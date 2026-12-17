//! Host scheduling for the explicit Ising tile work item.

use crate::tile::{Grid, Tile};

const THRESHOLDS: [[u8; 5]; 8] = [
    [0, 0, 0, 0, 0],
    [4, 0, 0, 0, 0],
    [17, 1, 0, 0, 0],
    [34, 4, 0, 0, 0],
    [67, 17, 4, 1, 0],
    [94, 34, 12, 4, 1],
    [131, 67, 34, 17, 9],
    [171, 115, 77, 51, 34],
];

#[derive(Clone, Copy, Default)]
pub struct Inputs {
    pub rst: bool,
    pub start: bool,
    pub step_en: bool,
    pub config: Option<(usize, u32)>,
}

pub struct Ising<'a> {
    pub grid: Grid<'a, u32>,
    pub schedule: Schedule,
}

pub struct Schedule {
    pub busy: bool,
    pub done: bool,
    pub temperature: usize,
    pub color: usize,
    pub sweeps: u32,
    dwell: u32,
    sweeps_per_temp: u32,
}

fn initial_spin(prng: u32) -> u32 {
    (prng ^ (prng >> 7) ^ (prng >> 12)) & 1
}

fn advance(prng: u32) -> u32 {
    ((prng << 1) | ((prng >> 15 ^ prng >> 13 ^ prng >> 12 ^ prng >> 10) & 1)) & 0xffff
}

impl Schedule {
    pub fn new(sweeps_per_temp: u32) -> Self {
        assert!(sweeps_per_temp != 0);
        Self {
            busy: false,
            done: false,
            temperature: 7,
            color: 0,
            sweeps: 0,
            dwell: 0,
            sweeps_per_temp,
        }
    }

    pub fn phase_requested(&self, input: Inputs) -> bool {
        !input.rst && self.busy && input.step_en
    }

    pub fn thresholds(&self) -> [u32; 2] {
        let [a, b, c, d, e] = THRESHOLDS[self.temperature];
        [u32::from_le_bytes([a, b, c, d]), u32::from(e)]
    }

    pub fn complete_phase(&mut self) {
        self.color ^= 1;
        if self.color == 0 {
            self.sweeps = self.sweeps.wrapping_add(1);
            self.dwell += 1;
            if self.dwell == self.sweeps_per_temp {
                self.dwell = 0;
                if self.temperature == 0 {
                    self.busy = false;
                    self.done = true;
                } else {
                    self.temperature -= 1;
                }
            }
        }
    }

    pub fn control(&mut self, input: Inputs, state: &mut [u32], cols: usize) -> bool {
        if input.rst {
            *self = Self::new(self.sweeps_per_temp);
            for (row, line) in state.chunks_exact_mut(cols).enumerate() {
                for (col, word) in line.iter_mut().enumerate() {
                    let id = row * cols + col;
                    let seed = (0xace1 ^ (id as u32).wrapping_add(1).wrapping_mul(0x9e37)) & 0xffff;
                    let prng = seed.max(1);
                    let east = u32::from((row + col) % 4 == 0);
                    let south = u32::from((row + 2 * col) % 5 == 0);
                    *word = (south << 18) | (east << 17) | (prng << 1) | initial_spin(prng);
                }
            }
            true
        } else if !self.busy && input.start {
            *self = Self::new(self.sweeps_per_temp);
            self.busy = true;
            for word in state {
                let prng = (*word >> 1) & 0xffff;
                *word = (*word & 0x1e0000) | (advance(prng) << 1) | initial_spin(prng);
            }
            true
        } else if !self.busy {
            if let Some((index, config)) = input.config {
                if let Some(word) = state.get_mut(index) {
                    *word = (*word & 0x1ffff) | ((config & 15) << 17);
                    return true;
                }
            }
            false
        } else {
            false
        }
    }
}

impl<'a> Ising<'a> {
    pub fn new(grid: Grid<'a, u32>, sweeps_per_temp: u32) -> Self {
        Self {
            grid,
            schedule: Schedule::new(sweeps_per_temp),
        }
    }

    pub fn tick<const I: usize, const O: usize>(
        &mut self,
        input: Inputs,
        mut evaluate: impl FnMut(&[u32; I]) -> [u32; O],
    ) {
        assert!(I == 2 + 2 * O && O > 0);
        let (rows, cols) = self.grid.dimensions();
        if self.schedule.phase_requested(input) {
            let mut ports = [0; I];
            ports[..2].copy_from_slice(&self.schedule.thresholds());
            let color = self.schedule.color;
            self.grid.phase(|tile, grid| {
                update_tile(
                    tile,
                    grid.words_mut(),
                    rows,
                    cols,
                    color,
                    &mut ports,
                    &mut evaluate,
                );
            });
            self.schedule.complete_phase();
        } else {
            self.schedule.control(input, self.grid.words_mut(), cols);
        }
    }
}

pub fn energy(grid: &Grid<'_, u32>) -> i32 {
    grid.reduce(
        0i32,
        |row, col, grid| {
            let site = grid.get(row, col).unwrap();
            let q = site & 1;
            let mut energy = match site >> 19 {
                1 => 1 - 2 * q as i32,
                2 => 2 * q as i32 - 1,
                _ => 0,
            };
            if let Some(east) = grid.get(row, col + 1) {
                energy += 2 * ((q ^ east ^ (site >> 17)) & 1) as i32 - 1;
            }
            if let Some(south) = grid.get(row + 1, col) {
                energy += 2 * ((q ^ south ^ (site >> 18)) & 1) as i32 - 1;
            }
            energy
        },
        i32::wrapping_add,
    )
}

#[inline(always)]
fn update_tile<const I: usize, const O: usize>(
    tile: Tile,
    state: &mut [u32],
    rows: usize,
    cols: usize,
    color: usize,
    ports: &mut [u32; I],
    evaluate: &mut impl FnMut(&[u32; I]) -> [u32; O],
) {
    let mut indices = [0; O];
    let mut count = 0;
    for row in tile.row..tile.row + tile.rows {
        let first = tile.col + ((row ^ tile.col ^ color) & 1);
        for col in (first..tile.col + tile.cols).step_by(2) {
            let i = row * cols + col;
            let old = state[i];
            let mut halo = 0;
            // Include the sign of the bond, using the site that owns it.
            if col + 1 < cols {
                halo |= 0x10 | ((state[i + 1] ^ (old >> 17)) & 1);
            }
            if col > 0 {
                let west = state[i - 1];
                halo |= 0x20 | (((west ^ (west >> 17)) & 1) << 1);
            }
            if row + 1 < rows {
                halo |= 0x40 | (((state[i + cols] ^ (old >> 18)) & 1) << 2);
            }
            if row > 0 {
                let north = state[i - cols];
                halo |= 0x80 | (((north ^ (north >> 18)) & 1) << 3);
            }
            indices[count] = i;
            ports[2 + 2 * count] = old;
            ports[3 + 2 * count] = halo;
            count += 1;
            if count == O {
                let next = evaluate(ports);
                for (index, word) in indices.into_iter().zip(next) {
                    state[index] = word;
                }
                count = 0;
            }
        }
    }
    if count != 0 {
        ports[2 + 2 * count..].fill(0);
        let next = evaluate(ports);
        for (index, word) in indices.into_iter().zip(next).take(count) {
            state[index] = word;
        }
    }
}
