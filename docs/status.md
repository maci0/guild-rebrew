# Status

Code/file figures: [README](../README.md#status). Next: [TODO.md](TODO.md).

## Data, open work, and names

<p><img src="assets/data-verification.svg" alt="Initialized bytes and data records per file by verification state" width="100%"></p>

<p><img src="assets/outstanding-work.svg" alt="Stubs, data drift, and extern counts per file" width="100%"></p>

<p><img src="assets/naming.svg" alt="Named vs generated functions, data, and source variables per file" width="100%"></p>

- **Code bytes**: accounted `.text` (incl. libs & padding). **C functions**: object/linked `EXACT` + `RELOC` (relocated addresses masked), excl. whole-fn asm. **File bytes**: same-offset raw comparison. Verdicts are stored and can predate edits ([measure-traps.md](measure-traps.md)).
- **Externs**: explicit `src/` decls (libs/SDK/scaffolds may supply definitions). **Names**: functions exclude libs; data uses `rebrew data status`; source vars count parsed `src/` decls (no extern-only, no prototype parameters) (placeholders: `g_00401234`, `local_10`, `uVar1`, `param_1`, `a2`; [naming_conventions.md](naming_conventions.md)).

## Refresh & dashboard

[scripts/refresh_readme_status.py](../scripts/refresh_readme_status.py) + [scripts/readme_figures.py](../scripts/readme_figures.py) update figures (need refs + raw builds); [scripts/gen_decompilati_report.py](../scripts/gen_decompilati_report.py) turns the committed reconstruction-status figure into a six-binary `report.json`, uploaded from `main` by [decompilati-report.yml](../.github/workflows/decompilati-report.yml). Pre-push hook auto-runs and blocks stale figures:

```sh
uv run --frozen python scripts/refresh_readme_status.py
install -m 755 .githooks/pre-push "$(git rev-parse --git-path hooks/pre-push)"   # once per clone
uv run --frozen --extra dashboard recoverage serve                             # prints URL; reads local sources, metadata, references
```
