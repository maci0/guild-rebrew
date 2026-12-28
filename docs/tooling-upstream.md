# Tooling

Use `uv run --frozen rebrew <command>` and its public APIs before adding a helper.
`pyproject.toml` and `uv.lock` specify package pins (currently `rebrew==6.194.0`
and `recoverage==11.3.0`). Metadata uses dual SQLite+TOML replication
(`read_backends = ["sqlite", "toml"]`, `write_backends = ["sqlite", "toml"]`),
and compilation runs via the configured `unshare` execution backend inside
pinned toolchain image filesystems. A sibling tooling checkout is not needed for
normal reconstruction.

## Choose an existing command

| Need | Command group |
| --- | --- |
| Address-keyed research | `source findings` |
| Work selection and accounting | `todo`, `status`, `coverage catalog` |
| Symbolize data accesses | `source symbolize --dry-run` |
| Verify that a stored allocation covers a data access | `data resolve ADDRESS --width N --json` |
| Check casts across editions | `source drop-dead-casts FILE --image-headers --check` |
| Gate checkpoint verdicts | `metadata checkpoint --base REV --exceptions docs/checkpoint-exceptions.txt` |
| Fail on lint warnings | `lint --warnings-as-errors --all-targets` |
| Check raw PE geometry | `binary pe FILE --json` |
| Rename/rebind a definition | `source rename`, `source binding` |
| Inspect native code and references | `binary asm show`, `binary xrefs` |
| Review/repair native boundaries | `binary repair-extents --dry-run` |
| Compare function bytes | `test`, `diff`, `diagnose probe` |
| Check linked operands/placement | `binary relocs`, `build check-text-placement`, `build check-data-placement` |
| Organize source/link order | `source organize`, `build anchors`, `build link-order` |
| Check library origin/providers | `library inspect`, `library match`, `library review-native`, `library adopt` |
| Reproduce vendor sources | `library vendor` |
| Review global and callback rewrites | `source check-symbol-rewrites --base HEAD --file FILE` |
| Replace evidenced code addresses and import calls | `source symbolize FILE --kind code\|imports --dry-run` |
| Preview raw strings | `source inline-strings --raw-addresses --files FILE --json` |
| Review related-target pairs | `source import-related --from TARGET --pair-evidence` |
| Search pairs independently of link order | `source import-related --from TARGET --pair-evidence --global-search` |
| Apply reviewed replacement bindings | `source binding rebind-batch PLAN --reason EVIDENCE --dry-run` |
| Preview function TOML drop-ins | `metadata split-functions --dry-run` |
| Refresh library inventories after adoption or rehome | `library headers src/library_*.h --dry-run` |
| Preview extents from byte verdicts | `binary preview-extents` |
| Compare translation-unit objects | `build compare-objects OLD NEW` |
| Report successful link-map providers | `build link-providers MAP` |
| Load a trusted DLL and resolve its exports | `build wine-load DLL Init Exit` |
| Render status SVGs | `coverage progress-svg STATUS.json` |

Read the command's help before composing flags. Preview guarded writes and use
the returned digest. [AGENTS.md](../AGENTS.md) owns metadata and upstream repair rules.

## Project-specific scripts

| Script | Purpose |
| --- | --- |
| `scripts/gate.sh` | Project verification gates (server DLLs, GoldTL, lint, and config checks) |
| `scripts/goldtl_link.py` | Two-pass NB10 PDB link driver for `Europa1400Gold_TL.exe` |
| `scripts/gen_import_includes.py` | Native import retention/order recipe |
| `scripts/clang-tidy-hook.sh` | Run `clang-tidy` across each file's configured target defines |
| `scripts/check_gate_configs.py` | Validate gate configuration and policy consistency |
| `scripts/onboarding.py` | CI and onboarding environment checks |
| `scripts/refresh_readme_status.py` | Refresh the generated status block in `README.md` |
| `scripts/link_worktree_original.py` | Link ignored `original/` binaries into a git worktree |
| `scripts/consolidate_decls.py`, `scripts/drop_duplicate_decls.py`, `scripts/drop_fnptr_casts.py`, `scripts/drop_unused_externs.py`, `scripts/drop_unused_locals.py` | Local header-placement and declaration/cast cleanup. Prefer `types contracts` and `source check-readability` for new audits |
| `scripts/type_records.py`, `scripts/type_messages.py` | Guild record and packet layouts, selectors and verified rewrite inputs |
| `scripts/check_c89_hygiene.py`, `scripts/drop_default_callconv.py` | Guild C89 and `/Gd` cleanup. Review target flags and type evidence before applying |

Layout generators do not establish original storage owners.
The BSS and data-lead generators were removed on 2026-11-12; their
outputs (`src/bss_layout/*.c`) remain committed. Recreating those generators
would risk reassigning ADDRESS bindings and splitting complete objects. Retired
split-link, copied-CRT and replacement-import emitters are not build alternatives.

## Open gaps

Log missing capabilities in upstream `docs/IDEAS-GUILD.md` (problem, capability, replay evidence); fix tooling bugs upstream with regression tests and passing suite before resuming reconstruction ([AGENTS.md](../AGENTS.md#upstream-rebrew)). Preview `data layout fill` and review target paths/ownership before applying. All four `src/crt_region/` files (`crt_imports.c`, `data_globals.c`, `rdata_restore.c`, `section_spans.c`) are historical experiments excluded from builds by CMake and documented in metadata support purposes.
