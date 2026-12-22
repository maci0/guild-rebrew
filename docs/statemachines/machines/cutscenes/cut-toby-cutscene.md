# Toby test cutscene

Generated from [`data/cutscenes/cut-toby-cutscene.json`](../../data/cutscenes/cut-toby-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Cutscene type 0. Loads the scene cutscene_toby.ed3, runs two turn rounds with a per-player step that does nothing, waits 5 ticks and cleans up. No code path creates a type 0 entry, so it is a leftover developer test scene.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-toby-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Toby test cutscene](../../svg/cutscenes/cut-toby-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Load scene" as s0
    state "Turn round 1" as s1
    state "Turn round 2" as s2
    state "Wait 5 ticks" as s3
    state "Cleaned up" as s4
    [*] --> s0
    s0 --> s1: advance
    s1 --> s2: advance
    s2 --> s3: advance
    s3 --> s4: advance
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Load scene |  | initial | The 3D scene cutscene_toby.ed3 is loaded as the active cutscene scene. |  |
| Turn round 1 |  | normal | Every participant gets one turn; the registered step does nothing. | [Turn round of a cutscene](cut-combat-turn-round.md) |
| Turn round 2 |  | normal | A second identical turn round. | [Turn round of a cutscene](cut-combat-turn-round.md) |
| Wait 5 ticks |  | normal | A short pause before the scene closes. |  |
| Cleaned up |  | final | The cutscene scene is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Load scene | advance |  | Turn round 1 | Scene is ready, the first round starts. |  | `cut_StartSceneCutscene` `cut_RunTurnRound` | `cut_RunTobyCutscene.c:11` |
| 1 | Turn round 1 | advance |  | Turn round 2 | First round finished. | `rounds_done = 1` | `cut_RunTurnRound` | `cut_RunTobyCutscene.c:12` |
| 2 | Turn round 2 | advance |  | Wait 5 ticks | Second round finished. | `rounds_done = 2` | `cut_WaitTicks` | `cut_RunTobyCutscene.c:13` |
| 3 | Wait 5 ticks | advance |  | Cleaned up | Pause is over, the scene is released. |  | `cut_CleanupCutscene` | `cut_RunTobyCutscene.c:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | next phase | The blocking call of the current phase returns. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `rounds_done` | output | int | 0 | 0..2 | Number of turn rounds finished (0 to 2). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunTobyCutscene` | C source | RELOC | GOLDTL `0x004e1920` | [`cut_RunTobyCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunTobyCutscene.c) |
| `cut_NoopTobyCutsceneStep` | C source | EXACT | GOLDTL `0x004e1950` | [`cut_NoopTobyCutsceneStep.c`](../../../../src/Develop/DieGildeAddOn/game/cut_NoopTobyCutsceneStep.c) |

## Notes

- The registration in he_consolidated.c:60 passes cut_NoopTobyCutsceneStep (a single ret) as the human step and no AI step, no event handler and no check callback.
- The scene is not reachable in GOLDTL. Cutscene entries are created only from packets sent through cm_EnqueueStagedPacket (0x004c5980; cm_RequestCreateCutscene 0x004c59b0 has no caller). All 21 call sites were read and every one sets a nonzero type at +8: 1 (main_RunGameLoop), 2 (he_RunAction0x2c), 3 (raids, attacks, patrols, d2_BroadcastCutscene0xa2), 4 (duel, debug hotkey 0x00535f02), 5 (executions, Prozess punishment), 6 (courtship 0x0054d5ed, debug hotkey 0x00536416), 7 (births), 8 (character death), 0xa (Pacht), and 4 to 0xa from d2_RunTheatreCutscenePicker. Type 0 could only come back from a savegame entry. Who Toby is cannot be read from the code: the only trace is the scene file name cutscene_toby.ed3.
