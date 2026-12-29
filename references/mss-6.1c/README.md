# Miles 6.1c build dependency

All 4 clients link ignored `references/mss-6.1c/mss32.lib` (reproducible input, not proof of original archive). Download unmodified from [ProjectDreamland/area51](https://raw.githubusercontent.com/ProjectDreamland/area51/dfaa140222e8918c47b844af15dd10150b05a9a9/xCore/3rdParty/Miles6/lib/win/Mss32.lib) (commit `dfaa140222e8918c47b844af15dd10150b05a9a9`, blob `79105dce07956c70a0e6bc4156236f3e91a36bea`, 253,742B, SHA-256 `34882ed6295c6d7937a505ccab6f32b50a47433856431565ef49860d6bd45f9d`).

Verify: `sha256sum references/mss-6.1c/mss32.lib`. `cmake/verify-mss32.cmake` enforces this hash and selection at configure and pre-link (never generate a replacement).

Evidence: snapshot header identified 6.1c; offline `link-probe.json` matched all 51 GoldTL and 31 Gold MSS32 import names/hints (`Europa1400Gold_TL.exe` builds byte-identically; [6.0](../mss-6.0/README.md) failed every hint). Game hashes: [build.md](../../docs/build.md#reference-inputs).
