# Global fade slots

Generated from [`data/characters/ch-fade-slots.json`](../../data/characters/ch-fade-slots.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character update pass (ch_Update)](ch-update-frame.md)

ch_FadeSlots holds 16 fades that run outside the action queue. ch_StartFade claims the first free slot, ch_UpdateFades steps every used slot at the end of ch_Update and frees it when alpha reaches 0 or 255.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-fade-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Global fade slots](../../svg/characters/ch-fade-slots.svg)

```mermaid
stateDiagram-v2
    state "Slot free" as s0
    state "Slot fading" as s1
    [*] --> s0
    s0 --> s0: start [!slot_available]
    s0 --> s1: start
    s1 --> s0: update [progress ≥ 100]
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot free | `obj = 0` | initial | The slot holds no fade and can be claimed. |  |
| Slot fading | `obj set` | normal | The slot drives the transparency of one model toward visible or hidden. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot free | start | `!slot_available` | Slot free | The request is dropped silently. |  |  | `ch_StartFade.c:34` |
| 1 | Slot free | start |  | Slot fading | Start time is ch_UpdateTime - 1 and alpha starts at 0xff. | `visible = 1`<br>`fading_flag = 1` | `ch_SetVisible` `d3_ChangeObjectTransparency` | `ch_StartFade.c:37` |
| 2 | Slot fading | update | `progress >= 100` | Slot free | The fade reached its end, the model is fully shown or hidden and the slot is released. | `fading_flag = 0`<br>`visible = fade_in` | `d3_ChangeObjectTransparency` `ch_SetVisible` | `ch_UpdateFades.c:79` |
| 3 | Slot fading | update |  | Slot fading | One fade step: the model's transparency moves toward the target. |  | `d3_ChangeObjectTransparency` | `ch_UpdateFades.c:69` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ch_StartFade() | Game code starts a fade of a model outside any character's action queue. |
| `update` | ch_UpdateFades() | The end of the per frame character update steps all running slot fades. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_available` | input | bool | 1 |  | One of the 16 slots has a null character pointer. |
| `fade_in` | input | bool | 1 |  | Direction byte of the slot. |
| `progress` | input | int | 0 | 0..100 | (ch_UpdateTime - start) * 2 in percent. |
| `visible` | output | bool | 0 |  | Argument of the last ch_SetVisible call. |
| `fading_flag` | output | bool | 0 |  | Character flag 0x40. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_StartFade` | C source | RELOC | GOLDTL `0x00402950` | [`ch_StartFade.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartFade.c) |
| `ch_UpdateFades` | C source | RELOC | GOLDTL `0x004027b0` | [`ch_UpdateFades.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateFades.c) |

## Notes

- ch_StartFade exists as a separate function only in GOLDTL (0x00402950).
- The intermediate alpha of an attached model is written with the main model's material pointer (ch_UpdateFades.c:74); the final reset uses the attached model's own pointer (ch_UpdateFades.c:86).
- Unlike the fade action, the slots do not touch the low poly model.
