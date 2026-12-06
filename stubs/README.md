# Client comparison builds

These scaffolds link recovered C with explicit placeholders. They are not playable
or byte-identical clients. Placeholder types and sizes prove neither native ABI
nor storage ownership. [Current work](../docs/TODO.md) owns build status.

## Inputs

Install the [host prerequisites](../docs/build.md#prerequisites), create the
[project environment](../docs/build.md#project-environment) and supply both
[client references](../docs/build.md#reference-inputs). Clone and select the
[toolchain recipes](../docs/build.md#prepare-compiler-images), then build the
client Processor Pack image:

```sh
uv run --frozen rebrew toolchain build msvc-6.0-sp5-pp
```

Supply the pinned [Miles 6.1c archive](../references/mss-6.1c/README.md).
GoldTL also needs `llvm-ar` and the local archives and supplementary objects
listed in the [DirectX input guide](../docs/directx-inputs.md).

## Placeholder stubs

CMake selects `symbol_stubs.c` and `symbol_stubs_extra.c` for each client.
Gold also selects `symbol_stubs_adopted.c`, `symbol_stubs_adopted2.c` and
`symbol_stubs_adopted3.c`.
GoldTL adds `abi_stubs.c`, `data_scaffold.c`, `link_scaffold.c` and the C++
`ctl_locale_stubs.cpp` object. These supply comparison definitions, including
zero-filled globals and empty functions. Their declarations do not establish
native types or allocation sizes. Review all selected scaffold files when a
real provider becomes available. GoldTL also uses `readd-symbols.rsp` to force
archive symbols; `readd-members.cmake` currently selects no extra members. Neither
file establishes original provider selection.

## Build

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/consolidation-baseline-pp \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF \
  -DREBREW_BUILD_GOLD=ON -DREBREW_BUILD_GOLDTL=ON \
  -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build/consolidation-baseline-pp --parallel 2
```

This writes both EXEs, their maps and objects to `build/consolidation-baseline-pp/`,
the tree both client `raw_link` paths in `rebrew-project.toml` name
([build trees](../docs/build.md#build-trees)). Each build replaces the previous
client images there. The toolchain file selects the Processor Pack profile both
client targets use.

Gold uses `/ML` with LIBC; GoldTL uses `/MT` with LIBCMT. The configured backend runs
CL/LINK/LIB in the pinned images ([toolchain filename](../docs/build.md#prepare-compiler-images)).
GoldTL compiles its resources with a direct Docker invocation, so it needs Docker
even when the compiler backend is `unshare`.

The scaffold's `/OPT:NOREF` retains selected contributions. Gold's placeholder
WinMain is in `src/Develop/DieGildeAddOn/game/GOLD.main.c`; GoldTL has a
reconstructed body. Retention does not establish
original providers or successful gameplay.

## Compare

Compare the images that build wrote; `rebrew status` reads the same files.

```sh
uv run --frozen rebrew verify --target Europa1400Gold.exe \
  --built build/consolidation-baseline-pp/Europa1400Gold.exe \
  --data --whole-binary --raw-link --dry-run --json
uv run --frozen rebrew verify --target Europa1400Gold_TL.exe \
  --built build/consolidation-baseline-pp/Europa1400Gold_TL.exe \
  --data --whole-binary --raw-link --dry-run --json
```

These check existing images without a function compile pass or verdict writes.
Exit 1 reports differences. Add explicit function verification only when needed;
[verification](../docs/verify-performance.md) explains the check scopes.

## Regenerate placeholders

Create a fresh diagnostic link log without placeholder objects, leaving selected
library/import providers on the link. Review signatures and conditional aliases
against the target ABI before applying generator output. The commands below
preview the historical inputs without replacing current scaffolds:

```sh
uv run --frozen rebrew build symbol-stubs --source-dir src --module GOLD \
  --reference original/Europa1400Gold.exe \
  --log stubs/gold/unresolved.txt --footer stubs/SCAFFOLD.txt \
  --specials stubs/gold/specials.toml --output stubs/gold/symbol_stubs.c --dry-run --json
uv run --frozen rebrew build symbol-stubs --source-dir src --module GOLDTL \
  --reference original/Europa1400Gold_TL.exe \
  --log stubs/goldtl/unresolved.txt --footer stubs/SCAFFOLD.txt \
  --specials stubs/goldtl/specials.toml --output stubs/goldtl/symbol_stubs.c --dry-run --json
uv run --frozen rebrew build symbol-stubs --source-dir src --module GOLDTL \
  --reference original/Europa1400Gold_TL.exe \
  --log stubs/goldtl/abi-variants.txt --output stubs/goldtl/abi_stubs.c --dry-run --json
```

Checked-in unresolved logs are historical generator inputs, not a current census.
Use a fresh log for current regeneration; do not append misses to an old list.
Remove placeholders as real providers become available. Conflicting decorated
signatures may need separate TUs.

`specials.toml` records explicit comparison capacities/initial values, not recovered
allocations. `omitted-sources.cmake` records collision choices, not native identity.
Do not link server BSS-owner files into client scaffolds.

Read providers from a successful link map with Rebrew. List the scaffold
objects explicitly. The count covers only the selected scaffold objects.
Keep the output under ignored `build/`.

```sh
uv run --frozen rebrew build link-providers build/consolidation-baseline-pp/Europa1400Gold.map \
  --scaffold-object symbol_stubs.c.obj --scaffold-object abi_stubs.c.obj \
  --symbol '_WinMain@16' --symbol _cm_TestCommandResult \
  --symbol '_IID_IDirect*' \
  --symbol _inflate --symbol _crc32 --symbol _g_slot_table --json > build/gold-symbols.json
```
