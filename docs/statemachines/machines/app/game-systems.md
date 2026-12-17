# All systems of the game

Generated from [`data/app/game-systems.json`](../../data/app/game-systems.json). Do not edit.

[Atlas](../../README.md) / [app](README.md)

Map of the whole client: the frame loop in the middle and the subsystems it calls. Open a subsystem to see its machines. The server runs in its own thread and has its own machine.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-systems)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 0 (Process) | 20 | 38 |  |

![All systems of the game](../../svg/app/game-systems.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop" as s0
    state "Client program overview" as s1
    state "User interface overview" as s2
    state "Command system overview" as s3
    state "Game rules overview" as s4
    state "World records overview" as s5
    state "Actions overview" as s6
    state "Computer players overview" as s7
    state "Characters overview" as s8
    state "Offices and court overview" as s9
    state "Event scripts overview" as s10
    state "Cutscenes overview" as s11
    state "Crafts overview" as s12
    state "Plants overview" as s13
    state "Sound and music overview" as s14
    state "3D engine overview" as s15
    state "Saving and loading overview" as s16
    state "Multiplayer lobby overview" as s17
    state "Network overview" as s18
    state "Runtime services overview" as s19
    [*] --> s0
    s0 --> s1: to-app-overview
    s1 --> s0: done
    s0 --> s2: to-ui-overview
    s2 --> s0: done
    s0 --> s3: to-commands-overview
    s3 --> s0: done
    s0 --> s4: to-game-rules-overview
    s4 --> s0: done
    s0 --> s5: to-game-core-overview
    s5 --> s0: done
    s0 --> s6: to-actions-overview
    s6 --> s0: done
    s0 --> s7: to-ai-overview
    s7 --> s0: done
    s0 --> s8: to-characters-overview
    s8 --> s0: done
    s0 --> s9: to-offices-overview
    s9 --> s0: done
    s0 --> s10: to-events-overview
    s10 --> s0: done
    s0 --> s11: to-cutscenes-overview
    s11 --> s0: done
    s0 --> s12: to-crafts-overview
    s12 --> s0: done
    s0 --> s13: to-plants-overview
    s13 --> s0: done
    s0 --> s14: to-audio-overview
    s14 --> s0: done
    s0 --> s15: to-engine3d-overview
    s15 --> s0: done
    s0 --> s16: to-loadsave-overview
    s16 --> s0: done
    s0 --> s17: to-lobby-overview
    s17 --> s0: done
    s0 --> s18: to-network-overview
    s18 --> s0: done
    s0 --> s19: to-runtime-overview
    s19 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop |  | initial | The client runs its frame loop. Each frame passes through the systems around it. |  |
| Client program overview |  | normal | The client process outside the game rules: start and end of the program, one frame, window messages, input, text formatting and interior scene loading. | [Client program overview](app-overview.md) |
| User interface overview |  | normal | Everything the player sees and clicks: the town and building views, room menus, dialogs, books, the tutorial, the widgets and the drawing code below them. | [User interface overview](../ui/ui-overview.md) |
| Command system overview |  | normal | Every change to the game world travels as a command packet. The map shows the client pipeline, the server queue and the table that routes a packet to its handler. | [Command system overview](../commands/commands-overview.md) |
| Game rules overview |  | normal | The rules that move the world: rounds and time, people and dynasties, buildings and the market, crimes and privileges, fights, tavern games and missions. | [Game rules overview](../game-rules/game-rules-overview.md) |
| World records overview |  | normal | The records the whole game is built on: the world tables, buildings (Gebaeude), objects (Objekte), characters, the market availability and the game clock. | [World records overview](../game-core/game-core-overview.md) |
| Actions overview |  | normal | An action (Handlung) is an order or event that takes time: a raid, a courtship, a fire, a birth. The map shows the request check, the life of an action record and the two countdown tables next to it. | [Actions (Handlungen) overview](../actions/actions-overview.md) |
| Computer players overview |  | normal | How computer controlled characters and workshop masters decide what to do: turn scheduling, drives, the choice of a method, production and trade planning, law proposals and the moves in the tavern games. | [Computer players overview](../ai/ai-overview.md) |
| Characters overview |  | normal | What a person in the 3D world does: the update pass, the action queue, movement, flags, held objects and creation, together with the scene records and paths they use. | [Characters overview](../characters/characters-overview.md) |
| Offices and court overview |  | normal | City offices, council offices and title offices: applying, electing, dismissing and using the privileges of an office, and the crime records and trials that belong to the court. | [Offices and court overview](../offices/offices-overview.md) |
| Event scripts overview |  | normal | The script engine that plays scripted scenes such as shop greetings, and the scripts the game starts through it. | [Event scripts overview](../events/events-overview.md) |
| Cutscenes overview |  | normal | Scripted scenes that take over the screen: fights, court, council, duels and the test scene. | [Cutscenes overview](../cutscenes/cutscenes-overview.md) |
| Crafts overview |  | normal | Special crafts and places: the laboratory of the alchemist, the graveyard, planting plots and the helpers that live in the same source files. | [Crafts overview](../crafts/crafts-overview.md) |
| Plants overview |  | normal | Plants in the gardens of buildings, from the seed to the harvest. | [Plants overview](../plants/plants-overview.md) |
| Sound and music overview |  | normal | Music tracks, the music scheduler, the master fade, the sample voices and the start and stop of the Miles Sound System. | [Sound and music overview](../audio/audio-overview.md) |
| 3D engine overview |  | normal | The 3D engine as the game uses it: frame rendering, scene objects, terrain and sky, effects, camera, sound positions, loading and the display device. | [3D engine overview](../engine3d/engine3d-overview.md) |
| Saving and loading overview |  | normal | Savegames on disk and the transfer of a world between the players of a network game. | [Saving and loading overview](../loadsave/loadsave-overview.md) |
| Multiplayer lobby overview |  | normal | The time between joining a network session and the start of the game: lobby requests, player states, chat and the ready protocol. | [Multiplayer lobby overview](../lobby/lobby-overview.md) |
| Network overview |  | normal | Connections between client and server, the search for servers on the local network and the buffer that moves the savegame. | [Network overview](../network/network-overview.md) |
| Runtime services overview |  | normal | Services below the game: start and stop of the engine runtime, the virtual file system, text and sound compilation, display setup and drawing helpers. | [Runtime services overview](../runtime/runtime-overview.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop | to-app-overview |  | Client program overview | The program starts, or the next frame is due. |  |  |  |
| 1 | Client program overview | done |  | Frame loop | Client program overview has finished its step and control returns to the caller. |  |  |  |
| 2 | Frame loop | to-ui-overview |  | User interface overview | The player looks at or clicks something. |  |  |  |
| 3 | User interface overview | done |  | Frame loop | User interface overview has finished its step and control returns to the caller. |  |  |  |
| 4 | Frame loop | to-commands-overview |  | Command system overview | A change of the world is ordered. |  |  |  |
| 5 | Command system overview | done |  | Frame loop | Command system overview has finished its step and control returns to the caller. |  |  |  |
| 6 | Frame loop | to-game-rules-overview |  | Game rules overview | Time passes or an order has to follow a rule. |  |  |  |
| 7 | Game rules overview | done |  | Frame loop | Game rules overview has finished its step and control returns to the caller. |  |  |  |
| 8 | Frame loop | to-game-core-overview |  | World records overview | A record of the world is created, read or changed. |  |  |  |
| 9 | World records overview | done |  | Frame loop | World records overview has finished its step and control returns to the caller. |  |  |  |
| 10 | Frame loop | to-actions-overview |  | Actions overview | An order or event takes time to carry out. |  |  |  |
| 11 | Actions overview | done |  | Frame loop | Actions overview has finished its step and control returns to the caller. |  |  |  |
| 12 | Frame loop | to-ai-overview |  | Computer players overview | A computer controlled character is due. |  |  |  |
| 13 | Computer players overview | done |  | Frame loop | Computer players overview has finished its step and control returns to the caller. |  |  |  |
| 14 | Frame loop | to-characters-overview |  | Characters overview | People move in the 3D world. |  |  |  |
| 15 | Characters overview | done |  | Frame loop | Characters overview has finished its step and control returns to the caller. |  |  |  |
| 16 | Frame loop | to-offices-overview |  | Offices and court overview | An office, a vote or a trial is involved. |  |  |  |
| 17 | Offices and court overview | done |  | Frame loop | Offices and court overview has finished its step and control returns to the caller. |  |  |  |
| 18 | Frame loop | to-events-overview |  | Event scripts overview | A scripted scene plays. |  |  |  |
| 19 | Event scripts overview | done |  | Frame loop | Event scripts overview has finished its step and control returns to the caller. |  |  |  |
| 20 | Frame loop | to-cutscenes-overview |  | Cutscenes overview | A fight or another full screen scene starts. |  |  |  |
| 21 | Cutscenes overview | done |  | Frame loop | Cutscenes overview has finished its step and control returns to the caller. |  |  |  |
| 22 | Frame loop | to-crafts-overview |  | Crafts overview | A special workshop or place is used. |  |  |  |
| 23 | Crafts overview | done |  | Frame loop | Crafts overview has finished its step and control returns to the caller. |  |  |  |
| 24 | Frame loop | to-plants-overview |  | Plants overview | A garden grows or is worked. |  |  |  |
| 25 | Plants overview | done |  | Frame loop | Plants overview has finished its step and control returns to the caller. |  |  |  |
| 26 | Frame loop | to-audio-overview |  | Sound and music overview | A sound or music is wanted. |  |  |  |
| 27 | Sound and music overview | done |  | Frame loop | Sound and music overview has finished its step and control returns to the caller. |  |  |  |
| 28 | Frame loop | to-engine3d-overview |  | 3D engine overview | The scene has to be drawn. |  |  |  |
| 29 | 3D engine overview | done |  | Frame loop | 3D engine overview has finished its step and control returns to the caller. |  |  |  |
| 30 | Frame loop | to-loadsave-overview |  | Saving and loading overview | A world is saved or loaded. |  |  |  |
| 31 | Saving and loading overview | done |  | Frame loop | Saving and loading overview has finished its step and control returns to the caller. |  |  |  |
| 32 | Frame loop | to-lobby-overview |  | Multiplayer lobby overview | Players gather for a network game. |  |  |  |
| 33 | Multiplayer lobby overview | done |  | Frame loop | Multiplayer lobby overview has finished its step and control returns to the caller. |  |  |  |
| 34 | Frame loop | to-network-overview |  | Network overview | Data goes to or comes from another computer. |  |  |  |
| 35 | Network overview | done |  | Frame loop | Network overview has finished its step and control returns to the caller. |  |  |  |
| 36 | Frame loop | to-runtime-overview |  | Runtime services overview | A part of the program needs a base service. |  |  |  |
| 37 | Runtime services overview | done |  | Frame loop | Runtime services overview has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-app-overview` | Client program overview | The program starts, or the next frame is due: Client program overview. |
| `to-ui-overview` | User interface overview | The player looks at or clicks something: User interface overview. |
| `to-commands-overview` | Command system overview | A change of the world is ordered: Command system overview. |
| `to-game-rules-overview` | Game rules overview | Time passes or an order has to follow a rule: Game rules overview. |
| `to-game-core-overview` | World records overview | A record of the world is created, read or changed: World records overview. |
| `to-actions-overview` | Actions overview | An order or event takes time to carry out: Actions (Handlungen) overview. |
| `to-ai-overview` | Computer players overview | A computer controlled character is due: Computer players overview. |
| `to-characters-overview` | Characters overview | People move in the 3D world: Characters overview. |
| `to-offices-overview` | Offices and court overview | An office, a vote or a trial is involved: Offices and court overview. |
| `to-events-overview` | Event scripts overview | A scripted scene plays: Event scripts overview. |
| `to-cutscenes-overview` | Cutscenes overview | A fight or another full screen scene starts: Cutscenes overview. |
| `to-crafts-overview` | Crafts overview | A special workshop or place is used: Crafts overview. |
| `to-plants-overview` | Plants overview | A garden grows or is worked: Plants overview. |
| `to-audio-overview` | Sound and music overview | A sound or music is wanted: Sound and music overview. |
| `to-engine3d-overview` | 3D engine overview | The scene has to be drawn: 3D engine overview. |
| `to-loadsave-overview` | Saving and loading overview | A world is saved or loaded: Saving and loading overview. |
| `to-lobby-overview` | Multiplayer lobby overview | Players gather for a network game: Multiplayer lobby overview. |
| `to-network-overview` | Network overview | Data goes to or comes from another computer: Network overview. |
| `to-runtime-overview` | Runtime services overview | A part of the program needs a base service: Runtime services overview. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `WinMain` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00544c50` | [`WinMain.c`](../../../../src/Develop/DieGildeAddOn/game/WinMain.c) |
| `d2_UpdateActionPopupFocus` | C source | RELOC | GOLDTL `0x00545aa0` | [`d2_UpdateActionPopupFocus.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateActionPopupFocus.c) |
| `cm_StepCommandQueue` | C source | RELOC | GOLDTL `0x00535960` | [`cm_StepCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_StepCommandQueue.c) |
| `gm_UpdateAmbientAnimals` | C source | RELOC | GOLDTL `0x004bbd70` | [`gm_UpdateAmbientAnimals.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAnimals.c) |
| `gm_AddTime` | C source | EXACT | GOLDTL `0x00500bb0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `he_CreateEventFromRequest` | C source | RELOC | GOLDTL `0x00545fe0` | [`he_CreateEventFromRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_CreateEventFromRequest.c) |
| `ai_MeisterTrade` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ob_HandleBepflanzung` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c5310` | [`ob_HandleBepflanzung.c`](../../../../src/Develop/DieGildeAddOn/game/ob_HandleBepflanzung.c) |
| `gs_RemoveStraftat` | C source | RELOC | GOLDTL `0x004f5940` | [`gs_RemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/game/gs_RemoveStraftat.c) |
| `evt_AllocScriptEngineBuffers` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00429920` | [`evt_AllocScriptEngineBuffers.c`](../../../../src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c) |
| `cut_RunAuction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e33a0` | [`cut_RunAuction.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunAuction.c) |
| `ahm_ExAllocAlchemist` | C source | NEAR_MATCHING | SERVER `0x1000bdf0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `plt_SetPlantMapSlot` | C source | RELOC | GOLDTL `0x004bcda0` | [`plt_SetPlantMapSlot.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_SetPlantMapSlot.c) |
| `msx_StopOutdoorTrackOnSeason` | C source | RELOC | GOLDTL `0x004c2860` | [`msx_StopOutdoorTrackOnSeason.c`](../../../../src/Develop/Units/Msx/msx_StopOutdoorTrackOnSeason.c) |
| `d3_BeginScenePass` | C source | RELOC | GOLDTL `0x00437160` | [`d3_BeginScenePass.c`](../../../../src/Develop/Units/d3/d3_BeginScenePass.c) |
| `ls_LoadNetworkGame` | C source | RELOC | GOLDTL `0x00514a20` | [`ls_LoadNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkGame.c) |
| `lb_ExPlayerRecordBroadcast` | C source | RELOC | GOLD `0x004f6f10` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `nt_ConnectTcp` | C source | RELOC | GOLDTL `0x00420db0` | [`nt_ConnectTcp.c`](../../../../src/Develop/Units/net/nt_ConnectTcp.c) |
| `dd_BeginLines` | C source | RELOC | GOLDTL `0x0041b5b0` | [`dd_BeginLines.c`](../../../../src/Develop/Units/dd_vesa/dd_BeginLines.c) |

## Sub-machines

- [3D engine overview](../engine3d/engine3d-overview.md): The 3D engine as the game uses it: frame rendering, scene objects, terrain and sky, effects, camera, sound positions, loading and the display device.
- [Actions (Handlungen) overview](../actions/actions-overview.md): An action (Handlung) is an order or event that takes time: a raid, a courtship, a fire, a birth. The map shows the request check, the life of an action record and the two countdown tables next to it. Each kind of action is a child of the action record lifecycle.
- [Characters overview](../characters/characters-overview.md): What a person in the 3D world does: the update pass, the action queue, movement, flags, held objects and creation, together with the scene records and paths they use.
- [Client program overview](app-overview.md): The client process outside the game rules: start and end of the program, one frame, window messages, input, text formatting and interior scene loading.
- [Command system overview](../commands/commands-overview.md): Every change to the game world travels as a command packet. The map shows the client pipeline, the server queue and the table that routes a packet to its handler.
- [Computer players overview](../ai/ai-overview.md): How computer controlled characters and workshop masters decide what to do: turn scheduling, drives, the choice of a method, production and trade planning, law proposals and the moves in the tavern games.
- [Crafts overview](../crafts/crafts-overview.md): Special crafts and places: the laboratory of the alchemist, the graveyard, planting plots and the helpers that live in the same source files.
- [Cutscenes overview](../cutscenes/cutscenes-overview.md): Scripted scenes that take over the screen: fights, court, council, duels and the test scene.
- [Event scripts overview](../events/events-overview.md): The script engine that plays scripted scenes such as shop greetings, and the scripts the game starts through it.
- [Game rules overview](../game-rules/game-rules-overview.md): The rules that move the world: rounds and time, people and dynasties, buildings and the market, crimes and privileges, fights, tavern games and missions.
- [Multiplayer lobby overview](../lobby/lobby-overview.md): The time between joining a network session and the start of the game: lobby requests, player states, chat and the ready protocol.
- [Network overview](../network/network-overview.md): Connections between client and server, the search for servers on the local network and the buffer that moves the savegame.
- [Offices and court overview](../offices/offices-overview.md): City offices, council offices and title offices: applying, electing, dismissing and using the privileges of an office, and the crime records and trials that belong to the court.
- [Plants overview](../plants/plants-overview.md): Plants in the gardens of buildings, from the seed to the harvest.
- [Runtime services overview](../runtime/runtime-overview.md): Services below the game: start and stop of the engine runtime, the virtual file system, text and sound compilation, display setup and drawing helpers.
- [Saving and loading overview](../loadsave/loadsave-overview.md): Savegames on disk and the transfer of a world between the players of a network game.
- [Sound and music overview](../audio/audio-overview.md): Music tracks, the music scheduler, the master fade, the sample voices and the start and stop of the Miles Sound System.
- [User interface overview](../ui/ui-overview.md): Everything the player sees and clicks: the town and building views, room menus, dialogs, books, the tutorial, the widgets and the drawing code below them.
- [World records overview](../game-core/game-core-overview.md): The records the whole game is built on: the world tables, buildings (Gebaeude), objects (Objekte), characters, the market availability and the game clock.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
