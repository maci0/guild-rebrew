# Reconstruction objective

Recover the shared C source the original developers most likely wrote and
reproduce every byte of `server.dll`, `Europa1400Gold_TL.exe`, and
`Europa1400Gold.exe` using the original toolchains.

## Priorities

1. Preserve and recover the server. Include any discarded or intermediate
   contributions that affect its final link.
2. Recover GoldTL and Gold from the shared tree.
3. Validate the shared tree against Gold and recover Gold-specific code.

## Acceptance criteria

- Raw toolchain output for each target matches its reference binary in full
  (code, data, headers, imports, exports, resources, and relocations).
- Game functions are faithful C or evidenced original assembly. Each function
  reaches object `EXACT` or verified linked `EXACT`. Record library origin and
  the selected provider separately.
- Data bytes, placement, operand bindings, and storage owners are verified.
- The server passes its gate (see `docs/build.md`), including Wine resolution
  of `Init` and `Exit`, 100 imports, and `.text` VirtualSize `0x22846`.
  Each client passes equivalent checks against its own reference.
- Shared declarations, types, and definitions agree across all targets.
  All-target lint passes with no findings.
- Remove invented padding, placeholder calls, fabricated logs, drifting copies,
  and post-link repairs.

## Working rules

- Report raw-file agreement, accounted code bytes, game C recovery, and data
  verification as separate metrics.
- Follow the current task queue and measurements in `docs/TODO.md`.
- Follow all implementation and verification requirements in `AGENTS.md`.
- Prefer the smallest change that advances a target toward exact match.
- Do not invent names, padding, or behavior. Use only evidence from the
  binaries, known libraries, or prior confirmed source.
- Keep the tree buildable for all three targets after every change.
