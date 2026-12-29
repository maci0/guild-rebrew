# Naming conventions

Preserve attested spellings (incl. typos like `gm_ObjectsAvailble` and German nouns like `Objekt`). Use an address-bound symbol when it matches the source definition; keep diagnostic text verbatim even when it uses another name. Semantic roles and community labels do not establish original names. Mark inferred names.

## Module prefix system

Never invent a prefix (error/broadcast helpers stay unprefixed where unattested). `fio_` marks module file I/O (e.g., `amt_fio_LoadAemter`). Asset/config prefixes are not automatically function prefixes.

`cm_` commands, `gm_` game/entities, `lb_` lobby, `ahm_` alchemy, `gv_` graveyards, `sim_` simulation, `amt_` offices and AI method tools, `ls_` persistence, `plt_` plants, `anm_` ambient animals, `av_` avatars, `stt_` stat dumps, `ch_` characters, `ai_` AI, `he_` events, `cut_` cutscenes, `msg_` notifications, `ain_` instant AI, `aimp_` privilege dispatch, `aip_` privilege purchases, `rndm_` random events, `rndu_` their inventory helper, `rndv_` their dispatch, `lc_` locations, `rd_` roads and record readers, `gs_` court, `am_` method registry, `sv_` client state, `io_` I/O, `init_` startup, `main_` main loop, `ob_` objects, `m_` allocator, `err_` diagnostics, `vfs_` VFS, `srv_` server, `nt_` network, `bc_` broadcast discovery, `cfg_` registry, `ctr_` controls, `pf_` pathfinding, `tb_` timebase/multimedia timers, `d2_` UI, `d3_` renderer, `d3q_` quadtree, `txt_` text, `d3sm_` supermaps, `d3ps_` particles, `d3s_` shadows, `evt_` event scripts, `ecmd_` event commands, `hst_` script host, `msx_` MSX, `sfx_` SFX, `sb_`/`sbs_` sample banks, `d3snd_` D3 sound.

Prefix witnesses (Base = German v1.01 catalog; `A -> B` = Base unit to Gold unit). Confirm each role in Gold by calls, fields, or literals, and check renderer, client, and server bodies before sharing a name:

- `ain_`: Base `F3/f3_ai_instant.c` dice callbacks -> `ai/ai_entscheidungen.c`
- `am_`: `am_Open1` score/start/exec regs in base `f3_ai_method1.c` -> `ai/ai_methoden.c`
- `amt_`: Base `f3_ai_mtools.c` (candidate ring; distinguish 1-output selectors, multi-output collectors in `ai/ai_objekte.c`); base `f3_amt.c` (office requests, slot lookups -> `game/aemter.c`)
- `sim_`: Base `f3_sim.c` -> `game/sim.c` (disasters, tax, residence; keep `sim_GetDesasterInfo`, `sim_ExSimDesaster`)
- `msg_`: Base `f3_messages.c` (18 notifications, order/format IDs -> `windows/notify.c`)
- `aimp_`, `aip_`: Base `f3_ai_politician.c` -> `ai/ai_privilegien.c`
- `prv_`, `prvc_`, `prva_UniqueUnterschlagung`: Base `f3_privs.c` (eval, panel, 46 callbacks -> `game/privilegien.c`; Gold adds slots 46–57)
- `evt_`, `evt_Console`, `evt_Path`: `Units/script/script.c`: diagnostic `evt_LoadScript`; 4B `evt_Console` (`evt_Open` sets, `evt_Close` clears); 256B `evt_Path` (`evt_OpenScript` prepends, `evt_LoadScript` strips)
- `ecmd_`: `Units/script/commands_d3.c`: `ecmd_LoadScene`, base command catalog
- `hst_`: `game/hst_text.c`: `hst_ParseText_Fake_1st_Pass` (`hst_ParseCommandline_1st_Pass`)
- `msx_`: Base `Units/Msx/msx.c` (thread/play/fade, `msx_FindTrack`; range also covers 2 inferred helpers)
- `sb_`, `sbs_`, `sfx_`: Base `Units/sfx/{sb,sfx}.c` (`sbs:CreateSB`; match `sfx_` handle checks/args/callers to Miles imports)
- `d3snd_`, `d3sndw_`: Base `Units/d3_sound/d3sound.c`, alloc tags `d3snd_Init`, `d3sndw_Init`
- `tr_`: Base `Units/tracker/tracker.c`
- `d3a_`: Base `Units/d3/d3_anim.c` -> `d3_core.c` (keep `GetHermiteS`, `PrepareObjectAnim`, `MakeAnimCacheSpace`, `GetAnimRadius`)
- `d3q_`: Base `gilde.dbg` -> `Units/d3/d3_quad.c`
- `d3t_`: Base `Units/d3_tools/d3_tools.c` (keep `iHermite`, `HighlightColoredHelper`)
- `d3r_`, `vMat`: Base `d3_rotate.c`/`d3_math.c` (match coordinate spaces, matrix operations; `vMatInverse` transposes; `vMatInverseReal` = general inverse)
- `d3l_`, `d3sky_`, `d3l_AmbColor`, `d3l_ACosTable`: Base `d3_light.c`/`d3_sky.c` (per renderer: lighting updates, RGB reads, indexed attenuation, sky mesh fields, layer transitions; keep `calclight`, `CreateLightCacheHelper`, 4-float ambient, 1,024-entry falloff)
- `ts_`, `tssc_`: Base `Units/d3/ts_texture.c` (keep DD/T&L `ts_Create` signatures in renderer branches)
- `d3s_size_table`, `d3s_pal`: Base shadow thresholds (all 4 clients), 2-color palette (software renderer)
- `d3fl_`, `fltx_`: Base floor/LOD/water/tile cache -> `Units/d3/d3_floor.c` (match calls, run records; keep scalar `fltx_CreateTile`, MMX `fltx_MMXCreateTile`)
- `pf_`, `tb_`: Base `pathfind.c` (`pf_{FindPath,DoFindPath,EvalFlds,InvertPath}`; Gold adds forward search); `timebase.c`
- `cfg_`, `ctr_`, `ch_`, `bio_`, `bc_`, `err_`, `vfs_`: Base `config` (registry modes)/`controls` (key translation, queue stride, mouse state)/`character` (action allocator, dispatcher: call order, queue fields)/`basic_io` (stream argument widths; keep lowercase suffixes, T&L entries)/`broadcast` (socket roles)/`Error` (channel tables)/`vfs` (stream operations)
- `shp_`, `gfx_`, `d2_`: Base `Units/d2/shapes/` (bank offsets, call targets, renderer ownership; [blitters](handwritten-asm.md#gold-directdraw-rle-blitters)), `gfx.c` (Gold cites `Units/d2.v1/GFX.C` in `gfx_CreateSurface`), `d2.c` (paintbox, buttons, markup) -> `Units/d2.v1/d2.c`
- `ob_`, `obj_`: Base `f3_objekte.c` (match offer IDs, callbacks, forms; keep 66-row `gm_SpecialObjectOffers`, both `ob_PlayerInventory` bodies, `_ob_TalentObjekt`)
- `lc_`: Base `f3_locations{,2}.c` -> `windows/produktion.c` (match form IDs, calls, callback operands; keep both `lc_KircheTop5` bodies)
- `anm_`, `av_`, `plt_`, `rd_`: Base `f3_animals` (slot, species dispatch)/`f3_avatar` (save stream; 244B Gold stride); `f3_plant`/`f3_road` -> `auxillary/plant.c` (slot fields, path setup, site projection; `rd_AllBauplatzToSupermap` calls `rd_BauplatzToSupermap` per site)
- `stt_`, `ls_`, `cut_`, `cmb_`: Base `f3_stats` -> `cutscenes/debug_dump.c` (6 formatter calls, entity offsets); `loadsave.c` (stream fields, callers; keep `ls_memread`); `f3_cuts` -> `cutscenes/cutscene.c` (registry slot, role); `f3_combat` -> `game/cut_combat.c` (record fields, dispatch edges; keep Gold renderer bodies, shared server providers)
- `init_`, `lr_`, `opt_`, `mis_`, `gs_fio_`: `init/{scene,ini}.c` (startup calls, slot fields, allocation paths; keep edition bodies); `ai/hst_ruler.c` (entry limits, selector logic, effect commands; keep entry stride); `windows/options.c` (form paths, save/load calls, setters; separate DD/T&L screenshot); `ai/gm_mission.c` (condition slots, dialog paths, job records; both `mis_ChooseMissionLevel` bodies, wider Gold save IDs)
- `dd_`, `d3d_`, `can_mipmap`: Base `dd_vesa.c` (keep `mDDEnumCallback`); `d3_d3d.c` (COM calls, arguments; 1B `can_mipmap` mip-filter capability)
- `d3_`, `d3io_`, `bmp_`, `dl1quant`, `BFGet*`: `d3_io.c` (call order, directory writes, reference counts; keep `d3_AnimDir`, `CalculateObjectSize`, `CalculatePointNormals`); bitmap/octree (header checks, row writes, palette arguments; keep literal labels); `d3_io_binary.c` (match tag, behavior; keep `LoadBF`, `GetBFTagID`)
- `rndm_`, `rndu_`, `rndv_`: Base `f3_randomevents.c` (69-entry `rndv_ExFunc`; check event ID, callback, shared entries per edition)

## Function naming

Inferred names: `prefix_VerbNoun` (module style; English verbs, German nouns where binary uses them). `cm_Chk*` usually validates and `cm_Ex*` executes, but names prove no signature or return; recover them from native table slot, packet fields, and effects (preserve shared/edition-specific callbacks). For events, trace alloc/exec pointers from native registrations (`he_Open` calls numbered registrars in base order; match AP expiry/cost by stride/fields, event bar/construction by panel/mesh tokens).

Adopt earlier build spellings after matching behavior, calls, and native order (prefer attested Gold spelling; strip Watcom decoration; resolve Gold VA independently; keep catalog vs validated base VAs distinct):

- Keep `d2_ShowPlayerObjektCounts` (Gold debug window; broader special-object count than base `misc_ShowPotions` testing `ob_ObjectIsPotion`).
- Keep both decl slots: DD `d3_InitObjectDir` (base `d3_InitObjectDir_`) vs T&L `d3_SetObjectBasePath` (sharing alters EN DD HUD order and DE T&L cutscene size).
- Keep attested cases/spellings: `ch_Updatelowpoly`, `vfs_Init` (literal stays `vfs_init`), `d3q_Delete` (from `d3q_Delete_`, recursive free), `io_Text` (writes the active window; called by the modal, green, master boxes, alert wrapper), `io_sprintf` (formats a caller buffer), `txt_ParseRandomText`, `sv_HandleRotation` (mouse, camera transforms), `sv_HandleCursorAnis` (`tp_TUER`, `contact_gate_`; match `sv_` by call order, panel lookups; keep renderer-specific decls, Gold literals), main lifecycle names (callback order, resource paths, call targets), `htk_CheckForQJ`, `hlp_Gebaeude`, `hlp_Contact` (dispatch branches, save fields, form paths), `MASTER` (shared modal loop in `main/hud.c`; from base `MASTER_`, Gold callback registrations, the diagnostic), `sv_DrawSelFrame`, `sv_ShowStatusText` (DD; T&L separate), `main_ChooseProfession` (DE DD folds with lobby at `0x0058b880`), `snd_` (base `f3_sound.c`; match queue, ambience, speech, shop calls; shop callback keeps edition offsets), history callbacks by native slot and token (`hchk_` context checks, `hexc_` commands; e.g., `hchk_RndNPCEinwohner`, `hexc_Glaubenwechsel`), `io_Open`/`io_Close` (paired overlay mouse calls).
- Nonstandard D3: `CalcConvexHullGiftWrap`, `CreateClippingPlanes4Texture`, `mirror_func`, `enumcheck`, `DrawPolys_D3D`, `ClipPoly2ArbPlanes`, `d3_ElementalDraw`, `vMatConcenate`, `FSCalculatePointNormals`, `FSCalculateObjectSize`, `LoadTextureSoft` (DD palette loader; T&L separate), `wr_object`, `rd_floor`, `wr_floor`, `DeletePSystemHelper` (T&L) vs `d3_RefreshObjectEffects` (DD, original decl slot). Match object queries by lookup arguments, traversal callbacks.
- Keep unused `d3_object.h` decl slots: `d3_CreateSceneTexture` (T&L; removing changed 37 DE T&L bytes), `d3_SetTextureFormatAndReload` (DD; removing shifted DD code after council cutscene).
- Script callbacks: match registered token, return, and arg descriptors per edition; keep native tokens and shared bindings; token and C name may differ (e.g., `SetCameraToDummy` vs `emcd_SetCameraToDummy`).
- Use CRT headers for library routines; a private helper's identity proves neither game ownership nor archive provider.

## Variable naming

- Preserve attested globals exactly (`lpGebaeudePROT`, `lpObjekteINST`, `gm_ObjektNr2MinimalHersteller`, `cm_LastSyncCount`, `BFtextable`, `BFmattable`, `BFfacetable`, `BFmeshtable`, `BFobjtable`, `bgftable`, `rndv_ExFunc`).
- Match earlier globals via operands/owning storage, keeping Gold layout/extent:
  - `pf_TTCstTable` (Gold: 5->6 rows, 1 cost changed); `pf_UpCstTable`/`pf_DwnCstTable` (6 floats each).
  - `d3q_marker_root` (3 alloc sites); `rstart` (3 camera-space floor-origin stores); `shadow_supermap` (destroy-and-clear sequence; 4B ptr in `d3_supermap.c`).
  - `nt_Conn` (24B; connection setup) and `nt_CommandTraffic` (106×4 dwords; clear/count routines) in `net.c`; `lc_Bauklasse` (1,200B; building ID lookup) and `lc_OeffnungsZeiten` (152B; category lookup) in `produktion.c`.
  - `he_State` and `message_filter_Storage` (Gold backing allocations; qualify offset-0 fields like `he_State.he_ActionSlots` in atlas; base `he_Handlung`/`he_RealTimeHandlung`/`he_RoundEvent`/`he_GfxInfo`/`he_ApEvent` = lineage; keep `he_ApEvents` separate).
- Gold spellings kept for placement constraints: `d3_PrefixObjectCount` (4B in `produktion.c`, base `bauplatz_cnt`; DD links place it 16B below native, unresolved), `d2_IconTable` (32 ptrs, base `d2_FadeStock` reorders 5 COMMONs/client), `err_LogPath` (260B, base `err_Path`, [source-layout.md](source-layout.md)).
- Conventions: inferred globals `<module>_CamelCase`; heap tables `lp<GermanNoun>{PROT,INST}` where supported; typed ptrs `tp_`; file statics `s_`; packet/struct fields German `snake_case`; compiler literals have no C identifier, only metadata rows `str_<content>`, `flt_<value>`, `dbl_<value>`.
- Keep unresolved address/span names until evidence supports name, backing, owner; add no new `g_` convention. Local names are inferred (preserve compiler-sensitive ones until measured).

## Struct and constant naming

- Inferred structs: `UPPER_CASE`; unknown fields keep offset/unknown labels (access width/stride proves no complete type/allocation).
- Enums/constants: `prefix_UPPER_SNAKE` (`cmdt_ALLOC_SPIELER`, `ob_MARKTSTAND`); preserve exceptions (`GM_WINTER`).

## Rename safely

Use `rebrew source rename` (qualify ambiguous spellings with `MODULE.0xVA`): preview scope/providers/callers/anchors, apply with digest, verify affected targets (earns no byte verdict).

- Update paired `#define`/`#undef` guards, cast-wrapper macro names/targets together.
- [Sync the atlas](../AGENTS.md#commits); refresh prior refs before reusing a spelling; qualify edition-divergent body refs. Renderer-specific defs may share an attested name when native callers prove the same role.
- Keep identifiers whose renaming shifts raw link (e.g., COMMON hash reorder); record attested spelling, backing storage, and drift in `source-layout.md`. Recheck `rebrew-functions.toml` before citing a name/VA.

## Source file names

Consolidated subsystem TUs live under `src/Develop/{DieGildeAddOn,Units}/` following Gold/AddOn layout and TU boundaries (earlier paths = lineage; native evidence settles path changes). Filenames carry no target suffix (`rebrew build cmake-sources`). Use `rebrew source rename --file` or `git mv` + `rebrew source rehome --from OLD --to NEW`, then rebind types.
