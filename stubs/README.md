# Client comparison builds

`stubs/` holds only shared client PE resources (`stubs/res/{client.rc,client.ico}`, identical across all 4 originals). All 4 clients build in pure C89 (0 `.s` layout/stub files; status: [TODO.md](../docs/TODO.md)):
- **`Europa1400Gold_TL.exe`**: byte-identical (2,850,888B, `/DEBUG`, `scripts/goldtl_link.py` NB10 link: sig `0x3ffd22bc`, age 2, PE timestamp `0x3ffed232`).
- **`GildeGold_TL.exe`**: pure C (`/OPT:REF /OPT:ICF`, exact headers/entry/image/section/`.bss`; appends 5 `/OPT:REF`-stripped TUs from `cmake/clients.cmake`).
- **`Europa1400Gold.exe` / `GildeGold.exe`**: pure C (`/OPT:REF /OPT:ICF`, exact 2,301,952B size & entry).

Needs [prerequisites](../docs/build.md#prerequisites), [project environment](../docs/build.md#project-environment), [references](../docs/build.md#reference-inputs), [PP image](../docs/build.md#prepare-compiler-images), [Miles 6.1c](../references/mss-6.1c/README.md); T&L also needs [DirectX](../docs/directx-inputs.md) & [PSDK](../docs/platform-sdk-inputs.md).

## Build

Writes EXEs/maps/objs to `build/consolidation-baseline-pp/` ([build trees](../docs/build.md#build-trees); Gold `/ML` LIBC, T&L `/MT` LIBCMT):

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/consolidation-baseline-pp \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF \
  -DREBREW_BUILD_GOLD=ON -DREBREW_BUILD_GOLDTL=ON -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --parallel "$(nproc)"
```

## Compare

Exit 1 on diffs; checks existing images without compiling or writing verdicts ([verify-performance.md](../docs/verify-performance.md)):

```sh
uv run --frozen rebrew verify --target Europa1400Gold.exe --built build/consolidation-baseline-pp/Europa1400Gold.exe --data --whole-binary --raw-link --dry-run --json
uv run --frozen rebrew verify --target Europa1400Gold_TL.exe --built build/consolidation-baseline-pp/Europa1400Gold_TL.exe --data --whole-binary --raw-link --dry-run --json
```
