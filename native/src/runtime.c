#include "portman/runtime.h"

#include "psprecomp/cpu.h"
#include "psprecomp/mem.h"

static int g_initialized;

portman_runtime_status portman_runtime_init(void)
{
    if (g_initialized) {
        return PORTMAN_RUNTIME_OK;
    }

    psp_cpu_reset();

    if (psp_mem_init() != 0) {
        psp_cpu_reset();
        return PORTMAN_RUNTIME_ERROR;
    }

    g_initialized = 1;
    return PORTMAN_RUNTIME_OK;
}

void portman_runtime_shutdown(void)
{
    if (!g_initialized) {
        return;
    }

    psp_mem_free();
    psp_cpu_reset();
    g_initialized = 0;
}

int portman_runtime_is_initialized(void)
{
    return g_initialized;
}
