# Title award popup

Generated from [`data/ui/ui-d2-title-award-popup.json`](../../data/ui/ui-d2-title-award-popup.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Office, title and council screens](map-ui-office.md)

Announces that a person received a title of the realm (Reichsamt). The action record is polled every frame. When its time has come a popup with fanfare and spoken address appears, and the player's confirmation frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-title-award-popup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 | `HE_ACTION_RECORD.action_state` |

Reviewed: a second reader compared every transition with the code.

![Title award popup](../../svg/ui/ui-d2-title-award-popup.svg)

```mermaid
stateDiagram-v2
    state "0 Waiting for its time" as s0
    state "1 Popup shown" as s1
    state "Record freed" as s2
    [*] --> s0
    s0 --> s2: poll [for_local_player && due && !valid]
    s0 --> s2: poll [for_local_player && due && !popup_ok]
    s0 --> s1: poll [for_local_player && due && is_self]
    s0 --> s1: poll [for_local_player && due]
    s1 --> s2: poll [for_local_player && due && !valid]
    s1 --> s2: poll [for_local_player && due && confirmed]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Waiting for its time | `0` | initial | The award exists as an action record but nothing is shown yet. |  |
| 1 Popup shown | `1` | normal | The popup SPECIAL\TITEL (own title) or SPECIAL\TITEL_ANDERE (somebody else's) is on screen and waits for the player. |  |
| Record freed |  | final | The popup is closed and the action record is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Waiting for its time | poll | `for_local_player && due && !valid` | Record freed | The house or the person vanished before the award was shown, so the record is dropped. |  | `he_FreeHandlungsEinheit` | `d2_ShowTitleAward:28` |
| 1 | 0 Waiting for its time | poll | `for_local_player && due && !popup_ok` | Record freed | No popup slot was free. The award is dropped without being shown. |  | `d2_CreateActionPopupSlot` `he_FreeHandlungsEinheit` | `d2_ShowTitleAward:73` |
| 2 | 0 Waiting for its time | poll | `for_local_player && due && is_self` | 1 Popup shown | The player's own award: a long fanfare, a spoken form of address by sex and rank, and the spoken title line are queued, and the popup text names the title. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `d3snd_QueueSound` `io_Text` | `d2_ShowTitleAward:79` |
| 3 | 0 Waiting for its time | poll | `for_local_player && due` | 1 Popup shown | Another person's award: the popup names the person and the title, without sound. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `io_Text` | `d2_ShowTitleAward:153` |
| 4 | 1 Popup shown | poll | `for_local_player && due && !valid` | Record freed | The person or house vanished while the popup was open. Popup and record are removed. |  | `he_CloseForm` `he_FreeHandlungsEinheit` | `d2_ShowTitleAward:28` |
| 5 | 1 Popup shown | poll | `for_local_player && due && confirmed` | Record freed | The player confirmed the popup. It is closed and the record is released. |  | `he_CloseForm` `he_FreeHandlungsEinheit` | `d2_ShowTitleAward:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `poll` | d2_ShowTitleAward(record) | The action system calls the handler for the record each frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `for_local_player` | input | bool | 1 |  | The record's house is the local player's and the world HUD is active. |
| `due` | input | bool | 1 |  | The record's time (+0x52) is not later than the game time. |
| `valid` | input | bool | 1 |  | The house slot is in use and the awarded person record still exists. |
| `popup_ok` | input | bool | 1 |  | A free action popup slot was available. |
| `is_self` | input | bool | 1 |  | The awarded person is the player's own character. |
| `confirmed` | input | bool | 0 |  | The popup's button reported action 2, or the popup is the active HUD popup and the generic modal confirm flag is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowTitleAward` | C source | EXACT | GOLDTL `0x0055b020` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Notes

- Record states -1 and -2 are treated like an invalid record and free it.
- State 1 with no popup pointer falls back to state 0 (d2_ShowTitleAward:41).
- Title kinds come from record field +0xc0: 0x23, 0x24, 0x25 select text ids 0x42ad, 0x42af, 0x42ab (own) or 0x42ae, 0x42b0, 0x42ac (other). Person byte +0xd (8, 9 or other) selects the form of address.
- No GOLD row exists for this file.
