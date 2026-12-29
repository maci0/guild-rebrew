# Data ownership

Only a C def or selected archive member allocates storage; headers declare, users reference. VAs, `extern`s, inventory rows, or byte matches prove no owner ([AGENTS.md](../AGENTS.md), [msvc6-link-layout.md](msvc6-link-layout.md)).

Kinds: **Object** (single def/archive member), **Import** (linker/loader ptr slot), **Compiler literal** (compiler-emitted), **Alias/view** (evidenced offset+extent in existing allocation), **Span** (layout interval, no allocation).

- Record VA, complete extent (incl. terminators; adjacency != bound), section, provenance, owner. Zero virtual tails prove no BSS decl.
- Game `extern`s -> subsystem headers; CRT `extern`s -> CRT header; keep stock lib storage in archives; back interior views with a confirmed object.
- Spans cannot overlap named objects unbacked (shrink/retire on extent change; lint W037 sizes, W038 overlaps; recipes/blobs never justify allocations).
- Keep width, C type, extent, and ownership distinct (e.g., 24B `VFS_FILE` in `vfs.c` != `VFS_DIR` != 320B pooled stream with mode flags `@+0x13c`).

All 6 targets allocate in pure C89 + stock CRT/SDK (no `data-layout.s`/`symbol_stubs.c`). Inspect: `uv run --frozen rebrew data list --all-targets --json`, `data bss --target server.dll --json`, `lint --all-targets --json`. Edit only via locked writers; verify against raw image/map.
