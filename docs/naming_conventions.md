# Naming conventions

Preserve attested spellings, including original errors such as
`gm_ObjectsAvailble` and German nouns such as `Objekt`. Use an address-bound
symbol when it identifies the same native definition as the source. Keep
diagnostic text verbatim when it uses another name for that definition.
A semantic role or a community label does not establish the original name.
Mark inferred names.

## Module prefix system

Use an evidenced module prefix. Do not invent one for a unit that lacks it.
Error and broadcast helpers retain unprefixed descriptive names where no original
prefix is attested. A `fio_` infix identifies module file I/O, as in
`amt_fio_LoadAemter`.

| Prefixes | Subsystems |
| --- | --- |
| `cm_`, `gm_`, `lb_` | Commands, game/entities, lobby |
| `ahm_`, `gv_`, `sim_`, `amt_`, `ls_`, `plt_` | Alchemy, graveyards, simulation, offices and AI method tools, persistence, plants |
| `m_`, `err_`, `vfs_`, `srv_` | Allocation, diagnostics, virtual files, server |
| `anm_`, `av_`, `stt_` | Ambient animals, avatars, statistics dumps |
| `ch_`, `ai_`, `he_`, `cut_` | Characters, AI, events, cutscenes |
| `msg_` | Game notifications |
| `ain_`, `aimp_`, `aip_` | Instant AI decisions, privilege dispatch and purchases |
| `pf_` | Grid pathfinding |
| `cfg_`, `ctr_`, `bc_` | Registry settings, controls, broadcast discovery |
| `tb_` | Timebase and multimedia timer callbacks |
| `rndm_`, `rndu_`, `rndv_` | Random event handlers, inventory helper, and dispatch |
| `d2_`, `d3_`, `d3q_`, `txt_`, `lc_`, `rd_` | UI, renderer, scene quadtree, text, location, roads and record readers |
| `d3sm_`, `d3ps_`, `d3s_` | Supermaps, particle systems, shadows |
| `sv_`, `io_`, `init_`, `main_`, `nt_`, `ob_`, `gs_`, `am_` | Client state, I/O, startup, main loop, network, objects, court, method registry |
| `evt_`, `ecmd_`, `hst_`, `msx_`, `sfx_`, `sb_`, `sbs_`, `d3snd_` | Event scripts, event commands, script host, MSX, sound effects, sample banks, D3 sound |

Asset/config prefixes are not automatically function prefixes.

Prefix witnesses in the current source tree:

| Prefix | Witness |
| --- | --- |
| `ain_` | Base `Develop/F3/f3_ai_instant.c` dice callbacks, retained in Gold `DieGildeAddOn/ai/ai_entscheidungen.c` |
| `am_` | `am_Open1` score, start and execution callback registrations in Base `Develop/F3/f3_ai_method1.c` and Gold `DieGildeAddOn/ai/ai_methoden.c` |
| `amt_` | Base `Develop/F3/f3_ai_mtools.c` method tools. Match the candidate ring and distinguish one-output selectors from multi-output collectors in Gold `ai/ai_objekte.c`. |
| `amt_` | Base `Develop/F3/f3_amt.c` office requests and slot lookups, retained in Gold `DieGildeAddOn/game/aemter.c` |
| `sim_` | Base `Develop/F3/f3_sim.c` names simulation and tax routines retained in Gold `DieGildeAddOn/game/sim.c`. Match the disaster tags, tax dispatcher and residence fields across editions. Preserve spellings such as `sim_GetDesasterInfo` and `sim_ExSimDesaster`. |
| `msg_` | Base `Develop/F3/f3_messages.c` names 18 notifications. Gold retains their order and format-ID families in `DieGildeAddOn/windows/notify.c`. |
| `aimp_`, `aip_` | Base `Develop/F3/f3_ai_politician.c` privilege dispatch and purchase helpers in Gold `DieGildeAddOn/ai/ai_privilegien.c` |
| `prv_`, `prvc_`, `prva_UniqueUnterschlagung` | Base `Develop/F3/f3_privs.c` names the evaluator, panel and 46 dispatch callbacks in Gold `DieGildeAddOn/game/privilegien.c`. Gold adds slots 46–57. |
| `evt_` | `src/Develop/Units/script/script.c`, diagnostic naming `evt_LoadScript` |
| `evt_Console` | Base v1.01 console pointer. Gold retains the four-byte slot that `evt_Open` sets and `evt_Close` clears in `Units/script/script.c`. |
| `evt_Path` | Base v1.01 script prefix. Gold retains the 256-byte buffer that `evt_OpenScript` prepends and `evt_LoadScript` strips in `Units/script/script.c`. |
| `ecmd_` | `src/Develop/Units/script/commands_d3.c`, diagnostic naming `ecmd_LoadScene` and the base command catalog |
| `hst_` | `src/Develop/DieGildeAddOn/game/hst_text.c`, diagnostic naming `hst_ParseText_Fake_1st_Pass` (`hst_ParseCommandline_1st_Pass`) |
| `msx_` | Base v1.01 `Units/Msx/msx.c` names the thread, playback, and fade routines. Gold retains their call relationships. `msx_FindTrack` names the lookup entry. The archive range also covers two separately called helpers with inferred names. |
| `sb_`, `sbs_` | Base `Units/sfx/sb.c`. Gold retains the sample-bank call sequence and the `sbs:CreateSB` diagnostic. |
| `sfx_` | Base `Units/sfx/sfx.c`. Compare handle checks, arguments and callers against Gold's Miles imports. |
| `d3snd_`, `d3sndw_` | Base `Units/d3_sound/d3sound.c` and Gold allocation tags `d3snd_Init` and `d3sndw_Init` |
| `tr_` | Base `Units/tracker/tracker.c`; Gold retains the trace buffer lifecycle, record stride and validation checks |
| `d3a_` | Base v1.01 `Units/d3/d3_anim.c` names object animation, path sampling and stream cache routines. Gold retains their call relationships in `d3_core.c`. Keep attested helpers such as `GetHermiteS`, `PrepareObjectAnim`, `MakeAnimCacheSpace` and `GetAnimRadius`. |
| `d3q_` | German base v1.01 `gilde.dbg` names all eleven routines in `Units/d3/d3_quad.c`. Gold retains their order and call relationships. |
| `d3t_` | Base `Units/d3_tools/d3_tools.c` and Gold's scene-slot, camera, terrain and particle call sequences. Preserve attested helpers such as `iHermite` and `HighlightColoredHelper`. |
| `d3r_`, `vMat` | Base `Units/d3/d3_rotate.c` and `d3_math.c`. Match coordinate spaces and matrix operations. `vMatInverse` transposes the matrix. `vMatInverseReal` computes the general inverse. |
| `d3l_`, `d3sky_` | Base `Units/d3/d3_light.c` and `d3_sky.c`. Corroborate lighting updates, sky mesh fields and layer transitions within each renderer. Preserve helper spellings such as `calclight` and `CreateLightCacheHelper`. |
| `d3l_AmbColor`, `d3l_ACosTable` | Base lighting storage corroborated by Gold RGB reads and indexed attenuation. Preserve the four-float ambient allocation and the 1,024-entry falloff table. |
| `ts_`, `tssc_` | Base `Units/d3/ts_texture.c` names texture creation, loading and surface caching. Keep the DirectDraw and T&L `ts_Create` signatures in their renderer branches. |
| `d3s_size_table`, `d3s_pal` | Base shadow size thresholds and two-color palette. The thresholds are shared by all four Gold clients and the palette belongs to the software renderer. |
| `d3fl_`, `fltx_` | Base floor geometry, LOD, water-region lookup and software tile cache, corroborated by Gold's call sequences and run records. Preserve the scalar `fltx_CreateTile` and MMX `fltx_MMXCreateTile` dispatch entries in Gold's `Units/d3/d3_floor.c`. |
| `pf_` | Base `Units/pathfind/pathfind.c` names `pf_FindPath`, `pf_DoFindPath`, `pf_EvalFlds` and `pf_InvertPath`. Gold retains their call relationships and adds a separate forward search. |
| `tb_` | Base `Units/timebase/timebase.c` names all seven timer routines. Gold retains their order and the 32-slot callback table. |
| `cfg_`, `ctr_` | Base `Units/config/config.c` and `Units/controls/controls.c`. Check registry modes, key translation, queue stride and mouse state against Gold. |
| `ch_` | Base `Units/character/character.c` and Gold's character queue, movement and animation calls. Match the action allocator and dispatcher by call order and queue fields. |
| `bio_` | Base `Units/basic_io/basic_io.c` and Gold's stream argument widths and calls. Preserve the attested lowercase suffixes and separate T&L entry points. |
| `bc_`, `err_`, `vfs_` | Base broadcast socket roles, error channel tables and virtual stream operations. Check each client's and server's implementation before sharing a name. |
| `shp_` | Base `Units/d2/shapes/` names the shape converters, bank operations and blitters. Check bank offsets, call targets and renderer-specific ownership. [Assembly audit](handwritten-asm.md#gold-directdraw-rle-blitters) |
| `gfx_` | Base `Units/d2/gfx.c` surface and bitmap routines. Gold cites the later `Units/d2.v1/GFX.C` path in `gfx_CreateSurface`. |
| `d2_` | Base `Units/d2/d2.c` names the paintbox, buttons and markup renderer. Gold retains their call relationships in `Units/d2.v1/d2.c`. |
| `ob_`, `obj_` | Base `F3/f3_objekte.c` names actions and inventory routines. Match the retained offer IDs, dispatch callbacks and forms in Gold. Keep the 66-row `gm_SpecialObjectOffers` table and both renderer bodies of `ob_PlayerInventory`. Preserve the leading underscore in `_ob_TalentObjekt`. |
| `lc_` | Base `F3/f3_locations.c` and `f3_locations2.c` name church dialogs, production UI, site callbacks and opening-hours checks. Match Gold form IDs, calls and callback operands in `windows/produktion.c`. Keep both renderer bodies of `lc_KircheTop5`. |
| `anm_`, `av_` | Base `F3/f3_animals.c` and `f3_avatar.c` names follow the animal slot and species dispatch and the avatar save stream into Gold. Gold avatar records use a 244-byte stride. |
| `plt_`, `rd_` | Base `F3/f3_plant.c` and `f3_road.c` names follow plant slot fields, path setup and building-site projection into Gold `auxillary/plant.c`. `rd_AllBauplatzToSupermap` collects sites and calls `rd_BauplatzToSupermap` for each site. |
| `stt_` | Base `F3/f3_stats.c` names the debug hierarchy retained in Gold `cutscenes/debug_dump.c`. Match the six formatter calls and entity field offsets. |
| `ls_` | Base `F3/loadsave.c` names save dispatch and record readers. Match the stream fields and callers in Gold. Preserve the archive spelling `ls_memread`. |
| `cut_` | Base `F3/f3_cuts.c` names cutscene callbacks by registry slot and role. Gold retains the matching callbacks in `DieGildeAddOn/cutscenes/cutscene.c`. |
| `cmb_` | Base `F3/f3_combat.c` names weapon lookups and battle callbacks. Match record fields and dispatch edges in Gold `game/cut_combat.c`. Keep the Gold renderer bodies and the shared server providers. |
| `init_` | Match Base scene and profile routines to Gold by startup calls, slot fields and allocation paths. Keep Gold's `init/scene.c` and `init/ini.c` providers and edition-specific bodies. |
| `lr_` | Match Base bard selectors and effect routines to Gold by entry limits, selector logic and effect commands. Keep Gold's `ai/hst_ruler.c` provider and entry stride. |
| `opt_` | Base options names follow the form paths, save and load calls, and settings setters into Gold `windows/options.c`. The screenshot role has separate DirectDraw and T&L implementations. |
| `mis_`, `gs_fio_` | Base `F3/f3_mission.c` names follow the condition slots, dialog paths and job records into Gold `ai/gm_mission.c`. Keep both bodies of `mis_ChooseMissionLevel` and the wider Gold save IDs. |
| `dd_`, `d3d_` | Base `Units/dd_vesa/dd_vesa.c` and Gold display setup, buffer locks and pixel conversions. Preserve attested exceptions such as `mDDEnumCallback`. Check the renderer before binding a shared name. |
| `d3d_`, `can_mipmap` | Base `Units/d3/d3_d3d.c` names the DirectDraw device callbacks, texture routines and render-state setters. Match their COM calls and arguments in Gold. `can_mipmap` is the one-byte capability set from the mip filter and read by the texture loaders. |
| `d3_`, `d3io_` | Base `Units/d3/d3_io.c` names the mesh and stock operations. Confirm shared roles from Gold call order, directory writes and reference counts. Preserve `d3_AnimDir` for the animation directory buffer and attested exceptions including `CalculateObjectSize` and `CalculatePointNormals`. |
| `bmp_`, `dl1quant` | Base bitmap I/O and octree quantization names match Gold header checks, row writes and palette arguments. Preserve diagnostic labels inside their literals. |
| `BFGet*` | Base `Units/d3/d3_io_binary.c` names the binary scene handlers. Confirm inherited callbacks by their tag and behavior in Gold. Preserve the spelling of the handlers and their parser helpers, including `LoadBF` and `GetBFTagID`. |
| `rndm_`, `rndu_`, `rndv_` | Base `F3/f3_randomevents.c` names the 69-entry `rndv_ExFunc` table and its routines. Check the event ID, callback behavior, and shared entries in each Gold edition. |

## Function naming

Use `prefix_VerbNoun` for inferred function names, with the original module style.
Keep English verbs and German game nouns where the binary uses them.
`cm_Chk*` usually validates and `cm_Ex*` executes, but recover each actual contract;
the names do not prove its signature or return values.
Match command handlers by native table slot, packet fields and effect.
Preserve callbacks shared by several opcodes and edition-specific roles.
For events, trace the allocation and execution pointers from each native
registration. Confirm each role by its effect, field accesses, calls or
surviving literals before adopting a Base name.
For event core routines, Base `he_Open` calls the numbered registrars in
the order Gold retains. Match AP expiry and cost queries by their record
stride and fields. Match event bar and construction calls by their shared
panel or mesh tokens.

Use an earlier build's symbol spelling after matching the routine by behavior,
call relationships and native order. Prefer an attested Gold spelling when it
differs. Strip Watcom name decoration and resolve the Gold address independently.
Keep `d2_ShowPlayerObjektCounts` for the Gold debug window. It counts a broader
special-object category than Base `misc_ShowPotions`, which tests `ob_ObjectIsPotion`.
Base `d3_InitObjectDir_` supplies the DirectDraw setter spelling. Gold T&L
keeps its separate `d3_SetObjectBasePath` name.
A shared declaration spelling changes the English DirectDraw HUD instruction
order and German T&L cutscene code size. Preserve both declaration slots.
Gold diagnostics establish the case of `ch_Updatelowpoly`. The decoded Base
symbol `vfs_Init_` establishes the initializer spelling. Base and Gold both
use lowercase `vfs_init` in the diagnostic, whose literal bytes are preserved.
`d3q_Delete_` supplies `d3q_Delete` for the Gold routine that frees the object
links and four child nodes recursively. Keep the catalog and validated
base addresses distinct in the evidence record.

The Base v1.01 modal, green and master message boxes and the alert wrapper
call `io_Text` to write to the active window. Gold retains those calls.
`io_sprintf` formats into a caller-supplied buffer. Keep Gold-attested
diagnostic spellings such as `txt_ParseRandomText`.

Match archived `sv_` camera and HUD names by native call order and panel
lookups. `sv_HandleRotation` keeps the mouse and camera transform calls,
and `sv_HandleCursorAnis` keeps the `tp_TUER` and `contact_gate_` lookups.
Keep renderer-specific declarations and Gold diagnostic literals.

Match Base main lifecycle names by callback order, resource paths and native
call targets. Gold retains `htk_` hotkeys and `hlp_` tooltips through their
dispatch branches, save fields and form paths. Preserve the archive case
in `htk_CheckForQJ`, `hlp_Gebaeude` and `hlp_Contact`.

Use `MASTER` for the shared modal frame loop in `main/hud.c`. The Base
`MASTER_` symbol, Gold callback registrations and the surviving diagnostic
establish the name. The Gold DirectDraw selection frame and status text keep
`sv_DrawSelFrame` and `sv_ShowStatusText`. T&L retains its separate draw
providers. `main_ChooseProfession` retains its main source definition. German
DirectDraw folds its linked body with the lobby chooser at `0x0058b880`.

Base v1.01 `F3/f3_sound.c` names the `snd_` control routines. Match Gold
queue, ambience, speech and shop calls before renaming. The shop callback
keeps its edition-specific field offsets.

For history callbacks, use the native table slot and token to map Base
context checks to `hchk_` and commands to `hexc_`. Preserve attested
spellings such as `hchk_RndNPCEinwohner` and `hexc_Glaubenwechsel`.
Mouse setup and teardown keep `io_Open` and `io_Close` where the
paired overlay surface calls establish their scope.

Keep the nonstandard spellings in `d3_mirror.c`, including
`CalcConvexHullGiftWrap`, `CreateClippingPlanes4Texture` and `mirror_func`.
The engine uses the same rule for `enumcheck`, `DrawPolys_D3D`,
`ClipPoly2ArbPlanes` and `d3_ElementalDraw`.
Keep `vMatConcenate`, `FSCalculatePointNormals` and `FSCalculateObjectSize`
as spelled in the base catalog.
Keep `LoadTextureSoft` for the DirectDraw palette loader. The T&L texture
creation path has its own binding.

Keep the unused `d3_CreateSceneTexture` declaration under T&L and
`d3_SetTextureFormatAndReload` under DirectDraw in their original slots in
`d3_object.h`. Removing the first changed 37 German T&L code bytes. Removing
the second displaced DirectDraw code after the council cutscene.
Keep `wr_object`, `rd_floor` and `wr_floor` for the scene stream routines.
Match object queries by their lookup arguments and traversal callbacks.
The T&L callback uses `DeletePSystemHelper`. DirectDraw keeps
`d3_RefreshObjectEffects` at the original shared declaration position to
preserve byte identity.

For script callbacks, check the registered command token, return descriptor
and argument descriptors in each edition. Preserve the native token and
shared callback bindings. The token and C name can differ, as in
`SetCameraToDummy` and `emcd_SetCameraToDummy`.

Use CRT headers for library functions. A private runtime helper's identity does
not make it a game routine or prove a selected archive provider.

## Variable naming

- Preserve attested globals such as `lpGebaeudePROT`, `lpObjekteINST`,
  `gm_ObjektNr2MinimalHersteller` and `cm_LastSyncCount` exactly.
- Match an earlier global to Gold through its operands and owning storage.
  Preserve the Gold layout and extent. `pf_TTCstTable` grew from five rows to
  six in Gold and changed one inherited cost.
- Match `pf_UpCstTable` and `pf_DwnCstTable` by their distinct path-search
  operands. Each Gold array has six floats.
- Match `d3q_marker_root` by its three allocator call sites and `rstart` by
  the three camera-space floor-origin stores.
- Match `nt_Conn` through connection initialization and field accesses, and
  `nt_CommandTraffic` through the clear and count routines. Gold keeps a
  24-byte client connection and 106 traffic rows of four dwords in `net.c`.
- Match `lc_Bauklasse` by its building ID lookup and `lc_OeffnungsZeiten`
  by its category lookup. Keep the 1,200- and 152-byte tables in `produktion.c`.
- Use `he_State` and `message_filter_Storage` for the Gold backing allocations.
  Qualify offset-zero fields such as `he_State.he_ActionSlots` in the atlas.
  Base `he_Handlung`, `he_RealTimeHandlung`, `he_RoundEvent`, `he_GfxInfo` and
  `he_ApEvent` establish lineage. Keep `he_ApEvents` as separate Gold storage.
- Match `shadow_supermap` through the destroy-and-clear sequence in each Gold
  client. Keep its four-byte pointer in `d3_supermap.c`.
- Keep attested table names and case, including `BFtextable`, `BFmattable`,
  `BFfacetable`, `BFmeshtable`, `BFobjtable`, `bgftable` and `rndv_ExFunc`.
- Base `bauplatz_cnt` identifies the four-byte Gold `d3_PrefixObjectCount`
  in `produktion.c`. Both DirectDraw links place it 16 bytes below its
  native address. Keep the current spelling while that placement is open.
- Base `d2_FadeStock` identifies the 32-pointer Gold `d2_IconTable`.
  Keep the current COMMON spelling because the archived name would reorder
  five allocations in each client.
- Keep `err_LogPath` for the 260-byte Base `err_Path` directory under the
  [recorded placement constraint](source-layout.md).
- Inferred module globals use `<module>_CamelCase`. Heap table pointers use `lp`
  plus a German noun and PROT/INST where supported; typed pointers use `tp_`.
- Actual file statics use `s_`. Packet/struct fields use German snake_case.
- Compiler literals have no C source identifier. Their metadata rows use
  `str_<content>`, `flt_<value>` or `dbl_<value>`.
- Keep unresolved address labels and layout-span names until evidence supports a
  name, backing object and owner. Do not create new global `g_` naming conventions.
- Local names are inferred descriptions. Renaming one can still affect compilation
  context, so preserve compiler-sensitive forms until measured.

## Struct naming

Use `UPPER_CASE` for inferred types. Unknown fields retain offset/unknown labels;
access width or a stride does not prove a complete original type or allocation.

## Enum / constant naming

Follow the attested `prefix_UPPER_SNAKE` style, for example `cmdt_ALLOC_SPIELER`,
`ob_MARKTSTAND`. Preserve exceptions such as `GM_WINTER`.

## Rename safely

Use `rebrew source rename` with the target-qualified `MODULE.0xVA` identity where
spelling is ambiguous. Preview scope, providers, callers and linker anchors;
apply the reviewed digest, then verify affected targets. Naming does not earn a
byte verdict. [Source layout](source-layout.md) owns placement guidance.

When an included declaration is guarded by a temporary macro, review the
matching `#define` and `#undef` together after a rename.
For a cast wrapper, the macro name and its reference to the wrapped function
must follow the rename too.

Update affected [atlas descriptions and evidence](statemachines/AUTHORING.md)
with source renames and moves. Run `bun run refs`, `bun run check`, and
`bun run build` in `tools/fsm-atlas`. Commit the atlas changes with the source.
When reusing a spelling for another definition, refresh references to the
first definition before assigning the spelling again. Renderer-specific definitions
may share an attested name when native callers establish the same role. Qualify
body-level atlas references by edition where the implementations differ.

Keep the current identifier when its rename changes the raw link. Record the
attested spelling, backing storage or definition, and the observed drift in
the subsystem's source layout. Uninitialized external definitions can move
when their MSVC COMMON symbols are renamed.

Recheck the current managed binding in `rebrew-functions.toml` before using a
recorded name or address.

## Source file names

Sources are consolidated into subsystem translation units under
`src/Develop/DieGildeAddOn/` and `src/Develop/Units/`. Follow the Gold and
AddOn layout and keep their translation-unit boundaries. Change a path when
later native evidence establishes it. Use earlier paths to document lineage.
Builds select sources through `rebrew build cmake-sources`, so filenames
carry no target suffix. Use a
reviewed `rebrew source rename --file` or follow `git mv` with
`rebrew source rehome --from OLD --to NEW`. Rebind affected stable type IDs
with `rebrew types bind`.
