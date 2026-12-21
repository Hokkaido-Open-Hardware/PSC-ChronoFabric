#include "coremark.h"

_Static_assert(TOTAL_DATA_SIZE == 2000, "standard CoreMark 2K run");
_Static_assert(sizeof(void *) == 4, "RV32 ILP32 shell");

volatile ee_s32 seed1_volatile, seed2_volatile;
volatile ee_s32 seed3_volatile = 0x66;
volatile ee_s32 seed4_volatile, seed5_volatile;
ee_u32 default_num_contexts = 1;
const char psc_coremark_compiler[] = COMPILER_VERSION;

// Mirrors shell/coremark.rs. The foreground shell serializes calls.
struct measurement {
    uint64_t cycles;
    uint32_t validated;
    uint16_t list, matrix, state, final_crc;
};
static struct measurement *current;
static uint32_t cpu_hz;
static uint64_t start;

static uint64_t cycles(void)
{
    // AE350 enables CY in mcounteren and scounteren before entering S mode.
    // CPU_V1 implements both read-only user CSRs directly.
    uint32_t high, low, check;
    do {
        __asm__ volatile ("rdcycleh %0\n\trdcycle %1\n\trdcycleh %2"
                          : "=r"(high), "=r"(low), "=r"(check) :: "memory");
    } while (high != check);
    return ((uint64_t)high << 32) | low;
}

void start_time(void) { start = cycles(); }
void stop_time(void) { current->cycles = cycles() - start; }
CORE_TICKS get_time(void) { return current->cycles; }
secs_ret time_in_secs(CORE_TICKS ticks) { return ticks / cpu_hz; }

void portable_init(core_portable *p, int *argc, char *argv[])
{
    (void)argc;
    (void)argv;
    p->portable_id = 1;
}

void portable_fini(core_portable *p)
{
    const core_results *r = (const core_results *)((const char *)p - offsetof(core_results, port));
    current->list = r->crclist;
    current->matrix = r->crcmatrix;
    current->state = r->crcstate;
    current->final_crc = r->crc;
    p->portable_id = 0;
}

// EEMBC main returns 0 even on failure. Accept only its positive verdict,
// after seed, algorithm CRC, type and duration checks. Never print from C:
// the RV32 upstream %lu tick field would truncate long measurements.
int ee_printf(const char *format, ...)
{
    static const char success[] = "Correct operation validated.";
    if (__builtin_strncmp(format, success, sizeof success - 1) == 0)
        current->validated = 1;
    return 0;
}

int MAIN_FUNC_NAME(void);
void psc_coremark_measure(uint32_t hz, uint32_t seed, uint32_t iterations,
                          struct measurement *out)
{
    current = out;
    current->validated = 0;
    cpu_hz = hz;
    seed1_volatile = seed2_volatile = seed;
    seed4_volatile = iterations;
    MAIN_FUNC_NAME();
    current = NULL;
}
