//! Synchronous execution of SV2Rust stateless tile entries on SDRAM PLE.

#[path = "mmio.rs"]
mod mmio;
use mmio::{install, read, write};

const DATA_BEGIN: u32 = 0x20000;
const DATA_END: u32 = 0xe0000;

#[derive(Clone, Copy)]
pub struct Region {
    pub start: u32,
    pub end: u32,
}

#[derive(Clone, Copy, PartialEq, Eq)]
pub struct Offset {
    pub row: i16,
    pub col: i16,
}

impl Offset {
    pub const fn new(row: i16, col: i16) -> Self {
        Self { row, col }
    }

    fn register(self) -> u32 {
        u32::from(self.row as u16) << 16 | u32::from(self.col as u16)
    }
}

#[derive(Clone, Copy)]
pub enum Input {
    Array {
        region: u8,
        offset: Offset,
        boundary: u32,
    },
    Constant(u32),
    Keep,
}

#[derive(Clone, Copy)]
pub struct Output {
    pub port: u8,
    pub offset: Offset,
    pub region: Option<u8>,
    pub reduce: Option<(u8, u8)>, // accumulator index and input width
}

#[derive(Clone, Copy)]
#[repr(u32)]
pub enum Operation {
    Disabled,
    Sum,
    Xor,
    And,
    Or,
    Min,
    Max,
}

#[derive(Clone, Copy)]
pub struct Reduction {
    pub operation: Operation,
    pub width: u8,
    pub signed: bool,
    pub initial: u32,
}

impl Reduction {
    pub const DISABLED: Self = Self {
        operation: Operation::Disabled,
        width: 32,
        signed: false,
        initial: 0,
    };

    fn register(self) -> u32 {
        self.operation as u32 | u32::from(self.width - 1) << 3 | u32::from(self.signed) << 8
    }
}

pub struct Plan<'a> {
    pub rows: u16,
    pub cols: u16,
    pub stride: u16, // words
    pub tile_rows: u16,
    pub tile_cols: u16,
    pub regions: &'a [Region],
    pub inputs: &'a [Input], // ordered by hardware input port, starting at zero
    pub outputs: &'a [Output],
    pub reductions: [Reduction; 2],
    pub replay: bool,
}

#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    Unsupported,
    InvalidProgram,
    InvalidPlan,
    AddressRange,
    Aliasing,
    Hardware(u32),
}

impl Plan<'_> {
    pub fn validate(&self, base: u32) -> Result<(), Error> {
        if self.rows == 0
            || self.cols == 0
            || self.stride < self.cols
            || self.tile_rows == 0
            || self.tile_cols == 0
            || self.regions.len() > 4
            || self.inputs.len() > 64
            || self.outputs.len() > 64
            || self.reductions.iter().any(|r| !(1..=32).contains(&r.width))
        {
            return Err(Error::InvalidPlan);
        }
        let begin = base.checked_add(DATA_BEGIN).ok_or(Error::AddressRange)?;
        let end = base.checked_add(DATA_END).ok_or(Error::AddressRange)?;
        let bytes = 4 * (u64::from(self.rows - 1) * u64::from(self.stride) + u64::from(self.cols));
        for (index, region) in self.regions.iter().enumerate() {
            if region.start < begin
                || region.end > end
                || region.start >= region.end
                || (region.start | region.end) & 3 != 0
                || u64::from(region.end - region.start) < bytes
            {
                return Err(Error::AddressRange);
            }
            if self.regions[..index]
                .iter()
                .any(|r| r.start < region.end && region.start < r.end)
            {
                return Err(Error::Aliasing);
            }
        }
        for input in self.inputs {
            if let Input::Array { region, .. } = *input {
                if usize::from(region) >= self.regions.len() {
                    return Err(Error::InvalidPlan);
                }
            }
        }
        for (index, &output) in self.outputs.iter().enumerate() {
            if output.port >= 64
                || output
                    .reduce
                    .is_some_and(|(slot, width)| slot >= 2 || !(1..=32).contains(&width))
                || (output.region.is_none() && output.reduce.is_none())
            {
                return Err(Error::InvalidPlan);
            }
            let Some(region) = output.region else {
                continue;
            };
            let pos = output.offset;
            if usize::from(region) >= self.regions.len()
                || pos.row < 0
                || pos.col < 0
                || pos.row as u16 >= self.tile_rows
                || pos.col as u16 >= self.tile_cols
            {
                return Err(Error::InvalidPlan);
            }
            if self.outputs[..index]
                .iter()
                .any(|o| o.region == Some(region) && o.offset == pos)
            {
                return Err(Error::Aliasing);
            }
            // Equal residues can refer to the same cell from different tiles.
            // Equal offsets are safe because the complete tile is read first.
            for input in self.inputs {
                if let Input::Array {
                    region: source,
                    offset,
                    ..
                } = *input
                {
                    if source == region
                        && offset != pos
                        && (i32::from(offset.row) - i32::from(pos.row)) % i32::from(self.tile_rows)
                            == 0
                        && (i32::from(offset.col) - i32::from(pos.col)) % i32::from(self.tile_cols)
                            == 0
                    {
                        return Err(Error::Aliasing);
                    }
                }
            }
        }
        Ok(())
    }
}

pub struct TileDma {
    base: u32,
    rows: u32,
    _exclusive: core::marker::PhantomData<*mut ()>,
}

impl TileDma {
    /// Install one or more existing stateless VLIW entries.
    ///
    /// # Safety
    /// The caller owns the PLE peripheral, its reserved memory, and the
    /// regions in every configured plan. Other agents must respect the
    /// ownership transitions described by publish_cpu_writes/acquire_cpu.
    pub unsafe fn attach(code: &[u64], lanes: usize, scratch_words: usize) -> Result<Self, Error> {
        if read(184) != 0x5449_4c31 || read(132) != 1 {
            return Err(Error::Unsupported);
        }
        if !matches!(lanes, 1 | 2 | 4 | 8)
            || read(8) as usize != lanes
            || code.is_empty()
            || code.len() % lanes != 0
            || code.len() / lanes > read(84) as usize
            || scratch_words > read(88) as usize
        {
            return Err(Error::InvalidProgram);
        }
        install(code, scratch_words, &[], true);
        Ok(Self {
            base: read(188),
            rows: (code.len() / lanes) as u32,
            _exclusive: core::marker::PhantomData,
        })
    }

    pub fn data_begin(&self) -> u32 {
        self.base + DATA_BEGIN
    }

    /// Publish CPU writes after the CPU has initialized a region. The prior
    /// CPU acquisition must have flushed any dirty PLE lines for that region.
    pub fn publish_cpu_writes(&mut self) {
        self.maintain(2);
    }

    /// Return the device-owned data to the CPU after completion, including
    /// after a failed run that may have written earlier tiles.
    pub fn acquire_cpu(&mut self) {
        self.maintain(2);
        self.maintain(1);
    }

    fn maintain(&mut self, command: usize) {
        #[cfg(target_arch = "riscv32")]
        unsafe {
            // The load waits for CPU_V1 cache maintenance, including the
            // private PLE writeback on command 2, to finish.
            core::arch::asm!(
                "fence iorw,iorw",
                "csrw 0x7f0, {command}",
                "csrw 0x7f0, zero",
                "lw zero, 0({address})",
                "fence iorw,iorw",
                command = in(reg) command,
                address = in(reg) self.data_begin(),
            );
        }
        #[cfg(not(target_arch = "riscv32"))]
        let _ = command;
    }

    pub fn configure(&mut self, plan: &Plan<'_>) -> Result<(), Error> {
        plan.validate(self.base)?;
        write(192, u32::from(plan.rows) << 16 | u32::from(plan.cols));
        write(
            196,
            u32::from(plan.tile_rows) << 16 | u32::from(plan.tile_cols),
        );
        write(200, u32::from(plan.stride));
        write(
            204,
            plan.inputs.len() as u32
                | (plan.outputs.len() as u32) << 7
                | u32::from(plan.replay) << 14,
        );
        for (i, region) in plan.regions.iter().enumerate() {
            write(208, i as u32);
            write(212, region.start - self.base);
            write(216, region.end - self.base);
        }
        write(220, 0);
        for (port, &input) in plan.inputs.iter().enumerate() {
            let (control, offset, fill) = match input {
                Input::Array {
                    region,
                    offset,
                    boundary,
                } => (u32::from(region) << 6, offset.register(), boundary),
                Input::Constant(value) => (1 << 8, 0, value),
                Input::Keep => (2 << 8, 0, 0),
            };
            write(224, control | port as u32);
            write(228, offset);
            write(232, fill);
        }
        for output in plan.outputs {
            let (slot, width) = output
                .reduce
                .map_or((0, 32), |(slot, width)| (slot + 1, width));
            let control = u32::from(output.port)
                | u32::from(output.region.unwrap_or(0)) << 6
                | 3 << 8
                | u32::from(slot) << 10
                | u32::from(output.region.is_some()) << 12
                | u32::from(width - 1) << 13;
            write(224, control);
            write(228, output.offset.register());
            write(232, 0);
        }
        write(
            236,
            plan.reductions[0].register() | plan.reductions[1].register() << 9,
        );
        write(240, plan.reductions[0].initial);
        write(244, plan.reductions[1].initial);
        Ok(())
    }

    pub fn set_ports(&mut self, first: u8, values: &[u32]) -> Result<(), Error> {
        if usize::from(first) + values.len() > 64 {
            return Err(Error::InvalidPlan);
        }
        write(24, u32::from(first));
        for &value in values {
            write(28, value);
        }
        Ok(())
    }

    pub fn execute(&mut self, entry: u32) -> Result<[u32; 2], Error> {
        if entry >= self.rows {
            return Err(Error::InvalidProgram);
        }
        write(248, entry);
        let error = read(252);
        if error != 0 {
            return Err(Error::Hardware(error));
        }
        Ok([read(240), read(244)])
    }
}
