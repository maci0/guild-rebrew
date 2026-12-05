# Reconstruction objective

Recover one readable C89 source tree that the original developers most likely
wrote, and reproduce every byte of all five configured targets using their
original toolchains.

| Target | Edition | Reference binary |
| --- | --- | --- |
| `server.dll` | English server | `original/Server/server.dll` |
| `Europa1400Gold_TL.exe` | English GoldTL client | `original/Europa1400Gold_TL.exe` |
| `Europa1400Gold.exe` | English Gold client | `original/Europa1400Gold.exe` |
| `GildeGold_TL.exe` | German v2.06 D3D8 client | `original/de/GildeGold_TL.exe` |
| `server_de.dll` | German v2.06 server | `original/de/server.dll` |

`server_de.dll` is the project target name; its output is the German
`server.dll`. Target identities and compiler settings live in
[rebrew-project.toml](rebrew-project.toml).

## Priorities

1. Preserve the byte-identical English server and finish its source recovery.
   Recover the German server from the same tree. Account for discarded or
   intermediate contributions where evidence shows they affect the final link.
2. Recover English GoldTL as the shared client baseline.
3. Validate and recover English Gold and German GoldTL from that shared tree,
   including their edition-specific code, data and build contexts.

## Acceptance criteria

- A reproducible build produces raw toolchain output identical to each complete
  reference file, including code, data, headers, imports, exports, resources,
  relocations and padding. No post-link byte repairs or build-time copying of
  bytes from reference binaries.
- Every game function is faithful C89 or positively evidenced original assembly,
  and reaches object `EXACT` or verified linked `EXACT` for every target that
  retains it. A whole-function assembly reconstruction without original assembly
  evidence does not complete source recovery.
- Library origin and the selected build provider are established separately.
  Linked stock libraries retain ownership of their code and data.
- Data contents, complete extents, placement, relocation operand bindings and
  storage owners are verified. Interior views identify their backing objects;
  masked relocation agreement alone does not establish operand identity.
- The English server passes its [gate](docs/build.md#run-the-server-gate),
  including Wine resolution of `Init` and `Exit`, 100 imports and `.text`
  VirtualSize `0x22846`. The German server passes equivalent checks against its
  own reference, including loading and export resolution. Each client passes
  checks against its own reference's structure, imports and resources.
- Shared declarations, types and definitions agree across all five targets.
  Evidenced edition differences remain in shared definitions or edition-specific
  translation units. All-target lint has zero errors and zero warnings.
- Remove invented padding, placeholder calls, fabricated logs, drifting copies,
  and post-link repairs.

## Working rules

- Report raw-file agreement, accounted code bytes, game C recovery and data
  verification separately for each target. Separate `EXACT`, `RELOC` and
  `PROVEN`; neither masked agreement nor semantic proof completes byte recovery.
  Library code and padding do not count as game C recovery.
- Use the task queue in [docs/TODO.md](docs/TODO.md) and current canonical
  measurements; dated snapshots are historical evidence.
- Follow [AGENTS.md](AGENTS.md) for implementation, verification and commit
  gates. Record changes, evidence, decision owner and verification in the
  [provenance ledger](docs/provenance.md).
- Prefer the smallest faithful change that advances a target toward exact match.
  Use the evidenced compiler and flags for the whole translation unit.
- Base names, types, padding and behavior on binary evidence, known libraries or
  confirmed source. Preserve attested spelling and mark inferred names under the
  [naming conventions](docs/naming_conventions.md).
- Keep all five targets buildable after every change. Reverify affected editions
  and preserve the English server's raw-file identity. No target's stored
  function status may fall under the project gates.
