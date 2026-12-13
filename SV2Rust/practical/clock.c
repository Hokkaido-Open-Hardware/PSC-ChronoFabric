// Monotonic wall time inside the vvp simulation, independent of RTL time.
#include <stdint.h>
#include <time.h>
#include <vpi_user.h>

static PLI_INT32 sample(PLI_BYTE8 *unused) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    s_vpi_value value = {.format = vpiRealVal};
    value.value.real = now.tv_sec + now.tv_nsec * 1e-9;
    vpi_put_value(vpi_handle(vpiSysTfCall, NULL), &value, NULL, vpiNoDelay);
    return 0;
}
static void install(void) {
    s_vpi_systf_data tf = {.type = vpiSysFunc, .sysfunctype = vpiRealFunc,
                           .tfname = "$wall_time", .calltf = sample};
    vpi_register_systf(&tf);
}
void (*vlog_startup_routines[])(void) = {install, 0};
