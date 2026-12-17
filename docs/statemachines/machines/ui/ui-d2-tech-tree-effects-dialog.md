# Building upgrade effects dialog

Generated from [`data/ui/ui-d2-tech-tree-effects-dialog.json`](../../data/ui/ui-d2-tech-tree-effects-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Dialog techtree\auswirkungen (effects). It lists every effect class a building has upgrades for, each with a gauge of the current and possible level, and refreshes the gauges every frame. Clicking a label opens a text box that explains the effect.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tech-tree-effects-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

![Building upgrade effects dialog](../../svg/ui/ui-d2-tech-tree-effects-dialog.svg)

```mermaid
stateDiagram-v2
    state "Dialog closed" as s0
    state "Effects list shown" as s1
    state "Explanation box" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s0: frame [building_gone]
    s1 --> s1: frame
    s1 --> s2: label-click
    s2 --> s1: message-closed
    s1 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog closed |  | initial | The effects list is not on screen. |  |
| Effects list shown |  | normal | One row per effect class 1 to 0x24 that the building has components for. Class 3 uses a gauge range of 6, class 0x24 a range of 4, others their component sum. |  |
| Explanation box |  | normal | The dialog is hidden and a modal message box shows the effect's title and description (text ids class * 2 + 0xf98 and 0xf99). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog closed | open |  | Effects list shown | The form is loaded, the rows are spread evenly over the window height and the button action is reset. |  | `d2_LoadForm` `gm_SumBuildingComponentValues` `d2_AddWindowValueGauge` | `0x005c3903` |
| 1 | Effects list shown | frame | `building_gone` | Dialog closed | The building was removed or its owner record is flagged, so the dialog closes by itself. |  | `d2_DestroyForm` | `0x005c3b28` |
| 2 | Effects list shown | frame |  | Effects list shown | Each gauge is set to the building's current effect value and the value reachable with upgrades. |  | `gm_GetBuildingTechEffect` `d2_SetElementValue` | `0x005c3c99` |
| 3 | Effects list shown | label-click |  | Explanation box | The dialog is hidden and the explanation for the clicked effect is shown. |  | `d2_SetGroupVisibility` `d2_ShowModalMessageBox` | `0x005c3bc4` |
| 4 | Explanation box | message-closed |  | Effects list shown | The effects list becomes visible again. |  | `d2_SetGroupVisibility` | `0x005c3bc4` |
| 5 | Effects list shown | close |  | Dialog closed | The dialog closes on the player's request. |  | `d2_DestroyForm` | `0x005c3b61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ShowTechTreeEffects(building, owner) | The player asks for the effects of a building's upgrades. |
| `frame` | frame | One pass of the dialog loop. |
| `label-click` | click on an effect label | The player clicks the name of an effect class. |
| `message-closed` | message box closed | The player dismisses the explanation box. |
| `close` | close button or right click | The player clicks the list button with text 0x17e1 or releases the right mouse button. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_gone` | input | bool | 0 |  | The building id is no longer found or the owner record has bit 4 at +0x5b set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowTechTreeEffects` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005c3820` | [`d2_ShowTechTreeEffects.c`](../../../../src/Develop/Units/d2.v1/d2_ShowTechTreeEffects.c) |

## Notes

- GOLDTL 0x005c3820 and GOLDDETL 0x005a5c60 are SIZE_MISMATCH. Call order, the class limits 3 and 0x24, the +0x5b bit test, both close writes and the loop flags 0x677c7 were read from the native body and agree with the C.
- The effect class names come from a table at 0x14a9180 (GOLDTL) that was not read.
