# Asphalt Urban GT 2: Android native port

This repository tracks the investigation and implementation of a native Android
port of the European PSP release **ULES00719**.

## Project goals

- Recompile the game's PSP Allegrex code into native ARM code.
- Support Android **ARMv7 (armeabi-v7a)** and **ARM64 (arm64-v8a)**.
- Implement the PSP runtime services required by this specific game.
- Do not depend on a PSP emulator at runtime.

## Current status

The repository is being initialized. The first automated workflow builds and
tests the pinned upstream PSP static-recompilation toolkit. This is a toolchain
baseline, **not yet a game build** and not proof that the game runs on Android.

See [the initial ISO analysis](docs/analysis/initial-iso-report.md) for the
recorded disc identity and the next verification steps.

## Source and game-data policy

This is a public repository. Do not commit the commercial game archive, ISO,
PSP executables, decrypted modules, generated game code, or proprietary assets.
The local game dump must remain outside Git. The root `.gitignore` blocks
common game-image and binary formats as a safety measure.

The project uses [sp00nznet/psprecomp](https://github.com/sp00nznet/psprecomp)
as an upstream research/toolchain dependency, pinned to a specific commit in
the CI workflow. Review its MIT license and upstream changes before updating
that pin.

## CI

GitHub Actions builds the upstream CMake project and runs its synthetic test
suite. The tests use hand-written instruction encodings and synthetic buffers;
they do not require or upload game data.

Workflow: **PSP recompiler toolchain CI**.
