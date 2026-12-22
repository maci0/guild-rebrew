# Held object attachment

Generated from [`data/characters/ch-held-object-attachment.json`](../../data/characters/ch-held-object-attachment.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

Keeps body attachment slot 2 of an entity's character in line with its equipped combat gear. The attachment model is ob_<OBJECT NAME> in upper case. +0x64 of the character holds the attached scene object (right hand), and the name stored at the start of that object is compared with the wanted name.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-held-object-attachment)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Held object attachment](../../svg/characters/ch-held-object-attachment.svg)

```mermaid
stateDiagram-v2
    state "Nothing attached" as s0
    state "Gear model attached" as s1
    [*] --> s0
    s0 --> s1: sync [has_char && gear != 0]
    s0 --> s0: sync
    s1 --> s1: sync [has_char && gear != 0 && same]
    s1 --> s1: sync [has_char && gear != 0]
    s1 --> s0: sync [has_char && gear == 0]
    s1 --> s1: sync
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing attached | `+0x64 = 0` | initial | The person's model carries no gear model. |  |
| Gear model attached | `+0x64 set` | normal | The person's model carries the model of the equipped gear. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nothing attached | sync | `has_char && gear != 0` | Gear model attached | The person equipped gear, so its model is attached to the body. | `swapped = 0` | `ch_SetBodyAttachment` | `ch_UpdateHeldObjectAttachment.c:34` |
| 1 | Nothing attached | sync |  | Nothing attached | The person has no model or no gear, so nothing is attached. |  |  | `ch_UpdateHeldObjectAttachment.c:37` |
| 2 | Gear model attached | sync | `has_char && gear != 0 && same` | Gear model attached | The equipped gear is already the one shown. | `swapped = 0` |  | `ch_UpdateHeldObjectAttachment.c:29` |
| 3 | Gear model attached | sync | `has_char && gear != 0` | Gear model attached | The person equipped different gear, so the shown model is replaced. | `swapped = 1` | `ch_SetBodyAttachment` | `ch_UpdateHeldObjectAttachment.c:32` |
| 4 | Gear model attached | sync | `has_char && gear == 0` | Nothing attached | The person no longer has gear equipped, so the shown model is removed. | `swapped = 0` | `ch_SetBodyAttachment` | `ch_UpdateHeldObjectAttachment.c:38` |
| 5 | Gear model attached | sync |  | Gear model attached | The person has no model, so the attachment is left alone. |  |  | `ch_UpdateHeldObjectAttachment.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `sync` | ch_UpdateHeldObjectAttachment() | Game code brings the visible weapon or gear of a person in line with what the person has equipped. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_char` | input | bool | 1 |  | Entity has a character (+0x184). |
| `gear` | input | int | 0 |  | Object kind of the equipped combat gear, 0 for none. |
| `same` | input | bool | 0 |  | The current attachment name equals the gear's name. |
| `swapped` | output | bool | 0 |  | The old attachment was removed before the new one was set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateHeldObjectAttachment` | C source | RELOC | GOLDTL `0x004ce9e0` | [`ch_UpdateHeldObjectAttachment.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateHeldObjectAttachment.c) |

## Notes

- The object name comes from lpObjektePROT, record size 0x41, name at +1. _strupr converts that table entry to upper case in place.
- When d3_CreateSceneModelObject fails, ch_SetBodyAttachment leaves +0x64 null (ch_SetBodyAttachment.c:33), so the transitions to attached then end in the empty state; that failure is not modelled.
