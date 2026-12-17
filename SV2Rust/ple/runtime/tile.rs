//! Allocation-free tile traversal for row-major SDRAM state.

use core::ops::Range;

#[derive(Clone, Copy)]
pub struct Layout {
    rows: usize,
    cols: usize,
    tile_rows: usize,
    tile_cols: usize,
}

impl Layout {
    pub fn new(rows: usize, cols: usize, tile_rows: usize, tile_cols: usize) -> Option<Self> {
        rows.checked_mul(cols)?;
        if rows == 0 || cols == 0 || tile_rows == 0 || tile_cols == 0 {
            return None;
        }
        Some(Self {
            rows,
            cols,
            tile_rows,
            tile_cols,
        })
    }

    pub fn line(len: usize, tile_len: usize) -> Option<Self> {
        Self::new(1, len, 1, tile_len)
    }

    pub fn cells(self) -> usize {
        self.rows * self.cols
    }

    pub fn tiles(self) -> impl Iterator<Item = Tile> {
        (0..self.rows).step_by(self.tile_rows).flat_map(move |row| {
            (0..self.cols).step_by(self.tile_cols).map(move |col| Tile {
                row,
                col,
                rows: self.tile_rows.min(self.rows - row),
                cols: self.tile_cols.min(self.cols - col),
            })
        })
    }

    pub fn index(self, row: usize, col: usize) -> Option<usize> {
        (row < self.rows && col < self.cols).then(|| row * self.cols + col)
    }

    fn tile_ranges(self, tile: Tile) -> Option<impl Iterator<Item = Range<usize>>> {
        let row_end = tile.row.checked_add(tile.rows)?;
        let col_end = tile.col.checked_add(tile.cols)?;
        if tile.rows == 0 || tile.cols == 0 || row_end > self.rows || col_end > self.cols {
            return None;
        }
        Some((tile.row..row_end).map(move |row| {
            let start = row * self.cols + tile.col;
            start..start + tile.cols
        }))
    }
}

#[derive(Clone, Copy)]
pub struct Tile {
    pub row: usize,
    pub col: usize,
    pub rows: usize,
    pub cols: usize,
}

impl Tile {
    pub fn contains(self, row: usize, col: usize) -> bool {
        row.wrapping_sub(self.row) < self.rows && col.wrapping_sub(self.col) < self.cols
    }
}

pub struct Grid<'a, T> {
    layout: Layout,
    state: &'a mut [T],
}

impl<'a, T> Grid<'a, T> {
    pub fn new(layout: Layout, state: &'a mut [T]) -> Option<Self> {
        Some(Self {
            layout,
            state: state.get_mut(..layout.cells())?,
        })
    }

    /// Bind a row-major grid to an SDRAM allocation bounded by `region`.
    ///
    /// # Safety
    /// The caller must exclusively own the initialized `T` values at `base`
    /// in normally cacheable SDRAM for the lifetime of the grid.
    pub unsafe fn from_sdram(layout: Layout, base: usize, region: Range<usize>) -> Option<Self> {
        let bytes = layout.cells().checked_mul(core::mem::size_of::<T>())?;
        let end = base.checked_add(bytes)?;
        if bytes == 0
            || bytes > isize::MAX as usize
            || base == 0
            || base < region.start
            || end > region.end
            || base % core::mem::align_of::<T>() != 0
        {
            return None;
        }
        Some(Self {
            layout,
            state: core::slice::from_raw_parts_mut(base as *mut T, layout.cells()),
        })
    }

    pub fn words(&self) -> &[T] {
        self.state
    }

    pub fn dimensions(&self) -> (usize, usize) {
        (self.layout.rows, self.layout.cols)
    }

    pub fn words_mut(&mut self) -> &mut [T] {
        self.state
    }

    /// Visits and commits each tile before returning. Use in-place phases
    /// when every written cell is independent of other writes in that phase.
    pub fn phase(&mut self, mut execute: impl FnMut(Tile, &mut Self)) {
        for tile in self.layout.tiles() {
            execute(tile, self);
        }
    }

    /// Read every halo from the same phase snapshot, writing to a second grid.
    pub fn phase_to(
        &self,
        destination: &mut Grid<'_, T>,
        mut execute: impl FnMut(Tile, &Self, &mut Grid<'_, T>),
    ) {
        assert!(
            self.layout.rows == destination.layout.rows
                && self.layout.cols == destination.layout.cols
        );
        for tile in self.layout.tiles() {
            execute(tile, self, destination);
        }
    }
}

impl<T: Copy> Grid<'_, T> {
    /// Copy the core, in row-major order, to an exactly sized caller buffer.
    pub fn load(&self, tile: Tile, output: &mut [T]) -> Option<()> {
        let ranges = self.layout.tile_ranges(tile)?;
        if tile.rows * tile.cols != output.len() {
            return None;
        }
        for (range, row) in ranges.zip(output.chunks_exact_mut(tile.cols)) {
            row.copy_from_slice(&self.state[range]);
        }
        Some(())
    }

    /// Commit an exactly sized row-major core buffer to SDRAM.
    pub fn store(&mut self, tile: Tile, input: &[T]) -> Option<()> {
        let ranges = self.layout.tile_ranges(tile)?;
        if tile.rows * tile.cols != input.len() {
            return None;
        }
        for (range, row) in ranges.zip(input.chunks_exact(tile.cols)) {
            self.state[range].copy_from_slice(row);
        }
        Some(())
    }

    /// Read a cell in the tile or its halo. Negative offsets can cross the
    /// top or left edge of the tile. None denotes the physical grid boundary.
    pub fn read(&self, tile: Tile, row: isize, col: isize) -> Option<T> {
        self.get(
            tile.row.checked_add_signed(row)?,
            tile.col.checked_add_signed(col)?,
        )
    }

    pub fn get(&self, row: usize, col: usize) -> Option<T> {
        Some(self.state[self.layout.index(row, col)?])
    }

    pub fn reduce<R>(
        &self,
        initial: R,
        mut site_value: impl FnMut(usize, usize, &Self) -> R,
        mut combine: impl FnMut(R, R) -> R,
    ) -> R {
        let mut result = initial;
        for row in 0..self.layout.rows {
            for col in 0..self.layout.cols {
                result = combine(result, site_value(row, col, self));
            }
        }
        result
    }
}
