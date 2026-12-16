#include "portman/runtime.h"

#include "psprecomp/cpu.h"
#include "psprecomp/mem.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const uint32_t test_address = PSP_RAM_BASE + 0x1000u;
    const uint32_t test_value = 0x504D414Eu; /* "PMAN" */

    puts("[1] runtime starts uninitialized");
    fflush(stdout);
    assert(!portman_runtime_is_initialized());

    puts("[2] initialize runtime");
    fflush(stdout);
    assert(portman_runtime_init() == PORTMAN_RUNTIME_OK);
    assert(portman_runtime_is_initialized());

    /* Initialization must leave the Allegrex zero register at zero. */
    puts("[3] verify CPU zero register");
    fflush(stdout);
    assert(psp_cpu.r[PSP_REG_ZERO] == 0u);

    /* Verify the runtime's PSP RAM is writable and readable. */
    puts("[4] inspect PSP RAM mapping");
    fflush(stdout);
    assert(psp_mem.ram != NULL);
    assert(psp_mem_ptr(test_address, sizeof(test_value)) != NULL);

    puts("[5] write PSP RAM");
    fflush(stdout);
    psp_write32(test_address, test_value);

    puts("[6] read PSP RAM");
    fflush(stdout);
    assert(psp_read32(test_address) == test_value);

    /* Repeated initialization must not discard the active memory map. */
    puts("[7] verify repeated initialization");
    fflush(stdout);
    assert(portman_runtime_init() == PORTMAN_RUNTIME_OK);
    assert(psp_read32(test_address) == test_value);

    puts("[8] shutdown runtime");
    fflush(stdout);
    portman_runtime_shutdown();
    assert(!portman_runtime_is_initialized());

    /* Shutdown is intentionally safe when called repeatedly. */
    portman_runtime_shutdown();

    puts("PortMan native runtime smoke test passed.");
    return 0;
}
