# Reconstruction objective

Recover the developers' likely readable C89 source in one tree. Each edition's original toolchain must reproduce its complete reference file byte for byte.

| Target | Edition | Reference binary |
| --- | --- | --- |
| `server.dll` | English server | `original/Server/server.dll` |
| `Europa1400Gold_TL.exe` | English GoldTL client | `original/Europa1400Gold_TL.exe` |
| `Europa1400Gold.exe` | English Gold client | `original/Europa1400Gold.exe` |
| `GildeGold_TL.exe` | German v2.06 D3D8 client | `original/de/GildeGold_TL.exe` |
| `GildeGold.exe` | German v2.06 DirectDraw client | `original/de/GildeGold.exe` |
| `server_de.dll` | German v2.06 server | `original/de/server.dll` |

Both servers build as `server.dll` (German target `server_de.dll`).
[Target configuration](rebrew-project.toml)

## Priorities

1. Keep English server (`server.dll`), German server (`server_de.dll`), and English GoldTL (`Europa1400Gold_TL.exe`) byte-identical from clean pure-C89 links while finishing source recovery.
2. Reach byte identity for German GoldTL (`GildeGold_TL.exe`), English Gold (`Europa1400Gold.exe`), and German Gold (`GildeGold.exe`) from the same shared tree, recovering edition-specific code, data, and build settings.

## Acceptance criteria

- Raw binary: Clean build matches reference byte-for-byte (headers, code, data, imports, exports, resources, relocations, padding) from unmodified linker output without copying reference bytes or post-link repairs.
- Game code: Recover each retained game function in faithful C89; keep assembly only with positive evidence of original use. Verify full extent (all reachable blocks, embedded switch tables), require object `EXACT` or linked `EXACT` at reference VA, and resolve call/data operands to intended targets.
- Libraries and data: Record each library routine's origin and link provider (source file or archive member); keep stock library code/data in its archive. Verify each data object's owner, full extent (including zero-initialized storage), contents, and VA; record backing object and offset for every interior reference.
- Shared source: One definition per common behavior with consistent declarations/types; isolate edition differences where native evidence requires. Replace placeholders with verified providers; remove invented padding and fabricated logs.
- Target checks: English server passes full gate (Wine resolution of `Init`/`Exit`, 100 imports, `.text` VirtualSize `0x22846`); verify German server loading/exports and each client's structure, imports, and resources against its reference ([server gate](docs/build.md#run-the-server-gate)).

## Working rules

1. Confirm current measurement of the highest-priority open [work item](docs/TODO.md).
2. Make the smallest faithful change backed by the binary, known library, or confirmed source using evidenced whole-TU compiler/flags. Preserve attested spellings; mark inferred names ([naming conventions](docs/naming_conventions.md)).
3. Keep all six targets buildable and reverify every affected edition. Report raw-file agreement, accounted `.text`, game C recovery, and data verification separately per target (libraries/padding count in `.text`, not game C; exclude whole-function assembly from game C; report `RELOC` as masked and `PROVEN` as bounded semantic equivalence; [measurement rules](docs/measure-traps.md)).
4. Log change, reason, evidence, owner, and verification in [docs/provenance.md](docs/provenance.md). Commit and push to `main` when `Europa1400Gold.exe` links, raw-link byte identity holds for `server.dll`, `server_de.dll`, and `Europa1400Gold_TL.exe`, all six targets pass lint with zero errors/warnings, and no stored status falls; repeat until all six targets meet acceptance criteria ([project rules](AGENTS.md#commits)).
