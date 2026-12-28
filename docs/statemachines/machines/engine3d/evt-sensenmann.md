# Sensenmann (grim reaper) event

Generated from [`data/engine3d/evt-sensenmann.json`](../../data/engine3d/evt-sensenmann.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Effects and battle objects](map-engine3d-effects.md)

The Sensenmann (grim reaper) event sends a reaper figure through the town while the track 'Der Seuchenzug' (the plague procession) plays. He moves to a building, is turned to face the next target building, then moves on, until his visit count is used up and he heads back to his start place. Any harm he does is not in this file.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/evt-sensenmann)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 11 | `HE_ACTION_RECORD.action_state` |

Reviewed: a second reader compared every transition with the code.

![Sensenmann (grim reaper) event](../../svg/engine3d/evt-sensenmann.svg)

```mermaid
stateDiagram-v2
    state "Walking to the target" as s0
    state "Turning to the next target" as s1
    state "Ending" as s2
    state "Removed" as s3
    state "any state" as any_state
    [*] --> s0
    s2 --> s3: run
    any_state --> s3: run [!has_obj && !spawn_ok]
    s0 --> s0: run [move == 1]
    s0 --> s1: run [move == 2 && visits == 0 && cam_ok]
    s0 --> s1: run [move == 2 && visits ＞ 0 && target_found && cam_…]
    s0 --> s2: run [move == 2 && visits ＞ 0 && target_found]
    s0 --> s2: run [move == 2 && visits == 0]
    s0 --> s2: run [move == 2]
    s0 --> s2: run
    s1 --> s0: run [aim_ok]
    s1 --> s2: run
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Walking to the target | `0` | initial | The reaper moves toward the current target building, re-run every 2 game minutes. |  |
| Turning to the next target | `2` | normal | The reaper arrived, the next target is set and he turns toward it. The event waits 15 game minutes, then aims him at the new target. |  |
| Ending | `-1` | normal | The event is over (also entered with -2 from outside). The next run removes the figure. |  |
| Removed |  | final | The figure is destroyed, the normal music is restored and the action record is freed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Ending | run |  | Removed | Cleanup run: the reaper disappears and the plague music stops. |  | `d3_DestroyObject` `msx_RestoreMusicIfAllowed` `he_FreeAction` | `he_RunSensenmann:12` |
| 1 | any state | run | `!has_obj && !spawn_ok` | Removed | The figure does not exist yet and cannot be created, so the event is dropped. |  | `he_SpawnSensenmann` `he_FreeAction` `msx_RestoreMusicIfAllowed` | `he_RunSensenmann:23` |
| 2 | Walking to the target | run | `move == 1` | Walking to the target | He has not arrived yet; check again in 2 game minutes. | `delay = 2` | `he_StepSensenmannMove` | `he_RunSensenmann:42` |
| 3 | Walking to the target | run | `move == 2 && visits == 0 && cam_ok` | Turning to the next target | All visits are done: the stored start place (+0xac) becomes the last target, so he walks back out. | `visits = -1`<br>`delay = 15` | `he_PlaceSensenmannCamera` | `he_RunSensenmann:53` |
| 4 | Walking to the target | run | `move == 2 && visits > 0 && target_found && cam_ok` | Turning to the next target | A next building was found by scanning up to 256 building slots in steps of +0xbc for one that is placed and whose category is in the mask 0x807c4110 or is 32. Which building kinds those categories are was not looked up. | `visits -= 1`<br>`delay = 15` | `he_PlaceSensenmannCamera` | `he_RunSensenmann:94` |
| 5 | Walking to the target | run | `move == 2 && visits > 0 && target_found` | Ending | A target was chosen but the reaper or the target building has no loaded model, so he cannot be turned toward it; the event ends. | `visits -= 1`<br>`delay = 2` |  | `he_RunSensenmann:98` |
| 6 | Walking to the target | run | `move == 2 && visits == 0` | Ending | On the way out the reaper or his start place has no loaded model, so he cannot be turned toward it; the event ends. | `delay = 2` |  | `he_RunSensenmann:58` |
| 7 | Walking to the target | run | `move == 2` | Ending | After the walk out (visit count below 0), or with no suitable building left, the event ends. |  |  | `he_RunSensenmann:61` |
| 8 | Walking to the target | run |  | Ending | The walk failed, so the event ends. | `delay = 2` |  | `he_RunSensenmann:102` |
| 9 | Turning to the next target | run | `aim_ok` | Walking to the target | He is turned toward the new target and starts walking. | `delay = 2` | `he_AimSensenmann` | `he_RunSensenmann:107` |
| 10 | Turning to the next target | run |  | Ending | He cannot be aimed at the target (a model is missing): a plague catastrophe message (text 0x20cd or 0x20ce, sound KATASTROPHE_PEST_HS_18 or _19, chosen by gm_RandomMod(2)) is posted to every entity of type 6, and the event ends. | `delay = 2` | `he_BroadcastReaperEvent` | `he_RunSensenmann:110` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | he_RunSensenmann(e) | The event scheduler runs the reaper's action record when its next run time is reached. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_obj` | input | bool | 1 |  | The action record's scene object (+0xc8) exists. |
| `spawn_ok` | input | bool | 1 |  | he_SpawnSensenmann created the figure. |
| `move` | input | int | 1 | 0 = failed, 1 = still walking, 2 = arrived | Result of he_StepSensenmannMove. |
| `target_found` | input | bool | 1 |  | The building scan found a next target. |
| `cam_ok` | input | bool | 1 |  | he_PlaceSensenmannCamera succeeded: the reaper and the target building both have a loaded model, and the reaper was set turning toward the target (d3_AnimateObjectTransform on the reaper object). Despite the name it moves no camera. |
| `aim_ok` | input | bool | 1 |  | he_AimSensenmann succeeded: both models are loaded, the reaper's heading toward the target and his start position for the next walk were stored in the record. |
| `visits` | internal | int | 3 | -1..16 | Remaining building visits (+0xc0). |
| `delay` | output | int | 0 |  | Game minutes added (gm_AddTime minutes argument) to the next run time. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSensenmann` | C source | EXACT | GOLDTL `0x00558e80` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Notes

- Every run first makes sure the music 'cd2\DerSeuchenzug.mp3' plays (he_SensenmannMusicActive) and stamps the record's next run time (+0x52) with the current game time before adding the delay.
- The initial visit count and the code that sets action_state to -2 are outside this file; the simulator starts with 3 visits.
- he_RunSensenmann:61,86 both end the event without a delay; they are one transition here.
- Same code in GOLD (0x00550db0), GOLDTL (0x00558e80) and GOLDDETL (0x0053f1e0), all RELOC.
