# Static native build model

PortMan targets ahead-of-time (AOT) static recompilation. It is not intended to
ship a MIPS interpreter, a JIT compiler, or a compatibility wrapper that runs
the original PSP executable at runtime.

## Intended build pipeline

1. Keep the original game image and executable inputs outside this repository.
2. Run the pinned host-side `allegrexrecomp` build tool during development or
   the controlled build pipeline.
3. Review the generated C and its unresolved function/import report. Do not
   treat incomplete output as a working game port.
4. Compile the reviewed generated C together with the PortMan native core and
   the required PSP compatibility/runtime implementation for the target ABI.
5. Link the result into the Android application. At runtime, the application
   loads already-compiled native code; it does not translate PSP instructions.

## Current bootstrap scope

The first native target is a static C library named `portman_core`. It links
against the pinned `psprecomp` runtime and currently provides only:

- Allegrex CPU-state reset;
- PSP RAM, VRAM, and scratchpad initialization through the upstream runtime;
- deterministic shutdown;
- a host smoke test for initialization and PSP RAM read/write.

It does **not** load or execute Asphalt: Urban GT 2 yet. No game-derived C,
binary, ISO, firmware key material, or proprietary assets belong in this
repository.

## Build on the host

The upstream toolchain source must already be checked out locally at the
pinned revision used by this repository's CI.

```sh
cmake -S native -B build/native \
  -DPSPRECOMP_SOURCE_DIR="$PWD/.ci/psprecomp" \
  -DCMAKE_BUILD_TYPE=Release

cmake --build build/native --parallel
ctest --test-dir build/native --output-on-failure
```

The host build is deliberate: the recompiler executable is a build-time host
tool. Android cross-compilation is a separate stage that will consume its
generated C output. Do not try to execute the recompiler binary on the Android
device.

## Static-linking requirements for the Android stage

- Compile the generated game C and PortMan-owned C sources for the selected
  Android ABI with the Android NDK.
- Link the runtime implementation statically into the final native library.
- Keep host-only analysis/recompiler executables out of the Android package.
- Add ABI targets only after the same source set passes the host tests.
- Record the exact upstream toolchain commit and NDK version used for each
  reproducible build.
