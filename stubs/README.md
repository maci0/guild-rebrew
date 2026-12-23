# Client comparison builds

These scaffolds link recovered C with explicit placeholders. They are not playable
or byte-identical clients. Placeholder types and sizes prove neither native ABI
nor storage ownership. [Current work](../docs/TODO.md) owns build status.

## Inputs

Install the [host prerequisites](../docs/build.md#prerequisites), create the
[project environment](../docs/build.md#project-environment) and supply both
[client references](../docs/build.md#reference-inputs). Prepare the
[Processor Pack image](../docs/build.md#prepare-compiler-images).

Supply the pinned [Miles 6.1c archive](../references/mss-6.1c/README.md).
GoldTL also needs `llvm-ar` and the local archives and supplementary objects
listed in the [DirectX input guide](../docs/directx-inputs.md).

## Placeholder stubs

Each client links two generated files that define exactly the names its link
leaves unresolved without them:

- `data-layout.s` holds the variables with a known native address. It is one
  zero-filled block with each name at its native distance from the block start,
  so tables, strides and views of one object share bytes. It contains addresses
  and no bytes of the original. The block is `.bss` and adds nothing to the file size.
- `symbol_stubs.c` holds the functions, the variables without an address, and the
  variables that `specials.toml` gives a value.

`aliases.toml` lists second C names of one native object with the name of its
data row. GoldTL also links the C++
`ctl_locale_stubs.cpp` object. These supply comparison definitions, including
zero-filled globals and empty functions. Their declarations do not establish
native types or allocation sizes. Regenerate the file when a real provider
becomes available. GoldTL also uses `stubs/goldtl/readd-symbols.rsp` (762
`/INCLUDE:` entries) to force archive symbols. That file does not establish
original provider selection.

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

This writes both EXEs, their maps and objects to `build/consolidation-baseline-pp/`,
the tree both client `raw_link` paths in `rebrew-project.toml` name
([build trees](../docs/build.md#build-trees)). Each build replaces the previous
client images there. The toolchain file selects the Processor Pack profile both
client targets use.

Gold uses `/ML` with LIBC; GoldTL uses `/MT` with LIBCMT. The configured backend runs
CL, LINK, LIB, and the GoldTL resource compiler in the pinned images.
[Toolchain setup](../docs/build.md#prepare-compiler-images)

The scaffold's `/OPT:NOREF` retains selected contributions. Gold, GoldTL and
GoldDETL compile one `WinMain` body from
`src/Develop/DieGildeAddOn/game/WinMain.c`, with edition address macros. Retention does not
establish original providers or successful gameplay.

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

Regenerate a client's `symbol_stubs.c` when its link gains an unresolved name
or a real provider replaces a placeholder. `unresolved.txt` is the
LNK2001/LNK2019 log of that client linked without `symbol_stubs.c`; the
committed placeholder file is the generator's output for the committed log.
Removing the file from the build recompiles every object of that target,
because the per-file flags change. For Gold, from the checkout root:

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

For GoldTL use `stubs/goldtl/`, target `europa1400gold_tl`, `--module GOLDTL`
and `--reference original/Europa1400Gold_TL.exe`. For the [German client](../docs/build.md#link-the-german-client),
use `stubs/golddetl/`, `build/golddetl`, target `gildegold_tl`, `--module GOLDDETL`
and `--reference original/de/GildeGold_TL.exe`. For the [German Gold client](../docs/build.md#link-the-german-gold-client),
use `stubs/goldde/`, `build/goldde`, target `gildegold`, `--module GOLDDE` and
`--reference original/de/GildeGold.exe`. Keep the first log line per
decorated symbol for the German scaffolds (`awk '!seen[$NF]++'`).
Run clang-format on the generated C file, then move the variables into the data
layout and relink:

```sh
uv run --frozen python scripts/client_data_layout.py addresses gold \
  --objects build/consolidation-baseline-pp/CMakeFiles/europa1400gold.dir \
  --reference original/Europa1400Gold.exe
uv run --frozen python scripts/client_data_layout.py build gold
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --target europa1400gold --parallel "$(nproc)"
uv run --frozen python scripts/client_data_layout.py check gold \
  --map build/consolidation-baseline-pp/Europa1400Gold.map --reference original/Europa1400Gold.exe
```

`addresses` reads the operands of EXACT and RELOC functions and prints the address
of each variable without a data row, and each second name. A `function` line is a
variable name that the source uses for code: name the function there. Review the output, then
repeat with `--apply` to write the data rows and `aliases.toml`. It must run while
`symbol_stubs.c` still holds the variables, so before `build`.

`check` fails when a name lies at another distance than in the original. It also prints:

- `overlap`: an object that a source file defines and that shares native bytes with
  placed names. The two have separate storage, so writes through one name are not
  seen through the other. Express the view in the source to remove the entry.
- `needs a value`: a placed name that is not zero when the original starts. Give it
  a source definition.

The generator refuses a name that a conditional macro may alias and asks for a
`specials.toml` entry; review the ABI and add one. It also refuses one C name
with conflicting fastcall decorations: generate those signatures into a second
TU from a split log and add that file after `symbol_stubs.c` in the client's
`rebrew_add_client_scaffolds` call in `cmake/clients.cmake`. An entry with
`impl = ""` emits nothing, so a name still in the log stays unresolved until
the entry gets a definition.

`specials.toml` records explicit comparison capacities/initial values, not recovered
allocations. `omitted-sources.cmake` records collision choices, not native identity.
Do not link server BSS-owner files into client scaffolds.

Read providers from a successful link map with Rebrew. List the scaffold
objects explicitly. The count covers only the selected scaffold objects.
Keep the output under ignored `build/`.

```sh
uv run --frozen rebrew build link-providers build/consolidation-baseline-pp/Europa1400Gold.map \
  --scaffold-object symbol_stubs.c.obj \
  --symbol '_WinMain@16' --symbol _cm_TestCommandResult \
  --symbol '_IID_IDirect*' \
  --symbol _inflate --symbol _crc32 --symbol _g_slot_table --json > build/gold-symbols.json
```
