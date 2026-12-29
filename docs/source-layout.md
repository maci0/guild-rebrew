# Source layout

One tree, `src/Develop/`, follows attested `D:\Develop` paths; mark inferred placement. Byte matches never establish original TUs. DD = DirectDraw clients (GOLD, German GOLDDE); T&L = GOLDTL, German GOLDDETL.

Totals: 150 `.c` (143 `src/Develop/`, 3 `src/bss_layout/` server BSS `bss_{head,head2,late}.c`, 4 excluded `src/crt_region/` CRT experiments filtered by `cmake/{server,clients}.cmake`), 273 `.h` (`src/*.h` shared headers), 0 `.s`.

`.c` counts under `src/Develop/`:

- `DieGildeAddOn/`, attested: `auxillary/` 3 (plant, animal, route), `command/` 3 (command, lobby), `game/` 16 (core: `spiel`, `sim`, `aemter`, `alchemistry_logic`, `friedhof_logic`, others), `loadsave/` 1.
- `DieGildeAddOn/`, inferred folders: `ai/` 15 (AI, mission, random event, ruler), `cutscenes/` 2 (playback, debug dumps), `init/` 2 (`ini.c`, `scene.c`), `main/` 2 (client entry `main.c`, `hud.c`), `messages/` 9 (event/message handlers `he*.c`, `message_filter.c`), `windows/` 17 (dialogs, UI), `world/` 2 (physics, weather).
- `DieGildeAddOnServer/` 1 (server entry, shared decls).
- `Units/` 70, attested: `basic_io`, `character`, `controls`, `d2.v1`, `d3`, `d3_sound`, `d3_tools`, `dd_vesa`, `Error`, `m_alloc`, `Msx`, `net`, `pathfind`, `script`, `sfx`, `timebase`, `vfs`; organized: `a_util`, `bmp`, `cmd`, `config`, `d8_vesa`, `evt`, `movie`, `text`, `trace`, `util`.

Filenames/private headers inside attested units may be inferred. Paths, diagnostics, counterparts, dependencies are placement evidence; clustering alone is not.

Gold/AddOn layout governs (v2.00 server cites `DieGildeAddOn/`, `DieGildeAddOnServer/`, `alchemistry_logic.c`, `friedhof_logic.c`, `lobbycommands.c`; all 23 full paths cited in Gold/AddOn binaries resolve case-insensitively; base v1.01 `Develop/F3/` = lineage):
- **GOLDDE**: `he_RunFreeAction` between `he_StartAction0x9a`/`0x9b` -> `he_assassin.c`. `d2_NoOp` (`0x0044ee40`, between parser fns, referenced by four `d3_io_a.c` parser callbacks) -> inferred `d3_io_a.c` (rebuilt linker folds it with empty scene callbacks, selecting `scene.c.obj`). `he_events.c` starts with `he_SetActionDeadlineToCurrentTime` (`0x00541a50`) and puts `he_InitAction0x56` between `he_HandleAction0x4b`/`he_StepActionTimer`. Profession chooser lives in both `main.c` (form-name literal's `.data` position requires it) and `lobby.c` (kept by `/OPT:ICF`).
- **Base units**: `d3_quad.c` (11 quadtree fns, all 4 clients); `pathfind.c` (4 base + `RunForwardPathSearch`); `timebase.c` (7 fns in order, 32 slots, COMMONs `tb_TimerCaps` 8B/`tb_Period` 4B/`tb_Function` 384B; 1B `tb_SlowDown` definition); `tracker.c` (`tr_{startup,shutdown,log,Character}`, Gold T&L keeps `0x84`B stride and character pointer checks, `trace.c` adds push/pop, base `tr_ObjectHelper` checks mesh pointers; Gold `0x0042E3C0` only returns success); `d3sound.c` (`0x54`B source slots, `+0x34` voice/`+0x38` object used in motion updates and cleanup; `d3sndw_WaterUpdate` paired voice slots/splash timer; keep renderer object link offsets and Gold voice-status helper here; old `d3sndw_LastSplash` range = 2 words: splash tick, then previous scene, separate in Gold; 6×25B water sample-name table; keep Gold padding and slot extents); `Error.c` (base `err_Path` 260B -> keep `err_LogPath`; `err_Path` shifts COMMON: GOLD/GOLDDE `0x01463460`->`0x01461440`, GOLDTL `0x014ce620`->`0x014cc600`, GOLDDETL `0x01473520`->`0x01471500`; servers keep initialized `bss_late.c` allocations).

## Placement evidence

Strongest first; weaker never overrides stronger: (1) native path string cited in the function in any target (`rebrew source units --json`); (2) its settled `server.dll` file; (3) native VA order: LINK keeps objects contiguous, so a function between two proven for one unit joins it, a stretch between two attested units of one folder joins that folder (check all compiling clients; open edges = "folder by run, unit open"); (4) shared callers, private data, literals, or alloc tags (`d3t:`->`d3_tools.c`, `gfx:`->`GFX.C`, `d3_sky:`->`d3_sky.c`, `d3_ts:`->`ts_texture.c`; tags name modules, not folders); (5) prefix, mostly inferred (if 1–4 disagree, follow them and propose a rename).

Proven client runs (one file per unit, attested name, lowercase `.c` since CMake treats `.C` as C++, native order):

| File | GOLD | GOLDTL | Limits |
|---|---|---|---|
| `Units/d3_tools/d3_tools.c` | `0x413b30`–`0x417142` | `0x415310`–`0x418637` | `d3t_InflateGroup` (1B) .. sun rays/VBs |
| `Units/dd_vesa/Dd_vesa.c` | `0x418ce0`–`0x41ebb2` | none | 3D sound .. surface scaling |
| `Units/d8_vesa/d8_vesa.c` | none | `0x41a2a0`–`0x41bcc9` | 3D sound .. octree |
| `Units/Msx/msx.c` | `0x423770`–`0x424502` | `0x41fa10`–`0x420892` | video list .. `net.c` |
| `Units/net/net.c` | `0x424510`–`0x424f27` | `0x4208a0`–`0x421347` | citing fn .. pathfind |
| `Units/d3/ts_texture.c` | `0x45f600`–`0x4616bf` | `0x45bda0`–`0x45d3ec` | texture surfaces .. zlib |

Single-function files take the function's name; Gold/T&L body splits share one file under `REBREW_GOLD` ([list](#functions-with-two-bodies)).

### Bodies in the same file

A callee body earlier in the TU can alter MSVC6 caller codegen (e.g., registers kept live across calls), tying both and intervening fns into one TU. Of 73 `spiel.c` callees moved behind callers one by one (3 failed to compile), these changed codegen in all 4 clients:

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

This binds `spiel.c` across GOLDTL `0x500bb0`–`0x510260` / GOLD `0x4fe140`–`0x50cdc0` (4 building extension counts follow to `0x510550`/`0x50d0b0`, no pair behind them). Server `gm_DaytimeMinutesBetween` reaches 515B only without `gm_SetTime`'s body in `spiel.c` (506B with it) -> stays at end of `sim.c`.

### Startup decls & allocator/script storage

- Client, server define `gm_Open` and `gm_InitObjektHersteller` in `spiel.c`. Client `main.c`/`spiel.c` spell the early `gm_Open` decl `gm_InitGameData`, and the early `gm_InitObjektHersteller` decl `init_BuildObjectProducerTables` (late slot unchanged); keep for MSVC6 layout; atlas qualifies server refs.
- `m_groups` (40B allocator root): clients in `m_alloc.c`, servers in `bss_late.c` (interior aliases keep offsets). `script_stack` (128B, 32 ptrs): client COMMON in `script.c` before script aggregate. `emitter` (164B, `CreateEmitter`): client COMMON in `commands_d3.c`.

### Functions with two bodies

Single differing offsets, constants, declarations, or steps go under `REBREW_GOLD` inside one body. These functions differ in native work (DD `IDirect3DDevice3`, T&L `IDirect3DDevice8`); never merge:

Gold (DD) vs T&L:

- `shp_ShowShape16BitNoRS` / `d2_BlitRawShape16`: draws clipped shape vs only stores size.
- `shp_ShowShapeBit{16Clipped,8,8OnBit16}`: draws vs only clears last size.
- `shp_ShowShapeBit16`: handwritten asm in both; 6 draw modes vs only the copy reached.
- `d2_ClearScreen`: clears surface 2x, presents once vs device clear, drops backdrop.
- `d2_CreateBitmapElement`: copies to RAM vs creates surface, copies by row.
- `gfx_CreateSurface`: DD surface/RAM vs pow2 texture.
- `d2_CreateWindow`: stack layout differs (shared text: Gold matches, T&L 86.09; best T&L variant 95.25, Gold 79.82).
- `d2_DestroyElement`: also frees surface elements, dirties area without active window vs frees kind `0x47` buffer as surface.
- `d2_DestroyForm`: releases 2 surfaces vs 2 pairs in loop.
- `shp_ShowShapeFromBank` / `d2_DrawSpriteFromSet`: checks frame, draws from bank vs tinted sprite.
- `sv_OpenPanel`: cuts 1 right-bar shape vs 3 tiled surfaces.
- `sv_OpenBook`: updates object lighting vs puts page textures into the book's materials (T&L `sv_CloseBook` first restores them).
- `gfx_{Kill,Unlock}Surface`: frees pixels, calls surface methods vs texture and level.
- `d2_RenderAndPresentFrame`: flushes dirty rects, locks screen vs renders all, presents.
- `d2_RestoreHudPanels`: redraws theme, copies surfaces, fades vs clears, recenters view, places top bar.
- `d2_SetBackdropResource`: draws to both surfaces vs stores, refcounts.
- `opt_SetGfxOptions`: resizes shadow texture vs forwards, sets gamma ramp.
- `d3_Init`: selects driver/device, sets mode, allocates poly lists, fills floor noise vs finds device ready, sets light buffers, render states, shadow format, VB.
- `d3t_HighlightObjectColored`: colors all face verts, updates lighting vs stores 1 color.
- `d3_SetViewVolume`: projection first, resets 2 flags vs adds aspect, projection last.
- `d3sm_Screen2SuperMap`: follows ray past map edge vs stops there.
- `d3sm_Update`: centers camera, rasterizes sorted faces vs mesh callback.
- Gold adds: `d3t_DeleteSnow` (then renews color keys, floor tiles, floor mipmaps), `d3_PrecacheTextures` (2 wrapping device calls, floor tile textures), `d3_ResetSkyDomeNormals` (fills screen verts), `d3t_InflateGroup` (empty in T&L). T&L adds: `d3s_DeleteTexture` (releases 2 buffers, clears 2 fields).

## Subsystem directories

Attested paths: `DieGildeAddOn\{auxillary\plant,command\{command,lobbycommands},game\{aemter,alchemistry_logic,friedhof_logic,sim,spiel},loadsave\loadsave}.c`, `DieGildeAddOnServer\server.c`, `Units\{d2.v1\GFX.C,d3\{d3_d3d,d3_engine,d3_interface,d3_sky,ts_texture}.c,d3_tools\d3_tools.c,dd_vesa\Dd_vesa.c,Error\Error.c,m_alloc\m_alloc.c,Msx\msx.c,net\{broadcast,net}.c,vfs\vfs.c}`.

### 2D, DirectDraw, audio, controls, runtime

- **2D (`Units/d2.v1/GFX.c`)**: Gold DD cites `GFX.C` in `gfx_CreateSurface` (lowercase `.c`). Base/Gold share `gfx_CopySurface` default flags, `gfx_FastPlotClipped` bounds, `SYSTEM_MotorolaToIntel` swap loop; base `gfx_SetRGBPixel` operates on a file, Gold writes 3B buffer.
- **DirectDraw (`Units/dd_vesa/Dd_vesa.c`)**: Base/Gold share enum/setup/surface/masks/locks (`0x801` in `dd_StartDrawingNoSysLock`), GUID/RGB helpers. Gold `dd_Line` locks -> `dd_Line_NoLock` -> unlocks; T&L queues 2 verts in `dd_BeginLines`. Keep T&L legacy release decl spelling in `d3_object.h` (changing it alters HUD/morph reloads).
- **Audio (`Units/sfx/{sfx,sb}.c`)**: Separate units; Gold keeps the digital driver, sample/stream handle tables, bank entry/playback/variation; its extra backend/sample-editing routines keep own identities; `sb.c` owns 4B memory cap `sb_Mem`, usage counter `MemUsed`; DD puts 256B `sb_rootPath` in zero `.data` tail before `sb_Voices`; `SB_STORAGE` holds 324B dummy bank (base `sb_DummyHSAMPLEBANK` 336B; keep Gold extent/pad) + 256B error buf.
- **Controls (`Units/controls/controls.c`)**: `MouseSpeed` `+0x100` adjustment, 32×`0x4c`B `ctr_MouseEvent`, `ctr_MouseTmp`->`ctr_MouseIntern`, Gold key-table widths, backing storage (base ranges overrun).
- **Runtime**: `LIBC:crt0dat.obj` (`_cinit`/`_initterm`), `crt0init.obj` (4 sentinels), `fpinit.obj` (FP init ptr) match native. Registry keeps root `Software\Ahead Entertainment\`, access modes, numeric fallbacks. Broadcast discovery keeps client bind and destination socket roles; EN server has separate one-shot broadcast. `err_Channels`/`err_ChnNames`: 12 base client, 3 Gold servers; `err_Buffer` stays an 8,192B member of the error storage. Object queries keep `gm_ff_Objekt` vararg filters, `gm_fn_Objekt` cursor advance. `m_free_debug` = Gold's tracked free; with that spelling the T&L ground-plan loader needs a separate mask-row local for `0x0052794A` reload order.

### D3, bitmap, VFS, mirrors

- **`d3_engine.c`**: Gold DD cites at `0x0043A939` (`DrawPolys_D3D` `0x0043A7D0`); base v1.01/v1.05 confirm `d3_GetNextObject`..`d3_ElementalDraw` (frame wrapper calls `d3_Draw`, then `d3_Advance`); T&L adds `d3_ResetDeviceObjects` after `d3_ElementalDraw` (also in base v1.05 T&L; keep in this unit).
- **DD COMMON spellings kept** (base -> Gold; base = lineage):
  - Engine (each rename changed linked `Europa1400Gold.exe`): `SortCount`->`d3_RadixHistogram` (256 depth-sort buckets), `random_buffer`->`d3_FloorNoise` (256×256 samples), `clip_poly`->`d3_ClipVertexLists` (1,024B polygon pointers), `clip_point_buffer`->`d3_ClipVertices` (10,240B), `AllScreenClippingPlanes`->`d3_FrustumPlaneSets` (64×104B).
  - Floor (`d3_floor.c`, identified by base calls at blend sizes 16/32/64, destination row stride; compound rename moved all four in both DD clients per MSVC name hashes, COFF sizes unchanged; each alone would cross a fixed COMMON (smallest shift, 32×32: the floor origin); origin uses 16B `rstart`, DD raw `0x00fbcc80`, native `0x00fbbd30`, formerly `d3_FloorOrigin`): `fltx_alpha_channel_16`->`d3_FloorBlendWeights16` (1,024B, ref `0x00fbb900`, pre `0x00fbdcc0`, trial `0x00fbc8a0`); `fltx_alpha_channel_32`->`d3_FloorBlendWeights32` (4,096B, `0x00fbbd40`, `0x00fbcca0`, `0x00fbd0a0`); `fltx_alpha_channel_64`->`d3_FloorBlendWeights64` (16,384B, `0x00fbcd40`, `0x00fbe0e0`, `0x00fbe0a0`); `fltx_dpitch`->`d3_FloorOutputPitch` (4B, `0x00fbb874`, `0x00fbac60`, `0x00fbc480`).
  - 9 more `d3_floor.c` globals (Gold->Base hash bucket, fixed COMMONs crossed in both pretrial DD objects; base 272B `xtra_light` exceeds Gold's evidenced extent): `bp_w_l`->`d3_FloorWaterLowerUv` (572->216, 3), `bp_w_r`->`d3_FloorWaterUpperUv` (752->226, 9), `amb_light`->`d3_FloorAmbient` (878->470, 14), `rdown`->`d3_FloorAxisY` (842->230, 13), `lightscale`->`d3_FloorLight` (755->53, 12), `rup`->`d3_FloorAxisZ` (843->420, 13), `xtra_light`->`d3_FloorHighlight` (741->207, 9), `fbp_random_table`->`d3_FloorTileUvs` (187->600, 7), `rright`->`d3_FloorAxisX` (837->544, 11).
  - Gold aggregates hold former `d3_universes`, `ScreenCornerVectors` as interior fields. DD animation reset uses `ResetObjData`; keep `d3_ResetMorphExt` for T&L (both compile in DD).
  - `d3_particle.c`: `d3ps_Head` = 796B `d3_SceneRenderListHeadSentinel` (DD raw `0x00fb9600`, native `0x00fb95e0`, bucket 909; base 699 would cross 12 4B UV COMMONs; T&L-only rename untested).
- **`d3_tools.c`**: 64-slot lookup, `d3t_Update` (camera, sun-ray frame step), `d3t_UpdateSun` (advances sun-ray object), base emitter names (sphere flow/blood/explosion/smoke/spray).
- **`d3_d3d.c`**: DD device/textures/states, 1B `can_mipmap`; T&L separate.
- **`d3_io.c`**: Keep both [directory-setter slots](naming_conventions.md#function-naming); stock/attachment names, 256B `d3_AnimDir` preserve all 6 links.
- **`d3_io_binary.c`**: `LoadBF` (`d3_io_b:` tags), 6 dispatch tables (tag order, child counts same in all 4 clients), 7 root entries (use for `bgftable` extent), `BFGetHeader`/`BFGetTimeIndex` (root, mesh tables); GOLDTL adds `BFGetVersion`/`BFDoneMesh` (others share version/material-index DWORD skip, binary/text mesh completion); `d3_LoadScene` indexes palette entries within 96B lighting rows (`RELOC` DD).
- **Bitmap/VFS**: `bmp/bmp.c`, `dd_vesa/dd_vesa_octree.c`, GOLDDETL D3DX screenshot. Base `vfs_Init_` (`0x0044b7e0`, ref `0x0044b81f`) emits `vfs_init: root` (DD `0x005f9234`, GOLDTL `0x0067a090`, GOLDDETL `0x00624cf4`).
- **Mirrors (`d3_mirror.c`)**: 7 fns (`CalcConvexHullGiftWrap`..`d3_PrepareMirrorData`) keep order and bytes outside address operands from base v1.05 to Gold DD; alloc tags agree; callers pass `GlobalMirror` to `d3_PrepareMirrorData` and, with `HandleMirror`, to scene traversal; T&L uses own matrix/traversal code in `d3_mirror_reflection.c`. Base `GlobalMirror` 48B; Gold `0x00FB9900` reads through `+0x28` (`+0x04`/`+0x08`/`+0x28` currently separate; establish full extent and owner before restoring the aggregate name).

### Tables, events, scripts

- **Random events (`ai/gm_zufall_ereignisse.c`, Gold path open)**: Base `f3_randomevents.c` (`rndv_ExecEvent`, `rndv_AllocRandomEvents`, `rndv_ExFunc`, 69 IDs shared by all four clients; matching shipment handlers' action search and stock handlers' `rndu_HandleLagerMinus` calls; base table overrides displaced catalog VAs). Gold shares `0x06`/`0x08`, `0x12`/`0x13`, `0x42`–`0x44` in some editions and replaces some base return-only entries; take callback ownership from each edition's table.
- **Scripts**: `Units/script/{command_sc,commands_ch,commands_d3,commands_sfx}.c` preserve 122 base tokens with return/arg descriptors (Gold shares some callbacks; keep its link order and extra registrations); `sinus` in `Units/cmd/cmd_a_math.c`.
- **Commands**: 94 base -> 106 Gold entries (some shared or reassigned: confirm packet fields and effects before reusing names). `0x27` `cm_ExStartCutscene` (uses server ID/timestamp), `0x28` `cm_ExAllocCutscene` (servers no-op); both copy `0x114`B. `0x3a` upgrade: DD compiles both, so keeps `cm_ExUpgradeBuilding` beside T&L `cm_ExGebUpgrade`.
- **Events**: `he_Register` fills `he_AllocFunc`/`he_RunFunc` (135->167 slots; 4 clients register 165 inside `HE_STATE`, 672B arrays incl. spare). Gold `0x1f` sells building object (base room-upgrade label unconfirmed; check both callbacks and effects before restoring names); `gm_HandleHausbau`, `he_RunGebaeudeBauen` stay separate.

### Order of the clients

`Units/` precedes `DieGildeAddOn/` (border: GOLD `0x47d9d0`, GOLDDE `0x47d9e0`, GOLDTL `0x47cf30`, GOLDDETL `0x46bef0`); attested folders and files sort alphabetically (GOLDTL stretches = lower bounds):

- `0x47cf30`–`0x4bcb20`: unresolved; mostly `ai_`
- `0x4bcb80`–`0x4bccf0`: `auxillary/plant.c`
- `0x4bcf20`–`0x4c3a10`: unresolved; routes, roads, music, voice selection
- `0x4c4d30`–`0x4cda90`: `command/command.c`
- `0x4e7f20`–`0x510260`: `game/{aemter,alchemistry_logic,friedhof_logic,sim,spiel}.c`
- `0x5218f0`–`0x524040`: `loadsave/loadsave.c`
- `0x524610`–`0x5e9da0`: unresolved; mostly `he_`, dialogs

Unit notes:

- Base `plt_SetPlantMap_` -> GOLDTL `0x4bcda0` (identified by 64-slot search, render-object calls; `auxillary/plant.c`, pointer-returning decl; `ai_meister.c` keeps both inherited decl slots, since dropping one changes codegen). `character.c`: `ch:`/`ch_t:` (`0x4022e0`–`0x40b8a0`), separate `ch_CreateAction`/`ch_Action`; base `ch_UsingGate`/`ch_DeclareFunction` already emit Gold's `UsingGate`/`ch_DeclareAction` diagnostics. `basic_io.c` (stream readers/writers, 4B `bio_wr_int`; GOLDTL adds `vfs_WriteInt32`, folded GOLDDETL) vs `a_util.c` (checksum, path, file lookup). `d3_io_fl.c` = chunk helpers of base `d3_io_fast{load,save}.c` (loader checks flag, seeks; saver computes normals, bounds, byte count before writing). `evt/evt_world.c`: `evt:`/`evt_t:` GOLD `0x4273d0`–`0x42b720` (folder open).
- `DieGildeAddOn/ai/` (inferred): `0x47cf30`–`0x4bcb20` holds 314/318 `ai_` (308/311 GOLD/GOLDDE, 306/311 GOLDDETL), sorts before `auxillary/`, `ai_CalcAngriff(): Meister %s ...`; `ai_InitMeister` (GOLDTL `0x47ddf0`, server `0x1000bd50` between `aemter.c`/`alchemistry_logic.c`). No path or filename string; GOLDTL also holds 211 `gm_`, 56 `hst_`. `d2_`/`d3_` game-band files stay in `Units/{d2.v1,d3}/` by prefix.

Engine folders up to `vfs` also sort alphabetically. GOLD stretches without a folder string stay in place; in address order:

- After `d3_tools.c`: `0x417150`–`0x418ce0` sun rays, 3D sound (`d3snd_`, `d3sndw_`).
- After `Dd_vesa.c`, before `Error.c`: `0x41ebc0`–`0x4214a0` surface scale/convert/octree.
- After `m_alloc.c`, before `msx.c`: `0x422c90`–`0x423770` video window.
- After `net.c`: `0x424f30`–`0x425bc0` path search; `0x425bc0`–`0x4273d0` sample banks/voices (`sb_`, `d3snd_`); `evt`; `0x42b720`–`0x42c3a0` Miles (`msx_`); `0x42c3b0`–`0x42e7b0` texts (`txt_`); `0x42e7b0`–`0x42eca0` timers (`tb_`), trace (`tr_`), RNG; `vfs.c`.

GOLD anim run (`0x4315c0`–`0x4359f0`, between `vfs.c`/`d3_d3d.c`, base `d3_anim.c`, fits an earlier-sorting `Units/d3/` unit, Gold name open) stays in `Units/d3/d3_core.c`.

### Game-part link order & fallback prefixes

Clients link by folder, then file; servers by filename alone. GOLDTL: `command.c` `0x4c3d50`–`0x4cde70`, `lobbycommands.c` `0x4cded0`–`0x4ce590`. `ahm_GetCommandPayloadSize` stays outside `command.c` (breaks 2 callers in all 4 clients). Initialized vars precede first-used string literals per `.obj`: a var after a literal starts a new object (converse proves nothing; exclude local-array copy literals).

Fallback prefix->directory map (only without stronger evidence; places files, not TUs; never moves server-named files; also inferred: `evt/`, `trace/` (`0x84`B stack shared with `ErrorContext.c`), `text/`, `d8_vesa/`, `d3e_`, `hp_`; base catalog corroborated by Gold: `ch_`, `pf_`, `ecmd_`, `d3q_`, `d3s_`, `sb_`, `bio_`, `tb_`, `shp_`, `d3sm_`, `d3snd_`; [prefix witnesses](naming_conventions.md#module-prefix-system)):
- `DieGildeAddOn/`: `command/` (`cm_`, `lb_`), `loadsave/` (`ls_`), `auxillary/` (`plt_`, `rt_`), `ai/` (`ai_`), `game/` (+ `ai/`, `cutscenes/`, `messages/`, `windows/`: `gm_`, `he_`, `hst_`, `ahm_`, `amt_`, `cut_`, `gv_`, `gs_`, `lc_`, `rd_`, `sim_`, `snd_`, game `msx_`/`d3snd_`), `{main,init,game}/` (`main_`, `init_`, `io_`, `sv_`, `am_`, `ob_`; `WinMain` in `main/main.c`).
- `DieGildeAddOnServer/` (`srv_`); `Units/`: `character/` (`ch_`), `pathfind/pathfind.c` (`pf_`), `script/` (`ecmd_`), `evt/` (`evt_`), `Msx/` (`msx_`), `sfx/` (`sb_`, `sbs_`), `net/` (`nt_`), `vfs/` (`vfs_`), `{basic_io,a_util}/` (`bio_`), `trace/` (`tr_`), `text/` (`txt_`), `timebase/timebase.c` (`tb_`), `dd_vesa/` (`dd_`), `d2.v1/` (`d2_`, `gfx_`, `shp_`), `d3/` (`d3_`, `d3d_`, `d3e_`, `d3sm_`->`d3_supermap.c`, `d3q_`->`d3_quad.c`, `d3s_`->`d3_shadow.c`), `d3_sound/d3sound.c` (`d3snd_`, `d3sndw_`), `d3_tools/d3_tools.c` (`d3t_`; `d3t_{DrawRain,DrawSnow,Open}` cite it), `m_alloc/` (`m_`, `hp_`), `d8_vesa/d8_vesa.c` (`d3_ClearDisplayAdapterList`..`d3_PresentFrame`; D3D8 counterpart of `Dd_vesa.c`; `dd_Line` cites `d8_vesa.c`, reg key `d8_vesa`).

## Move, merge or split

Run `rebrew source organize review` before edits; after rebuilding, compare preserved and rebuilt raw images with `rebrew source organize check`. Preserve baselines, includes, decl order, flags. Never split a native run merely because files differ; shared files may hold target-specific definitions, identical names distinct functions. Verify complete objects/operand bindings; [type, metadata, logging rules](../AGENTS.md#commits). Storage: [data-ownership.md](data-ownership.md).
