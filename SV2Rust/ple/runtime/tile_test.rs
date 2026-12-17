#[path = "tile.rs"]
mod tile;
use tile::{Grid, Layout, Tile};

#[test]
fn line_phase_reads_previous_state_and_reduces_outputs() {
    let layout = Layout::line(5, 2).unwrap();
    let mut source = [1u32, 2, 3, 4, 5];
    let mut target = [0; 5];
    let source = Grid::new(layout, &mut source).unwrap();
    let mut target = Grid::new(layout, &mut target).unwrap();
    source.phase_to(&mut target, |tile, old, new| {
        let mut result = [0; 2];
        for (col, value) in result.iter_mut().enumerate().take(tile.cols) {
            *value = old.read(tile, 0, col as isize - 1).unwrap_or(0)
                + old.read(tile, 0, col as isize + 1).unwrap_or(0);
        }
        new.store(tile, &result[..tile.cols]).unwrap();
    });
    assert_eq!(target.words(), [2, 4, 6, 8, 4]);
    let get = |r, c, g: &Grid<'_, u32>| g.get(r, c).unwrap();
    assert_eq!(target.reduce(0, get, u32::wrapping_add), 24);
    assert_eq!(target.reduce(0, get, core::ops::BitXor::bitxor), 12);
    assert_eq!(target.reduce(u32::MAX, get, u32::min), 2);
    assert_eq!(target.reduce(0, get, u32::max), 8);
}

#[test]
fn rectangular_tiles_clip_and_commit_only_the_core() {
    let layout = Layout::new(3, 5, 2, 3).unwrap();
    let mut words = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14];
    let mut grid = Grid::new(layout, &mut words).unwrap();
    grid.phase(|tile, grid| {
        let mut scratch = [0; 6];
        let core = &mut scratch[..tile.rows * tile.cols];
        grid.load(tile, core).unwrap();
        core.iter_mut().for_each(|value| *value += 10);
        grid.store(tile, core).unwrap();
    });
    let last = layout.tiles().last().unwrap();
    assert!(last.contains(2, 3));
    assert!(!last.contains(1, 3));
    assert_eq!(grid.read(last, -1, -1), Some(17));
    assert_eq!(grid.read(last, 0, 2), None);
    assert_eq!(
        grid.words(),
        [10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24]
    );
    let invalid = Tile { rows: 2, ..last };
    assert_eq!(grid.store(invalid, &[0; 4]), None);
    assert_eq!(grid.store(last, &[0]), None);
}

#[test]
fn sdram_allocation_checks_bounds_and_alignment() {
    let layout = Layout::new(2, 2, 2, 2).unwrap();
    assert!(Layout::new(usize::MAX, 2, 1, 1).is_none());
    assert!(Layout::line(4, 0).is_none());
    let mut state = [0u32; 4];
    let base = state.as_mut_ptr() as usize;
    let mut mapped = unsafe { Grid::<u32>::from_sdram(layout, base, base..base + 16) }.unwrap();
    assert_eq!(mapped.dimensions(), (2, 2));
    mapped.words_mut()[3] = 17;
    assert_eq!(state[3], 17);
    assert!(unsafe { Grid::<u32>::from_sdram(layout, base + 1, base..base + 17) }.is_none());
    assert!(unsafe { Grid::<u32>::from_sdram(layout, base, base..base + 15) }.is_none());
}
