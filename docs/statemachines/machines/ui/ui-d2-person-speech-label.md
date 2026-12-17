# Speech label above a person

Generated from [`data/ui/ui-d2-person-speech-label.json`](../../data/ui/ui-d2-person-speech-label.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [What a clicked person says](ui-d2-person-speech-click.md)

One of 64 labels that show a spoken line above a character for 0x12c game ticks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-person-speech-label)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 8 | `d2_HoverTooltipEntries[i].o` |

Reviewed: a second reader compared every transition with the code.

![Speech label above a person](../../svg/ui/ui-d2-person-speech-label.svg)

```mermaid
stateDiagram-v2
    state "Label free" as s0
    state "Line shown" as s1
    [*] --> s0
    s0 --> s0: say [!in_scene]
    s0 --> s1: say [!same_person]
    s1 --> s1: say [same_person]
    s1 --> s1: say [all_used && in_scene]
    s1 --> s0: frame [expired]
    s1 --> s1: frame [on_screen]
    s1 --> s1: frame
    s1 --> s0: person-gone
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Label free |  | initial | Nobody is speaking through this label. |  |
| Line shown |  | normal | The line stands above the character and follows it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Label free | say | `!in_scene` | Label free | The person is not in the shown scene, so the line is dropped. |  |  | `d2_SetHoverTooltip.c:32` |
| 1 | Label free | say | `!same_person` | Line shown | The person's line appears above their head. |  |  | `d2_SetHoverTooltip.c:59` |
| 2 | Line shown | say | `same_person` | Line shown | The person is still speaking. Further clicks do not change the line. |  |  | `d2_SetHoverTooltip.c:36` |
| 3 | Line shown | say | `all_used && in_scene` | Line shown | Every label is in use, so an older line makes room for the new one. |  |  | `d2_SetHoverTooltip.c:51` |
| 4 | Line shown | frame | `expired` | Label free | The line has been up long enough and disappears. |  |  | `0x00532670` |
| 5 | Line shown | frame | `on_screen` | Line shown | The line is drawn above the character. |  | `d3_GetObjectScreenRect` `d2_DrawWordWrappedText` | `0x00532729` |
| 6 | Line shown | frame |  | Line shown | The character is out of view, so nothing is drawn while the time keeps running. |  |  | `0x005326b4` |
| 7 | Line shown | person-gone |  | Label free | The character left the scene and takes the line along. |  | `d2_ClearHoverTooltipSlot` | `d2_SetHoverTooltip.c:63` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `say` | d2_SetHoverTooltip(person, text id, text) | A clicked person says something. |
| `frame` | d2_RenderHoverTooltips() | One rendered frame. |
| `person-gone` | callback at character +0x228 | The character object is removed from the scene. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_scene` | input | bool | 1 |  | The speaker is in the scene that is shown now. |
| `same_person` | input | bool | 0 |  | This label already belongs to the person who speaks. |
| `on_screen` | input | bool | 1 |  | The speaker, or what they ride or sit in, is visible in the shown scene. |
| `expired` | input | bool | 0 |  | The line has been up for more than 0x12c game ticks. |
| `all_used` | input | bool | 0 |  | All 64 labels are taken and this one, set in an earlier tick, was picked for reuse. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_SetHoverTooltip` | C source | RELOC | GOLDTL `0x00531c40` | [`d2_SetHoverTooltip.c`](../../../../src/Develop/Units/d2.v1/d2_SetHoverTooltip.c) |
| `d2_RenderHoverTooltips` | native disassembly | NEAR_MATCHING | GOLDTL `0x00532650` | [`d2_RenderHoverTooltips.c`](../../../../src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c) |
| `d2_ClearHoverTooltipSlot` | C source | RELOC | GOLDTL `0x00531c00` | [`d2_ClearHoverTooltipSlot.c`](../../../../src/Develop/Units/d2.v1/d2_ClearHoverTooltipSlot.c) |

## Notes

- When all labels are in use the last one whose time stamp lies before the current tick is reused, not the oldest.
- d2_RenderHoverTooltips is SIZE_MISMATCH; all of GOLDTL 0x00532650 was read and agrees with the C.
- If every label was set in the current tick, the new line is dropped (line 55).
