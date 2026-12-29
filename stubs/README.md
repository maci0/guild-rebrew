# Client comparison builds

`stubs/` holds only shared client PE resources (`stubs/res/{client.rc,client.ico}`, identical across all 4 originals). All 4 clients build in pure C89 (0 `.s` layout/stub files; status: [TODO.md](../docs/TODO.md)):
- **`Europa1400Gold_TL.exe`**: byte-identical (`/DEBUG`, `scripts/goldtl_link.py` NB10 link: sig `0x3ffd22bc`, age 2, PE timestamp `0x3ffed232`).
- **Other three**: `/OPT:REF /OPT:ICF`.

Needs [prerequisites](../docs/build.md#prerequisites), [environment](../docs/build.md#project-environment), [PP image](../docs/build.md#prepare-compiler-images), [references and SDKs](../docs/build.md#reference-inputs).

## Build

Writes EXEs/maps/objs to `build/consolidation-baseline-pp/` ([build trees](../docs/build.md#build-trees), [runtimes](../docs/build.md#prepare-compiler-images)):

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/consolidation-baseline-pp \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF \
  -DREBREW_BUILD_GOLD=ON -DREBREW_BUILD_GOLDTL=ON -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --parallel "$(nproc)"
```

## Compare

For T&L, substitute `Europa1400Gold_TL.exe` twice ([exit codes, scope](../docs/build.md#build-the-server)):

```sh
uv run --frozen rebrew verify --target Europa1400Gold.exe --built build/consolidation-baseline-pp/Europa1400Gold.exe --data --whole-binary --raw-link --dry-run --json
```
