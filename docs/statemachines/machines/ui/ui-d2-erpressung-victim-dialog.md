# Erpressung (blackmail) confirmation dialog

Generated from [`data/ui/ui-d2-erpressung-victim-dialog.json`](../../data/ui/ui-d2-erpressung-victim-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The player has picked a victim and is asked whether to go through with the Erpressung (blackmail). d2_RunErpressungDialog calls this after the choice. Accepting rolls the evidence against a random number below 8: with enough evidence action 0x45, HE_ERPRESSUNG, starts with the player as blackmailer; otherwise the attempt costs favor and 2 action points. The form is privillegien\erpressung2. The machine id says victim, but the dialog belongs to the blackmailer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-erpressung-victim-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Erpressung (blackmail) confirmation dialog](../../svg/ui/ui-d2-erpressung-victim-dialog.svg)

```mermaid
stateDiagram-v2
    state "Dialog closed" as s0
    state "Question shown" as s1
    [*] --> s0
    s0 --> s1: open
    s1 --> s0: accept [evidence ≥ roll]
    s1 --> s0: accept
    s1 --> s0: decline
    s1 --> s0: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog closed |  | initial | No blackmail question is open. |  |
| Question shown |  | normal | Texts 0x1d57 and 0x1d58 name the victim and the two answers. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog closed | open |  | Question shown | The player's evidence against the victim is collected and the dialog is shown. | `result = 0` | `gs_CollectEvidenceForTarget` `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` | `gm_HandleErpressung.c:75` |
| 1 | Question shown | accept | `evidence >= roll` | Dialog closed | The evidence holds: action 0x45 is sent with the player as blackmailer (+0xac) and the picked person as victim (+0xb0), and the client waits for it. When the player's flag 0x100 is set, text 0x1d5a tells how long the hold lasts (now + 96 hours). | `result = 1` | `gm_RandomMod` `gm_AddTime` `cm_SendCopyEntityData` `cm_GetCommandStatus` `cm_StepCommandQueue` `cm_GetCommandResult` `io_FormatTextBuffer` `d2_ShowModalMessageBox` `d2_DestroyForm` | `gm_HandleErpressung.c:94` |
| 2 | Question shown | accept |  | Dialog closed | The evidence is too weak: the favor between the two drops by 26, the player loses 2 action points and text 0x1d59 reports the failure. | `result = 0` | `gm_RandomMod` `cm_RequestCopyEntityData` `cm_RequestModifyHealth` `io_FormatTextBuffer` `d2_ShowModalMessageBox` `d2_DestroyForm` | `gm_HandleErpressung.c:121` |
| 3 | Question shown | decline |  | Dialog closed | The player takes the second answer and nothing happens. | `result = 0` | `d2_DestroyForm` | `gm_HandleErpressung.c:129` |
| 4 | Question shown | right-click |  | Dialog closed | The dialog is dismissed without a decision. |  | `d2_DestroyForm` | `gm_HandleErpressung.c:134` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | gm_HandleErpressung(blackmailer, victim) | The player clicked a victim in the blackmail list. |
| `accept` | button action 2 (0 in GOLD) | The player picks the first answer and goes through with the blackmail. |
| `decline` | button action 1 | The player picks the second answer and drops the plan. |
| `right-click` | right mouse button released | The player dismisses the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `evidence` | input | int | 4 | 0..8 | Evidence the player holds against the victim, from gs_CollectEvidenceForTarget. |
| `roll` | input | int | 3 | 0..7 | gm_RandomMod(8), 0 to 7. |
| `result` | output | int | 0 |  | Return value: 1 when the blackmail was started, 0 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleErpressung` | C source | RELOC | GOLDTL `0x005d5670` | [`gm_HandleErpressung.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleErpressung.c) |

## Notes

- The roles follow from the packet: sender and +0x58 are the first argument, +0x5c the second, and he_StartDuellChallenge gives the first one the blackmailer's flag 0x100.
- A null argument, or a blackmailer (first argument) whose entity state byte +2 is not 6 or 7, returns 0 without a dialog (lines 70 to 75).
- ui-d2-erpressung-dialog is the victim list that opens this dialog (d2_RunErpressungDialog).
- GOLD uses button action 0 for the first answer and a literal form name address.
