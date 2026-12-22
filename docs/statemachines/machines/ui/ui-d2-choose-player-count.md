# Player count dialog

Generated from [`data/ui/ui-d2-choose-player-count.json`](../../data/ui/ui-d2-choose-player-count.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Host a network game (GOLD)](ui-d2-host-network-game.md)

Modal dialog Menu\CHOOSE_PLAYERCOUNT with a spin control for the number of players in a network game. Accept stores the value in gm_PlayerCount, cancel or a right click leaves it unchanged apart from the minimum of 2.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-player-count)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 7 | `d2_DialogCloseRequested` |

Reviewed: a second reader compared every transition with the code.

![Player count dialog](../../svg/ui/ui-d2-choose-player-count.svg)

```mermaid
stateDiagram-v2
    state "Dialog not shown" as s0
    state "Waiting for the player" as s1
    state "Close requested" as s2
    state "Dialog destroyed" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: frame [action == 2]
    s1 --> s2: frame [action == 1 || right_click]
    s1 --> s1: frame
    s2 --> s2: frame
    s2 --> s3: loop-end
    s1 --> s3: loop-end
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog not shown |  | initial | No player count dialog is open. |  |
| Waiting for the player |  | normal | The dialog shows a headline (text 0x1ab5), the spin control with range 2 to 8 and two buttons (texts 0x7d and 0x7e). |  |
| Close requested |  | normal | d2_DialogCloseRequested is 1. The frame loop ends on its next pass. |  |
| Dialog destroyed |  | final | The form is destroyed and the result goes back to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog not shown | open |  | Waiting for the player | The dialog opens. A stored count below 2 is raised to 2 and shown as the start value. | `player_count = max(player_count, 2)`<br>`result = 0` | `d2_LoadForm` `d2_GetWindowListItem` `d2_SetElementValue` `d2_SetForm` `io_AppendText` | `d2_ChoosePlayerCount.c:50` |
| 1 | Waiting for the player | frame | `action == 2` | Close requested | The player accepts. The chosen number is stored and the dialog is hidden. | `player_count = spin_value`<br>`result = 1` | `d2_GetControlValue` `d2_SetFormVisibility` | `d2_ChoosePlayerCount.c:72` |
| 2 | Waiting for the player | frame | `action == 1 \|\| right_click` | Close requested | The player cancels with the button or a right click. |  |  | `d2_ChoosePlayerCount.c:69` |
| 3 | Waiting for the player | frame |  | Waiting for the player | The player has not decided yet, so the dialog stays open. |  |  | `d2_ChoosePlayerCount.c:64` |
| 4 | Close requested | frame |  | Close requested | A late frame after the close request repeats the same checks. The model keeps the request. |  |  | `d2_ChoosePlayerCount.c:64` |
| 5 | Close requested | loop-end |  | Dialog destroyed | The dialog disappears and the caller goes on with the number in gm_PlayerCount. |  | `d2_DestroyForm` | `d2_ChoosePlayerCount.c:78` |
| 6 | Waiting for the player | loop-end |  | Dialog destroyed | The loop was ended from outside, for example by a jump to an outer handler. |  | `d2_DestroyForm` | `d2_ChoosePlayerCount.c:78` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ChoosePlayerCount() | The host flow asks how many players the network game has. |
| `frame` | main_RunFrameLoop returns nonzero | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop returned 0 because a close was requested. The dialog can now be removed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action` | input | int | -1 | 1 = 1 cancel, 2 = 2 accept (0 in GOLD), -1 = -1 none | d2_DialogButtonAction. |
| `right_click` | input | bool | 0 |  | io_RightButtonReleased. |
| `spin_value` | input | int | 2 | 2..8 | Value of the spin control. |
| `player_count` | output | int | 2 | 1..8 | gm_PlayerCount. |
| `result` | output | bool | 0 |  | Return value: 1 when accepted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ChoosePlayerCount` | C source | RELOC | GOLDTL `0x00539380` | [`d2_ChoosePlayerCount.c`](../../../../src/Develop/Units/d2.v1/d2_ChoosePlayerCount.c) |

## Notes

- RELOC in GOLD (0x00532850), GOLDDETL (0x00520b80) and GOLDTL.
- GOLD uses accept code 0, centers with d2_CenterTopLevelWindows and frees the form with d2_FreeWindowSlot.
- The frame mask is 0x24087. The cancel test comes before the accept test, and a right click sets the close request before either.
