# Handel suchen (raw material search) dialog

Generated from [`data/ui/ui-d2-trade-search.json`](../../data/ui/ui-d2-trade-search.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog (form HANDEL\HANDEL_SUCHEN) that sends selected workers to search for one of two or three raw goods, action 0x8c. Each frame it recounts the running searches per good and rewrites the button labels.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-search)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Handel suchen (raw material search) dialog](../../svg/ui/ui-d2-trade-search.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Owner check" as s1
    state "Dialog open" as s2
    state "Wait for the command" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [owner_blocked]
    s1 --> s2
    s2 --> s3: pick-good [workers_selected != 0]
    s2 --> s2: pick-good
    s3 --> s2: command-done
    s2 --> s2: right-click
    s2 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Owner check |  | choice | The building's owner may be blocked from acting (d2_CheckOwnerBlocked). In that case the search dialog is not offered. |  |
| Dialog open |  | normal | Per frame: sync the production slot grid, recount searches, relabel buttons (d2_RunRohstoffsuchenDialog:93-140). |  |
| Wait for the command |  | normal | Runs main_RunFrameLoop(0, 0x20007) until the command status is nonzero. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Owner check | The player opens the raw material search in a trade building. A building of level 2 or higher offers three goods, lower levels two. | `good_count = level >= 2 ? 3 : 2` |  | `d2_RunRohstoffsuchenDialog:20` |
| 1 | Owner check | automatic | `owner_blocked` | Closed | The owner is blocked from giving orders in this building, so no dialog appears. |  |  | `d2_RunRohstoffsuchenDialog:40` |
| 2 | Owner check | automatic |  | Dialog open | The dialog appears with one button per raw good, and the HUD switches to the player bar so workers can be selected. |  | `d2_LoadForm` `d2_InitPlayerBar` `d2_ResetBuildingUiSlots` `d2_AddElementToWindow` | `d2_RunRohstoffsuchenDialog:62` |
| 3 | Dialog open | pick-good | `workers_selected != 0` | Wait for the command | The player picks a good with workers selected. The search order is sent and the dialog waits for the server to accept it. | `sent = 1` | `cm_SendCopyEntityData` | `d2_RunRohstoffsuchenDialog:175` |
| 4 | Dialog open | pick-good |  | Dialog open | The player picks a good without any worker selected. A message box says nobody is selected and the dialog stays open. | `msgbox = 1` | `d2_ShowModalMessageBox` `sv_ClearObjectSelection` | `d2_RunRohstoffsuchenDialog:188` |
| 5 | Wait for the command | command-done |  | Dialog open | The server processed the search order. The worker selection is cleared and the dialog takes input again. |  | `sv_ClearObjectSelection` | `d2_RunRohstoffsuchenDialog:179` |
| 6 | Dialog open | right-click |  | Dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunRohstoffsuchenDialog:194` |
| 7 | Dialog open | automatic | `close_requested` | Closed | The dialog is removed, the worker selection is cleared and the normal HUD and camera come back. |  | `sv_ClearObjectSelection` `d2_RestoreHudAfterDialog` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunRohstoffsuchenDialog:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRohstoffsuchenDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `pick-good` | Good button pressed | Player input: good button pressed. |
| `command-done` | cm_GetCommandStatus returns nonzero | The server acknowledged the command that was sent. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) returned nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `level` | input | int | 1 | 0..3 | Upgrade level of the building. From level 2 on a third raw good can be searched. |
| `workers_selected` | input | int | 1 | 0..4 | Entity slots with byte +0x184 set, capped at 4. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `good_count` | output | int | 2 |  | Number of good buttons, 3 from level 2 on. |
| `sent` | output | bool | 0 |  | The search order (packet 0x8c) was sent to the server. |
| `msgbox` | output | bool | 0 |  | txt_NoWorkerSelectedMsg was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRohstoffsuchenDialog` | C source | RELOC | GOLD `0x00585030` | [`d2_RunRohstoffsuchenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c) |

## Notes

- Addresses: GOLD 0x00585030, GOLDDE 0x00584d70, GOLDTL 0x0058d5f0 and GOLDDETL 0x005732b0.
- Prototype category 0x1f offers goods 0x293, 0x294, 0x295, every other category 0x225, 0x226, 0x227 (d2_RunRohstoffsuchenDialog:22-39).
- The right button is only read in frames without a button action (else-if at d2_RunRohstoffsuchenDialog:194).
- When cm_SendCopyEntityData returns -1 the wait is skipped (d2_RunRohstoffsuchenDialog:177).
- The unused worker ids of the packet are filled with a step of 2 (d2_RunRohstoffsuchenDialog:172: for i = j; i < 4; i += 2), so with one or three workers one unused entry keeps the value 0 from the memset instead of -1.
