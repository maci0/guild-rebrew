# Tooling

Run `uv run --frozen rebrew <command>` (pins in `pyproject.toml`/`uv.lock`: `rebrew==6.195.0`, `recoverage==11.3.0`; no sibling checkout needed). Preview guarded writes, pass their digest ([rules](../AGENTS.md)).

## Rebrew commands

- **Research & work**: `source findings`, `todo`, `status`, `coverage catalog`, `coverage progress-svg STATUS.json`
- **Symbolize & data**: `source symbolize FILE [--kind code|imports] --dry-run` (data accesses, code addresses, import calls), `data resolve ADDRESS --width N --json` (allocation covers access), `source inline-strings --raw-addresses --files FILE --json`, `source check-symbol-rewrites --base HEAD --file FILE` (global/callback rewrites), `source drop-dead-casts FILE --image-headers --check` (all editions)
- **Gates**: `metadata checkpoint`, `lint` ([flags](../AGENTS.md#behaviour-fixes)), `metadata split-functions --dry-run` (TOML drop-ins)
- **Binary & build**: `binary {pe FILE --json,relocs,asm show,xrefs,repair-extents --dry-run,preview-extents}`, `build {check-text-placement,check-data-placement,anchors,link-order,compare-objects OLD NEW,link-providers MAP,wine-load DLL Init Exit}` (`repair-extents`: native boundaries; `preview-extents`: from byte verdicts; `compare-objects`: TU objects; `link-providers`: successful link's map; `wine-load`: trusted DLLs only)
- **Diff, rename, organize, related**: `test`, `diff`, `diagnose probe`, `source {rename,binding,binding rebind-batch PLAN --reason EVIDENCE --dry-run,organize,import-related --from TARGET --pair-evidence [--global-search]}` (`rebind-batch` applies reviewed replacements; `--global-search` ignores link order)
- **Libraries**: `library {inspect,match,review-native,adopt,vendor}`, `library headers src/library_*.h --dry-run` (refresh after adoption/rehome)

## Project scripts

`scripts/gate.sh` (server/GoldTL/lint/config gates); `goldtl_link.py` (2-pass NB10 link); `gen_import_includes.py` (import order); `clang-tidy-hook.sh` (per-target defines); `check_gate_configs.py`; `onboarding.py`; `refresh_readme_status.py` (README SVGs); `link_worktree_original.py` (worktree `original/`); `type_{records,messages}.py` (record/packet layouts, selectors, verified rewrite inputs); `{consolidate_decls,drop_duplicate_decls,drop_fnptr_casts,drop_unused_externs,drop_unused_locals}.py` (prefer `types contracts`/`source check-readability` for new audits); `{check_c89_hygiene,drop_default_callconv}.py` (C89, `/Gd`; review target flags/type evidence first).

BSS/data-lead generators removed 2026-11-12 (outputs `src/bss_layout/*.c` stay committed; layout generators never establish owners; recreating these risks reassigning `ADDRESS` bindings and splitting objects). Retired split-link, copied-CRT, and replacement-import emitters are not build alternatives.

## Open gaps

Log gaps and fix bugs upstream first ([rules](../AGENTS.md#upstream-rebrew)). Preview `data layout fill` and review target paths/ownership before applying. `src/crt_region/{crt_imports,data_globals,rdata_restore,section_spans}.c` are historical experiments, excluded by CMake (see metadata support purposes).
