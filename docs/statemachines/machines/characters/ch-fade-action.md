# Fade action (kind 56)

Generated from [`data/characters/ch-fade-action.json`](../../data/characters/ch-fade-action.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 56. It fades a character and its attached and low poly models in or out over 50 update ticks. A character that is not in the rendered scene and sector is switched at once. A fade in next to another character is postponed by a wait action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-fade-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Fade action (kind 56)](../../svg/characters/ch-fade-action.svg)

```mermaid
stateDiagram-v2
    state "New entry (call counter 0)" as s0
    state "Fading" as s1
    state "Postponed by a wait action" as s2
    state "Entry removed" as s3
    [*] --> s0
    s0 --> s3: tick [!has_model]
    s0 --> s3: tick [!rendered && !detached]
    s0 --> s3: tick [!rendered]
    s0 --> s1: tick
    s1 --> s2: tick [fade_in && progress ＜ 10 && crowd_near]
    s1 --> s3: tick [progress ≥ 100]
    s1 --> s1: tick
    s2 --> s1: wait-done
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New entry (call counter 0) | `zustand 0` | initial | The fade action was queued and has not started. |  |
| Fading | `flag 0x40` | normal | The character and the models attached to it become more or less transparent each tick. |  |
| Postponed by a wait action |  | normal | The fade in is postponed because another character stands at the same place. | [Wait action (kind 59)](ch-wait-action.md) |
| Entry removed |  | final | The fade is complete or was skipped and the action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New entry (call counter 0) | tick | `!has_model` | Entry removed | The character has no model to fade, so the action is dropped. |  | `ch_RemoveQueueEntry` | `ch_UpdateFade.c:54` |
| 1 | New entry (call counter 0) | tick | `!rendered && !detached` | Entry removed | The character is not on screen and still belongs to the scene, so it is hidden at once without a fade. | `visible = 0` | `ch_SetVisible` `ch_RemoveQueueEntry` | `ch_UpdateFade.c:59` |
| 2 | New entry (call counter 0) | tick | `!rendered` | Entry removed | The character is not on screen, so it is shown or hidden at once without a fade. | `visible = fade_in` | `ch_SetVisible` `ch_RemoveQueueEntry` | `ch_UpdateFade.c:62` |
| 3 | New entry (call counter 0) | tick |  | Fading | Start time is ch_UpdateTime - 1. Flag 0x4000 is cleared. The first alpha step follows in the same call. | `visible = 1`<br>`fading_flag = 1` | `ch_SetVisible` `d3_ChangeObjectTransparency` | `ch_UpdateFade.c:67` |
| 4 | Fading | tick | `fade_in && progress < 10 && crowd_near` | Postponed by a wait action | The start time is reset, the found character gets flag 0x4000 and a wait action (kind 0x3b, 0x4b ticks) is inserted in front of this entry. |  | `ch_FindNearbyCharacters` `ch_InsertAction` | `ch_UpdateFade.c:92` |
| 5 | Fading | tick | `progress >= 100` | Entry removed | Alpha is reset to 0xff on all three models before the final visibility is set. | `fading_flag = 0`<br>`visible = fade_in` | `d3_ChangeObjectTransparency` `ch_SetVisible` `ch_RemoveQueueEntry` | `ch_UpdateFade.c:108` |
| 6 | Fading | tick |  | Fading | One fade step: the transparency moves toward the target. |  | `d3_ChangeObjectTransparency` | `ch_UpdateFade.c:100` |
| 7 | Postponed by a wait action | wait-done |  | Fading | The place is free again and the fade in starts. |  |  | `ch_UpdateWait.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_UpdateFade() | The per frame run of this action while it is the head of the character's queue. |
| `wait-done` | inserted wait removed | The short wait that postponed the fade has run out and was removed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_model` | input | bool | 1 |  | The character's node has model data (+0x1cc). |
| `rendered` | input | bool | 1 |  | Character scene id and sector (+0x2c, +0x30) equal ch_RenderSceneId and ch_RenderSectorId. |
| `detached` | input | bool | 0 |  | Scene id (+0x2c) is -1. |
| `fade_in` | input | bool | 1 |  | Entry parameter +0x30: 1 fades in, 0 fades out. |
| `progress` | input | int | 0 | 0..100 | Elapsed part of the fade in percent: (ch_UpdateTime - start) * 2. |
| `crowd_near` | input | bool | 0 |  | The character is in the active scene, its flag 0x4000 is clear and ch_FindNearbyCharacters finds another character within 30 units. Only read during the first tenth of a fade in. |
| `visible` | output | bool | 0 |  | Argument of the last ch_SetVisible call. |
| `fading_flag` | output | bool | 0 |  | Character flag 0x40. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateFade` | C source | RELOC | GOLDTL `0x0040ba30` | [`ch_UpdateFade.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateFade.c) |

## Notes

- Alpha is progress for a fade in and 1 - progress for a fade out, clamped to 0..1 and scaled to 255.
- The end test is alpha == 0 or alpha == 255, so a fade in whose computed alpha is exactly 0 would also end and hide the character (ch_UpdateFade.c:119). The start offset of one tick avoids that on the first call.
