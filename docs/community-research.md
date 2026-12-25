# Community research

External analysis supplies hypotheses and test cases. Confirm each against the
exact local binary before accepting a name, signature, field or counterpart.
[Reference hashes](build.md#reference-inputs) identify a build. Community target
labels can differ from this project's module names.

## Public sources reviewed on 2026-12-06

The review covered the 13 public repositories, their published releases,
issues, pull requests and branches with research material, and 24 pages in the
linked public wiki. Links below pin Git evidence to the revision reviewed.
[Organization repository list](https://github.com/orgs/europa1400-community/repositories)
· [Community wiki](https://europa1400-wiki.eulenet.io/s/wiki)

| Source | Research use |
| --- | --- |
| [europa1400-database](https://github.com/europa1400-community/europa1400-database/tree/f048b8b7476c33ed230ccf134bf4ed14a87a89ea) | Exact file identities, edition and distribution taxonomy, patch compatibility |
| [europa1400-patches](https://github.com/europa1400-community/europa1400-patches/tree/acfa33793008f9c9f53e8500c6bd8c0ee1f3d5ff) | German server symbol fingerprints, runtime changes, test fixtures and crash reports |
| [europa1400-manager](https://github.com/europa1400-community/europa1400-manager/tree/cd56b3d06f47955eb054e20e38655067b8ff4bf2) | Edition detection, original versus patched configurations, archive and save handling |
| [Europa1400.Tools](https://github.com/europa1400-community/Europa1400.Tools/tree/7d1a881628c5071d99f7051faf1af45613678273) | C# decoders and a separate research branch with asset and engine evidence |
| [europa1400-tools](https://github.com/europa1400-community/europa1400-tools/tree/f394fca9c3cae86c6aeb3f858f739d98a173d55d) | Python parsers, texture and audio conversion, mesh and animation exports |
| [europa1400-imhex](https://github.com/europa1400-community/europa1400-imhex/tree/4dba622fded416d8dc06c453770e0320c807fa46) | Field-by-field binary layouts, particularly city and save files |
| [europa1400-memory-editor](https://github.com/europa1400-community/europa1400-memory-editor/tree/8174ab853151f62d3290752350ab314f2ac8d305) | RU and DE address anchors, Ghidra record views, prototype IDs |
| [europa1400-hooks](https://github.com/europa1400-community/europa1400-hooks/tree/9932b46bab8de0d5a4294454fbd3375523a9461b) | Older multiplayer workarounds and API observations. GPL-3.0 fork of The-Guild-1-HookDLLs |
| [europa1400-network-bridge](https://github.com/europa1400-community/europa1400-network-bridge/tree/c37e09e6a1bd22998d9242bdc7dc7579845a1c0c) | Async TCP relay with client and server modes for controlled connection tests |
| [die-gulde](https://github.com/europa1400-community/die-gulde/tree/5c8c9492bf63174dd504816932846a077b6958c0) | Unity remake with scene-loader examples and inventory, production and exchange tests. Treat simulation rules as remake behavior |
| [fuse_file_access_monitor](https://github.com/europa1400-community/fuse_file_access_monitor/tree/9e34df24f7ee749b8132caf1a9d1750abeadf854) | Rust filesystem observer for recording which assets a run accesses |
| [.github](https://github.com/europa1400-community/.github/tree/7855c149716bafe66926b9fc5a29fc41f8bc5699) | Organization profile and wiki location |
| [europa1400-docker](https://github.com/europa1400-community/europa1400-docker) | Empty public repository at review time |

## Identify the build first

All five local references match database SHA-256 records: English GOG uses `Europa1400Gold_TL.exe` (D3D8) and `Europa1400Gold.exe` (DirectDraw); German GOG uses `GildeGold_TL.exe` (`GOLDDETL`) and `GildeGold.exe`; German Steam reverses the English filenames/renderer roles. One German 2.06 server hash serves both GOG and Steam. German GOG DirectDraw and both German Steam EXEs are catalogued external builds ([game_file.yml](https://github.com/europa1400-community/europa1400-database/blob/f048b8b7476c33ed230ccf134bf4ed14a87a89ea/data/game_file.yml), [de/README.md](de/README.md)).

The database maps edition/language/version/DRM to hashes, patch compatibility, and settings; the manager tracks patch conflicts (standalone `networkfix` vs loader `netfix`, competing `d3d8.dll` wrappers); older wiki MD5s match the four English/server local files ([patches.md](https://github.com/europa1400-community/europa1400-manager/blob/cd56b3d06f47955eb054e20e38655067b8ff4bf2/docs/patches.md), [versions](https://europa1400-wiki.eulenet.io/s/wiki/doc/versions-VaGZ3sbkt4), [release history](https://europa1400-wiki.eulenet.io/s/wiki/doc/release-history-ZdHPVz1JCg)).

The German patch table lists 26 server entries (16B FNV-1a with PE HIGHLOW relocs zeroed): all 26 match the local German DLL at listed RVAs/entry points; English server `.text` matches 9 uniquely (1 at same RVA). Verify full bodies and operands before transferring names ([server-de-2.06.ini](https://github.com/europa1400-community/europa1400-patches/blob/acfa33793008f9c9f53e8500c6bd8c0ee1f3d5ff/builds/server-de-2.06.ini), [builds.md](https://github.com/europa1400-community/europa1400-patches/blob/acfa33793008f9c9f53e8500c6bd8c0ee1f3d5ff/docs/builds.md)).

Memory editor (`LANG`: RU/DE): DE `0x00520500`, `0x0051df40`, `0x004ecc20` are `GOLDDETL` functions; `0x006438e4`, `0x0079cd40` are local data rows; packed `Character` (`0x21c`), `LinkedList` (`0x43`), and `BuildingInstance` (`0xa9`) are starting views for verifying native extents. Wiki Ghidra notes explain how names came from action strings/diagnostics (caveat: diagnostics can name neighbors/callers, and reused pointer slots can alias types) ([globals.cpp](https://github.com/europa1400-community/europa1400-memory-editor/blob/8174ab853151f62d3290752350ab314f2ac8d305/globals.cpp), [Ghidra notes](https://europa1400-wiki.eulenet.io/s/wiki/doc/initial-state-of-ghidra-project-vDD7BcP8MN)).

## Assets, scripts and saved games

The wiki identifies the observed `resources/*.bin` archives as ZIP containers,
including objects, groups, scenes, scripts, textures, animations, forms and the
English text bank. The .NET research branch adds a PE inventory for the
Steam executables and companion DLLs and records asset observations separately
from instruction-level findings. An archive member or executable string gives
a search lead. Use a call reference or loader access to establish its meaning.
[Resource containers](https://europa1400-wiki.eulenet.io/s/wiki/doc/file-formats-cEPK1bYZ8S)
· [.NET research journal](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/reverse-engineering/README.md)
· [PE inventory](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/reverse-engineering/pe-inventory.md)

| Format | Leads for the reconstruction |
| --- | --- |
| `A_Geb.dat`, `A_Obj.dat` | Building and object prototype IDs, names, production and price fields. Compare the Python and C# records before naming packed fields. [Python constructs](https://github.com/europa1400-community/europa1400-tools/tree/f394fca9c3cae86c6aeb3f858f739d98a173d55d/europa_1400_tools/construct) |
| BGF, TXS | BGF editor and runtime geometry/UV and texture tables can differ even with equal counts. The research branch uses runtime polygon material indices and counts three Latin-1 strings plus six metadata bytes per runtime texture record. Material-index width changes at a texture count of 255. Same-basename TXS lookups and some reversed mesh surfaces remain follow-ups in the Python tools. [BGF mapping](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/bgf-texture-mapping.md) · [Missing textures](https://github.com/europa1400-community/europa1400-tools/issues/13) · [Mesh orientation](https://github.com/europa1400-community/europa1400-tools/issues/14) |
| BAF | Samples are vertex blocks in model-object order. The research exporter applies deltas from frame zero to the selected BGF rest pose and documents loop and attachment records. Original scripts select character actions by context and attach explicit clips to scene objects. Vertex-count compatibility is weaker evidence than that dispatch. [Animation format](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/baf-animation.md) · [Dispatch research](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/baf-bgf-dispatch-reverse-engineering.md) |
| OGR | Recursive model groups with local transforms, dummies, lights and contact records. The branch reports 375 files and 15 observed versions. Versions from `0xae` have a root count after the four-byte signature. Strings are NUL-terminated Latin-1. [OGR format](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/ogr-format.md) |
| ED3 | Scene instances refer to BGF names or OGR groups. City records also carry height and ground-texture data. The branch reports 113 decoded files. The preview uses leading-byte counts for depth and a near-zero-offset parenting heuristic. Python hierarchy notes and Unity rotation reports supply cases to compare against the native reader. [ED3 format](https://github.com/europa1400-community/Europa1400.Tools/blob/cef37c2024e763fabfb66e02db06a680e01ca4ad/docs/ed3-format.md) · [Hierarchy discussion](https://github.com/europa1400-community/europa1400-tools/issues/15) · [Scene rotation report](https://github.com/europa1400-community/die-gulde/issues/63) |
| CTY, SAV, SCR | The ImHex pattern recognizes tutorial city `0x53`, ordinary city `0x56` and decompressed save `0x5a`. The save path uses gzip and branches to a different building record. The pattern locates preview fields, people, cities and embedded ED3. SCR is modelled as 160×120 RGB24. Treat the city count adjustment and unidentified regions as hypotheses. [City and saves](https://github.com/europa1400-community/europa1400-imhex/blob/4dba622fded416d8dc06c453770e0320c807fa46/cty.imhex) · [Screenshot pattern](https://github.com/europa1400-community/europa1400-imhex/blob/4dba622fded416d8dc06c453770e0320c807fa46/includes/scr.imhex) |
| GFX, SBF | GFX uses shape banks, graphics rows and transparency blocks. SBF records soundbank headers and sample definitions. The .NET release exports PNG and WAV, and its issue tracker records a length mismatch and a missing audio export. Use those cases when comparing extraction to the native readers. [Released structs](https://github.com/europa1400-community/Europa1400.Tools/tree/7d1a881628c5071d99f7051faf1af45613678273/Europa1400.Tools/Structs) · [WAV length](https://github.com/europa1400-community/Europa1400.Tools/issues/8) · [Export count](https://github.com/europa1400-community/Europa1400.Tools/issues/9) |
| FORM, RES | The FORM pattern recognizes `FRM2` and sketches font and texture records. RES models counted text offsets, definitions and variable-length text. The .NET branch adds FORM and RES decoders and separates decoded data from export presentation. [ImHex layouts](https://github.com/europa1400-community/europa1400-imhex/tree/4dba622fded416d8dc06c453770e0320c807fa46) · [.NET decoder branch](https://github.com/europa1400-community/Europa1400.Tools/pull/11) |
| ESC | The wiki catalogues C-like script syntax, observed integer and string use, string arrays, `main` and `exit`, and action, audio, animation, particle and camera builtin names. The semantics of the step directives, integer arrays and several builtin signatures remain open. Compare script spelling with `evt_ImportCommand` registrations and the native interpreter. [ESC notes](https://europa1400-wiki.eulenet.io/s/wiki/doc/esc-scripts-cZFqBfAGom) |

The C# default branch and its unmerged research branch have different format
coverage. The latter adds BAF/BAFINI, TXS, ED3, OGR, RES, FORM, SCR and SAV
readers alongside audio and rendering diagnostics. The Python `develop` and
`feat/animations` branches include a TXS construct. The standalone ImHex
repository adds CTY and SCR beyond the older bundled patterns. Use the pinned
branch when following a format claim. [.NET research tree](https://github.com/europa1400-community/Europa1400.Tools/tree/cef37c2024e763fabfb66e02db06a680e01ca4ad)
· [Python animation branch](https://github.com/europa1400-community/europa1400-tools/tree/9ff904b2afcc1ab75e76fd363bffa8bbc52685dd)
· [CTY and SCR change](https://github.com/europa1400-community/europa1400-imhex/pull/2)

The wiki's open questions identify useful comparison cases for the asset
readers. Check scene objects with multiple transforms, later element groups
whose members stay aligned locally, terrain tile and height interpretation,
animation time units, and the full set of script trigger sources. Several
questions predate the decoders linked above.
[Open asset questions](https://europa1400-wiki.eulenet.io/s/wiki/doc/open-questions-and-todos-BP827OXdwA)

## Runtime observations and regression cases

- **Server shim/netfix (DE 2.06):** Buffers 1B-opcode + 2B-length TCP records (loopback test splits messages across TCP reads, contrasting with original one-tick reads). Replay harness logs socket/clock inputs and outgoing buffers (notes baseline nondeterminism in command `0x20`) ([netfix README](https://github.com/europa1400-community/europa1400-patches/blob/acfa33793008f9c9f53e8500c6bd8c0ee1f3d5ff/patches/netfix/README.md), [testing.md](https://github.com/europa1400-community/europa1400-patches/blob/acfa33793008f9c9f53e8500c6bd8c0ee1f3d5ff/docs/testing.md)).
- **Gfxfix / renderer / bridge:** Gfxfix exposes one adapter and power-of-two D3D8 textures; wiki notes fixed-size UI, T&L cropping, and classic workarounds; old hooks fork and TCP bridge differ; wiki protocol page is a placeholder ([GFXFIX.txt](https://github.com/europa1400-community/europa1400-patches/blob/acfa33793008f9c9f53e8500c6bd8c0ee1f3d5ff/package/GFXFIX.txt), [running-the-game](https://europa1400-wiki.eulenet.io/s/wiki/doc/running-the-game-cQPcg8D5t0), [bridge.py](https://github.com/europa1400-community/europa1400-network-bridge/blob/c37e09e6a1bd22998d9242bdc7dc7579845a1c0c/europa1400_network_bridge/bridge.py)).
- **English GOG client leads** (original behavior, runtime confirmation separate): uncached interior loads leak completed fades in 32-slot pool ([#6](https://github.com/europa1400-community/europa1400-patches/issues/6)); cemetery automation queries compost upgrade with wrong filter key ([#7](https://github.com/europa1400-community/europa1400-patches/issues/7)); long interior sessions exhaust tracked allocator before save ([#8](https://github.com/europa1400-community/europa1400-patches/issues/8)); equipment dialog confuses window ID with control ID leaving stale HUD label ([#10](https://github.com/europa1400-community/europa1400-patches/issues/10)).
- **Open branches/PRs:** DE D3D8 harvest crash (valid worker, missing issuer) + orphaned leases ([C001](https://github.com/europa1400-community/europa1400-patches/blob/6abf3c8649a86e36d47034e33c586fdfd6d6e8cc/cases/C001-harvest-crash-after-loading/README.md)); flag-based `fadefix` ([README](https://github.com/europa1400-community/europa1400-patches/blob/061046b4837de7412527411f73e10034c494bca9/patches/fadefix/README.md)); API v2 / manager / catalogue proposals ([patches#12](https://github.com/europa1400-community/europa1400-patches/pull/12), [manager#12](https://github.com/europa1400-community/europa1400-manager/pull/12), [database#7](https://github.com/europa1400-community/europa1400-database/pull/7)).
- **Wiki leads:** `MO_MONEY` startup arg and unlocated debug-mode byte ([debug args](https://europa1400-wiki.eulenet.io/s/wiki/doc/debug-mode-and-arguments-wVS9pLhPBX)); memory-address/RES pages are placeholders ([memory notes](https://europa1400-wiki.eulenet.io/s/wiki/doc/memory-addresses-F8nbTuXJwY)).

## Related maci0 repositories

Reviewed five public `guild` search results and related repos ([search](https://github.com/maci0?tab=repositories&q=guild)).

### Network and historical analysis

- `europa1400-networkfix`: standalone ASI plugin; hashes match both local DLLs; EN `0x10003960` and DE `0x10003720` hooks target `gzread` (already `EXACT` from vendored zlib; `+0x38` = stream error); adds would-block/partial-write handling, `TCP_NODELAY`, optional fast sync, Wine impairment harness, and join/town-data stall reports ([versions.c](https://github.com/maci0/europa1400-networkfix/blob/22b50126133c1913b819b32c6eab2845b67996d4/src/versions.c), [docs](https://github.com/maci0/europa1400-networkfix/tree/22b50126133c1913b819b32c6eab2845b67996d4/docs), [#7](https://github.com/maci0/europa1400-networkfix/issues/7), [#6](https://github.com/maci0/europa1400-networkfix/issues/6)).
- `guildhook`: earlier Zig/MinHook port; clock hook targets DE `server.dll` RVAs `0x9ac0`-`0x9bdf` (`srv_ReceivePacketHeader`, `0x10009ac0`, 288B; patch behavior only) ([tree](https://github.com/maci0/guildhook/tree/a7d87406b41042db064b67e1481afe45a0ee31c7)).
- `gilde-decomp`: older server decomp/notes; claims 1B packet size, whereas both local `srv_ReceivePacketHeader` read 3 prefix bytes with 16-bit length at `+1` ([tree](https://github.com/maci0/gilde-decomp/tree/d1117e1a76544e5302b3f3ef921d14ab987ae0ba), [server.c](../src/Develop/DieGildeAddOnServer/server.c)).
- Personal `europa1400-manager` fork: older launcher/DDrawCompat; prefer org repo above ([tree](https://github.com/maci0/europa1400-manager/tree/53dadc646df12205f6c40dd2286cedc559e1f975)).

### Assets, graphics and audio

- `guild-hd`: Gold asset extractor/decisions; GoldTL confirms tags `0x0a` (alpha type `0x0044da30`), `0x26` (alpha value `0x0044da60`), `0x0b` (properties `0x0044da90`, bit 0 = black color key); 161 keyed textures, 4/440 OGRs with unknown group type; BAF indexes original vertices (subdivision breaks it; skins composite by part name) ([materials.py](https://github.com/maci0/guild-hd/blob/8305ff428add24d987409c3c2da100e9f217d738/scripts/materials.py), [README](https://github.com/maci0/guild-hd/blob/8305ff428add24d987409c3c2da100e9f217d738/README.md), [catalog](https://github.com/maci0/guild-hd/blob/8305ff428add24d987409c3c2da100e9f217d738/docs/catalog-decisions.tsv)).
- `Gold-Guild-Patch`: explains GOG D3D8 UI cropping (`d2_CreateSurface` `0x004770a0` power-of-two branch; device caps copied to `0x014ce740`; DxWrapper override) ([readme](https://github.com/maci0/Gold-Guild-Patch/blob/f6976d135f0037b8c4d8eac77966d08d0d56b2be/readme.md), [d3_CreateGraphicsDevice.c](../src/Develop/Units/d3/d3_CreateGraphicsDevice.c), [d2_CreateSurface.c](../src/Develop/Units/d2.v1/d2_CreateSurface.c)).
- OpenMiles: GoldTL run under Wine 11.6 (4 ASI plugins, 3 drivers, 48 sample handles, MP3/WAV); export parity notes versioned ABIs; verify against pinned Miles 6.1c SDK ([API_STATUS](https://github.com/maci0/openmiles/blob/5f85bb1d2d64ec7734742c1a99bc1ec5a8a26529/docs/API_STATUS.md#test-coverage-2026-04-14), [EXPORT_PARITY](https://github.com/maci0/openmiles/blob/5f85bb1d2d64ec7734742c1a99bc1ec5a8a26529/docs/EXPORT_PARITY.md), [mss-6.1c](../references/mss-6.1c/README.md)).

### Analysis and project tooling

| Source | Use |
| --- | --- |
| [europa1400-lua](https://github.com/maci0/europa1400-lua/tree/79610f48e072a811f721c27924223024631a17a1) | In-process inspection and tracing. The catalog has 4,463 candidate names and signatures, one AOB pattern, and zero resolved addresses. Domain helper offsets are placeholders. |
| [rebrew](https://github.com/maci0/rebrew/tree/1149dbad78bc13a45434ccd030f045466e1a74b9), [recoverage](https://github.com/maci0/recoverage/tree/7567c6075f3fbb2b2858b5406dfdda8fe34b4243) | Compiler comparisons, managed metadata and views of project coverage. Use this checkout's [pinned tools](tooling-upstream.md) for local results. |
| [recompile-toolchains](https://github.com/maci0/recompile-toolchains/tree/76a3dced0a44424c271df63cefc78dd10a918e8e) | Build and smoke-test inputs for historical compiler images. `rebrew-toolchains` links to the same repository. |
| [resembl](https://github.com/maci0/resembl/tree/9029d52b639b7f9d66184ab94068da9dbdcbde51) | Assembly similarity search for structural candidates. Fingerprints normalize registers and immediates, so verify specific symbols and operands separately. |
| [rebrew-workspace](https://github.com/maci0/rebrew-workspace/tree/4403f0f8399ef691a929a44e179f4661c6f266ce) | Archived pre-consolidation workspace API. The maintained implementation is `rebrew.workspace`. |

## Retained native checks

Checked in the local Gold and GoldTL images on 2026-11-24. The server image
has none of these strings. [Naming](naming_conventions.md) owns adoption rules.

- Both client images contain `ch_SetVisible(): invalid character`. GoldTL
  `0x00402a00` and Gold `0x00402480` are both bound to `ch_SetVisible` in the
  shared `src/Develop/DieGildeAddOn/game/ch_SetVisible.c`.
- Both client images contain `ch_Create:Too many characters!`. Keep that
  spelling, including the missing space, when reviewing the GoldTL `0x00403200`
  name. The current definition is `ch_Create` in
  `src/Develop/DieGildeAddOn/game/ch_Create.c` and reports the string through
  `ReportMessage`.
- GoldTL `0x004050c0` and Gold `0x004047a0` are named `ch_RemoveQueueEntry`.
  That name describes the body. No original spelling is attested for it.
- Both client images contain
  `gs_AddBeweis(): Executed---- owner = %i, st_id = %i, slot = %i`. Keep
  `Beweis`. The shared definition is `gs_AddBeweis` in
  `src/Develop/DieGildeAddOn/game/gs_AddBeweis.c` (GoldTL `0x004f5770`, Gold
  `0x004f3640`).

## Reuse research carefully

Record/replay and shadow fixtures offer designs for API results, call order,
callback mutation, random calls and x87 rounding. Their build hashes, modeled
regions and masks limit the conclusions. Deliberate wrong-output controls help
show whether a harness detects the claimed fault.

Check the license of the exact material before copying source or harnesses.
A dependency's license does not establish the surrounding repository's license.
The pinned research reviews remain in the archive.

Older write-ups are in the [archive](goal-history.md#full-notebooks) under this filename.
