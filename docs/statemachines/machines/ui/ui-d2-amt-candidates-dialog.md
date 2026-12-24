# Amt (office) candidates dialog

Generated from [`data/ui/ui-d2-amt-candidates-dialog.json`](../../data/ui/ui-d2-amt-candidates-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Amt (office) chamber overview menu](ui-d2-amt-chamber-menu.md)

Shows up to eight holders or candidates of one office group as person cards with status texts. Holding the right button on a card redraws the grid from that person's point of view, releasing it switches back. The info element opens the office info dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-amt-candidates-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Amt (office) candidates dialog](../../svg/ui/ui-d2-amt-candidates-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Rebuild the grid" as s1
    state "Grid shown" as s2
    state "Office info dialog" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!((office ＞ 0 && office ＜ 7) || office == 8 || …]
    s1 --> s4: [candidate_count == 0]
    s1 --> s2
    s2 --> s1: right-hold [!has_selection && candidate_valid]
    s2 --> s1: right-release [has_selection]
    s2 --> s3: info-click
    s3 --> s1: info-closed
    s2 --> s1: other-click
    s2 --> s2: right-click
    s2 --> s4: [close_requested]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Rebuild the grid |  | choice | Collects candidates and their four status texts, then draws the grid. |  |
| Grid shown |  | normal | The player sees up to eight office holders or candidates as person cards with short status lines. |  |
| Office info dialog |  | normal | d2_ShowAmtInfo(candidate text, record). The grid is hidden. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Rebuild the grid | The player picked an office building in the chamber overview. The card grid frame is loaded and centered. |  | `d2_LoadForm` `d2_CenterDialogWindows` | `d2_RunAmtCandidatesDialog:21` |
| 1 | Rebuild the grid | automatic | `!((office > 0 && office < 7) \|\| office == 8 \|\| office == 7)` | Returned | The office group number is not one the game knows (1 to 8). Nothing is shown. |  |  | `d2_RunAmtCandidatesDialog:62` |
| 2 | Rebuild the grid | automatic | `candidate_count == 0` | Returned | Nobody holds or applies for an office in this group. Nothing is shown. |  |  | `d2_RunAmtCandidatesDialog:65` |
| 3 | Rebuild the grid | automatic |  | Grid shown | The cards are filled with the current holders and candidates and their status lines. | `refresh = 0` | `d2_ClearWindowChildren` `amt_FindOfficeSlotsByKind` `amt_CollectOfficeGroup7` `he_StartHandlungSearch` `gm_GetEntityHealth` `d2_DrawOfficeCandidateGrid` `d2_DrawPersonCardGrid` | `d2_RunAmtCandidatesDialog:167` |
| 4 | Grid shown | right-hold | `!has_selection && candidate_valid` | Rebuild the grid | The player holds the right button on a card. The grid is redrawn to show how that person stands towards the others. | `has_selection = 1`<br>`refresh = 1` |  | `d2_RunAmtCandidatesDialog:183` |
| 5 | Grid shown | right-release | `has_selection` | Rebuild the grid | The player lets go of the right button. The grid switches back to the player's own point of view. | `has_selection = 0`<br>`refresh = 1` |  | `d2_RunAmtCandidatesDialog:197` |
| 6 | Grid shown | info-click |  | Office info dialog | The player clicks a card's info element. The grid is hidden and the office info dialog for that seat opens. |  | `d2_SetFormVisibility` `d2_ShowAmtInfo` | `d2_RunAmtCandidatesDialog:211` |
| 7 | Office info dialog | info-closed |  | Rebuild the grid | The office info dialog closed. The grid is shown again and refreshed. | `refresh = 1` | `d2_SetFormVisibility` | `d2_RunAmtCandidatesDialog:222` |
| 8 | Grid shown | other-click |  | Rebuild the grid | The player clicked something else in the grid. The grid is refreshed. | `refresh = 1` |  | `d2_RunAmtCandidatesDialog:222` |
| 9 | Grid shown | right-click |  | Grid shown | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAmtCandidatesDialog:169` |
| 10 | Grid shown | automatic | `close_requested` | Returned | The card grid is removed and the chamber overview comes back. |  | `d2_DestroyForm` | `d2_RunAmtCandidatesDialog:226` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAmtCandidatesDialog(office) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `right-hold` | Right button held over a card | io_MiddleButtonHeld (0x14ce8e8, set by a right button hold longer than 0x0f ticks or a drag of more than 3 pixels) and d2_CurrentElementId is a card's selection element. |
| `right-release` | Right button not held | Player input: right button not held. |
| `info-click` | Info element pressed | io_LeftButtonPressed, a button action and d2_CurrentElementId is a card's info element. |
| `other-click` | Other button action with left press | Player input: other button action with left press. |
| `info-closed` | d2_ShowAmtInfo returns | The nested dialog ended and control is back in this loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office` | input | int | 1 | 0..9 | Office group of the building the player clicked in the chamber overview. |
| `candidate_count` | input | int | 1 | 0..8 | Slots returned by amt_FindOfficeSlotsByKind or amt_CollectOfficeGroup7. |
| `candidate_valid` | input | bool | 1 |  | The card under the cursor has a record whose slot is not 0xffff. |
| `refresh` | internal | bool | 1 |  | refreshGrid: the card grid must be rebuilt on the next frame. |
| `has_selection` | internal | bool | 0 |  | hasSelection: a focus person is active. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAmtCandidatesDialog` | C source | RELOC | GOLDTL `0x005cd810` | [`d2_RunAmtCandidatesDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAmtCandidatesDialog.c) |

## Notes

- Status texts per candidate: 0x6c9/0x6ca from byte +0xc, 0x6cc for a type 0x6f action (HE_GELIEBTE, lover) with the player, 0x6cd/0x6ce for crimes or a type 0x18 action (HE_SPIONAGE, espionage), 0x6cb for a type 0x45 action (HE_ERPRESSUNG, blackmail), else a health band 0x6d2, 0x6d1, 0x6d0, 0x6cf at 100, 350 and 650 (d2_RunAmtCandidatesDialog:74-130).
- A right button hold on a card whose record has slot 0xffff still forces a rebuild but sets no focus person (d2_RunAmtCandidatesDialog:186-191).
- GOLD (0x005c1650) centers with d2_CenterDialogWindows and frees the form with d2_DestroyForm.
- The two early returns in the rebuild step leave the loaded form alive.
