# Runtime services overview

Generated from [`data/runtime/runtime-overview.json`](../../data/runtime/runtime-overview.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md)

Services below the game: start and stop of the engine runtime, the virtual file system, text and sound compilation, display setup and drawing helpers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 15 | 28 |  |

![Runtime services overview](../../svg/runtime/runtime-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Services ready" as s0
    state "2D line batch" as s1
    state "Debug hotkey dispatch" as s2
    state "Engine runtime bring-up and teardown" as s3
    state "Floor tile water build" as s4
    state "GOLD Direct3D device list callback" as s5
    state "GOLD primary surface lock with restore" as s6
    state "Game text compile at start" as s7
    state "Game window and display device setup" as s8
    state "Network save game load" as s9
    state "Particle emitter mode bits" as s10
    state "Sound sample bank compile" as s11
    state "Text bank slot" as s12
    state "Water sound slot tables" as s13
    state "Workshop production share update" as s14
    [*] --> s0
    s0 --> s1: to-runtime-dd-line-batch
    s1 --> s0: done
    s0 --> s2: to-runtime-d2-debug-hotkey-dispatch
    s2 --> s0: done
    s0 --> s3: to-runtime-engine-lifecycle
    s3 --> s0: done
    s0 --> s4: to-runtime-d3-floor-water-prepare
    s4 --> s0: done
    s0 --> s5: to-runtime-dd-device-enum
    s5 --> s0: done
    s0 --> s6: to-runtime-dd-surface-lock-retry
    s6 --> s0: done
    s0 --> s7: to-runtime-txt-compile
    s7 --> s0: done
    s0 --> s8: to-runtime-display-setup
    s8 --> s0: done
    s0 --> s9: to-runtime-ls-net-save-load
    s9 --> s0: done
    s0 --> s10: to-runtime-emitter-mode-flags
    s10 --> s0: done
    s0 --> s11: to-runtime-sbs-compile
    s11 --> s0: done
    s0 --> s12: to-runtime-txt-text-bank-slot
    s12 --> s0: done
    s0 --> s13: to-runtime-d3sndw-tables
    s13 --> s0: done
    s0 --> s14: to-runtime-hp-prod-share-normalize
    s14 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Services ready |  | initial | The base services wait for a call. |  |
| 2D line batch |  | normal | dd_BeginLines, dd_Line and dd_EndLines draw screen space lines in one batch. Begin locks the line vertex buffer, each line adds two vertices, and End unlocks the buffer and draws all lines as a line list. | [2D line batch](runtime-dd-line-batch.md) |
| Debug hotkey dispatch |  | normal | Developer cheat keys of the client. | [Debug hotkey dispatch](runtime-d2-debug-hotkey-dispatch.md) |
| Engine runtime bring-up and teardown |  | normal | Order in which the client starts and stops its base services: error handler, tracked allocator, error context stack, virtual file system and the multimedia timer. main_InitRuntime walks the start order in one call, main_ShutdownClientSubsystems walks the stop order in one call. | [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) |
| Floor tile water build |  | normal | PrepareFloorWater builds the water layer of one terrain tile. | [Floor tile water build](runtime-d3-floor-water-prepare.md) |
| GOLD Direct3D device list callback |  | normal | GOLD edition only. dd_EnumDevicesCallback is called once per Direct3D device. | [GOLD Direct3D device list callback](runtime-dd-device-enum.md) |
| GOLD primary surface lock with restore |  | normal | GOLD edition only. dd_LockPrimarySurface locks a DirectDraw surface for direct pixel access. | [GOLD primary surface lock with restore](runtime-dd-surface-lock-retry.md) |
| Game text compile at start |  | normal | txt_OpenText reads the text definition file of the selected language, follows its #include lines to the text source files, parses every text entry and its label, packs all strings into one text bank, writes the bank as a .res file and, on request, a C header with the text ids. | [Game text compile at start](runtime-txt-compile.md) |
| Game window and display device setup |  | normal | main_CreateGameWindowAndDevice brings the game window to its final size, creates the Direct3D device for the configured resolution, starts the 3D engine, hides the cursor, sets up the mouse and opens the 2D interface layer. | [Game window and display device setup](runtime-display-setup.md) |
| Network save game load |  | normal | ls_WaitAndLoadNetSave is the client side of joining a multiplayer game. It waits until the save game sent by the host has arrived completely in cm_LoadBuf, opens that buffer as a memory stream and reads the game state block by block in a fixed order. | [Network save game load](runtime-ls-net-save-load.md) |
| Particle emitter mode bits |  | normal | Four script commands write the mode bits of an emitter object: a 5 bit texture mode, two unnamed flags, the is-trigger bit and the trigger-once bit, plus a scale. | [Particle emitter mode bits (script commands)](runtime-emitter-mode-flags.md) |
| Sound sample bank compile |  | normal | sbs_Compile turns the loaded sample bank description into one memory block that the sound code plays from. | [Sound sample bank compile](runtime-sbs-compile.md) |
| Text bank slot |  | normal | txt_TextBanks holds 128 slots of 0x74 bytes, one per compiled text file (.res): the bank name, the first and last text id at +0x60 and +0x64 and the string buffer at +0x68. | [Text bank slot](runtime-txt-text-bank-slot.md) |
| Water sound slot tables |  | normal | d3sndw_Init allocates three tables with one entry per sound slot: a sine table over one full turn (d3snd_ProbeSinTable), a table of water ids (d3sndw_SlotWaterIds) and a table of slot states (d3sndw_SlotStates). d3sndw_Shutdown frees them. d3snd_UpdateAmbientSources uses them to look for water in a circle around the camera and play its ambient sound. | [Water sound slot tables](runtime-d3sndw-tables.md) |
| Workshop production share update |  | normal | hp_UpdateProdSetting keeps the production plan of a building valid. A plan holds up to seven goods, each with a share in percent. | [Workshop production share update](runtime-hp-prod-share-normalize.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Services ready | to-runtime-dd-line-batch |  | 2D line batch | Lines are drawn on the screen. |  |  |  |
| 1 | 2D line batch | done |  | Services ready | 2D line batch has finished its step and control returns to the caller. |  |  |  |
| 2 | Services ready | to-runtime-d2-debug-hotkey-dispatch |  | Debug hotkey dispatch | A developer key is pressed in debug mode 2. |  |  |  |
| 3 | Debug hotkey dispatch | done |  | Services ready | Debug hotkey dispatch has finished its step and control returns to the caller. |  |  |  |
| 4 | Services ready | to-runtime-engine-lifecycle |  | Engine runtime bring-up and teardown | The program starts or ends. |  |  |  |
| 5 | Engine runtime bring-up and teardown | done |  | Services ready | Engine runtime bring-up and teardown has finished its step and control returns to the caller. |  |  |  |
| 6 | Services ready | to-runtime-d3-floor-water-prepare |  | Floor tile water build | A terrain tile with water is prepared. |  |  |  |
| 7 | Floor tile water build | done |  | Services ready | Floor tile water build has finished its step and control returns to the caller. |  |  |  |
| 8 | Services ready | to-runtime-dd-device-enum |  | GOLD Direct3D device list callback | DirectDraw reports a Direct3D device. |  |  |  |
| 9 | GOLD Direct3D device list callback | done |  | Services ready | GOLD Direct3D device list callback has finished its step and control returns to the caller. |  |  |  |
| 10 | Services ready | to-runtime-dd-surface-lock-retry |  | GOLD primary surface lock with restore | Pixels of a surface are read or written. |  |  |  |
| 11 | GOLD primary surface lock with restore | done |  | Services ready | GOLD primary surface lock with restore has finished its step and control returns to the caller. |  |  |  |
| 12 | Services ready | to-runtime-txt-compile |  | Game text compile at start | The game texts are loaded at start. |  |  |  |
| 13 | Game text compile at start | done |  | Services ready | Game text compile at start has finished its step and control returns to the caller. |  |  |  |
| 14 | Services ready | to-runtime-display-setup |  | Game window and display device setup | The window and the display device are set up. |  |  |  |
| 15 | Game window and display device setup | done |  | Services ready | Game window and display device setup has finished its step and control returns to the caller. |  |  |  |
| 16 | Services ready | to-runtime-ls-net-save-load |  | Network save game load | A client waits for the savegame of the host. |  |  |  |
| 17 | Network save game load | done |  | Services ready | Network save game load has finished its step and control returns to the caller. |  |  |  |
| 18 | Services ready | to-runtime-emitter-mode-flags |  | Particle emitter mode bits | A script sets a mode of a particle emitter. |  |  |  |
| 19 | Particle emitter mode bits | done |  | Services ready | Particle emitter mode bits has finished its step and control returns to the caller. |  |  |  |
| 20 | Services ready | to-runtime-sbs-compile |  | Sound sample bank compile | A sound bank is loaded. |  |  |  |
| 21 | Sound sample bank compile | done |  | Services ready | Sound sample bank compile has finished its step and control returns to the caller. |  |  |  |
| 22 | Services ready | to-runtime-txt-text-bank-slot |  | Text bank slot | A compiled text file is loaded or released. |  |  |  |
| 23 | Text bank slot | done |  | Services ready | Text bank slot has finished its step and control returns to the caller. |  |  |  |
| 24 | Services ready | to-runtime-d3sndw-tables |  | Water sound slot tables | The water sounds are set up. |  |  |  |
| 25 | Water sound slot tables | done |  | Services ready | Water sound slot tables has finished its step and control returns to the caller. |  |  |  |
| 26 | Services ready | to-runtime-hp-prod-share-normalize |  | Workshop production share update | The goods or shares of a workshop change. |  |  |  |
| 27 | Workshop production share update | done |  | Services ready | Workshop production share update has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-runtime-dd-line-batch` | 2D line batch | Lines are drawn on the screen: 2D line batch. |
| `to-runtime-d2-debug-hotkey-dispatch` | Debug hotkey dispatch | A developer key is pressed in debug mode 2: Debug hotkey dispatch. |
| `to-runtime-engine-lifecycle` | Engine runtime bring-up and teardown | The program starts or ends: Engine runtime bring-up and teardown. |
| `to-runtime-d3-floor-water-prepare` | Floor tile water build | A terrain tile with water is prepared: Floor tile water build. |
| `to-runtime-dd-device-enum` | GOLD Direct3D device list callback | DirectDraw reports a Direct3D device: GOLD Direct3D device list callback. |
| `to-runtime-dd-surface-lock-retry` | GOLD primary surface lock with restore | Pixels of a surface are read or written: GOLD primary surface lock with restore. |
| `to-runtime-txt-compile` | Game text compile at start | The game texts are loaded at start: Game text compile at start. |
| `to-runtime-display-setup` | Game window and display device setup | The window and the display device are set up: Game window and display device setup. |
| `to-runtime-ls-net-save-load` | Network save game load | A client waits for the savegame of the host: Network save game load. |
| `to-runtime-emitter-mode-flags` | Particle emitter mode bits | A script sets a mode of a particle emitter: Particle emitter mode bits (script commands). |
| `to-runtime-sbs-compile` | Sound sample bank compile | A sound bank is loaded: Sound sample bank compile. |
| `to-runtime-txt-text-bank-slot` | Text bank slot | A compiled text file is loaded or released: Text bank slot. |
| `to-runtime-d3sndw-tables` | Water sound slot tables | The water sounds are set up: Water sound slot tables. |
| `to-runtime-hp-prod-share-normalize` | Workshop production share update | The goods or shares of a workshop change: Workshop production share update. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_BeginLines` | C source | RELOC | GOLDTL `0x0041b5b0` | [`dd_BeginLines.c`](../../../../src/Develop/Units/dd_vesa/dd_BeginLines.c) |
| `d2_DispatchDebugHotkey` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00535ec0` | [`d2_DispatchDebugHotkey.c`](../../../../src/Develop/Units/m_alloc/d2_DispatchDebugHotkey.c) |
| `main_InitRuntime` | C source | RELOC | GOLDTL `0x00538710` | [`main_InitRuntime.c`](../../../../src/Develop/Units/m_alloc/main_InitRuntime.c) |
| `PrepareFloorWater` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0043db70` | [`PrepareFloorWater.c`](../../../../src/Develop/Units/m_alloc/PrepareFloorWater.c) |
| `dd_EnumDevicesCallback` | native disassembly | STUB | GOLD `0x0041c460` | [`dd_Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/dd_Dd_vesa.c) |
| `dd_LockPrimarySurface` | C source | RELOC | GOLD `0x0041ddb0` | [`dd_Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/dd_Dd_vesa.c) |
| `txt_OpenText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0042bf20` | [`txt_OpenText.c`](../../../../src/Develop/Units/vfs/txt_OpenText.c) |
| `main_CreateGameWindowAndDevice` | C source | RELOC | GOLDTL `0x00538850` | [`main_CreateGameWindowAndDevice.c`](../../../../src/Develop/Units/m_alloc/main_CreateGameWindowAndDevice.c) |
| `ls_WaitAndLoadNetSave` | C source | RELOC | GOLDTL `0x00525b40` | [`ls_WaitAndLoadNetSave.c`](../../../../src/Develop/Units/vfs/ls_WaitAndLoadNetSave.c) |
| `SetEmitterFlags` | C source | RELOC | GOLDTL `0x004104e0` | [`SetEmitterFlags.c`](../../../../src/Develop/Units/m_alloc/SetEmitterFlags.c) |
| `sbs_Compile` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004248a0` | [`sbs_Compile.c`](../../../../src/Develop/Units/m_alloc/sbs_Compile.c) |
| `txt_loadTextFile` | C source | RELOC | GOLDTL `0x0042d880` | [`txt_loadTextFile.c`](../../../../src/Develop/Units/vfs/txt_loadTextFile.c) |
| `d3sndw_Init` | C source | RELOC | GOLDTL `0x00419480` | [`d3sndw_Init.c`](../../../../src/Develop/Units/m_alloc/d3sndw_Init.c) |
| `hp_UpdateProdSetting` | C source | RELOC | GOLDTL `0x005b1980` | [`hp_UpdateProdSetting.c`](../../../../src/Develop/Units/m_alloc/hp_UpdateProdSetting.c) |

## Sub-machines

- [2D line batch](runtime-dd-line-batch.md): dd_BeginLines, dd_Line and dd_EndLines draw screen space lines in one batch. Begin locks the line vertex buffer, each line adds two vertices, and End unlocks the buffer and draws all lines as a line list. The vertex counter is -1 outside of a batch, and calls in the wrong order report a message.
- [Debug hotkey dispatch](runtime-d2-debug-hotkey-dispatch.md): Developer cheat keys of the client. While the cached debug mode is 2, gm_DispatchDebugMode calls d2_DispatchDebugHotkey, which switches on the last keyboard scancode and runs one of 14 test actions on the local player, the selected person or the selected building. The file sits under Units/m_alloc by address, it is game UI code.
- [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md): Order in which the client starts and stops its base services: error handler, tracked allocator, error context stack, virtual file system and the multimedia timer. main_InitRuntime walks the start order in one call, main_ShutdownClientSubsystems walks the stop order in one call.
- [Floor tile water build](runtime-d3-floor-water-prepare.md): PrepareFloorWater builds the water layer of one terrain tile. It finds the tile's texture slot named WASSER (water), derives a water mask and a water height map from the tile, groups connected water cells into regions with their own animated texture, and builds the per cell strip and triangle tables that the renderer draws. A tile without water releases everything from an earlier build. The file sits under Units/m_alloc by address, it is 3D terrain code.
- [Game text compile at start](runtime-txt-compile.md): txt_OpenText reads the text definition file of the selected language, follows its #include lines to the text source files, parses every text entry and its label, packs all strings into one text bank, writes the bank as a .res file and, on request, a C header with the text ids. The engine start calls it once (main_OpenEngine.c:259). A fatal failure ends the function with 0, in most cases after a message box; some text errors only show a box and parsing goes on.
- [Game window and display device setup](runtime-display-setup.md): main_CreateGameWindowAndDevice brings the game window to its final size, creates the Direct3D device for the configured resolution, starts the 3D engine, hides the cursor, sets up the mouse and opens the 2D interface layer. Each stage that fails ends the function with 0, and a failed device creation also tears down the allocator and the error handler.
- [GOLD Direct3D device list callback](runtime-dd-device-enum.md): GOLD edition only. dd_EnumDevicesCallback is called once per Direct3D device. It keeps a device when it can render at the wanted colour depth, is not a mono (ramp) device and has triangle capabilities, copies its GUID, description, name and capability block into the next free entry of dd_Devices, and stops the enumeration after eight entries.
- [GOLD primary surface lock with restore](runtime-dd-surface-lock-retry.md): GOLD edition only. dd_LockPrimarySurface locks a DirectDraw surface for direct pixel access. When DirectDraw answers that the surface memory was lost (0x887601c2, which happens after the player switches away from the full screen game), the surface is restored and the lock is tried again.
- [Network save game load](runtime-ls-net-save-load.md): ls_WaitAndLoadNetSave is the client side of joining a multiplayer game. It waits until the save game sent by the host has arrived completely in cm_LoadBuf, opens that buffer as a memory stream and reads the game state block by block in a fixed order. Any block that fails ends the load. The file sits under Units/vfs by address, it is save game code.
- [Particle emitter mode bits (script commands)](runtime-emitter-mode-flags.md): Four script commands write the mode bits of an emitter object: a 5 bit texture mode, two unnamed flags, the is-trigger bit and the trigger-once bit, plus a scale. Each command first checks that its handle is a live allocator block and logs a script error otherwise. The files sit under Units/m_alloc by address, they are script command handlers.
- [Sound sample bank compile](runtime-sbs-compile.md): sbs_Compile turns the loaded sample bank description into one memory block that the sound code plays from. It drops the previous bank, measures all sample files, allocates the block, writes a directory with one entry per single sample and per sample set and loads every sample file into the block. The file sits under Units/m_alloc by address, it is sound code.
- [Text bank slot](runtime-txt-text-bank-slot.md): txt_TextBanks holds 128 slots of 0x74 bytes, one per compiled text file (.res): the bank name, the first and last text id at +0x60 and +0x64 and the string buffer at +0x68. Loading a bank fills its text ids in txt_TextRecords, txt_EntryVariantKinds and txt_TextEntries. History banks are released at engine start and reloaded on demand by name; all banks are freed at shutdown.
- [Water sound slot tables](runtime-d3sndw-tables.md): d3sndw_Init allocates three tables with one entry per sound slot: a sine table over one full turn (d3snd_ProbeSinTable), a table of water ids (d3sndw_SlotWaterIds) and a table of slot states (d3sndw_SlotStates). d3sndw_Shutdown frees them. d3snd_UpdateAmbientSources uses them to look for water in a circle around the camera and play its ambient sound. The files sit under Units/m_alloc by address.
- [Workshop production share update](runtime-hp-prod-share-normalize.md): hp_UpdateProdSetting keeps the production plan of a building valid. A plan holds up to seven goods, each with a share in percent. The function adds goods the building can make that are missing from the plan and then shifts the shares one percent at a time until they add up to 100. The file sits under Units/m_alloc by address, it is production planning code.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
