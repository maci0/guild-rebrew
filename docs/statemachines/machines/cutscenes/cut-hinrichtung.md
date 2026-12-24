# Execution (Hinrichtung)

Generated from [`data/cutscenes/cut-hinrichtung.json`](../../data/cutscenes/cut-hinrichtung.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Shows the public execution of a condemned person on the Richtplatz (place of execution). One of five methods and one of three kinds of weather are used.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-hinrichtung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Execution (Hinrichtung)](../../svg/cutscenes/cut-hinrichtung.svg)

```mermaid
stateDiagram-v2
    state "Awaiting the day" as s0
    state "Place of execution" as s1
    state "Execution" as s2
    state "End of the scene" as s3
    state "Over" as s4
    [*] --> s0
    s0 --> s4: start [exists == 0]
    s0 --> s1: start
    s1 --> s2: step [is_host]
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Awaiting the day |  | initial | The condemned person sits in prison. |  |
| Place of execution |  | normal | The condemned person and three other people take their places. |  |
| Execution |  | normal | The sentence is carried out. |  |
| End of the scene |  | normal | The screen turns black and the stage is cleared. |  |
| Over |  | final | The town returns. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Awaiting the day | start | `exists == 0` | Over | The condemned person died before the day came. |  |  | `cut_PlayHinrichtung.c:58` |
| 1 | Awaiting the day | start |  | Place of execution | The crowd gathers. In one of three cases it rains. |  | `cut_StartSceneCutscene` `evt_StartGfxScript` `d3_CreateSceneRain` | `cut_PlayHinrichtung.c:66` |
| 2 | Place of execution | step | `is_host` | Execution | The host takes all health from the condemned person and the method is shown. | `alive = 0`<br>`wait_ms = method == 0 ? 14000 : method == 3 ? 15000 : method == 4 ? 10000 : 12000` | `gm_ApplyEntityHealthDelta` `evt_StartGfxScript` | `cut_PlayHinrichtung.c:113` |
| 3 | Place of execution | step |  | Execution | Other machines only show the scene. | `wait_ms = method == 0 ? 14000 : method == 3 ? 15000 : method == 4 ? 10000 : 12000` | `evt_StartGfxScript` | `cut_PlayHinrichtung.c:115` |
| 4 | Execution | step |  | End of the scene | The player has seen enough. |  | `cut_FadeToBlack` | `cut_PlayHinrichtung.c:131` |
| 5 | End of the scene | step |  | Over | Music and weather return to normal. |  | `cut_CleanupCutscene` `msx_RestoreMusicIfAllowed` | `cut_PlayHinrichtung.c:138` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Execution day | The planned time has come. |
| `step` | Continue | The current part of the scene has finished playing and the code moves on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `exists` | input | bool | 1 |  | The condemned person still exists. |
| `weather` | input | int | 0 | 0 = one of four fair skies, 1 = rain, 2 = one of three other skies | Weather, chosen at random. |
| `method` | input | int | 0 | 0 = beheading, 1 = gallows, 2 = gallows, 3 = script hinrichtung-shaufen, not identified, 4 = cannon | Method, chosen when the sentence was passed. |
| `is_host` | input | bool | 1 |  | This machine hosts the event and changes the health. |
| `alive` | output | bool | 1 |  | The condemned person is alive. |
| `wait_ms` | output | int | 0 | 0..20000 | Length of the execution scene in milliseconds. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_PlayHinrichtung` | C source | RELOC | GOLDTL `0x004e1b00` | [`cut_PlayHinrichtung.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PlayHinrichtung.c) |

## Notes

- The order of the actors comes from the trial code, which puts the Catholic and the Protestant judge (gm_RichterKatholisch, gm_RichterEvangelisch) at places two and three. Their parts in this scene are inferred from the script arguments.
- Rain is created only for weather 1 but removed for weather 1 and 2 (line 132).
