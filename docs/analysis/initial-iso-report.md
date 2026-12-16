# Initial ISO analysis record

This document preserves the metadata observed during the initial inspection of
the user-provided archive. It is an analysis record, not a copy of the game.

## Disc identity

| Field | Observed value |
|---|---|
| Game | Asphalt: Urban GT 2 |
| Region / languages | Europe; En, Fr, De, Es, It |
| Disc ID | `ULES00719` |
| PARAM.SFO version | `1.01` |
| ISO size | `884,146,176` bytes |
| ISO CRC-32 | `f867eb93` |
| ISO SHA-256 | `64ab1ba788baade948b9b89d47145a653c063e85afed403b89d917d8a8703ec4` |
| Uploaded ZIP size | `295,571,854` bytes |

The ZIP passed its CRC integrity test during the inspection. The ISO size and
hash identify the expected European disc image. Recompute both hashes from the
locally held file before relying on them for a future binary-analysis run.

## Executable observations

The first inspection recorded the following:

- `PSP_GAME/SYSDIR/EBOOT.BIN` is a PSP-wrapped executable, beginning with
  `~PSP`.
- `PSP_GAME/SYSDIR/BOOT.BIN` was readable as an ELF32 little-endian MIPS
  executable in that inspection.
- The module metadata included the string `187 Ride Or Die`.

The internal module name is an observation, not proof that the wrong game
executable is present. Keep it as an open verification item. Upstream
`psprecomp` documentation notes that retail-disc `BOOT.BIN` files can be
zeroed, so verify the exact bytes and extraction path again before selecting
the input module.

## Next verification steps

1. Recompute the ISO SHA-256 and CRC-32 from the local original.
2. List the ISO directory tree and verify the exact paths and sizes of
   `EBOOT.BIN`, `BOOT.BIN`, and `PARAM.SFO`.
3. Inspect the `~PSP` header and determine whether the executable is encrypted
   or requires KIRK decryption.
4. Run the upstream container inspection and disassembly tools against the
   locally supplied data.
5. Record decoder coverage, imports, relocations, and unresolved instructions
   before writing any game-specific runtime code.

## Handling rules

Do not add the ZIP, ISO, executable modules, decrypted binaries, PSP key
material, or generated game-derived C files to this public repository. Keep
those inputs local. Commit only independently authored code, generic tests,
metadata that does not reproduce game content, and technical notes.
