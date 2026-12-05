# Reconstruction objective

Recover the readable C89 source the developers most likely wrote for Europa 1400. From that one tree, each edition's original toolchain must reproduce its complete reference file byte for byte.

| Target | Edition | Reference binary |
| --- | --- | --- |
| `server.dll` | English server | `original/Server/server.dll` |
| `Europa1400Gold_TL.exe` | English GoldTL client | `original/Europa1400Gold_TL.exe` |
| `Europa1400Gold.exe` | English Gold client | `original/Europa1400Gold.exe` |
| `GildeGold_TL.exe` | German v2.06 D3D8 client | `original/de/GildeGold_TL.exe` |
| `server_de.dll` | German v2.06 server | `original/de/server.dll` |

Both server builds produce a file named `server.dll`. Select the German build by its target name, `server_de.dll`. [Target configuration](rebrew-project.toml)

## Priorities

1. Preserve the English server's byte-identical raw link while finishing its source recovery. Recover the German server from the same definitions. Include intermediate or discarded contributions when object or link evidence shows how they affect the final image.
2. Recover English GoldTL as the baseline for shared client code.
3. Check those definitions against English Gold and German GoldTL. Recover the code, data, and build settings specific to each edition.

## Acceptance criteria

- **Raw binary.** A clean build must match the target's entire reference file in length and contents, including headers, code, data, imports, exports, resources, relocations, and padding. Compare the unmodified linker output. Build without copying bytes from the reference or applying post-link repairs.
- **Game code.** Recover each retained game function in faithful C89. Retain assembly where there is positive evidence that the developers used it. Verify its full extent, including reachable blocks and embedded switch tables. Require an exact byte match in the object (object `EXACT`) or at the function's reference address in the raw link (linked `EXACT`). Resolve call and data operands to their intended targets.
- **Libraries and data.** Record each library routine's origin and the source file or archive member that supplied it to the link. Leave stock library code and data with the library that provides them. Verify each data object's owner, full extent, contents, and address, including zero-initialized storage. Identify the backing object and offset of each interior reference.
- **Shared source.** Give common behavior one definition with consistent declarations and types. Keep edition differences where native evidence requires them. Replace placeholder calls and data with verified providers. Remove invented padding and fabricated logs.
- **Target checks.** The English server must pass its full gate, including Wine resolution of `Init` and `Exit`, 100 imported symbols, and `.text` VirtualSize `0x22846`. Check the German server's loading and exports, and each client's structure, imports, and resources, against that edition's reference. [Server gate](docs/build.md#run-the-server-gate)

## Working rules

1. Pick the highest-priority unfinished item in the [work queue](docs/TODO.md) and confirm its current measurement.
2. Make the smallest faithful change supported by the binary, a known library, or confirmed source. Use the evidenced compiler and flags for the whole translation unit. Preserve attested spellings and mark inferred names. [Naming conventions](docs/naming_conventions.md)
3. Keep all five targets buildable and reverify each affected edition. Report raw-file agreement, accounted `.text` bytes, game C recovery, and data verification separately per target. Libraries and padding count toward `.text` coverage. Exclude them and whole-function assembly from game C totals. Report `RELOC` as a masked match and `PROVEN` as a bounded semantic result. [Measurement rules](docs/measure-traps.md)
4. Record the change, reason, evidence, owner, and verification in the [provenance ledger](docs/provenance.md). Commit and push to `main` when both English clients link, the English server gate passes, all five targets lint with zero errors and warnings, and no stored function status falls. Repeat until all five targets meet the acceptance criteria. [Project rules](AGENTS.md#commits)
