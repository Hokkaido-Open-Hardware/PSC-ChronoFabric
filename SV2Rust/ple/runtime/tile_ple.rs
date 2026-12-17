//! One installed, reusable SDRAM PLE tile entry.

#[allow(dead_code)]
#[path = "mmio.rs"]
mod mmio;
use mmio::{check_completion, install, read, write};

pub struct TilePle<'a, const I: usize, const O: usize> {
    masks: &'a [u32; I],
    _exclusive: core::marker::PhantomData<*mut ()>,
}

impl<'a, const I: usize, const O: usize> TilePle<'a, I, O> {
    /// Install a stateless entry at PC 0.
    ///
    /// # Safety
    /// The caller must exclusively own the MMIO peripheral while this
    /// handle is live. Code and masks must describe a stateless entry at PC 0.
    pub unsafe fn attach(
        code: &[u64],
        lanes: usize,
        scratch_words: usize,
        masks: &'a [u32; I],
    ) -> Self {
        assert!(I <= 64 && (1..=64).contains(&O));
        assert!(matches!(lanes, 1 | 2 | 4 | 8) && !code.is_empty() && code.len() % lanes == 0);
        let rows = code.len() / lanes;
        assert!(read(132) == 1 && read(8) as usize == lanes);
        assert!(rows <= 1024 && rows <= read(84) as usize && scratch_words <= read(88) as usize);
        install(code, scratch_words, &[], true);
        // install resets the active width to the hardware width.
        Self {
            masks,
            _exclusive: core::marker::PhantomData,
        }
    }

    #[inline(always)]
    pub fn evaluate(&mut self, input: &[u32; I]) -> [u32; O] {
        write(24, 0);
        for (value, mask) in input.iter().zip(self.masks) {
            write(28, value & mask);
        }
        write(20, 0);
        let mut output = [0; O];
        for (port, value) in output.iter_mut().enumerate() {
            if O > 1 {
                write(32, port as u32);
            }
            *value = read(36);
        }
        check_completion();
        output
    }
}
