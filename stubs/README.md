# Client comparison builds

Scaffolds link recovered C with explicit placeholders (not playable or byte-identical; placeholder types/sizes prove neither native ABI nor storage ownership). Build status: [docs/TODO.md](../docs/TODO.md).

## Inputs

Requires [host prerequisites](../docs/build.md#prerequisites), [project environment](../docs/build.md#project-environment), [client references](../docs/build.md#reference-inputs), [Processor Pack image](../docs/build.md#prepare-compiler-images), and [Miles 6.1c](../references/mss-6.1c/README.md). T&L clients also require [DirectX](../docs/directx-inputs.md) and [Platform SDK](../docs/platform-sdk-inputs.md) archives.

## Placeholder stubs

Each client links two generated files defining unresolved symbols:

- `data-layout.s`: variables with known native VAs placed in one zero-filled `.bss` block at exact native relative offsets (no file size added, no original bytes; views/strides share bytes).
- `symbol_stubs.c`: placeholder functions, addressless variables, and `specials.toml` initialized variables.

`aliases.toml` maps secondary C names to their data-row name. Placeholder declarations prove neither native types nor allocation sizes; regenerate when real providers exist. `res/` holds resources (identical across all four originals).

## Build

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/consolidation-baseline-pp \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF \
  -DREBREW_BUILD_GOLD=ON -DREBREW_BUILD_GOLDTL=ON \
  -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --parallel "$(nproc)"
```

Writes EXEs, maps, and objects to `build/consolidation-baseline-pp/` (configured `raw_link` tree; [build trees](../docs/build.md#build-trees)), overwriting prior images. Uses Processor Pack (`Gold`: `/ML` LIBC; `GoldTL`: `/MT` LIBCMT; [toolchain setup](../docs/build.md#prepare-compiler-images)).

Originals used `/OPT:REF` except GoldTL (`/DEBUG` implies `/OPT:NOREF`). GoldDETL links with `/OPT:REF`; the Gold pair still retains unused contributions. Gold, GoldTL, and GoldDETL share `WinMain` (`src/Develop/DieGildeAddOn/game/WinMain.c`) via edition address macros. Retention proves neither original providers nor gameplay.

## Compare

```sh
uv run --frozen rebrew verify --target Europa1400Gold.exe \
  --built build/consolidation-baseline-pp/Europa1400Gold.exe \
  --data --whole-binary --raw-link --dry-run --json
uv run --frozen rebrew verify --target Europa1400Gold_TL.exe \
  --built build/consolidation-baseline-pp/Europa1400Gold_TL.exe \
  --data --whole-binary --raw-link --dry-run --json
```

Checks existing images without compiling functions or writing verdicts (exit 1 on diffs; [verification scopes](../docs/verify-performance.md)).

## Regenerate placeholders

Regenerate `symbol_stubs.c` when unresolved names change or real providers land (`unresolved.txt` holds LNK2001/LNK2019 errors without `symbol_stubs.c`). Removing the file recompiles the target's objects due to per-file flag changes. Example (Gold, from checkout root):

```sh
mv stubs/gold/symbol_stubs.c stubs/gold/symbol_stubs.c.off
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --target europa1400gold --parallel "$(nproc)" 2>&1 |
  grep -E 'error LNK20(01|19)' > stubs/gold/unresolved.txt
rm stubs/gold/symbol_stubs.c.off
uv run --frozen rebrew build symbol-stubs --source-dir src --module GOLD \
  --reference original/Europa1400Gold.exe \
  --log stubs/gold/unresolved.txt --footer stubs/SCAFFOLD.txt \
  --specials stubs/gold/specials.toml --output stubs/gold/symbol_stubs.c --json
```

Other clients:

| Client | Stub dir | Build dir | CMake target | `--module` | `--reference` |
| --- | --- | --- | --- | --- | --- |
| GoldTL | `stubs/goldtl/` | `build/consolidation-baseline-pp` | `europa1400gold_tl` | `GOLDTL` | `original/Europa1400Gold_TL.exe` |
| [German T&L](../docs/build.md#link-the-german-client) | `stubs/golddetl/` | `build/golddetl` | `gildegold_tl` | `GOLDDETL` | `original/de/GildeGold_TL.exe` |
| [German Gold](../docs/build.md#link-the-german-gold-client) | `stubs/goldde/` | `build/goldde` | `gildegold` | `GOLDDE` | `original/de/GildeGold.exe` |

For German scaffolds, deduplicate by symbol (`awk '!seen[$NF]++'`). Run `clang-format` on generated C, then populate `data-layout.s` and relink:

```sh
uv run --frozen python scripts/client_data_layout.py addresses gold \
  --objects build/consolidation-baseline-pp/CMakeFiles/europa1400gold.dir \
  --reference original/Europa1400Gold.exe
uv run --frozen python scripts/client_data_layout.py build gold
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --target europa1400gold --parallel "$(nproc)"
uv run --frozen python scripts/client_data_layout.py check gold \
  --map build/consolidation-baseline-pp/Europa1400Gold.map --reference original/Europa1400Gold.exe
```

- `addresses` extracts missing data-row VAs and aliases from `EXACT`/`RELOC` operands (`function` lines indicate a variable used for code; name the function). Review, then rerun with `--apply` before `build` (while variables remain in `symbol_stubs.c`).
- `check` fails on offset mismatches and reports `overlap` (source-defined object sharing native bytes with placed names; express the view in source) and `needs a value` (non-zero initial native bytes; give it a source definition).
- Generator rejects conditional-macro-aliased names (review ABI, add `specials.toml` entry) and conflicting fastcall decorations for one C name (split into a second TU added after `symbol_stubs.c` in `rebrew_add_client_scaffolds` in `cmake/clients.cmake`). `impl = ""` emits nothing.
- `specials.toml` sets comparison capacities/values (not recovered allocations); `omitted-sources.cmake` records collision choices (not native identity). Never link server BSS-owner files into client scaffolds.

Inspect link providers explicitly (keep output under ignored `build/`):

```sh
uv run --frozen rebrew build link-providers build/consolidation-baseline-pp/Europa1400Gold.map \
  --scaffold-object symbol_stubs.c.obj \
  --symbol '_WinMain@16' --symbol _cm_TestCommandResult \
  --symbol '_IID_IDirect*' \
  --symbol _inflate --symbol _crc32 --symbol _g_slot_table --json > build/gold-symbols.json
```
