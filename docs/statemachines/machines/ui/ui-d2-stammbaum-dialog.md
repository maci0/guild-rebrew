# Stammbaum dialog

Generated from [`data/ui/ui-d2-stammbaum-dialog.json`](../../data/ui/ui-d2-stammbaum-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal Stammbaum (family tree) view around one person: two records on the top row (fields +0x60 and +0x64), the person and the partner (+0x5c) in the middle with up to four more records from the +0x60 record's list, and up to five records from the person's own list on the bottom row. The mode byte decides which portraits are clickable and what a click does. A click that hits no portrait rebuilds the tree.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stammbaum-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Stammbaum dialog](../../svg/ui/ui-d2-stammbaum-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Rebuild tree" as s2
    state "Dialog loop" as s3
    state "Click dispatch" as s4
    state "Closed" as s5
    state "Rejected" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s6: [!tutorial_allows]
    s1 --> s6: [!person_found]
    s1 --> s2
    s2 --> s3: [rebuild]
    s2 --> s3
    s3 --> s3: right-click [!(mode & 8)]
    s3 --> s4: button
    s4 --> s3: [!hit_portrait]
    s4 --> s3: [mode & 0x10]
    s4 --> s3: [(mode & 8) && !hit_self && heir_confirmed]
    s4 --> s3: [mode & 8]
    s4 --> s3
    s3 --> s5: frame [close_requested]
    s3 --> s2: frame
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Prechecks |  | choice | The tutorial and the existence of the person decide whether the tree may open. |  |
| Rebuild tree |  | choice | The tree is drawn again when needed. Clears the paintbox and the window children, collects the records, places a frame (element 0x5db) and portrait per record, draws the connecting lines and the name texts. | [Stammbaum portrait click enable](ui-d2-stammbaum-dialog-clickable.md) |
| Dialog loop |  | normal | The player looks at the family tree and can click a portrait. Form Special\Stammbaum. The frame mask is the fourth argument. Title text is the third argument or text 0x9f when that is 0. |  |
| Click dispatch |  | choice | The game finds out which relative, if any, was clicked. |  |
| Closed |  | final | The family tree is gone and the tutorial is told so. d2_DestroyForm and d2_DispatchTutorialInput(6, 0, 1, 0). |  |
| Rejected |  | final | No family tree was shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The tree is requested for one person. | `rebuild = 1`<br>`close_requested = 0`<br>`info_opened = -1`<br>`rebuilds = 0` | `d2_TutorialAllowsFlag` | `0x005d0668` |
| 1 | Prechecks | automatic | `!tutorial_allows` | Rejected | The tutorial does not allow the family tree yet. |  |  | `0x005d0672` |
| 2 | Prechecks | automatic | `!person_found` | Rejected | The person does not exist any more, so there is no tree to show. d2_DispatchTutorialInput(6, 0, 0, 0) has already run and is not paired with the closing call on this path. |  | `d2_DispatchTutorialInput` `gm_LookupEntityRecordById` | `0x005d069b` |
| 3 | Prechecks | automatic |  | Rebuild tree | The tree window opens with its title. |  | `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` | `0x005d06ae` |
| 4 | Rebuild tree | automatic | `rebuild` | Dialog loop | The relatives are collected and drawn with portraits, names and connecting lines. | `rebuild = 0`<br>`rebuilds++` | `gm_LookupEntityRecordById` `d2_SetForm` `d2_ClearPaintbox` `d2_ClearWindowChildren` `d2_AddElementToWindow` `d2_DrawLine` `io_FormatTextBuffer` `d2_ShowCenteredText` | `0x005d072a` |
| 5 | Rebuild tree | automatic |  | Dialog loop | The picture is still valid and is kept. |  |  | `0x005d072a` |
| 6 | Dialog loop | right-click | `!(mode & 8)` | Dialog loop | The player closes the tree with the right mouse button. In a mode with bit 8 a right click does not close the dialog. | `close_requested = 1` |  | `0x005d1601` |
| 7 | Dialog loop | button |  | Click dispatch | The player clicked inside the tree. Searches the six middle row frames, then the two top row frames, then the five bottom row frames. |  | `gm_LookupEntityRecordById` | `0x005d1610` |
| 8 | Click dispatch | automatic | `!hit_portrait` | Dialog loop | The click hit no relative; the tree is simply drawn again. | `rebuild = 1` |  | `0x005d173b` |
| 9 | Click dispatch | automatic | `mode & 0x10` | Dialog loop | Opened from the HUD: the clicked relative's info sheet is shown. The form is hidden for the info dialog and shown again after it. | `info_opened = 0` | `d2_SetFormVisibility` `d2_ShowSpielerInfoDialog` | `0x005d1726` |
| 10 | Click dispatch | automatic | `(mode & 8) && !hit_self && heir_confirmed` | Dialog loop | Opened by the death cutscene: the player takes over the clicked relative. The info sheet sends cm_SendChangePlayerIdentity and sets d2_DialogCloseRequested to 2; its own frame loop uses one count, so the tree's next frame ends the tree as well. | `info_opened = 1`<br>`close_requested = 1` | `d2_SetFormVisibility` `d2_ShowSpielerInfoDialog` `cm_SendChangePlayerIdentity` | `0x005d1719` |
| 11 | Click dispatch | automatic | `mode & 8` | Dialog loop | Opened by the death cutscene: the clicked relative's sheet is shown, with the second argument set for anyone but the tree's own person. With that argument the sheet offers "Continue playing with ..." (text 0x1f50) instead of the gift, profession and study options. Here the player backs out of the sheet, which closes only the sheet. | `info_opened = hit_self ? 0 : 1` | `d2_SetFormVisibility` `d2_ShowSpielerInfoDialog` | `0x005d1719` |
| 12 | Click dispatch | automatic |  | Dialog loop | In other modes a click on a relative has no effect beyond a flicker of the window. Without bits 0x10 and 8 the form is only hidden and shown again. |  | `d2_SetFormVisibility` | `0x005d1717` |
| 13 | Dialog loop | frame | `close_requested` | Closed | The player has closed the Stammbaum (family tree), so its window is removed. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x005d1765` |
| 14 | Dialog loop | frame |  | Rebuild tree | Nothing closed the family tree, so it stays on screen and is drawn again when needed. |  |  | `0x005d1750` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunStammbaumDialog(personId, mode, titleText, frameFlags) | The family tree is opened, by the HUD button or by the death cutscene. |
| `button` | Dialog button action | The player clicks something in the tree window. d2_DialogButtonAction is not -1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop while the dialog is open. The loop reports 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_allows` | input | bool | 1 |  | d2_TutorialAllowsFlag(1) is nonzero. |
| `person_found` | input | bool | 1 |  | gm_LookupEntityRecordById(first argument) found the record. |
| `mode` | input | int | 17 | 10 = 0xa death cutscene, choose from the family, 17 = 0x11 HUD family tree button | Second argument, a flag byte. |
| `hit_portrait` | input | bool | 1 |  | d2_CurrentElementId is one of the thirteen portrait frames (six middle, two top, five bottom) and its entity record resolves. |
| `hit_self` | input | bool | 0 |  | The clicked record is the dialog's own person. |
| `heir_confirmed` | input | bool | 0 |  | In the info sheet opened with read_only 1 the player picks "Continue playing with ..." (text 0x1f50) and answers yes to the question 0x1f51 ("Change character"). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `rebuild` | internal | bool | 1 |  | Redraw flag at esp+0x40. |
| `info_opened` | output | int | -1 | -1..1 | Second argument of the last d2_ShowSpielerInfoDialog call, -1 when none. |
| `rebuilds` | output | int | 0 |  | Number of tree redraws. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStammbaumDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005d0660` | [`d2_RunStammbaumDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStammbaumDialog.c) |

## Sub-machines

- [Stammbaum portrait click enable](ui-d2-stammbaum-dialog-clickable.md): Decides during each Stammbaum rebuild which portrait frames accept clicks. The value is written to control field +0x5c of the frame element and depends only on the mode byte and, for the bottom row in the choose mode, on the record's word +0xa.

## Notes

- All editions are SIZE_MISMATCH. This machine was read from the GOLDTL listing and decompile of 0x005d0660 to 0x005d1785; the C body was used for names only.
- The person shown never changes inside this function. A click on a relative opens d2_ShowSpielerInfoDialog for that relative; it does not move the tree.
- In mode 0xa (bit 8) the dialog ends only through d2_DialogCloseRequested. main_RunFrameLoop (RELOC, main_RunFrameLoop.c:309) treats it as a count of nested dialog loops to end: each loop call with a nonzero value decrements it and returns 0. d2_ShowSpielerInfoDialog (0x005d1790, RELOC) sets 1 on a right click, which ends only the sheet, and 2 after the player confirms text 0x1f51 and cm_SendChangePlayerIdentity is sent (d2_ShowSpielerInfoDialog.c:405 to 378), which ends the sheet and then the tree.
- Callers: main_RunFrameLoop passes mode 0x11 and frame mask 0x657c7 for the HUD button, cut_PlayDeathCutscene passes mode 0xa.
- The tree layout code 0x005d0730 to 0x005d15f1 was read from the decompile only. Its coordinates are not modeled. Which relatives the lists hold (parents, siblings, children) is inferred from the row layout and is not named in the code.
- The partner at +0x5c is drawn only when neither record has bit 0x40000 in the flags at +0x1c8. Bottom row records need byte +2 at most 9 (compare at 0x005d08a1).
- GOLD 0x005c42a0 is 4542 bytes against 4389 here. Its listing has the same calls, conditional branches and strings in the same order as GOLDTL; it lacks one unconditional jump and uses the GOLD names of the helpers. The extra bytes are data moves and address arithmetic (522 mov or lea instructions against 485), not calls or branches.
