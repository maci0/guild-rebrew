# Source layout

Use one shared tree under `src/Develop/`, following attested `D:\Develop` paths.
Label inferred placement. A byte match does not establish the original TU.

The tree contains 150 `.c` files (143 under `src/Develop/`, 3 in `src/bss_layout/`, 4 in `src/crt_region/`), 273 `.h` files, and zero `.s` layout files.

Paths in this table are relative to `src/Develop/`. Outside it:
`src/bss_layout/` holds the server's committed BSS layout pieces (`bss_head.c`,
`bss_head2.c`, `bss_late.c`),
`src/crt_region/` holds historical CRT experiments excluded from current
builds (`cmake/server.cmake` and `cmake/clients.cmake` filter `/crt_region/`),
and `src/*.h` holds cross-cutting declaration headers.

| Location | `.c` | Role |
| --- | ---: | --- |
| `DieGildeAddOn/ai/` | 15 | AI, mission, random event, and ruler units (inferred folder) |
| `DieGildeAddOn/auxillary/` | 3 | Plant, animal, and route units; retains attested spelling |
| `DieGildeAddOn/command/` | 3 | Command and lobby units |
| `DieGildeAddOn/cutscenes/` | 2 | Cutscene playback and debug dumps (inferred folder) |
| `DieGildeAddOn/game/` | 16 | Core game units such as `spiel`, `sim`, `aemter`, `alchemistry_logic`, and `friedhof_logic` |
| `DieGildeAddOn/init/` | 2 | Initialization units (`ini.c`, `scene.c`; inferred folder) |
| `DieGildeAddOn/loadsave/` | 1 | Save/load code |
| `DieGildeAddOn/main/` | 2 | Client entry and HUD (`main.c`, `hud.c`; inferred folder) |
| `DieGildeAddOn/messages/` | 9 | Event/message handlers (`he*.c`, `message_filter.c`; inferred folder) |
| `DieGildeAddOn/windows/` | 17 | In-game dialogs and UI windows (inferred folder) |
| `DieGildeAddOn/world/` | 2 | World physics and weather (inferred folder) |
| `DieGildeAddOnServer/` | 1 | Server entry and shared declarations |
| `Units/` | 70 | Engine units: attested (`basic_io/`, `character/`, `controls/`, `d2.v1/`, `d3/`, `d3_sound/`, `d3_tools/`, `dd_vesa/`, `Error/`, `m_alloc/`, `Msx/`, `net/`, `pathfind/`, `script/`, `sfx/`, `timebase/`, `vfs/`) and organized unit directories (`a_util/`, `bmp/`, `cmd/`, `config/`, `d8_vesa/`, `evt/`, `movie/`, `text/`, `trace/`, `util/`) |

Reconstructed filenames and private headers may be inferred even when the parent
unit is attested. Native paths, diagnostics, counterparts and dependencies provide
placement evidence; automatic address clustering alone does not.

German DirectDraw places `he_RunFreeAction` between `he_StartAction0x9a` and
`he_StartAction0x9b`, so its reconstructed definition lives in `he_assassin.c`.
The four parser callbacks in `d3_io_a.c` reference `d2_NoOp` at native
`0x0044ee40`, between two parser functions. The German DirectDraw definition
is placed there by inference. The rebuilt linker still folds it with the
empty scene callbacks and selects `scene.c.obj`.

German DirectDraw starts `he_events.c` with `he_SetActionDeadlineToCurrentTime`
at `0x00541a50` and places `he_InitAction0x56` between `he_HandleAction0x4b`
and `he_StepActionTimer`. Both `main.c` and `lobby.c` define the profession
chooser: the position of its form-name literal in `.data` requires the `main.c`
copy, and `/OPT:ICF` keeps the `lobby.c` body.

The Gold and AddOn layout governs this tree. The AddOn v2.00 server cites
`DieGildeAddOn/` and `DieGildeAddOnServer/` and names `alchemistry_logic.c`,
`friedhof_logic.c` and `lobbycommands.c`. The German base v1.01 catalog
records their lineage in the earlier `Develop/F3/` tree.
All 23 full source paths cited in the Gold and AddOn binaries resolve in
the tree with Windows case folding.
The base catalog supplies `Units/d3/d3_quad.c`
for the eleven-routine quadtree run corroborated in all four Gold clients.
Base `Units/pathfind/pathfind.c` supplies the four inherited pathfinding names.
Gold keeps the separate `RunForwardPathSearch` in that unit alongside them.
Base `Units/timebase/timebase.c` supplies the timer unit name. All seven
routines retain their order in Gold and use the same callback slot layout.
The four clients define `tb_TimerCaps`, `tb_Period` and `tb_Function` as
COMMONs of 8, 4 and 384 bytes. The callback array holds 32 slots.
`tb_SlowDown` is a one-byte definition in `timebase.c`.

Base `Units/tracker/tracker.c` supplies `tr_startup`, `tr_shutdown`, `tr_log`
and `tr_Character`. Gold T&L retains the `0x84`-byte stack record stride
and character pointer checks. `Units/trace/trace.c` also holds the later
context push/pop functions. The base `tr_ObjectHelper` validates mesh
pointers. Gold's callback at `0x0042E3C0` returns success without those checks.

Base `Units/d3_sound/d3sound.c` names the positional and water sound unit.
The Gold run preserves `0x54`-byte source slots, the voice and object fields
at `+0x34` and `+0x38`, and their use in motion updates and cleanup.
`d3sndw_WaterUpdate` retains the paired water voice slots and splash timer.
Keep the renderer-specific object link offsets and the Gold voice-status helper
in this unit.

The old `d3sndw_LastSplash` catalog range covers two words. The first is the
splash tick used in elapsed-time comparisons. The second holds the previous
scene and keeps a separate definition in Gold. The water sample-name table
uses six 25-byte entries. Preserve the Gold padding and slot extents.

Base v1.01 `err_Path` names the 260-byte log directory in `Units/Error/Error.c`.
Keep `err_LogPath` in the shared source. The archive spelling moves Gold and
German Gold COMMON storage from `0x01463460` to `0x01461440`, Gold T&L from
`0x014ce620` to `0x014cc600`, and German Gold T&L from `0x01473520` to
`0x01471500`. Both servers keep their initialized `bss_late.c` allocations.

## Placement evidence

Strongest first (weaker evidence never overrides stronger):

1. Native path string cited in the function in any of the six targets (`rebrew source units --json`).
2. Same function's settled file in `server.dll`.
3. Native address order: LINK keeps each object contiguous, so a function between two functions proven for one unit belongs to that unit, and a stretch between two attested units of one folder belongs to that folder (check every compiling client; open boundaries record "folder by run, unit open").
4. Shared callers, private data, string literals, or allocation tags (`d3t:` -> `d3_tools.c`, `gfx:` -> `GFX.C`, `d3_sky:` -> `d3_sky.c`, `d3_ts:` -> `ts_texture.c`; tags name modules, not folders).
5. Name prefix (mostly inferred; when 1-4 contradict it, follow 1-4 and propose a rename).

Proven client unit runs (one file per unit, attested name with `.c` lowercase since CMake treats `.C` as C++, functions in native order):

| File | GOLD | GOLDTL | Limits |
| --- | --- | --- | --- |
| `Units/d3_tools/d3_tools.c` | `0x413b30`-`0x417142` | `0x415310`-`0x418637` | 1B `d3t_InflateGroup` to sun rays/vertex buffers |
| `Units/dd_vesa/Dd_vesa.c` | `0x418ce0`-`0x41ebb2` | none | 3D sound sources to surface scaling |
| `Units/d8_vesa/d8_vesa.c` | none | `0x41a2a0`-`0x41bcc9` | 3D sound sources to octree quantization |
| `Units/Msx/msx.c` | `0x423770`-`0x424502` | `0x41fa10`-`0x420892` | video list to `net.c` |
| `Units/net/net.c` | `0x424510`-`0x424f27` | `0x4208a0`-`0x421347` | citing function to path search |
| `Units/d3/ts_texture.c` | `0x45f600`-`0x4616bf` | `0x45bda0`-`0x45d3ec` | texture surfaces to zlib objects |

Single-function files take the function's name; Gold vs T&L body splits stay in one file under `REBREW_GOLD` ([list](#functions-with-two-bodies)).

### Bodies in the same file

MSVC6 may change caller codegen (e.g., keeping registers live across calls) when a callee body appears earlier in the same TU, tying the caller, callee, and intervening native functions into one unit. Moving 70/73 earlier-defined `spiel.c` bodies behind their callers one by one (3 failed to compile there) changed codegen in all four clients for these pairs:

| Caller | Needs the body of | GOLDTL | GOLD |
| --- | --- | --- | --- |
| `gm_CalcActionCompletionTime` | `gm_AddTime` | 0x507540, 0x500bb0 | 0x504510, 0x4fe140 |
| `gm_CalcActionCompletionTime` | `gm_time_DeltaTime` | 0x507540, 0x500d20 | 0x504510, 0x4fe280 |
| `gm_CalcPersonBirthDate` | `gm_time_Real2Pseudo` | 0x509120, 0x500d60 | 0x5060d0, 0x4fe2c0 |
| `gm_AllocObjekt` | `gm_FindById` | 0x502fe0, 0x5015e0 | 0x500190, 0x4fea50 |
| `gm_SubObjectNoKill` | `gm_FindById` | 0x503930, 0x5015e0 | 0x500ae0, 0x4fea50 |
| `gm_TransferDynastyEstate` | `gm_GetOppositeStatIndex` | 0x509620, 0x507d10 | 0x5064d0, 0x504ce0 |
| `gm_TransferEntityBuildings` | `gm_FindNextFilteredEntity` | 0x5099e0, 0x503e80 | 0x506890, 0x501030 |
| `gm_TransferEntityBuildings` | `gm_GetBuildingTypeCategory` | 0x5099e0, 0x504bd0 | 0x506890, 0x501d80 |
| `gm_GetFreeStorageSlotCapacity` | `gm_GetStorageSlotCapacity` | 0x50e170, 0x50dfd0 | 0x50acf0, 0x50ab50 |
| `d2_BuildDependencyDiagram` | `d2_CalculateDependencyDepth` | 0x50e830, 0x50e780 | 0x50b3a0, 0x50b2f0 |
| `gm_TechTreeSetStatus` | `gm_time_DeltaTime` | 0x50ee80, 0x500d20 | 0x50b9f0, 0x4fe280 |
| `gm_GetHireWage` | `gm_MapBuildingCatToGuildSlot` | 0x5101e0, 0x507910 | 0x50cd40, 0x5048e0 |
| `gm_CalcBuildingProductivity` | `gm_FindBuildingOwner` | 0x510260, 0x50dc90 | 0x50cdc0, 0x50a810 |

The pairs tie `spiel.c` together from 0x500bb0 to 0x510260 in GOLDTL and from
0x4fe140 to 0x50cdc0 in GOLD. The four building extension counts follow
directly, up to 0x510550 and 0x50d0b0; no pair stands behind them.

A body can also have to stay out of sight. The server function
`gm_DaytimeMinutesBetween` has its 515 bytes only without the body of
`gm_SetTime` in `spiel.c` (506 with it), so that function stays at the
end of `sim.c`.

### Spiel startup declarations

The client and server each define `gm_Open` and `gm_InitObjektHersteller` in
`game/spiel.c`. The client include order in `main.c` and `spiel.c` keeps the
early declaration under `gm_InitGameData`. The client manufacturer declaration
uses `init_BuildObjectProducerTables` in the early slot and
`gm_InitObjektHersteller` in the late slot. These slots preserve MSVC 6 object
layout. The atlas qualifies the server references where the names overlap.

### Allocator and script storage

`m_groups` names the 40-byte allocator root. The four clients define it in
`m_alloc.c`; both servers select it from their `bss_late.c` archive. Interior
aliases retain their existing offsets.

The clients define `script_stack` in `script.c` as a 128-byte array of 32 script
pointers. Its COMMON precedes the separate script aggregate. `commands_d3.c`
defines the 164-byte `emitter` configuration used by `CreateEmitter`. Both
client objects retain their COMMON extents.

### Functions with two bodies

A family difference in one body goes under `REBREW_GOLD` inside it: a member
offset, a constant, a declaration or a single step. These functions keep a body
per family because the native code does different work. Do not merge them.

GOLD and GOLDDE draw through DirectDraw and `IDirect3DDevice3`, the T&L clients
through `IDirect3DDevice8`.

| Function | What differs |
| --- | --- |
| `shp_ShowShape16BitNoRS` (DirectDraw), `d2_BlitRawShape16` (T&L) | DirectDraw draws the clipped shape; T&L only stores its size |
| `shp_ShowShapeBit16Clipped`, `shp_ShowShapeBit8`, `shp_ShowShapeBit8OnBit16` | Gold draws; T&L only clears the last drawn size |
| `shp_ShowShapeBit16` | hand-written assembly in both; Gold has six draw modes, T&L reaches only the copy |
| `d2_ClearScreen` | Gold clears the screen surface twice and presents once; T&L clears through the device and drops the backdrop |
| `d2_CreateBitmapElement` | Gold copies the pixels to memory; T&L creates a surface and copies row by row |
| `gfx_CreateSurface` | Gold creates a DirectDraw surface or a memory block; T&L a texture with sides rounded to powers of two |
| `d2_CreateWindow` | same steps, other stack layout; a shared text matches Gold and leaves T&L at 86.09, the best T&L variant reaches 95.25 with Gold at 79.82 |
| `d2_DestroyElement` | Gold also frees surface elements and marks the area dirty without an active window; T&L frees the buffer of kind 0x47 as a surface |
| `d2_DestroyForm` | Gold releases two surfaces; T&L releases two pairs in a loop |
| `shp_ShowShapeFromBank` (DirectDraw), `d2_DrawSpriteFromSet` (T&L) | DirectDraw checks the frame number and draws from a shape bank; T&L draws a tinted sprite |
| `sv_OpenPanel` | Gold cuts one shape for the right bar; T&L creates three tiled surfaces |
| `sv_OpenBook` | T&L puts the page textures into the materials of the book itself; Gold updates the object lighting |
| `gfx_KillSurface`, `gfx_UnlockSurface` | Gold frees the pixel memory and calls the surface functions; T&L calls the texture and its level |
| `d2_RenderAndPresentFrame` | Gold flushes dirty rectangles and locks the screen surface; T&L renders everything and presents |
| `d2_RestoreHudPanels` | Gold redraws the theme, copies surfaces and fades; T&L clears, recentres the view and places the top bar |
| `d2_SetBackdropResource` | Gold draws the resource to both surfaces; T&L stores the resource and counts the reference |
| `opt_SetGfxOptions` | Gold changes the shadow texture size itself; T&L passes it on and sets the gamma ramp |
| `sv_CloseBook` | T&L first restores the page textures in the materials of the book |
| `d3t_DeleteSnow` | Gold then renews colour keys, floor tiles and floor mipmaps |
| `d3t_InflateGroup` | empty in T&L |
| `d3_Init` | Gold selects the driver and device, sets the display mode, allocates the polygon lists and fills the floor noise table; T&L finds the device ready and sets up light buffers, render states, the shadow texture format and the vertex buffer |
| `d3_PrecacheTextures` | Gold wraps the pass in two device calls and builds the floor tile textures |
| `d3s_DeleteTexture` | T&L also releases two buffers and clears two members |
| `d3_ResetSkyDomeNormals` | Gold also fills the screen vertices |
| `d3t_HighlightObjectColored` | Gold colours the vertices of every face and updates the lighting; T&L stores one colour |
| `d3_SetViewVolume` | Gold sets the projection first and resets two flags; T&L adds the aspect ratio and sets the projection last |
| `d3sm_Screen2SuperMap` | Gold follows the ray beyond the map edge; T&L stops at the edge |
| `d3sm_Update` | Gold centres the camera and rasterizes sorted faces; T&L draws the meshes by callback |

## Subsystem directories

Native paths attested in the binaries' strings: `DieGildeAddOn\auxillary\plant.c`,
`DieGildeAddOn\command\command.c`, `DieGildeAddOn\command\lobbycommands.c`,
`DieGildeAddOn\game\{aemter,alchemistry_logic,friedhof_logic,sim,spiel}.c`,
`DieGildeAddOn\loadsave\loadsave.c`, `DieGildeAddOnServer\server.c`, `Units\d2.v1\GFX.C`,
`Units\d3\{d3_d3d,d3_engine,d3_interface,d3_sky,ts_texture}.c`,
`Units\d3_tools\d3_tools.c`, `Units\dd_vesa\Dd_vesa.c`, `Units\Error\Error.c`, `Units\m_alloc\m_alloc.c`,
`Units\Msx\msx.c`, `Units\net\{broadcast,net}.c`, `Units\vfs\vfs.c`.

### 2D graphics

Base `Units/d2/gfx.c` names the bitmap readers and surface operations.
Gold's DirectDraw clients cite `Units/d2.v1/GFX.C` through `gfx_CreateSurface`.
The reconstructed `GFX.c` uses a lowercase extension for C compilation.
The base and Gold routines share the default flags in `gfx_CopySurface`,
the clipped bounds in `gfx_FastPlotClipped` and the byte-swap loop in
`SYSTEM_MotorolaToIntel`. Gold keeps the renderer-specific surface bodies.
Base `gfx_SetRGBPixel` operates on a file. The Gold implementation writes
three bytes to a supplied buffer.

### DirectDraw display unit

Base `Units/dd_vesa/dd_vesa.c` and Gold's `Units/dd_vesa/Dd_vesa.c` share
the device enumeration, display setup, surface lifecycle and pixel-mask
operations. The drawing paths retain the ordinary lock and the `0x801`
lock flags used by `dd_StartDrawingNoSysLock`.

Gold DirectDraw `dd_Line` locks the buffer, calls `dd_Line_NoLock` and
unlocks it. T&L's `dd_Line` queues two vertices in the batch opened by
`dd_BeginLines`. The GUID and RGB conversion helpers retain their roles
across both renderers.

`d3_object.h` keeps the established T&L spelling of the legacy release
declaration. Changing it alters MSVC's register-reload order in the HUD
and morph animation code.

### Sound effects and sample banks

Base `Units/sfx/sfx.c` and `Units/sfx/sb.c` identify two separate units.
Gold retains the digital driver, sample and stream handle tables and the
sample bank's entry, playback and variation operations. Its additional
backend and sample-editing routines retain their own identities.
`sb.c` owns the four-byte sample memory cap `sb_Mem` and the separate
usage counter `MemUsed`. In both DirectDraw clients, the 256-byte
`sb_rootPath` occupies the zero-filled `.data` tail before `sb_Voices`.

Gold's `SB_STORAGE` holds the dummy bank and the 256-byte error buffer.
The dummy bank occupies 324 bytes in Gold. The base catalog gives a 336-byte
range for `sb_DummyHSAMPLEBANK`. Preserve the Gold member extent and padding.

### Controls

Base `Units/controls/controls.c` contains the key translation, mouse polling
and cursor update run. Gold retains the `MouseSpeed` adjustment by `0x100`,
the 32-entry `ctr_MouseEvent` queue with a `0x4c`-byte stride, and the copy
from `ctr_MouseTmp` to `ctr_MouseIntern`. The named key tables retain their
Gold widths and backing storage. The base key-map and transition-table
catalog ranges extend past the bytes indexed by these routines.

### Runtime units

Gold links `_cinit` and `_initterm` from stock `LIBC:crt0dat.obj`.
`crt0init.obj` owns the four C and C++ initializer sentinels, and `fpinit.obj`
owns the floating-point initializer pointer. The five data slots and both
complete function bodies agree with the native image.

Base and Gold registry helpers retain the `Software\Ahead Entertainment\`
root, access modes and numeric fallback paths. Broadcast discovery retains
the client bind address and destination socket roles. The English server
keeps its separate one-shot broadcast routine.

Base `err_Channels` and `err_ChnNames` identify the error masks and log names.
The base client has 12 entries, while the Gold servers have three. The Gold
`err_Buffer` remains an 8,192-byte member of the existing error storage.
Gold's object queries preserve the base `gm_ff_Objekt` vararg filter selectors
and the `gm_fn_Objekt` call that advances the cursor.

Base `m_free_debug` identifies Gold's tracked allocator free routine. The
Gold T&L ground-plan loader uses a separate local for the mask row so MSVC
preserves the stack reload order at `0x0052794A` with the archived spelling.

### D3 engine

Both Gold DirectDraw clients reference `Units/d3/d3_engine.c` at `0x0043A939`
inside `DrawPolys_D3D` (`0x0043A7D0`). Base v1.01 names the run from
`d3_GetNextObject` through `d3_ElementalDraw`. The v1.05 bodies corroborate
the traversal, clipping, drawing and cleanup sequences. The frame wrapper
calls `d3_Draw` then `d3_Advance` in base and Gold.

Both Gold T&L editions retain `d3_ResetDeviceObjects` immediately after
`d3_ElementalDraw`. The same adjacent bodies occur in base v1.05 T&L.
Keep this addition in the reconstructed engine run. The v1.01 catalog
predates it.

Five DirectDraw arrays retain their v1.01 roles and extents. Each individual
rename changed the linked `Europa1400Gold.exe`, so keep these spellings in
source and use the archive names as lineage evidence.

| Base v1.01 | Gold source | Extent |
| --- | --- | --- |
| `SortCount` | `d3_RadixHistogram` | 256 depth-sort buckets |
| `random_buffer` | `d3_FloorNoise` | 256 × 256 samples |
| `clip_poly` | `d3_ClipVertexLists` | 1,024 bytes of polygon pointers |
| `clip_point_buffer` | `d3_ClipVertices` | 10,240 bytes of clipped vertices |
| `AllScreenClippingPlanes` | `d3_FrustumPlaneSets` | 64 sets of 104 bytes |

Four floor texture allocations also keep their Gold spellings in
`Units/d3/d3_floor.c`. The base calls at blend sizes 16, 32 and 64 and the
destination row stride establish the names. The compound rename reordered
MSVC COMMON symbols and moved all four allocations in both DirectDraw
clients. COFF extents stayed the same.

| Base v1.01 | Gold source | Bytes | Gold reference VA | Raw VA before trial | Trial raw VA |
| --- | --- | ---: | --- | --- | --- |
| `fltx_alpha_channel_16` | `d3_FloorBlendWeights16` | 1,024 | `0x00fbb900` | `0x00fbdcc0` | `0x00fbc8a0` |
| `fltx_alpha_channel_32` | `d3_FloorBlendWeights32` | 4,096 | `0x00fbbd40` | `0x00fbcca0` | `0x00fbd0a0` |
| `fltx_alpha_channel_64` | `d3_FloorBlendWeights64` | 16,384 | `0x00fbcd40` | `0x00fbe0e0` | `0x00fbe0a0` |
| `fltx_dpitch` | `d3_FloorOutputPitch` | 4 | `0x00fbb874` | `0x00fbac60` | `0x00fbc480` |

The new COFF order matches the MSVC name hashes. Each isolated spelling
would cross an unchanged COMMON neighbor. Even the smallest predicted shift,
the 32-by-32 table, crosses the floor origin, then named `d3_FloorOrigin`.

The floor origin now uses `rstart`. Its 16-byte allocation stays at raw
`0x00fbcc80` in both DirectDraw clients. The native address is `0x00fbbd30`.

Nine other Base globals keep their Gold spellings. Each proposed spelling
crosses at least one fixed COMMON in the pretrial order of both DirectDraw
`d3_floor.c.obj` files.

| Base v1.01 | Gold source | Gold → Base bucket | COMMONs crossed |
| --- | --- | ---: | ---: |
| `bp_w_l` | `d3_FloorWaterLowerUv` | 572 → 216 | 3 |
| `bp_w_r` | `d3_FloorWaterUpperUv` | 752 → 226 | 9 |
| `amb_light` | `d3_FloorAmbient` | 878 → 470 | 14 |
| `rdown` | `d3_FloorAxisY` | 842 → 230 | 13 |
| `lightscale` | `d3_FloorLight` | 755 → 53 | 12 |
| `rup` | `d3_FloorAxisZ` | 843 → 420 | 13 |
| `xtra_light` | `d3_FloorHighlight` | 741 → 207 | 9 |
| `fbp_random_table` | `d3_FloorTileUvs` | 187 → 600 | 7 |
| `rright` | `d3_FloorAxisX` | 837 → 544 | 11 |

The 272-byte Base `xtra_light` range also exceeds Gold's evidenced
highlight vector extent.

Gold storage aggregates carry the former `d3_universes` and
`ScreenCornerVectors` as interior fields. The DirectDraw animation reset
uses the attested `ResetObjData` spelling. Keep `d3_ResetMorphExt` for the
T&L counterpart because both definitions compile in DirectDraw.

Base `d3ps_Head` identifies the 796-byte `d3_SceneRenderListHeadSentinel`
COMMON in `Units/d3/d3_particle.c`. Both DirectDraw clients place it at
raw `0x00fb9600`, with native placement at `0x00fb95e0`. The current
spelling hashes to bucket 909. The Base spelling hashes to 699 and would
cross twelve four-byte UV COMMONs. Keep the shared spelling for DirectDraw
placement. A T&L-only rename remains untested.

### D3 tools

Base `Units/d3_tools/d3_tools.c` names the scene-slot, camera-flight, terrain
and particle routines. Gold retains the 64-slot lookup and the camera and
particle call sequences. `d3t_Update` runs the camera and sun-ray frame step.
`d3t_UpdateSun` advances the sun-ray object. The archived emitter names
distinguish sphere flow, blood, explosion, smoke and spray.

### DirectDraw device

Base v1.01 `Units/d3/d3_d3d.c` names the device setup, format callbacks,
texture routines and render-state setters retained by Gold DirectDraw.
Matching call sites and COM operations identify both Gold DirectDraw entries
for each restored name. The T&L device and material routines retain their
own contracts. `can_mipmap` keeps its one-byte storage in `d3_d3d.c`.

### Mesh I/O and stock

Base v1.01 `Units/d3/d3_io.c` names the mesh loaders, stock lookup and
attachment helpers. Gold calls and reference counts corroborate these roles.
DirectDraw uses the archived `d3_InitObjectDir` spelling for its object
directory setter. T&L keeps `d3_SetObjectBasePath`. Keep both declarations
in their original positions in `d3_object.h`. Combining the spellings
changed compiled bytes in the earlier trial. The stock and attachment
names and the 256-byte `d3_AnimDir` spelling keep all six raw links
identical in this layout.

### Binary scene parser

Base v1.01 `d3_io_binary.c` names the `LoadBF` parser and its chunk handlers.
Gold's `d3_io_b:` allocation tags support the current unit name. The six
dispatch tables retain tag order and child counts in all four Gold clients.
`LoadBF` passes seven root entries to `LoadBFHelper` in both base and Gold.
Use those Gold entries for the extent of `bgftable`.
`BFGetHeader` and `BFGetTimeIndex` retain their root and mesh table
entries. English Gold T&L has dedicated `BFGetVersion` and `BFDoneMesh`
handlers. The other clients retain their shared DWORD skip for version
and material index and their shared binary and text mesh completion.
`d3_LoadScene` indexes palette entries within each 96-byte lighting row.
Both DirectDraw objects match the native routine after masking relocations.

### Bitmap and VFS

Base bitmap header reads, palette conversion and BGR row writes identify
the routines in Gold's `Units/bmp/bmp.c`. The octree quantizer remains in
`Units/dd_vesa/dd_vesa_octree.c`. German Gold T&L uses its existing D3DX
screenshot writer.

Base v1.01 records `vfs_Init_` at `0x0044b7e0`. Its operand at
`0x0044b81f` points to the lowercase `vfs_init: root` diagnostic.
Gold DirectDraw uses the same literal at `0x005f9234`, and Gold T&L
uses it at `0x0067a090` in English and `0x00624cf4` in German.

### DirectDraw mirrors

Base v1.01 `Units/d3/d3_mirror.c` names seven routines from
`CalcConvexHullGiftWrap` through `d3_PrepareMirrorData`. The whole run retains
its order and instruction bytes outside address operands from base v1.05 to
both Gold DirectDraw clients. The allocation tags tie the outline, clipping
planes and reflected mesh routines to that run. Readable v1.01 callers pass
`GlobalMirror` to `d3_PrepareMirrorData` and supply it with `HandleMirror` to
scene traversal. Gold retains both call sites. The T&L clients render planar
reflections through their own matrix and traversal code in
`d3_mirror_reflection.c`.

The v1.01 catalog records 48 bytes for `GlobalMirror`. Gold passes
`0x00FB9900` to the same routines and accesses context fields through offset
`0x28`. Current Gold rows at `+0x04`, `+0x08` and `+0x28` name fields
separately. Establish the full Gold extent and storage owner before restoring
the aggregate name.

### Random turn events

Base v1.01 `F3/f3_randomevents.c` contains `rndv_ExecEvent`,
`rndv_AllocRandomEvents`, and `rndv_ExFunc`. The base and all four Gold clients
dispatch the same 69 event IDs. Matching sequences include the shipment
handlers' action search and the stock handlers' calls to `rndu_HandleLagerMinus`.
The base table supplies the actual callback addresses, including entries whose
catalog addresses are displaced. `DieGildeAddOn/ai/gm_zufall_ereignisse.c`
holds the Gold run. Its original Gold path remains open.

Gold shares callbacks for `0x06`/`0x08`, `0x12`/`0x13`, and
`0x42`–`0x44` in some editions. It also replaces some of the base return-only
entries. Use the native table in each edition to establish callback ownership.

### Script command units

Base v1.01 places the core, character, scene and sound registrars in
`Units/script/command_sc.c`, `commands_ch.c`, `commands_d3.c` and
`commands_sfx.c`. All four Gold clients preserve 122 base command tokens
with their return and argument descriptors. Their native registration
calls establish the surviving callback bindings and show where Gold shares
one callback between multiple tokens.

These inherited units use the base paths in the source tree. Gold's link
order and additional registrations remain in place. The separate `sinus`
unit stays at `Units/cmd/cmd_a_math.c`.

### Game command tables

The base check and execution tables have 94 entries each. Gold has 106.
The native table operands identify the client and server callbacks for
each opcode. Confirm the packet fields and effects before carrying a
name forward. Later builds share handlers between some slots and assign
different operations to others.

The base and Gold clients distinguish `cm_ExStartCutscene` at `0x27`
from `cm_ExAllocCutscene` at `0x28`. Both copy the 0x114-byte cutscene
payload. Start also uses the packet's ID and timestamp, which the Gold
server writes. Slot `0x28` uses a shared no-op in the Gold servers.

Both renderer families retain the base building upgrade at `0x3a`. The
DirectDraw build compiles both bodies, so its selected callback keeps the
`cm_ExUpgradeBuilding` spelling alongside T&L's `cm_ExGebUpgrade`.

### Event dispatch

Base v1.01 `he_Register` puts the allocation callback in `he_AllocFunc`
and the execution callback in `he_RunFunc`. The native slot range grows
from 135 to 167 in Gold. The four Gold clients register 165 slots and
store both tables inside `HE_STATE`. The reconstructed arrays each have
672 bytes, including the spare last slot.

Check both callbacks and their effects before restoring a base name.
Gold slot `0x1f` sells a building object. Its room-upgrade label from the
base needs corroboration. Gold keeps separate functions
for the construction roles associated with `gm_HandleHausbau` and
`he_RunGebaeudeBauen`.

### Order of the clients

Each client links the engine units first, then the game units. Every cited
`Units` path stands below the border, every cited `DieGildeAddOn` path above it:

| Client | First address of the game part |
| --- | --- |
| GOLD | 0x47d9d0 |
| GOLDDE | 0x47d9e0 |
| GOLDTL | 0x47cf30 |
| GOLDDETL | 0x46bef0 |

In the game part the attested folders follow each other in alphabetical order,
and so do the files inside a folder. Stretches with a file name end at the first
and last function proven for it, so they are lower bounds:

| Stretch, GOLDTL | Native folder | Evidence |
| --- | --- | --- |
| 0x47cf30 to 0x4bcb20 | Unresolved | mostly `ai_`, before `auxillary/plant.c` |
| 0x4bcb80 to 0x4bccf0 | `DieGildeAddOn/auxillary/` | `plant.c` |
| 0x4bcf20 to 0x4c3a10 | Unresolved | routes, roads, music and voice selection between `plant.c` and `command.c` |
| 0x4c4d30 to 0x4cda90 | `DieGildeAddOn/command/` | `command.c` |
| 0x4e7f20 to 0x510260 | `DieGildeAddOn/game/` | `aemter.c`, `alchemistry_logic.c`, `friedhof_logic.c`, `sim.c`, `spiel.c` |
| 0x5218f0 to 0x524040 | `DieGildeAddOn/loadsave/` | `loadsave.c` |
| 0x524610 to 0x5e9da0 | Unresolved | mostly `he_` and dialogs, after `loadsave.c` |

The Base catalog places `plt_SetPlantMap_` in `f3/f3_plant.c`. Its 64-slot
search and render-object calls identify the GOLDTL routine at `0x4bcda0`, which
links from the reconstructed `auxillary/plant.c`. The GoldTL stretch above
uses native path evidence. The client definition and caller select the
pointer-returning declaration. `ai_meister.c` keeps both inherited declaration
slots because dropping one changes its client code generation.

The base catalog names `Units/character/character.c`. Gold's `ch:` and `ch_t:`
allocation tags corroborate the unit from `0x4022e0` to `0x40b8a0`. Queue
allocation and dispatch preserve separate `ch_CreateAction` and `ch_Action`
bindings. Base `ch_UsingGate` and `ch_DeclareFunction` already emit the
`UsingGate` and `ch_DeclareAction` diagnostics carried into Gold.

The base catalog names `Units/basic_io/basic_io.c`. Gold keeps its checksum,
path and file lookup routines in `Units/a_util/a_util.c` and its stream readers
and writers in `Units/basic_io/basic_io.c`. The four-byte writer is `bio_wr_int`.
English Gold T&L also has a separate `vfs_WriteInt32` entry. The German T&L
link folds both names to the same address.

Base `d3_io_fastload.c` and `d3_io_fastsave.c` identify the chunk helpers in
Gold's `Units/d3/d3_io_fl.c`. The loader checks the flag and seeks to the
chunk. The saver computes normals, bounds and the byte count before
serializing the chunk. Keep these definitions in their current Gold unit.

The `evt:` and `evt_t:` tags identify the unit at GOLD `0x4273d0` to
`0x42b720`, reconstructed as `Units/evt/evt_world.c`. The original Gold
folder remains open.

Similarly, `DieGildeAddOn/ai/` holds the grouped `ai_` files even though no
string attests the folder name `ai`:

- The first run of the game part (GOLDTL 0x47cf30 to 0x4bcb20) holds 314 of the
  318 `ai_` functions, in GOLD and GOLDDE 308 of 311, in GOLDDETL 306 of 311.
- It stands before `auxillary/plant.c`. The folders follow each other in
  alphabetical order, so its folder sorts before `auxillary`, as `ai` does.
- `ai_` is attested by messages such as `ai_CalcAngriff(): Meister %s ...`.
- `ai_InitMeister` stands inside the run in the clients (GOLDTL 0x47ddf0).
  In `server.dll`, which links by file name, it stands between `aemter.c` and
  `alchemistry_logic.c` (0x1000bd50), so its file name sorts between the two.
- Caveat: no string gives a path or a file name, and the run also holds 211
  `gm_` and 56 `hst_` functions in GOLDTL.

Files with a `d2_` or `d3_` name whose functions stand in the game part are still
in `Units/d2.v1/` and `Units/d3/` by their prefix.

In the engine part of the clients the folders up to `vfs` also follow each other
in alphabetical order. The stretches between attested units have no folder name
in any string, so their files stay where they are:

| Stretch, GOLD | Content | Between |
| --- | --- | --- |
| 0x417150 to 0x418ce0 | sun rays, sources of 3D sound (`d3snd_`, `d3sndw_`) | `d3_tools.c` and `Dd_vesa.c` |
| 0x41ebc0 to 0x4214a0 | scaling, conversion and octree quantization of surfaces | `Dd_vesa.c` and `Error.c` |
| 0x422c90 to 0x423770 | video window | `m_alloc.c` and `msx.c` |
| 0x424f30 to 0x425bc0 | path search | `net.c` and the sample banks |
| 0x425bc0 to 0x4273d0 | sample banks and voices (`sb_`, `d3snd_`) | the path search and `evt` |
| 0x42b720 to 0x42c3a0 | Miles sound system calls (`msx_`) | `evt` and the texts |
| 0x42c3b0 to 0x42e7b0 | texts (`txt_`) | the Miles calls and the timers |
| 0x42e7b0 to 0x42eca0 | timers (`tb_`), trace buffer (`tr_`), random numbers | the texts and `vfs.c` |

In GOLD, the animation run (0x4315c0 to 0x4359f0) lies between `vfs.c`
and `d3_d3d.c`, consistent with an earlier-sorting unit in `Units/d3/`.
The reconstruction keeps it in `Units/d3/d3_core.c`.
Base v1.01 names the earlier unit `Units/d3/d3_anim.c`. Gold's native
filename remains unresolved.

### Units of the game part

The clients link their objects in the order of folder, then file name:
`auxillary\plant`, `command\command`, `command\lobbycommands`, `game\aemter`,
`game\alchemistry_logic`, `game\friedhof_logic`, `game\sim`, `game\spiel`,
`loadsave\loadsave`. The server links by file name alone.

- `command.c` is GOLDTL 0x4c3d50 to 0x4cde70, `lobbycommands.c` 0x4cded0 to
  0x4ce590.
- `ahm_GetCommandPayloadSize` is not in `command.c`: with its body there, two
  callers lose their match in all four clients.
- An object places its initialised variables first, then the string literals that
  it is the first to use. A variable behind a literal therefore starts a new
  object. The reverse proves nothing, and the "variable" must not be a literal
  copied into a local array.

### Prefixes

Use this table only when no stronger evidence exists. It places the file, not
its translation unit ([prefixes](naming_conventions.md#module-prefix-system)).

| Prefixes | Directory | Basis |
| --- | --- | --- |
| `cm_`, `lb_` | `DieGildeAddOn/command/` | attested command and lobby units |
| `ls_` | `DieGildeAddOn/loadsave/` | attested loadsave unit |
| `plt_` | `DieGildeAddOn/auxillary/` | plant subsystem (see [naming prefixes](naming_conventions.md#module-prefix-system)) |
| `gm_`, `he_`, `hst_`, `ahm_`, `amt_`, `cut_`, `gv_`, `gs_`, `lc_`, `rd_`, `sim_` | `DieGildeAddOn/game/` (and grouped `ai/`, `cutscenes/`, `messages/`, `windows/`) | attested game units and inferred subsystem splits |
| `ai_` | `DieGildeAddOn/ai/` | inferred folder before `auxillary/plant.c` |
| `main_`, `init_`, `io_`, `sv_`, `am_`, `ob_` | `DieGildeAddOn/main/`, `init/`, `game/` | inferred: client entry and state; `WinMain` is in `main/main.c` |
| `ch_` | `Units/character/` | base catalog path corroborated by Gold's `ch:` and `ch_t:` tags and call sequences |
| `pf_` | `Units/pathfind/pathfind.c` | base symbols corroborated by Gold callers and search tables |
| `ecmd_` | `Units/script/` | base unit paths and Gold script registrations |
| `evt_` | `Units/evt/` | inferred folder; tag `evt:` / `evt_t:` |
| `msx_` | `Units/Msx/` | attested audio unit; music selection of the game part is in `DieGildeAddOn/game/` |
| `sb_`, `sbs_` | `Units/sfx/` | base sample-bank unit and Gold's handle operations |
| `snd_`, `rt_` | `DieGildeAddOn/game/`, `auxillary/` | game part (`routes.c`, `sound_control.c`) |
| `srv_` | `DieGildeAddOnServer/` | server prefix (see [naming prefixes](naming_conventions.md#module-prefix-system)); server-named files are not moved by prefix below |
| `nt_` | `Units/net/` | attested network unit |
| `vfs_` | `Units/vfs/` | attested VFS unit |
| `bio_` | `Units/basic_io/`, `Units/a_util/` | base catalog names corroborated by Gold stream widths and calls |
| `tr_` | `Units/trace/` | inferred from the 0x84-byte trace stack shared with `ErrorContext.c` |
| `txt_` | `Units/text/` | inferred: text-bank loading, parsing, lookup, and release |
| `tb_` | `Units/timebase/timebase.c` | base symbols corroborated by Gold timer code and callback slots |
| `dd_` | `Units/dd_vesa/` | attested display driver unit |
| `d2_`, `gfx_`, `shp_` | `Units/d2.v1/` | attested Gold 2D unit and base `shp_` assembly labels |
| `d3_`, `d3d_` | `Units/d3/` | attested D3 engine and device units |
| `d3e_` | `Units/d3/` | inferred |
| `d3sm_` | `Units/d3/d3_supermap.c` | inherited Base supermap unit and matching Gold terrain operations |
| `d3snd_`, `d3sndw_` | `Units/d3_sound/d3sound.c` | Base positional and water sound; game voice selection with `d3snd_` remains in `DieGildeAddOn/game/` |
| `d3q_` | `Units/d3/d3_quad.c` | base symbols and matching Gold call graph and order |
| `d3s_` | `Units/d3/d3_shadow.c` | Base shadow routines and matching Gold cache and render calls |
| `d3t_`: `d3t_CreateRain` to `d3t_Open` (GOLD 0x413b30 to 0x417142) | `Units/d3_tools/d3_tools.c` | rain, snow and particle effects: `d3t_DrawRain`, `d3t_DrawSnow` and `d3t_Open` cite `d3_tools.c`, `d3t:` allocation tags |
| `m_`, `hp_` | `Units/m_alloc/` | attested allocation unit; `hp_` inferred |
| none: `d3_ClearDisplayAdapterList` to `d3_PresentFrame` (GOLDTL 0x41a2a0 to 0x41bcc9) | `Units/d8_vesa/d8_vesa.c` | Direct3D 8 counterpart of `Dd_vesa.c`: a message of `dd_Line` names `d8_vesa.c`, the registry key is `d8_vesa`; folder inferred |

Files a server row names are not moved by prefix.

## Move, merge or split

Use `rebrew source organize review` (all-target providers, native order, compiler context, storage) before edits; preserve baselines, includes, declaration order, and flags. Update metadata via Rebrew writers, verify complete objects and operand bindings, and compare preserved vs rebuilt raw images with `rebrew source organize check`.

Do not split a native sequence solely because definitions live in different files; shared files may hold target-specific definitions, and identical symbol names can represent distinct functions. See [data-ownership.md](data-ownership.md) for storage/declarations; keep types in owning headers (`Units/d3/d3_object.h` for D3) and bind stable IDs via `rebrew types bind`. Use `rebrew source units --json` for path witnesses; record merge receipts in [provenance.md](provenance.md).
