# Selecting fighters with the mouse

Generated from [`data/cutscenes/cut-combat-selection-box.json`](../../data/cutscenes/cut-combat-selection-box.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

Lets the player pull a frame around his fighters, order with a left click and drop the selection with a right click. Selected fighters are tinted.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-selection-box)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Selecting fighters with the mouse](../../svg/cutscenes/cut-combat-selection-box.svg)

```mermaid
stateDiagram-v2
    state "Nobody selected" as s0
    state "Pulling a frame" as s1
    state "Fighters selected" as s2
    [*] --> s0
    s0 --> s1: press [free]
    s2 --> s1: press [free]
    s1 --> s2: release [caught ＞ 0]
    s1 --> s0: release
    s2 --> s0: click [accepted]
    s2 --> s2: click
    s2 --> s0: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nobody selected |  | initial | Clicks have no effect on fighters. |  |
| Pulling a frame |  | normal | The frame grows with the mouse. |  |
| Fighters selected |  | normal | The selected fighters are tinted and wait for an order. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nobody selected | press | `free` | Pulling a frame | The player starts a frame. | `selected = 0` | `cut_ClearStatusOverlaySlots` `d3_BeginSelectionBox` | `cut_UpdateCombatSelectionBox:15` |
| 1 | Fighters selected | press | `free` | Pulling a frame | A new frame replaces the old selection. | `selected = 0` | `cut_ClearStatusOverlaySlots` `d3_BeginSelectionBox` | `cut_UpdateCombatSelectionBox:14` |
| 2 | Pulling a frame | release | `caught > 0` | Fighters selected | The fighters inside the frame are selected. | `selected = caught` | `d3_ClearSelectionBox` | `cut_UpdateCombatSelectionBox:8` |
| 3 | Pulling a frame | release |  | Nobody selected | The frame was empty. |  | `d3_ClearSelectionBox` | `cut_UpdateCombatSelectionBox:8` |
| 4 | Fighters selected | click | `accepted` | Nobody selected | All selected fighters take the order, acknowledge it and become deselected. In GoldTL the colour can stay grey when the mesh flag is clear. | `selected = 0` | `gm_GetEntityControlMask` `cut_DispatchTacticalOrder` `snd_Speech` `d3t_HighlightObject` | `cut_UpdateCombatSelectionBox:37` |
| 5 | Fighters selected | click |  | Fighters selected | The target makes no sense, so the selection stays. |  |  | `cut_UpdateCombatSelectionBox:38` |
| 6 | Fighters selected | right-click |  | Nobody selected | The player drops the selection. | `selected = 0` | `cut_ClearStatusOverlaySlots` | `cut_UpdateCombatSelectionBox:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `press` | Button held down | The left button is held long enough to start a frame. |
| `release` | Button released | The left button is let go. |
| `click` | Left click | A short click on the map. |
| `right-click` | Right click | The right button is released. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `free` | input | bool | 1 |  | The mouse pointer is over the battle map and not over a button. |
| `caught` | input | int | 2 | 0..32 | Own living fighters inside the frame when it is released. |
| `accepted` | input | bool | 1 |  | The clicked target allows an order. The code asks cut_DispatchTacticalOrder once per selected own living fighter: each fighter that accepts confirms by voice and is deselected, one that refuses stays selected. The model treats the answer as the same for all. |
| `selected` | output | int | 0 | 0..32 | Selected fighters. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateCombatSelectionBox` | C source | EXACT | GOLDTL `0x004d1790` | [`cut_combat.c`](../../../../src/Develop/DieGildeAddOn/game/cut_combat.c) |

## Notes

- Gold T&L clears the flags through 32 combat status overlays at a 0x21c stride. The first overlay's object pointer is at offset 0x184 in gm_SmallEntityTable.
- Which fighters the frame catches is decided in the frame drawing code, not here; the count is an input of the model.
- The recovered name io_LeftButtonDoubleClicked is misleading: the code uses the flag as the held button.
