# Vendored libraries

zlib and minizip generate from `references/zlib-1.1.3/` + `references/vendor/<name>/{vendor.toml,NNNN-*.patch}` into tracked `references/{zlib,minizip}/` (`unzip.{c,h}`; CMake enforces manifests). Edit manifests/patches, never generated trees or stock archives.

Check (default, no writes on failure) or regenerate (`--apply`, then reconfigure):
```sh
uv run --frozen rebrew library vendor references/vendor/zlib/vendor.toml references/vendor/minizip/vendor.toml
```

**Patches** (reproduce evidence, not original distribution; removing stand-ins needs original evidence + full image checks):
- zlib `0001`: native `malloc` diff (authorship unresolved); `0002`: EN server `g_zlib_version` in `deflate.c` (DE/clients use macro `ZLIB_VERSION`; DE links stock `compress.c`); `0003`/`0004`: server `selectany` tables / `inflateSync` mark (stand-ins; clients use stock).
- minizip `0001`/`0003`: `0.15a` version / file-position extensions (unresolved); `0002`: server `selectany` copyright (stand-in).

Keep library attribution, raw-link provider, and game recovery separate (verify full body/operands on target). Miles 6.1c is a pinned import lib ([mss-6.1c](../references/mss-6.1c/README.md)); clients link unpatched local DirectX/PSDK archives ([directx-inputs.md](directx-inputs.md)) from pure C89 + stock CRT.
