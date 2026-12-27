# Client comparison builds

`stubs/` holds the shared PE resource files used by client builds. Build status: [docs/TODO.md](../docs/TODO.md).

## Current status

All four clients build purely from C89 with zero `.s` layout files and no stub sources in `stubs/`.

- **`Europa1400Gold_TL.exe` (`goldtl`)**: byte-identical (2,850,888 bytes, 0 B diff). Links with `/DEBUG` via the two-pass NB10 PDB link in [scripts/goldtl_link.py](../scripts/goldtl_link.py).
- **`GildeGold_TL.exe` (`golddetl`)**: pure-C build (`/OPT:REF /OPT:ICF`). Exact headers, entry point, image size, section sizes, and `.bss` layout; appends the five `/OPT:REF`-stripped shared client TUs listed in `cmake/clients.cmake`.
- **`Europa1400Gold.exe` (`gold`) and `GildeGold.exe` (`goldde`)**: pure-C builds (`/OPT:REF /OPT:ICF`). Exact file sizes (2,301,952 bytes) and entry points.
- **`stubs/res/`**: client resource files (`client.rc`, `client.ico`), identical across all four originals (the only non-README files in `stubs/`).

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

Writes EXEs, maps, and objects to `build/consolidation-baseline-pp/` (configured `raw_link` tree; [build trees](../docs/build.md#build-trees)). Uses Processor Pack (`Gold`/`GoldDE`: `/ML` LIBC; `GoldTL`/`GoldDETL`: `/MT` LIBCMT; [toolchain setup](../docs/build.md#prepare-compiler-images)). `GoldTL` links with `/DEBUG` and runs the two-pass NB10 PDB link via `scripts/goldtl_link.py` (reproducing signature `0x3ffd22bc`, age 2, and PE timestamp `0x3ffed232` natively through `LINK.EXE`); `Gold`, `GoldDE`, and `GoldDETL` link with `/OPT:REF /OPT:ICF`.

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
