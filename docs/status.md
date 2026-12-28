# Status

The [README](../README.md#status) shows matching code and files. The figures here cover global data, open work and names. [Current work](TODO.md) says what comes next.

## Data

<p><img src="assets/data-verification.svg" alt="Initialized bytes and data records per file: verified, content only, different, not checked or not catalogued" width="100%"></p>

## Outstanding work

<p><img src="assets/outstanding-work.svg" alt="Stubs, unchecked data, displaced data and other drift per file, and extern declaration counts" width="100%"></p>

The extern counts cover explicit declarations in tracked `src/` files. Libraries, the SDK or scaffolds may supply names without a definition there.

## Names

<p><img src="assets/naming.svg" alt="Named and generated function and data names per file, and named variables in the source" width="100%"></p>

Function counts use the catalogue without libraries; data counts use `rebrew data status`. Source counts cover parsed declarations in tracked `src/` C and header files, without extern-only declarations and prototype parameters. Placeholders include `g_00401234`, `local_10`, `uVar1`, `param_1` and `a2` ([naming conventions](naming_conventions.md)).

## How to read the measures

- Code bytes count accounted `.text`, including libraries and padding.
- C functions count object `EXACT`, linked `EXACT` and `RELOC` verdicts, without whole-function assembly. `RELOC` masks relocated addresses.
- File bytes compare the configured build with the original at the same offsets.
- All verdicts are stored and can predate working-tree edits ([measurement rules](measure-traps.md)).

## Refresh the figures

[scripts/refresh_readme_status.py](../scripts/refresh_readme_status.py) measures and [scripts/readme_figures.py](../scripts/readme_figures.py) draws, in the colors and lettering of the state machine atlas. File comparisons need the reference binaries and current raw builds.

```sh
uv run --frozen python scripts/refresh_readme_status.py
```

[scripts/gen_decompilati_report.py](../scripts/gen_decompilati_report.py) reads the committed reconstruction-status figure and writes a combined `report.json` for the six binaries. The [decompilati.onl report](../.github/workflows/decompilati-report.yml) workflow uploads that file on `main`.

The pre-push hook does this on every branch push and stops the push when the figures need committing. Install it once per checkout:

```sh
install -m 755 .githooks/pre-push "$(git rev-parse --git-path hooks/pre-push)"
```

## Dashboard

```sh
uv run --frozen --extra dashboard recoverage serve
```

Open the URL it prints. The dashboard reads local sources, metadata and reference binaries.
