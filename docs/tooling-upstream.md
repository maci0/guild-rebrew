# Tooling

Use `uv run --frozen rebrew <command>` and its public APIs before adding a helper.
`pyproject.toml` and `uv.lock` specify package pins. A sibling tooling checkout is not
needed for normal reconstruction.

## Choose an existing command

| Need | Command group |
| --- | --- |
| Address-keyed research | `source findings` |
| Work selection and accounting | `todo`, `status`, `coverage catalog` |
| Symbolize data accesses | `source symbolize --dry-run` |
| Verify that a stored allocation covers a data access | `data resolve ADDRESS --width N --json` |
| Check casts across edition compile contexts | `source drop-dead-casts FILE --image-headers --check` |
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
| `scripts/gate.sh` | Server acceptance checks |
| `scripts/verify_objective.py` | Independent server file equality and PE checks |
| `scripts/gen_import_includes.py` | Native import retention/order recipe |

Layout generators do not establish original storage owners.
`scripts/gen_text_lead.py` is disabled by default and is not a reconstruction
procedure. The BSS and data-lead generators were removed on 2026-11-12; their
outputs (`src/bss_layout/*.c`) remain committed. Recreating those generators
would risk reassigning ADDRESS bindings and splitting complete objects. Retired
split-link, copied-CRT and replacement-import emitters are not build alternatives.

## Open gaps

Record missing capabilities in the upstream checkout's `docs/IDEAS-GUILD.md`,
with the problem, proposed capability and replay evidence. Tooling bugs require
an upstream fix, regression test and passing suite before reconstruction resumes;
a local workaround or backlog entry does not close them. See
[upstream rules](../AGENTS.md#upstream-rebrew) for the checkout path.

Before using `data layout fill`, check installed help and preview the selected
target's writes. Review proposed source paths and storage ownership before applying.

The managed support-purpose descriptions mark `src/crt_region/amsg_exit.c` and
`src/crt_region/data_restore.c` as historical experiments excluded from the
current server build.

Older write-ups are in the [archive](goal-history.md#full-notebooks) under this filename.
