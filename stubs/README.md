# Client comparison builds

`stubs/` holds the remaining Gold/GoldDE BSS layout scaffolds and the shared PE resource files used by client builds. Build status: [docs/TODO.md](../docs/TODO.md).

## Current status

- **`Europa1400Gold_TL.exe` (`goldtl`)**: 100% pure-C byte-identical (`data-layout.s`, `symbol_stubs.c`, `specials.toml`, `unresolved.txt`, and `omitted-sources.cmake` removed).
- **`GildeGold_TL.exe` (`golddetl`)**: pure-C build (`data-layout.s`, `symbol_stubs.c`, `specials.toml`, and `unresolved.txt` removed).
- **`Europa1400Gold.exe` (`gold`) and `GildeGold.exe` (`goldde`)**: `symbol_stubs.c` and `unresolved.txt` removed; `data-layout.s` and `specials.toml` remain until the Gold/GoldDE pure-C `COMMON` migration completes.
- **`stubs/aliases.toml`**: maps secondary C names to data-row names for `scripts/client_data_layout.py` (used while `gold`/`goldde` retain `data-layout.s`).
- **`stubs/res/`**: client resource files (`client.rc`, `client.ico`), identical across all four originals.

## Inputs

Requires [host prerequisites](../docs/build.md#prerequisites), [project environment](../docs/build.md#project-environment), [client references](../docs/build.md#reference-inputs), [Processor Pack image](../docs/build.md#prepare-compiler-images), and [Miles 6.1c](../references/mss-6.1c/README.md). T&L clients also require [DirectX](../docs/directx-inputs.md) and [Platform SDK](../docs/platform-sdk-inputs.md) archives.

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

Writes EXEs, maps, and objects to `build/consolidation-baseline-pp/` (configured `raw_link` tree; [build trees](../docs/build.md#build-trees)). Uses Processor Pack (`Gold`/`GoldDE`: `/ML` LIBC; `GoldTL`/`GoldDETL`: `/MT` LIBCMT; [toolchain setup](../docs/build.md#prepare-compiler-images)). `GoldTL` links with `/DEBUG` (matching its original NB10 debug directory); `Gold`, `GoldDE`, and `GoldDETL` link with `/OPT:REF /OPT:ICF`.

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

## Check remaining `data-layout.s` (`gold` / `goldde`)

```sh
uv run --frozen python scripts/client_data_layout.py check gold \
  --map build/consolidation-baseline-pp/Europa1400Gold.map --reference original/Europa1400Gold.exe
```

`check` fails on offset mismatches and reports overlaps or non-zero initialized native bytes that need source definitions.
