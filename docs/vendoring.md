# Vendored libraries

zlib and minizip generate from `references/zlib-1.1.3/` + `references/vendor/<name>/{vendor.toml,NNNN-*.patch}` into `references/{zlib,minizip}/` (`unzip.{c,h}`), tracked because function bindings compile them; CMake configure refuses drift. Edit manifests/patches (one evidenced change per patch, no fuzz), never `zlib-1.1.3/`, generated trees or stock archives.

Check (default; failure writes nothing) or regenerate (`--apply`, then reconfigure):
```sh
uv run --frozen rebrew library vendor references/vendor/zlib/vendor.toml references/vendor/minizip/vendor.toml
```

**Patches** (reproduce evidence, not original distribution; removing link-layout stand-ins needs ownership/composition evidence + full image checks, not equal imports or section sizes):
- zlib `0001`: native `malloc`-based allocator (authorship unresolved); `0002`: EN server `g_zlib_version` in `deflate.c` (DE/clients use macro `ZLIB_VERSION`; DE links stock `compress.c`); `0003`/`0004`: server `selectany` tables / `inflateSync` mark (stand-ins; clients use stock).
- minizip `0001`: native `0.15a` version (upstream fork not located); `0003`: native file-position extensions (authorship unresolved); `0002`: server `selectany` copyright (stand-in).

Library attribution, raw-link provider, and game recovery are separate claims (prove complete native body/operands with the target's own runtime/callees, not a family-wide address shift or matching wrapper). [Miles 6.1c](../references/mss-6.1c/README.md) and [DirectX](directx-inputs.md) inputs stay pinned and unpatched.
