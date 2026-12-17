# Zigeuner Blutrache (curse) dialog

Generated from [`data/ui/ui-d2-blutrache-curse-dialog.json`](../../data/ui/ui-d2-blutrache-curse-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Fortune teller order (form Locations\zigeuner\blutrache): pick a target person, choose a curse level on a six step gauge limited by the building's slot capacity, and confirm. Confirm sets a player flag, pays max(level, 1) * 32000 in a foreign building and sends packet type 0x9d, the Zigeuner service action (actions/action-0x9d-zigeuner-visit).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-blutrache-curse-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Zigeuner Blutrache (curse) dialog](../../svg/ui/ui-d2-blutrache-curse-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Player flag check" as s1
    state "Target picker" as s2
    state "Curse level dialog open" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [flag_0x10]
    s1 --> s2
    s2 --> s4: [!picked]
    s2 --> s3
    s3 --> s3: ok [stock_ok]
    s3 --> s3: ok [!stock_ok]
    s3 --> s3: cancel
    s3 --> s3: right-click
    s3 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Player flag check |  | choice | The dialog refuses a player whose flags have mask 0x10, which a confirmed curse sets. What clears the mask again was not traced. |  |
| Target picker |  | choice | The player chooses the person to be cursed, using the office overview target picker. | [Office overview target picker](ui-d2-target-picker.md) |
| Curse level dialog open |  | normal | Each frame the gauge is clamped and the level text 0x41d0 + level is redrawn. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Player flag check | The player asks the Zigeuner (fortune teller) for a Blutrache curse. |  |  | `0x005e5a69` |
| 1 | Player flag check | automatic | `flag_0x10` | Closed | The player already has a curse running. A sound plays and a green message box refuses the request. |  | `d3snd_PlaySoundEffect` `d2_ShowGreenMessageBox` | `0x005e5a71` |
| 2 | Player flag check | automatic |  | Target picker | No curse is running. The target picker opens. |  | `d2_OpenTargetPicker` | `0x005e5afa` |
| 3 | Target picker | automatic | `!picked` | Closed | The player left the picker without a target. The camera returns to normal and nothing is ordered. |  | `d3_EndCameraAndUiMode` | `0x005e5b06` |
| 4 | Target picker | automatic |  | Curse level dialog open | A target was picked. The dialog appears with a six step gauge for the strength of the curse. |  | `d2_LoadForm` `d2_AddWindowValueGauge` `d2_SetValueGaugeStepLabels` `d2_CreateButtonRow` | `0x005e5b20` |
| 5 | Curse level dialog open | ok | `stock_ok` | Curse level dialog open | The player confirms and the currency check passes. The player gets mask 0x10, a foreign building is paid max(level, 1) * 32000, the curse is sent and the fortune teller speaks it. | `price = foreign ? max(level, 1) * 32000 : 0`<br>`sent = 1`<br>`close_requested = 1` | `gm_CheckEntityStock` `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` `cm_SendCopyEntityData` `io_FormatTextBuffer` `d3snd_PlaySoundEffect` `d2_ShowModalMessageBox` | `0x005e5cf8` |
| 6 | Curse level dialog open | ok | `!stock_ok` | Curse level dialog open | The player holds fewer currency units than the level. gm_CheckEntityStock shows text 0x75 (not enough money) and the dialog stays open with nothing ordered. |  | `gm_CheckEntityStock` `d2_ShowModalMessageBox` | `0x005e5cf8` |
| 7 | Curse level dialog open | cancel |  | Curse level dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `0x005e5e5d` |
| 8 | Curse level dialog open | right-click |  | Curse level dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `0x005e5ca9` |
| 9 | Curse level dialog open | automatic | `close_requested` | Closed | The dialog is removed and the camera returns to the fortune teller's room. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x005e5e7d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBlutracheDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `ok` | First button pressed | The player presses the button that confirms the choice. |
| `cancel` | Second button pressed | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag_0x10` | input | bool | 0 |  | The local player's entity flags (+0x1cc) have mask 0x10 set. This dialog and ai_RunVerfluchen set it when a curse is ordered. |
| `picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `level` | input | int | 0 | 0..5 | Gauge value after clamping to gm_GetBuildingSlotCapacity(building) - 1. |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, level, town) returned nonzero: the player holds at least level units of the town currency. It compares the level (0 to 5), not the price, so any balance of 5 or more passes. |
| `foreign` | input | bool | 1 |  | The building owner slot is not the local player. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `sent` | output | bool | 0 |  | The curse order (packet 0x9d, Zigeuner service) was sent to the server. |
| `price` | output | int | 0 |  | Money the player paid the foreign fortune teller for the curse. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBlutracheDialog` | native disassembly | RELOC | GOLDTL `0x005e5a50` | [`d2_RunBlutracheDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBlutracheDialog.c) |

## Notes

- Read from GOLDTL native code (status NEAR_MATCHING). Branches and calls of the whole function were read and match the C control flow. The transfer amount is max(level, 1) * 32000 in native code too: edi is 1 from 0x005e5c3c, 0x005e5d37 picks the larger of level and 1, then three lea x*5 and shl 8 multiply by 125 * 256 = 32000 (d2_RunBlutracheDialog.c:140).
- The sound name is built from the string WAHRSAGERIN_FLUCH with the level.
- The target picker state links to ui-d2-target-picker, which keeps its own parent.
