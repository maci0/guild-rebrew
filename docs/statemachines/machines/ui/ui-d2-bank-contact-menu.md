# Bank hotspot menu

Generated from [`data/ui/ui-d2-bank-contact-menu.json`](../../data/ui/ui-d2-bank-contact-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Interior loop of the bank. Registers the exchange and loan hotspots, plus Meisterbrief and wealth overview with UI flag 0x200, and routes clicks. Exchange and loan open the owner dialogs in the player's own bank and the customer dialogs elsewhere.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-bank-contact-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Bank hotspot menu](../../svg/ui/ui-d2-bank-contact-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Hotspot loop" as s1
    state "Left" as s2
    [*] --> s0
    s0 --> s1: enter [frame_loop_alive]
    s0 --> s2: enter [!frame_loop_alive]
    s1 --> s1: click-meisterbrief [ui_flag_200]
    s1 --> s1: click-vermoegen [ui_flag_200]
    s1 --> s1: click-geldwechsel [own_bank]
    s1 --> s1: click-geldwechsel
    s1 --> s1: click-kredite [own_bank]
    s1 --> s1: click-kredite
    s1 --> s2: frame [!frame_loop_alive]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Hotspot loop |  | normal | The player stands in the bank and can click the counters for money exchange and loans, and with full access the Meisterbrief and wealth overview. |  |
| Left |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter | `frame_loop_alive` | Hotspot loop | The player enters the bank. The status texts are cleared, one frame runs, and then every pass registers the clickable counters again (exchange and loan always, Meisterbrief and wealth overview with UI flag 0x200). |  | `d2_ClearStatusTextSlots` `main_RunFrameLoop` `RegisterStatusText` | `d2_RunBankContactMenu.c:27` |
| 1 | Not running | enter | `!frame_loop_alive` | Left | The frame loop ended before the first frame, so the bank view is left at once. |  | `d2_ClearStatusTextSlots` `main_RunFrameLoop` | `d2_RunBankContactMenu.c:28` |
| 2 | Hotspot loop | click-meisterbrief | `ui_flag_200` | Hotspot loop | The player clicks the Meisterbrief (master's certificate) hotspot. Its purchase dialog opens. | `opened = 1` | `d2_OpenMeisterbriefDialog` | `d2_RunBankContactMenu.c:40` |
| 3 | Hotspot loop | click-vermoegen | `ui_flag_200` | Hotspot loop | The player clicks the Vermoegensuebersicht (wealth overview) hotspot. A target selection for the wealth report opens. | `opened = 2` | `d2_SelectWealthOverviewTarget` | `d2_RunBankContactMenu.c:44` |
| 4 | Hotspot loop | click-geldwechsel | `own_bank` | Hotspot loop | The player clicks money exchange in a bank they own. The owner's dialog for setting exchange terms opens. | `opened = 3` | `d2_RunGeldleiheWechselDialog` | `d2_RunBankContactMenu.c:50` |
| 5 | Hotspot loop | click-geldwechsel |  | Hotspot loop | The player clicks money exchange in someone else's bank. The customer exchange dialog opens. | `opened = 5` | `d2_ShowMoneyExchangeDialog` | `d2_RunBankContactMenu.c:58` |
| 6 | Hotspot loop | click-kredite | `own_bank` | Hotspot loop | The player clicks loans in a bank they own. The lender's dialog for granting credit opens. | `opened = 4` | `d2_RunKreditGeberDialog` | `d2_RunBankContactMenu.c:53` |
| 7 | Hotspot loop | click-kredite |  | Hotspot loop | The player clicks loans in someone else's bank. The borrower's loan dialog opens. | `opened = 6` | `d2_ShowLoanDialog` | `d2_RunBankContactMenu.c:61` |
| 8 | Hotspot loop | frame | `!frame_loop_alive` | Left | The frame loop ended, for example because the player left the room. The bank view closes. |  |  | `d2_RunBankContactMenu.c:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBankContactMenu(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `click-meisterbrief` | contact_MEISTERBRIEF clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-vermoegen` | contact_VERMOEGENSUEBERSICHT clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-geldwechsel` | contact_GELDWECHSEL clicked | The player clicks the 3D hotspot of that name inside the room. |
| `click-kredite` | contact_KREDITE clicked | The player clicks the 3D hotspot of that name inside the room. |
| `frame` | Frame loop poll | One pass of the frame loop while the dialog or menu is on screen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. |
| `own_bank` | input | bool | 0 |  | The building owner slot is the local player. |
| `frame_loop_alive` | input | bool | 1 |  | main_RunFrameLoop(d2_RunBankContactMenu, 0x67fff) returns nonzero. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_OpenMeisterbriefDialog, 2 = d2_SelectWealthOverviewTarget, 3 = d2_RunGeldleiheWechselDialog, 4 = d2_RunKreditGeberDialog, 5 = d2_ShowMoneyExchangeDialog, 6 = d2_ShowLoanDialog | Which dialog the last hotspot click opened. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBankContactMenu` | C source | RELOC | GOLDTL `0x005a7200` | [`d2_RunBankContactMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunBankContactMenu.c) |

## Notes

- The loop has no right click handler of its own. It ends when main_RunFrameLoop returns 0.
- After the Meisterbrief or wealth handler returns, sv_ClickedObjekt is read again and can match the exchange or loan hotspot in the same frame (lines 40-46).
