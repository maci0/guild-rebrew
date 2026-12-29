# Data ownership

Only a C def or selected archive member allocates storage; headers declare, users reference. A VA, `extern`, inventory row, or byte match alone proves no owner ([AGENTS.md](../AGENTS.md), [msvc6-link-layout.md](msvc6-link-layout.md)).

Kinds: **Object** (single def/archive member), **Import** (linker/loader ptr slot), **Compiler literal** (complete literal in a compiler-owned object), **Alias/view** (evidenced offset+extent in existing allocation), **Span** (layout interval, no allocation).

- Record VA, complete extent (incl. terminators; adjacency != bound), section, provenance, owner. Zero virtual tails prove no BSS decl.
- Game `extern`s -> subsystem headers; CRT `extern`s -> CRT header; keep stock lib storage in archives; back interior views with a confirmed object. Unknown extents/owners stay unknown.
- Spans must not overlap named objects without an explicit relationship (shrink/retire on extent change; lint W037 definition sizes, W038 unbacked overlaps; layout recipes/copied blobs never justify allocations).
- Keep width, C type, extent, and ownership distinct (e.g., 24B `VFS_FILE` in `vfs.c` != `VFS_DIR` != 320B pooled stream with mode flags `@+0x13c`); a pointer contract can stay opaque while its layout is unknown. Changing parameters, adding declaration identities, binding literals, or assigning owners creates no storage and earns no verdict.

All 6 targets allocate in pure C89 + stock CRT/SDK (no `data-layout.s`/`symbol_stubs.c`). Inspect: `uv run --frozen rebrew data list --all-targets --json`, `data bss --target server.dll --json`, `lint --all-targets --json`. Edit only via locked writers; verify bytes and placement against the matching raw image/map.
