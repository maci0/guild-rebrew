# Source layout

Single tree under `src/Develop/` following attested `D:\Develop` paths; mark inferred placement. Byte matches never establish original TUs. DD = DirectDraw clients (GOLD, German GOLDDE); T&L = GOLDTL, German GOLDDETL.

Totals: 150 `.c` (143 `src/Develop/`, 3 `src/bss_layout/` server BSS `bss_{head,head2,late}.c`, 4 excluded `src/crt_region/` CRT experiments filtered by `cmake/{server,clients}.cmake`), 273 `.h` (`src/*.h` shared headers), 0 `.s`.

Relative to `src/Develop/`:

| Location | `.c` | Role |
|---|---:|---|
| `DieGildeAddOn/ai/` | 15 | AI, mission, random event, ruler (inferred) |
| `DieGildeAddOn/auxillary/` | 3 | Plant, animal, route (attested spelling) |
| `DieGildeAddOn/command/` | 3 | Command, lobby |
| `DieGildeAddOn/cutscenes/` | 2 | Cutscenes, debug dumps (inferred) |
| `DieGildeAddOn/game/` | 16 | Core (`spiel`, `sim`, `aemter`, `alchemistry_logic`, `friedhof_logic`) |
| `DieGildeAddOn/init/` | 2 | Startup (`ini.c`, `scene.c`; inferred) |
| `DieGildeAddOn/loadsave/` | 1 | Save/load |
| `DieGildeAddOn/main/` | 2 | Entry, HUD (`main.c`, `hud.c`; inferred) |
| `DieGildeAddOn/messages/` | 9 | Event/message handlers (`he*.c`, `message_filter.c`; inferred) |
| `DieGildeAddOn/windows/` | 17 | Dialogs, UI (inferred) |
| `DieGildeAddOn/world/` | 2 | Physics, weather (inferred) |
| `DieGildeAddOnServer/` | 1 | Server entry, shared decls |
| `Units/` | 70 | Attested: `basic_io`, `character`, `controls`, `d2.v1`, `d3`, `d3_sound`, `d3_tools`, `dd_vesa`, `Error`, `m_alloc`, `Msx`, `net`, `pathfind`, `script`, `sfx`, `timebase`, `vfs`; organized: `a_util`, `bmp`, `cmd`, `config`, `d8_vesa`, `evt`, `movie`, `text`, `trace`, `util` |

Filenames/private headers may be inferred inside attested units. Paths, diagnostics, counterparts, and dependencies prove placement; clustering alone does not.

Gold/AddOn layout governs (v2.00 server cites `DieGildeAddOn/`, `DieGildeAddOnServer/`, `alchemistry_logic.c`, `friedhof_logic.c`, `lobbycommands.c`; all 23 cited paths resolve case-insensitively; base v1.01 `Develop/F3/` = lineage):
- **GOLDDE**: `he_RunFreeAction` between `he_StartAction0x9a`/`0x9b` -> `he_assassin.c`. Four `d3_io_a.c` parser callbacks call `d2_NoOp` (`0x0044ee40`, between parser fns) -> inferred `d3_io_a.c` (linker folds onto `scene.c.obj`). `he_events.c` starts with `he_SetActionDeadlineToCurrentTime` (`0x00541a50`) and puts `he_InitAction0x56` between `he_HandleAction0x4b`/`he_StepActionTimer`. Profession chooser lives in both `main.c` (needed for `.data` form-name literal) and `lobby.c` (kept by `/OPT:ICF`).
- **Base units**: `d3_quad.c` (11 quadtree fns, all 4 clients); `pathfind.c` (4 base + `RunForwardPathSearch`); `timebase.c` (7 fns in order, 32 slots, COMMONs `tb_TimerCaps` 8B/`tb_Period` 4B/`tb_Function` 384B, 1B `tb_SlowDown`); `tracker.c` (`tr_{startup,shutdown,log,Character}`, GOLDTL `0x84`B stride, `trace.c` adds push/pop, Gold `0x0042E3C0` skips base `tr_ObjectHelper` mesh check); `d3sound.c` (`0x54`B slots `+0x34` voice/`+0x38` obj, `d3sndw_WaterUpdate` paired slots/timer, keep renderer offsets/voice helper; old `d3sndw_LastSplash` = 2 words, tick + prev scene separate in Gold; 6×25B water sample table); `Error.c` (base `err_Path` 260B -> keep `err_LogPath`; `err_Path` shifts COMMON: GOLD/GOLDDE `0x01463460`->`0x01461440`, GOLDTL `0x014ce620`->`0x014cc600`, GOLDDETL `0x01473520`->`0x01471500`; servers use `bss_late.c`).

## Placement evidence

Strongest first: (1) native path string cited in the function in any target (`rebrew source units --json`); (2) its settled `server.dll` file; (3) native VA order: LINK keeps objects contiguous, so a function between two proven for one unit belongs to it, and a stretch between two attested units of one folder to that folder (check all compiling clients; open edges = "folder by run, unit open"); (4) shared callers, private data, literals, or alloc tags (`d3t:`->`d3_tools.c`, `gfx:`->`GFX.C`, `d3_sky:`->`d3_sky.c`, `d3_ts:`->`ts_texture.c`; module-only); (5) prefix, mostly inferred (if 1–4 disagree, follow them and propose a rename).

Proven client runs (lowercase `.c` for CMake C mode, native order):

| File | GOLD | GOLDTL | Limits |
|---|---|---|---|
| `Units/d3_tools/d3_tools.c` | `0x413b30`–`0x417142` | `0x415310`–`0x418637` | `d3t_InflateGroup` (1B) .. sun rays/VBs |
| `Units/dd_vesa/Dd_vesa.c` | `0x418ce0`–`0x41ebb2` | none | 3D sound .. surface scaling |
| `Units/d8_vesa/d8_vesa.c` | none | `0x41a2a0`–`0x41bcc9` | 3D sound .. octree |
| `Units/Msx/msx.c` | `0x423770`–`0x424502` | `0x41fa10`–`0x420892` | video list .. `net.c` |
| `Units/net/net.c` | `0x424510`–`0x424f27` | `0x4208a0`–`0x421347` | citing fn .. pathfind |
| `Units/d3/ts_texture.c` | `0x45f600`–`0x4616bf` | `0x45bda0`–`0x45d3ec` | texture surfaces .. zlib |

Single-function files take the function's name; small family splits use `#ifdef REBREW_GOLD` ([two-body list](#functions-with-two-bodies)).

### Bodies in the same file

Earlier callees in the same TU alter MSVC6 caller codegen, tying caller, callee, and intervening fns into one TU. Of 73 `spiel.c` callees moved behind their callers one by one (3 failed to compile), these pairs changed codegen in all 4 clients:

| Caller | Earlier body | GOLDTL | GOLD |
|---|---|---|---|
| `gm_CalcActionCompletionTime` | `gm_AddTime` / `gm_time_DeltaTime` | `0x507540`, `0x500bb0`/`0x500d20` | `0x504510`, `0x4fe140`/`0x4fe280` |
| `gm_CalcPersonBirthDate` | `gm_time_Real2Pseudo` | `0x509120`, `0x500d60` | `0x5060d0`, `0x4fe2c0` |
| `gm_AllocObjekt` / `gm_SubObjectNoKill` | `gm_FindById` | `0x502fe0`/`0x503930`, `0x5015e0` | `0x500190`/`0x500ae0`, `0x4fea50` |
| `gm_TransferDynastyEstate` | `gm_GetOppositeStatIndex` | `0x509620`, `0x507d10` | `0x5064d0`, `0x504ce0` |
| `gm_TransferEntityBuildings` | `gm_FindNextFilteredEntity` / `gm_GetBuildingTypeCategory` | `0x5099e0`, `0x503e80`/`0x504bd0` | `0x506890`, `0x501030`/`0x501d80` |
| `gm_GetFreeStorageSlotCapacity` | `gm_GetStorageSlotCapacity` | `0x50e170`, `0x50dfd0` | `0x50acf0`, `0x50ab50` |
| `d2_BuildDependencyDiagram` | `d2_CalculateDependencyDepth` | `0x50e830`, `0x50e780` | `0x50b3a0`, `0x50b2f0` |
| `gm_TechTreeSetStatus` | `gm_time_DeltaTime` | `0x50ee80`, `0x500d20` | `0x50b9f0`, `0x4fe280` |
| `gm_GetHireWage` | `gm_MapBuildingCatToGuildSlot` | `0x5101e0`, `0x507910` | `0x50cd40`, `0x5048e0` |
| `gm_CalcBuildingProductivity` | `gm_FindBuildingOwner` | `0x510260`, `0x50dc90` | `0x50cdc0`, `0x50a810` |

This binds `spiel.c` across GOLDTL `0x500bb0`–`0x510260` / GOLD `0x4fe140`–`0x50cdc0` (4 extension counts follow to `0x510550`/`0x50d0b0`, with no pair behind them). Server `gm_DaytimeMinutesBetween` reaches 515B only without `gm_SetTime` in `spiel.c` (506B with it) -> stays at end of `sim.c`.

### Startup decls & allocator/script storage

- Client & server define `gm_Open` and `gm_InitObjektHersteller` in `spiel.c`. Client `main.c`/`spiel.c` spell the early `gm_Open` decl `gm_InitGameData`, and the early `gm_InitObjektHersteller` decl `init_BuildObjectProducerTables` (late slot unchanged); keep for MSVC6 layout; atlas qualifies server refs.
- `m_groups` (40B): clients in `m_alloc.c`, servers in `bss_late.c` (interior aliases keep offsets). `script_stack` (128B, 32 ptrs): client COMMON in `script.c` before script aggregate. `emitter` (164B, `CreateEmitter`): client COMMON in `commands_d3.c`.

### Functions with two bodies

Keep these DD (`IDirect3DDevice3`) vs T&L (`IDirect3DDevice8`) bodies separate:

| Function | Gold (DD) vs T&L |
|---|---|
| `shp_ShowShape16BitNoRS` / `d2_BlitRawShape16` | Draws clipped shape vs stores size only |
| `shp_ShowShapeBit{16Clipped,8,8OnBit16}` | Draws vs clears last size |
| `shp_ShowShapeBit16` | Inline asm both: 6 modes vs copy only |
| `d2_ClearScreen` | Clears surface 2x + present vs device clear + drop backdrop |
| `d2_CreateBitmapElement` | Copies to RAM vs creates surface + row copy |
| `gfx_CreateSurface` | DD surface/RAM vs pow2 texture |
| `d2_CreateWindow` | Stack layout differs (shared text: Gold matches, T&L 86.09; best T&L variant 95.25, Gold 79.82) |
| `d2_DestroyElement` | Frees surfaces & dirties without window vs frees kind `0x47` buffer as surface |
| `d2_DestroyForm` | Releases 2 surfaces vs 2 pairs in loop |
| `shp_ShowShapeFromBank` / `d2_DrawSpriteFromSet` | Frame check + bank draw vs tinted sprite |
| `sv_OpenPanel` | Cuts 1 right-bar shape vs 3 tiled surfaces |
| `sv_OpenBook` / `sv_CloseBook` | Updates lighting vs swaps/restores book material page textures |
| `gfx_{Kill,Unlock}Surface` | Frees pixels + surface methods vs texture + level |
| `d2_RenderAndPresentFrame` | Dirty rects + lock screen vs render all + present |
| `d2_RestoreHudPanels` | Theme/copy/fade vs clear/recenter/top bar |
| `d2_SetBackdropResource` | Draws to both surfaces vs stores + refcounts |
| `opt_SetGfxOptions` | Resizes shadow texture vs forwards + gamma ramp |
| `d3t_DeleteSnow` | Gold also renews color keys, floor tiles, mipmaps |
| `d3t_InflateGroup` | Empty in T&L |
| `d3_Init` | Driver/device/mode/poly lists/floor noise vs ready device/lights/states/shadow/VB |
| `d3_PrecacheTextures` | Gold wraps in 2 device calls + floor tile textures |
| `d3s_DeleteTexture` | T&L also releases 2 buffers & clears 2 fields |
| `d3_ResetSkyDomeNormals` | Gold also fills screen verts |
| `d3t_HighlightObjectColored` | Colors all face verts + lighting vs 1 color |
| `d3_SetViewVolume` | Proj first + reset 2 flags vs aspect + proj last |
| `d3sm_Screen2SuperMap` | Traces past map edge vs stops at edge |
| `d3sm_Update` | Centers camera + rasterizes sorted faces vs mesh callback |

## Subsystem directories

Attested paths: `DieGildeAddOn\{auxillary\plant,command\{command,lobbycommands},game\{aemter,alchemistry_logic,friedhof_logic,sim,spiel},loadsave\loadsave}.c`, `DieGildeAddOnServer\server.c`, `Units\{d2.v1\GFX.C,d3\{d3_d3d,d3_engine,d3_interface,d3_sky,ts_texture}.c,d3_tools\d3_tools.c,dd_vesa\Dd_vesa.c,Error\Error.c,m_alloc\m_alloc.c,Msx\msx.c,net\{broadcast,net}.c,vfs\vfs.c}`.

### 2D, DirectDraw, audio, controls, runtime

- **2D (`Units/d2.v1/GFX.c`)**: Gold DD cites `GFX.C` in `gfx_CreateSurface` (lowercase `.c`). Shares `gfx_CopySurface` flags, `gfx_FastPlotClipped` bounds, `SYSTEM_MotorolaToIntel`; base `gfx_SetRGBPixel` writes file, Gold writes 3B buffer.
- **DirectDraw (`Units/dd_vesa/Dd_vesa.c`)**: Shares enum/setup/surface/masks/locks (`0x801` in `dd_StartDrawingNoSysLock`), GUID/RGB helpers. Gold `dd_Line` locks -> `dd_Line_NoLock` -> unlocks; T&L queues 2 verts in `dd_BeginLines`. Keep T&L legacy release decl spelling in `d3_object.h` (changing it alters HUD/morph reloads).
- **Audio (`Units/sfx/{sfx,sb}.c`)**: Separate units; Gold's extra backend and sample-editing routines keep their own identities; `sb.c` owns 4B `sb_Mem` & `MemUsed`; DD puts 256B `sb_rootPath` in zero `.data` tail before `sb_Voices`; `SB_STORAGE` holds 324B dummy bank (base `sb_DummyHSAMPLEBANK` 336B; keep Gold extent/pad) + 256B error buf.
- **Controls (`Units/controls/controls.c`)**: `MouseSpeed` `+0x100` adjustment, 32×`0x4c`B `ctr_MouseEvent`, `ctr_MouseTmp`->`ctr_MouseIntern`, Gold key-table widths (base ranges overrun).
- **Runtime**: `LIBC:crt0dat.obj` (`_cinit`/`_initterm`), `crt0init.obj` (4 sentinels), `fpinit.obj` (FP init ptr) match native. Registry helpers keep root `Software\Ahead Entertainment\`, access modes, numeric fallbacks. Broadcast discovery keeps client bind and destination socket roles; EN server keeps separate one-shot broadcast. `err_Channels`/`err_ChnNames`: 12 base client, 3 Gold servers; `err_Buffer` 8,192B. `gm_ff_Objekt` vararg filters + `gm_fn_Objekt`. `m_free_debug`: GOLDTL ground-plan loader keeps separate mask-row local for `0x0052794A` reload order.

### D3, bitmap, VFS, mirrors

- **`d3_engine.c`**: Gold DD cites at `0x0043A939` (`DrawPolys_D3D` `0x0043A7D0`); base v1.01/v1.05 confirm `d3_GetNextObject`..`d3_ElementalDraw` (`d3_Draw` then `d3_Advance`); T&L adds `d3_ResetDeviceObjects` after `d3_ElementalDraw` (also in base v1.05 T&L; keep in this unit).
- **DD COMMON spellings kept** (renames change the linked image; base = lineage):
  - Engine: `SortCount`->`d3_RadixHistogram` (256), `random_buffer`->`d3_FloorNoise` (256×256), `clip_poly`->`d3_ClipVertexLists` (1,024B), `clip_point_buffer`->`d3_ClipVertices` (10,240B), `AllScreenClippingPlanes`->`d3_FrustumPlaneSets` (64×104B).
  - Floor (`d3_floor.c`, compound rename shifts hash buckets across neighbors; COFF sizes unchanged; floor origin uses 16B `rstart` DD raw `0x00fbcc80`, native `0x00fbbd30`, formerly `d3_FloorOrigin`): `fltx_alpha_channel_16`->`d3_FloorBlendWeights16` (1,024B, ref `0x00fbb900`, pre `0x00fbdcc0`, trial `0x00fbc8a0`); `fltx_alpha_channel_32`->`d3_FloorBlendWeights32` (4,096B, `0x00fbbd40`, `0x00fbcca0`, `0x00fbd0a0`); `fltx_alpha_channel_64`->`d3_FloorBlendWeights64` (16,384B, `0x00fbcd40`, `0x00fbe0e0`, `0x00fbe0a0`); `fltx_dpitch`->`d3_FloorOutputPitch` (4B, `0x00fbb874`, `0x00fbac60`, `0x00fbc480`).
  - 9 more `d3_floor.c` globals (Gold->Base hash bucket, fixed DD COMMONs crossed; base 272B `xtra_light` exceeds Gold extent): `bp_w_l`->`d3_FloorWaterLowerUv` (572->216, 3), `bp_w_r`->`d3_FloorWaterUpperUv` (752->226, 9), `amb_light`->`d3_FloorAmbient` (878->470, 14), `rdown`->`d3_FloorAxisY` (842->230, 13), `lightscale`->`d3_FloorLight` (755->53, 12), `rup`->`d3_FloorAxisZ` (843->420, 13), `xtra_light`->`d3_FloorHighlight` (741->207, 9), `fbp_random_table`->`d3_FloorTileUvs` (187->600, 7), `rright`->`d3_FloorAxisX` (837->544, 11).
  - Aggregates hold `d3_universes` & `ScreenCornerVectors`. DD uses `ResetObjData`; keep `d3_ResetMorphExt` for T&L (both compile in DD).
  - `d3_particle.c`: `d3ps_Head` = 796B `d3_SceneRenderListHeadSentinel` (DD raw `0x00fb9600`, native `0x00fb95e0`, bucket 909 vs 699 crossing 12 UV COMMONs; T&L-only untested).
- **`d3_tools.c`**: 64-slot lookup, `d3t_Update`/`d3t_UpdateSun`, emitters (sphere flow/blood/explosion/smoke/spray).
- **`d3_d3d.c`**: DD device/textures/states + 1B `can_mipmap`; T&L separate.
- **`d3_io.c`**: Keep both directory-setter slots in `d3_object.h` ([why](naming_conventions.md#function-naming)); stock/attachments + 256B `d3_AnimDir` preserve all 6 links.
- **`d3_io_binary.c`**: `LoadBF` (`d3_io_b:` tags), 6 dispatch tables, 7 root entries (use for `bgftable` extent), `BFGetHeader`/`BFGetTimeIndex`; GOLDTL adds `BFGetVersion`/`BFDoneMesh` (others share DWORD skip & mesh completion); `d3_LoadScene` indexes 96B lighting rows (`RELOC` DD).
- **Bitmap/VFS**: `bmp/bmp.c`, `dd_vesa/dd_vesa_octree.c`, GOLDDETL D3DX screenshot. `vfs_Init_` (`0x0044b7e0`, ref `0x0044b81f`) emits `vfs_init: root` (DD `0x005f9234`, GOLDTL `0x0067a090`, GOLDDETL `0x00624cf4`).
- **Mirrors (`d3_mirror.c`)**: 7 fns (`CalcConvexHullGiftWrap`..`d3_PrepareMirrorData`) match v1.05 -> Gold DD; callers pass `GlobalMirror` + `HandleMirror`; T&L uses `d3_mirror_reflection.c`. Base `GlobalMirror` 48B; Gold `0x00FB9900` reads through `+0x28` (`+0x04`/`+0x08`/`+0x28` currently separate; establish full extent and owner before restoring the aggregate name).

### Tables, events, scripts

- **Random events (`ai/gm_zufall_ereignisse.c`, Gold path open)**: Base `f3_randomevents.c` (`rndv_ExecEvent`, `rndv_AllocRandomEvents`, `rndv_ExFunc`, 69 IDs, `rndu_HandleLagerMinus`; base table overrides displaced catalog VAs). Gold shares `0x06`/`0x08`, `0x12`/`0x13`, `0x42`–`0x44` in some editions and replaces some base return-only entries; take callback ownership from each edition's table.
- **Scripts**: `Units/script/{command_sc,commands_ch,commands_d3,commands_sfx}.c` preserve 122 base tokens with return/arg descriptors (Gold shares some callbacks; keep its link order and extra registrations); `sinus` in `Units/cmd/cmd_a_math.c`.
- **Commands**: 94 base -> 106 Gold entries (some shared or reassigned: confirm packet fields and effects before reusing names). `0x27` `cm_ExStartCutscene` (uses server ID/timestamp) vs `0x28` `cm_ExAllocCutscene` (both `0x114`B; servers no-op `0x28`). `0x3a` upgrade: DD compiles both -> keeps `cm_ExUpgradeBuilding` alongside T&L `cm_ExGebUpgrade`.
- **Events**: `he_Register` fills `he_AllocFunc`/`he_RunFunc` (135->167 slots; 4 clients register 165 inside `HE_STATE`, 672B arrays incl. spare). Gold `0x1f` sells building object (base room-upgrade label unconfirmed; check both callbacks and effects before restoring names); `gm_HandleHausbau` & `he_RunGebaeudeBauen` stay separate.

### Order of the clients

`Units/` precedes `DieGildeAddOn/` (border: GOLD `0x47d9d0`, GOLDDE `0x47d9e0`, GOLDTL `0x47cf30`, GOLDDETL `0x46bef0`); attested folders and files sort alphabetically (stretches = lower bounds):

| GOLDTL stretch | Native folder | Evidence |
|---|---|---|
| `0x47cf30`–`0x4bcb20` | Unresolved | Mostly `ai_`, before `auxillary/plant.c` |
| `0x4bcb80`–`0x4bccf0` | `DieGildeAddOn/auxillary/` | `plant.c` |
| `0x4bcf20`–`0x4c3a10` | Unresolved | Routes, roads, music, voice |
| `0x4c4d30`–`0x4cda90` | `DieGildeAddOn/command/` | `command.c` |
| `0x4e7f20`–`0x510260` | `DieGildeAddOn/game/` | `aemter`, `alchemistry_logic`, `friedhof_logic`, `sim`, `spiel` |
| `0x5218f0`–`0x524040` | `DieGildeAddOn/loadsave/` | `loadsave.c` |
| `0x524610`–`0x5e9da0` | Unresolved | Mostly `he_` & dialogs |

- `plt_SetPlantMap_` -> GOLDTL `0x4bcda0` (`auxillary/plant.c`, pointer-returning decl; `ai_meister.c` keeps both inherited decl slots, since dropping one changes codegen). `character.c`: `ch:`/`ch_t:` (`0x4022e0`–`0x40b8a0`), `ch_CreateAction`/`ch_Action`, `UsingGate`/`ch_DeclareAction`. `basic_io.c` (`bio_wr_int`; GOLDTL adds `vfs_WriteInt32`, folded GOLDDETL) vs `a_util.c`. `d3_io_fl.c` = base `d3_io_fast{load,save}.c`. `evt/evt_world.c`: `evt:`/`evt_t:` GOLD `0x4273d0`–`0x42b720` (folder open).
- `DieGildeAddOn/ai/` (inferred): `0x47cf30`–`0x4bcb20` holds 314/318 `ai_` GOLDTL (308/311 GOLD/GOLDDE, 306/311 GOLDDETL), sorts before `auxillary/`, `ai_CalcAngriff(): Meister %s ...`; `ai_InitMeister` (GOLDTL `0x47ddf0`, server `0x1000bd50` between `aemter.c`/`alchemistry_logic.c`). Caveat: no path string; also holds 211 `gm_` & 56 `hst_` in GOLDTL. `d2_`/`d3_` game-band files stay in `Units/{d2.v1,d3}/`.

Unnamed engine stretches up to `vfs` (alphabetical; stay in place):

| GOLD stretch | Content | Between |
|---|---|---|
| `0x417150`–`0x418ce0` | Sun rays, 3D sound (`d3snd_`, `d3sndw_`) | `d3_tools.c`, `Dd_vesa.c` |
| `0x41ebc0`–`0x4214a0` | Surface scale/convert/octree | `Dd_vesa.c`, `Error.c` |
| `0x422c90`–`0x423770` | Video window | `m_alloc.c`, `msx.c` |
| `0x424f30`–`0x425bc0` | Path search | `net.c`, sample banks |
| `0x425bc0`–`0x4273d0` | Sample banks/voices (`sb_`, `d3snd_`) | Path search, `evt` |
| `0x42b720`–`0x42c3a0` | Miles (`msx_`) | `evt`, texts |
| `0x42c3b0`–`0x42e7b0` | Texts (`txt_`) | Miles, timers |
| `0x42e7b0`–`0x42eca0` | Timers (`tb_`), trace (`tr_`), RNG | Texts, `vfs.c` |

GOLD anim run (`0x4315c0`–`0x4359f0`, between `vfs.c`/`d3_d3d.c`, base `d3_anim.c`, Gold name open) stays in `Units/d3/d3_core.c`.

### Game-part link order & fallback prefixes

Clients link folder then file (`auxillary\plant`, `command\{command,lobbycommands}`, `game\{aemter,alchemistry_logic,friedhof_logic,sim,spiel}`, `loadsave\loadsave`); servers link by filename alone. GOLDTL: `command.c` `0x4c3d50`–`0x4cde70`, `lobbycommands.c` `0x4cded0`–`0x4ce590`. `ahm_GetCommandPayloadSize` stays outside `command.c` (breaks 2 callers in all 4 clients). Initialized vars precede first-used string literals per `.obj`: a var after a literal starts a new object (converse proves nothing; exclude local-array copy literals).

Fallback prefix->directory map (use only without stronger evidence; places the file, not its TU; never moves server-named files; inferred: `ai/`, `main/`, `init/`, `evt/`, `trace/` (`0x84`B stack shared with `ErrorContext.c`), `text/`, `d8_vesa/`, `d3e_`, `hp_`; base catalog corroborated by Gold: `ch_`, `sb_`, `bio_`, `tb_`, `shp_`, `d3sm_`, `d3snd_`; [prefix witnesses](naming_conventions.md#module-prefix-system)):
- `DieGildeAddOn/`: `command/` (`cm_`, `lb_`), `loadsave/` (`ls_`), `auxillary/` (`plt_`, `rt_`), `ai/` (`ai_`), `game/` (+ `ai/`, `cutscenes/`, `messages/`, `windows/`: `gm_`, `he_`, `hst_`, `ahm_`, `amt_`, `cut_`, `gv_`, `gs_`, `lc_`, `rd_`, `sim_`, `snd_`, game `msx_`/`d3snd_`), `{main,init,game}/` (`main_`, `init_`, `io_`, `sv_`, `am_`, `ob_`; `WinMain` in `main/main.c`).
- `DieGildeAddOnServer/`: `srv_`.
- `Units/`: `character/` (`ch_`), `pathfind/pathfind.c` (`pf_`), `script/` (`ecmd_`), `evt/` (`evt_`), `Msx/` (`msx_`), `sfx/` (`sb_`, `sbs_`), `net/` (`nt_`), `vfs/` (`vfs_`), `{basic_io,a_util}/` (`bio_`), `trace/` (`tr_`), `text/` (`txt_`), `timebase/timebase.c` (`tb_`), `dd_vesa/` (`dd_`), `d2.v1/` (`d2_`, `gfx_`, `shp_`), `d3/` (`d3_`, `d3d_`, `d3e_`, `d3sm_`->`d3_supermap.c`, `d3q_`->`d3_quad.c`, `d3s_`->`d3_shadow.c`), `d3_sound/d3sound.c` (`d3snd_`, `d3sndw_`), `d3_tools/d3_tools.c` (`d3t_`, GOLD `0x413b30`–`0x417142`), `m_alloc/` (`m_`, `hp_`), `d8_vesa/d8_vesa.c` (`d3_ClearDisplayAdapterList`..`d3_PresentFrame`, GOLDTL `0x41a2a0`–`0x41bcc9`, `dd_Line` cites `d8_vesa.c`, reg key `d8_vesa`).

## Move, merge or split

Run `rebrew source organize review` before and `rebrew source organize check` after rebuilding; preserve baselines, includes, decl order, flags. Never split a native run merely because files differ; identical names can be distinct functions. Update metadata via Rebrew writers, verify objects/bindings, rebind types (`rebrew types bind`, D3 in `Units/d3/d3_object.h`), log merges in [provenance.md](provenance.md) ([data-ownership.md](data-ownership.md)).
