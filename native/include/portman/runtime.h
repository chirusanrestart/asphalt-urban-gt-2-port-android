#ifndef PORTMAN_RUNTIME_H
#define PORTMAN_RUNTIME_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Minimal lifecycle for the statically linked PSP runtime.
 *
 * This does not load a game module, translate instructions, or execute game
 * code yet. Game code is intended to be recompiled ahead of time by the
 * host-side allegrexrecomp tool and linked into the final native build.
 */

typedef enum portman_runtime_status {
    PORTMAN_RUNTIME_OK = 0,
    PORTMAN_RUNTIME_ERROR = -1
} portman_runtime_status;

/* Initializes the Allegrex CPU state and PSP memory map. Idempotent. */
portman_runtime_status portman_runtime_init(void);

/* Releases PSP memory. Safe to call more than once. */
void portman_runtime_shutdown(void);

/* Returns non-zero after successful initialization. */
int portman_runtime_is_initialized(void);

#ifdef __cplusplus
}
#endif

#endif
