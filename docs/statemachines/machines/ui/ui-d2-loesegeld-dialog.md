# Loesegeld dialog

Generated from [`data/ui/ui-d2-loesegeld-dialog.json`](../../data/ui/ui-d2-loesegeld-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Kerker cell menu loop](ui-d2-kerker-zelle-menu.md)

Modal ransom dialog for a kidnapped prisoner held in the building. Prechecks need an unblocked owner, a prisoner record, no pending ransom action (type 0x3e) and an existing kidnap action (type 0x3d). Three buttons demand ransom, release the prisoner or leave things as they are. Each shows a message box and closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-loesegeld-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Loesegeld dialog](../../svg/ui/ui-d2-loesegeld-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [owner_blocked]
    s1 --> s4: [!prisoner_found]
    s1 --> s4: [ransom_pending]
    s1 --> s4: [!kidnap_action]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: demand
    s2 --> s2: release
    s2 --> s2: keep
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Prechecks |  | choice | The game checks that the player may act here and that the prisoner is a kidnap victim without a ransom demand. |  |
| Dialog loop |  | normal | The kidnapper sees the victim and three choices: demand ransom, release, or keep waiting. Form locations\diebesgilde\diebesgilde_loesegeld, frame mask 0x677c7. The ransom base is the victim's wealth unless a first roll (rand * 0.5 + 0.75) * 1600000 is below it; then a second, independent roll of the same formula is the base, which can exceed the wealth. The ransom is the base times the weight. |  |
| Closed |  | final | The ransom dialog is gone and the camera returns to normal play. d3_EndCameraAndUiMode then d2_DestroyForm. |  |
| Rejected |  | final | No ransom can be demanded. At most a message box explained why. No form was loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player clicked the ransom hotspot in the cell. | `msgbox = 0`<br>`outcome = 0`<br>`close_requested = 0`<br>`weight_permille = 0` |  | `d2_RunLoesegeldDialog.c:91` |
| 1 | Prechecks | automatic | `owner_blocked` | Rejected | The building owner has mask 1 set in field +0x1b4, so d2_CheckOwnerBlocked shows text 0x78 in a message box and the function returns. |  | `d2_CheckOwnerBlocked` | `d2_RunLoesegeldDialog.c:92` |
| 2 | Prechecks | automatic | `!prisoner_found` | Rejected | The cell holds no known prisoner. A message box says so. | `msgbox = 1` | `d2_ShowModalMessageBox` | `d2_RunLoesegeldDialog.c:97` |
| 3 | Prechecks | automatic | `ransom_pending` | Rejected | A ransom demand (action 0x3e) for this prisoner is already under way. Text 0x19c9 tells the player. | `msgbox = 2` | `he_StartHandlungSearch` `he_fn_Handlung` `d2_ShowModalMessageBox` | `d2_RunLoesegeldDialog.c:104` |
| 4 | Prechecks | automatic | `!kidnap_action` | Rejected | No kidnapping action (0x3d) exists for this prisoner, so there is no victim to ransom. A message box says so. | `msgbox = 3` | `he_StartHandlungSearch` `he_fn_Handlung` `d2_ShowModalMessageBox` | `d2_RunLoesegeldDialog.c:117` |
| 5 | Prechecks | automatic |  | Dialog loop | The dialog opens. The asked sum is a share (2, 4, 6 or 10 percent, 0 when field +0x1b1 is 0) of a base that grows with field +0x1b1, the rounds the victim is still held. The base is the victim's wealth, or a fresh roll between 1200000 and 2000000 when a first roll of that range came out below the wealth. | `weight_permille = cls >= 4 ? 100 : cls == 3 ? 60 : cls == 2 ? 40 : cls == 1 ? 20 : 0` | `gm_CalcPersonWealth` `gm_RandomFloat01` `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `d2_RunLoesegeldDialog.c:120` |
| 6 | Dialog loop | right-click |  | Dialog loop | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunLoesegeldDialog.c:159` |
| 7 | Dialog loop | demand |  | Dialog loop | The kidnapper demands the ransom. A ransom action with the sum is sent and a confirmation (text 0x19c5) is shown. Packet type 0x3e, field +0x36 = 9, amount at +0x60. | `outcome = 1`<br>`msgbox = 4`<br>`close_requested = 1` | `cm_SendCopyEntityData` `d2_ShowModalMessageBox` | `d2_RunLoesegeldDialog.c:163` |
| 8 | Dialog loop | release |  | Dialog loop | The kidnapper lets the prisoner go. The cell is emptied, the prisoner is unblocked and text 0x19c6 confirms it. Writes -1 to building field +0x65 and sends cm_SendBlockCharacter with minus field +0x1b1. | `outcome = 2`<br>`msgbox = 5`<br>`close_requested = 1` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_SendBlockCharacter` `d2_ShowModalMessageBox` | `d2_RunLoesegeldDialog.c:177` |
| 9 | Dialog loop | keep |  | Dialog loop | The kidnapper decides to keep the prisoner for now. Text 0x19c7 is shown and nothing changes. | `msgbox = 6`<br>`close_requested = 1` | `d2_ShowModalMessageBox` | `d2_RunLoesegeldDialog.c:187` |
| 10 | Dialog loop | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunLoesegeldDialog.c:193` |
| 11 | Dialog loop | frame |  | Dialog loop | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunLoesegeldDialog.c:193` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunLoesegeldDialog(rec) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `demand` | First button | d2_CurrentElementId is list item v of text 0x19c4. |
| `release` | Second button | List item v + 1. |
| `keep` | Third button | List item v + 2. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(rec) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `prisoner_found` | input | bool | 1 |  | gm_LookupEntityRecordById(rec+0x65) found the prisoner. |
| `ransom_pending` | input | bool | 0 |  | An action of type 0x3e already targets this prisoner. |
| `kidnap_action` | input | bool | 1 |  | An action of type 0x3d targets this prisoner. |
| `cls` | input | int | 2 | 0..5 | Prisoner field +0x1b1. Sets the ransom weight. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `weight_permille` | output | int | 0 |  | Share of the capped wealth asked as ransom, in thousandths. |
| `msgbox` | output | int | 0 | 0 = none, 1 = txt_TextEntries[0x19c8] prisoner missing, 2 = 0x19c9 ransom already demanded, 3 = txt_TextEntries[0x19ca] no kidnap action, 4 = 0x19c5 ransom demanded, 5 = 0x19c6 released, 6 = 0x19c7 kept | Text id of the last message box. |
| `outcome` | output | int | 0 | 0 = none, 1 = ransom action 0x3e sent, 2 = prisoner released | Command sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunLoesegeldDialog` | C source | RELOC | GOLDTL `0x005aeab0` | [`d2_RunLoesegeldDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunLoesegeldDialog.c) |

## Notes

- The file comment calls this the recruitable thief offer. The code checks actions 0x3e (ransom) and 0x3d and text ids 0x19c4 to 0x19c9. The reading as a ransom dialog follows the function name and the caller d2_RunKerkerZelleMenu (contact_LOESEGELD).
- GOLD reads the characters through g_slot_table (a macro in the C file). All three editions are RELOC.
