# Source layout

Use one shared tree under `src/Develop/`, following attested `D:\Develop` paths.
Label inferred placement. A byte match does not establish the original TU.

Paths in this table are relative to `src/Develop/`. Outside it:
`src/bss_layout/` holds the server's committed BSS layout pieces,
`src/crt_region/` holds historical CRT experiments excluded from current
builds, and `src/*.h` holds cross-cutting declaration headers.

| Location | Role |
| --- | --- |
| `DieGildeAddOn/game/` | Game units such as spiel, sim and aemter |
| `DieGildeAddOn/command/` | Command and lobby units |
| `DieGildeAddOn/auxillary/` | Plant subsystem; retain the attested spelling |
| `DieGildeAddOn/loadsave/` | Save/load code |
| `DieGildeAddOnServer/` | Server entry and shared declarations |
| `Units/` | Engine units: error, allocation, VFS, network, audio, 2D and renderer |
| `Unassigned/` | Bodies whose original module/TU remains unresolved |

Reconstructed filenames and private headers may be inferred even when the parent
unit is attested. Native paths, diagnostics, counterparts and dependencies provide
placement evidence; automatic address clustering alone does not.

## Placement evidence

Strongest first. A weaker kind never overrides a stronger one.

1. A native path string cited in the function, in any of the six targets
   (`rebrew source units --json`).
2. The file of the same function in `server.dll`, whose units are settled.
3. Native address order. The linker keeps each object's code contiguous, so a
   function between two functions proven for one unit belongs to that unit, and
   a stretch between two attested units of one folder belongs to that folder.
   Check every client that has the function. A run boundary without a witness on
   both sides proves nothing: record "folder by run, unit open".
4. Callers, private data and string literals shared with a proven unit.
   Allocation tags count here: `d3t:` occurs in `d3_tools.c`, `gfx:` in `GFX.C`,
   `d3_sky:` in `d3_sky.c`, `d3_ts:` in `ts_texture.c`. A tag names the module,
   not its folder.
5. The name prefix. Most names are inferred. When kinds 1 to 4 contradict the
   prefix, the file follows them and the name becomes a rename proposal.

A unit with a proven run is one file with the attested name, functions in native
order. The clients' units so far:

| File | GOLD | GOLDTL | Limits |
| --- | --- | --- | --- |
| `Units/d3_tools/d3_tools.c` | 0x413b30 to 0x417142 | 0x415310 to 0x418637 | from the one-byte `d3_InflateObjectTree` to the sun rays and vertex buffers |
| `Units/dd_vesa/Dd_vesa.c` | 0x418ce0 to 0x41ebb2 | none | from the 3D sound sources to the scaling of surfaces |
| `Units/d8_vesa/d8_vesa.c` | none | 0x41a2a0 to 0x41bcc9 | from the 3D sound sources to the octree quantization |
| `Units/Msx/msx.c` | 0x423770 to 0x424502 | 0x41fa10 to 0x420892 | from the video list to `net.c` |
| `Units/net/net.c` | 0x424510 to 0x424f27 | 0x4208a0 to 0x421347 | from the citing function to the path search |
| `Units/d3/ts_texture.c` | 0x45f600 to 0x4616bf | 0x45bda0 to 0x45d3ec | from the texture surfaces to the zlib objects |
| `Units/d3/d3_interface.c`, `Units/d3/d3_sky.c`, `Units/d2.v1/GFX.c` | | | [moves.tsv](placement/moves.tsv) |

Attested `.C` names are written `.c`, because CMake compiles `.C` as C++.

A file with one function carries the function's name. When the Gold and the T&L
editions need different bodies, one file holds both under `REBREW_GOLD`
([list](#functions-with-two-bodies)).
Each move has a row in [moves.tsv](placement/moves.tsv).

### Bodies in the same file

MSVC 6 can compile a call differently when the body of the called function
stands earlier in the same file, for example by keeping a value in a register
across the call. A caller that matches only with the body above it shares the
file with that function, and native order puts everything between the two into
the same unit.

For `spiel.c`, 70 of the 73 bodies with a later caller were moved behind their
callers one at a time (three do not compile there). These callers then change
their code in all four clients:

| Caller | Needs the body of | GOLDTL | GOLD |
| --- | --- | --- | --- |
| `gm_CalcActionCompletionTime` | `gm_AddTime` | 0x507540, 0x500bb0 | 0x504510, 0x4fe140 |
| `gm_CalcActionCompletionTime` | `gm_GetElapsedMinutes` | 0x507540, 0x500d20 | 0x504510, 0x4fe280 |
| `gm_CalcPersonBirthDate` | `gm_PackGameTime` | 0x509120, 0x500d60 | 0x5060d0, 0x4fe2c0 |
| `gm_AllocObjekt` | `gm_ResolveEntityById` | 0x502fe0, 0x5015e0 | 0x500190, 0x4fea50 |
| `gm_SubObjectNoKill` | `gm_ResolveEntityById` | 0x503930, 0x5015e0 | 0x500ae0, 0x4fea50 |
| `gm_TransferDynastyEstate` | `gm_GetOppositeStatIndex` | 0x509620, 0x507d10 | 0x5064d0, 0x504ce0 |
| `gm_TransferEntityBuildings` | `gm_FindNextFilteredEntity` | 0x5099e0, 0x503e80 | 0x506890, 0x501030 |
| `gm_TransferEntityBuildings` | `gm_GetBuildingTypeCategory` | 0x5099e0, 0x504bd0 | 0x506890, 0x501d80 |
| `gm_GetFreeStorageSlotCapacity` | `gm_GetStorageSlotCapacity` | 0x50e170, 0x50dfd0 | 0x50acf0, 0x50ab50 |
| `d2_BuildDependencyDiagram` | `d2_CalculateDependencyDepth` | 0x50e830, 0x50e780 | 0x50b3a0, 0x50b2f0 |
| `d2_UpdateDependencyDiagram` | `gm_GetElapsedMinutes` | 0x50ee80, 0x500d20 | 0x50b9f0, 0x4fe280 |
| `gm_GetHireWage` | `gm_MapBuildingCatToGuildSlot` | 0x5101e0, 0x507910 | 0x50cd40, 0x5048e0 |
| `gm_CalcBuildingProductivity` | `gm_FindBuildingOwner` | 0x510260, 0x50dc90 | 0x50cdc0, 0x50a810 |

The pairs tie `spiel.c` together from 0x500bb0 to 0x510260 in GOLDTL and from
0x4fe140 to 0x50cdc0 in GOLD. The four building extension counts follow
directly, up to 0x510550 and 0x50d0b0; no pair stands behind them.

A body can also have to stay out of sight. The server function
`gm_DaytimeMinutesBetween` has its 515 bytes only without the body of
`sim_SetSyncParams` in `spiel.c` (506 with it), so that function stays at the
end of `sim.c`.

### Functions with two bodies

A family difference in one body goes under `REBREW_GOLD` inside it: a member
offset, a constant, a declaration or a single step. These functions keep a body
per family because the native code does different work. Do not merge them.

GOLD and GOLDDE draw through DirectDraw and `IDirect3DDevice3`, the T&L clients
through `IDirect3DDevice8`.

| Function | What differs |
| --- | --- |
| `d2_BlitRawShape16` | Gold draws the clipped shape; T&L only stores its size |
| `d2_BlitRleShape16Clipped`, `d2_BlitRleShape8`, `d2_BlitRleShapePal16` | Gold draws; T&L only clears the last drawn size |
| `d2_BlitRleSprite` | hand-written assembly in both; Gold has six draw modes, T&L reaches only the copy |
| `d2_ClearScreen` | Gold clears the screen surface twice and presents once; T&L clears through the device and drops the backdrop |
| `d2_CreateBitmapElement` | Gold copies the pixels to memory; T&L creates a surface and copies row by row |
| `d2_CreateSurface` | Gold creates a DirectDraw surface or a memory block; T&L a texture with sides rounded to powers of two |
| `d2_CreateWindow` | same steps, other stack layout; a shared text matches Gold and leaves T&L at 86.09, the best T&L variant reaches 95.25 with Gold at 79.82 |
| `d2_DestroyElement` | Gold also frees surface elements and marks the area dirty without an active window; T&L frees the buffer of kind 0x47 as a surface |
| `d2_DestroyForm` | Gold releases two surfaces; T&L releases two pairs in a loop |
| `d2_DrawSpriteFromSet` | Gold checks the frame number and draws from a shape bank; T&L draws a tinted sprite |
| `d2_InitHudPanels` | Gold cuts one shape for the right bar; T&L creates three tiled surfaces |
| `d2_OpenJournalBook` | T&L puts the page textures into the materials of the book itself; Gold updates the object lighting |
| `d2_ReleaseSurface`, `d2_UnlockSurface` | Gold frees the pixel memory and calls the surface functions; T&L calls the texture and its level |
| `d2_RenderAndPresentFrame` | Gold flushes dirty rectangles and locks the screen surface; T&L renders everything and presents |
| `d2_RestoreHudPanels` | Gold redraws the theme, copies surfaces and fades; T&L clears, recentres the view and places the top bar |
| `d2_SetBackdropResource` | Gold draws the resource to both surfaces; T&L stores the resource and counts the reference |
| `d3_ApplyGraphicsOptions` | Gold changes the shadow texture size itself; T&L passes it on and sets the gamma ramp |
| `d3_CloseBookPagerDialog` | T&L first restores the page textures in the materials of the book |
| `d3_DestroySnowEffect` | Gold then renews colour keys, floor tiles and floor mipmaps |
| `d3_InflateObjectTree` | empty in T&L |
| `d3_Init` | Gold selects the driver and device, sets the display mode, allocates the polygon lists and fills the floor noise table; T&L finds the device ready and sets up light buffers, render states, the shadow texture format and the vertex buffer |
| `d3_PrecacheAllSceneTextures` | Gold wraps the pass in two device calls and builds the floor tile textures |
| `d3_ReleaseMeshSlotTextures` | T&L also releases two buffers and clears two members |
| `d3_ResetSkyDomeNormals` | Gold also fills the screen vertices |
| `d3_SetObjectColorRgb` | Gold colours the vertices of every face and updates the lighting; T&L stores one colour |
| `d3_SetViewport` | Gold sets the projection first and resets two flags; T&L adds the aspect ratio and sets the projection last |
| `d3sm_RaycastScreenPoint` | Gold follows the ray beyond the map edge; T&L stops at the edge |
| `d3sm_Rebuild` | Gold centres the camera and rasterizes sorted faces; T&L draws the meshes by callback |

## Subsystem directories

Native paths attested in the binaries' strings: `DieGildeAddOn\auxillary\plant.c`,
`DieGildeAddOn\command\command.c`, `DieGildeAddOn\command\lobbycommands.c`,
`DieGildeAddOn\game\{aemter,alchemistry_logic,friedhof_logic,sim,spiel}.c`,
`DieGildeAddOn\loadsave\loadsave.c`, `DieGildeAddOnServer\server.c`, `Units\d2.v1\GFX.C`,
`Units\d3\{d3_d3d,d3_engine,d3_interface,d3_sky,ts_texture}.c`,
`Units\d3_tools\d3_tools.c`, `Units\dd_vesa\Dd_vesa.c`, `Units\Error\Error.c`, `Units\m_alloc\m_alloc.c`,
`Units\Msx\msx.c`, `Units\net\{broadcast,net}.c`, `Units\vfs\vfs.c`.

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

| Stretch, GOLDTL | Folder | Evidence |
| --- | --- | --- |
| 0x47cf30 to 0x4bcb20 | `DieGildeAddOn/game/`, unit open | mostly `ai_`; before `auxillary/plant.c`, so not `game/` by path order; no string names the folder |
| 0x4bcb80 to 0x4bccf0 | `DieGildeAddOn/auxillary/` | `plant.c` |
| 0x4bcf20 to 0x4c3a10 | `DieGildeAddOn/game/`, unit open | routes, roads, music and voice selection between `plant.c` and `command.c` |
| 0x4c4d30 to 0x4cda90 | `DieGildeAddOn/command/` | `command.c` |
| 0x4e7f20 to 0x510260 | `DieGildeAddOn/game/` | `aemter.c`, `alchemistry_logic.c`, `friedhof_logic.c`, `sim.c`, `spiel.c` |
| 0x5218f0 to 0x524040 | `DieGildeAddOn/loadsave/` | `loadsave.c` |
| 0x524610 to 0x5e9da0 | `DieGildeAddOn/game/`, unit open | mostly `he_` and dialogs; behind `loadsave.c`, so not `game/` by path order; no string names the folder |

In the engine part three modules are named by allocation tags or messages, but
no string gives their folder. Their files stay in `DieGildeAddOn/game/`:
`ch` (`ch:`, `ch_t:`, GOLD 0x4022e0 to 0x40b8a0), `ecmd` (script commands,
messages `ecmd_...`, GOLD 0x40b8a0 to 0x411680) and `evt` (`evt:`, `evt_t:`,
GOLD 0x4273d0 to 0x42b720).

A folder `ai` under `DieGildeAddOn/` is the same kind of question as folders for
`ch`, `ecmd` and `evt`. The project owner decides all four, and no file moves
before that. For `ai`:

- The first run of the game part (GOLDTL 0x47cf30 to 0x4bcb20) holds 314 of the
  318 `ai_` functions, in GOLD and GOLDDE 308 of 311, in GOLDDETL 306 of 311.
- It stands before `auxillary/plant.c`. The folders follow each other in
  alphabetical order, so its folder sorts before `auxillary`, as `ai` does.
- `ai_` is attested by messages such as `ai_CalcAngriff(): Meister %s ...`.
- `ahm_ResetEntityState` stands inside the run in the clients (GOLDTL 0x47ddf0).
  In `server.dll`, which links by file name, it stands between `aemter.c` and
  `alchemistry_logic.c` (0x1000bd50), so its file name sorts between the two.
- Against it: no string gives a path or a file name, and the run also holds 211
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

Behind `vfs.c` come the animation functions (0x4315c0 to 0x4359f0) and
`d3_d3d.c`, so the animation functions are a unit of `Units/d3/` whose file name
sorts before `d3_d3d.c`. No string names it.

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
| `gm_`, `he_`, `ai_`, `hst_`, `ahm_`, `amt_`, `ch_`, `cut_`, `gv_`, `gs_`, `lc_`, `rd_`, `sim_` | `DieGildeAddOn/game/` | attested game units |
| `main_`, `init_`, `io_`, `sv_`, `am_`, `ob_` | `DieGildeAddOn/game/` | inferred: client entry and state; `WinMain` is there |
| `evt_`, `ecmd_` | `DieGildeAddOn/game/` | inferred: event scripts beside their host `hst_` |
| `msx_` | `Units/Msx/` | attested audio unit; music selection of the game part is in `DieGildeAddOn/game/` |
| `sb_`, `sbs_` | `Units/Msx/` | inferred: sample banks of the audio unit |
| `snd_`, `rt_` | `DieGildeAddOn/game/` | game part, folder by run |
| `srv_` | `DieGildeAddOnServer/` | server prefix (see [naming prefixes](naming_conventions.md#module-prefix-system)); server-named files are not moved by prefix below |
| `nt_` | `Units/net/` | attested network unit |
| `vfs_` | `Units/vfs/` | attested VFS unit |
| `bio_` | `Units/vfs/` | inferred from binary stream reads and the paired `bio_wr_buffer` |
| `tr_` | `Units/Error/` | inferred from the 0x84-byte trace stack shared with `ErrorContext.c` |
| `txt_` | `Units/vfs/` | inferred: every txt_ function loads, parses, looks up or releases text-bank data, whose type and file loader (`vfs_text.c`, `txt_loadTextFile.c`) are in the VFS unit |
| `dd_` | `Units/dd_vesa/` | attested display driver unit |
| `d2_`, `gfx_`, `shp_` | `Units/d2.v1/` | attested 2D unit; `shp_` inferred |
| `d3_`, `d3snd_`, `d3sm_`, `d3e_`, `d3d_` | `Units/d3/` | attested D3 engine; `d3sm_`, `d3e_` inferred; voice selection of the game part (`d3snd_`) is in `DieGildeAddOn/game/` |
| `d3s_`, `d3sndw_` | `Units/d3/` | inferred from the shadow cache in `d3_shadow_textures.h` and water sound slots in `d3_object.h` |
| none: `d3_CreateRain` to `d3_InitSnowMipMaps` (GOLD 0x413b30 to 0x417142) | `Units/d3_tools/d3_tools.c` | rain, snow and particle effects: `d3_RenderRainLines`, `d3_RenderSnowLines` and `d3_InitSnowMipMaps` cite `d3_tools.c`, `d3t:` allocation tags |
| `m_`, `hp_` | `Units/m_alloc/` | attested allocation unit; `hp_` inferred |
| none: `d3_ClearDisplayAdapterList` to `d3_PresentFrame` (GOLDTL 0x41a2a0 to 0x41bcc9) | `Units/d8_vesa/d8_vesa.c` | Direct3D 8 counterpart of `Dd_vesa.c`: a message of `dd_Line` names `d8_vesa.c`, the registry key is `d8_vesa`; folder inferred |

Files whose function is unnamed, and prefixes without a subsystem (`tb_`, `client_`,
`gold_`, `z_`), stay in `Unassigned/`. Files a server row names are not
moved by prefix.

## Move, merge or split

Use `rebrew source organize review` to inspect all-target providers, native order,
compiler context and storage instances. Preserve baselines, includes, declaration
order and flags. Update managed identities through Rebrew writers. Recheck
complete objects and operand bindings, then compare preserved and rebuilt raw
images with `rebrew source organize check`.

Do not split a native sequence merely because recovered definitions live
in different files. A shared file may contain target-specific definitions;
the same symbol spelling can also name independent functions.

[Data ownership](data-ownership.md) covers storage and declarations. Keep types
in the owning subsystem header or private source and bind stable IDs through
`rebrew types bind`. Use `Units/d3/d3_object.h` for current D3 layouts.

Use `rebrew source units --json` for native path witnesses. Current definition
bindings belong in managed function metadata; merge receipts belong in
[provenance](provenance.md).

Older write-ups are in the [archive](goal-history.md#full-notebooks) under this filename.
