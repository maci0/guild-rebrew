# High office privilege entry

Generated from [`data/ui/ui-d2-high-office-privilege-dialog.json`](../../data/ui/ui-d2-high-office-privilege-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Office, title and council screens](map-ui-office.md)

Entry for the special privilege of the four guild master titles (grade 0x1e to 0x21). After an eligibility check it routes to the dialog that belongs to the player's title.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-high-office-privilege-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![High office privilege entry](../../svg/ui/ui-d2-high-office-privilege-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not called" as s0
    state "Eligible?" as s1
    state "Which title?" as s2
    state "d2_OpenTargetPicker" as s3
    state "d2_RunAmtChamberMenu (discord)" as s4
    state "d2_RunAmtChamberMenu (feud)" as s5
    state "Returned" as s6
    [*] --> s0
    s0 --> s1: open
    s1 --> s6: [eligibility == -1]
    s1 --> s6: [eligibility != 1]
    s1 --> s2
    s2 --> s3: [grade == 0x1e]
    s2 --> s4: [grade == 0x1f || grade == 0x21]
    s2 --> s5: [grade == 0x20]
    s2 --> s6
    s3 --> s6: sub-closed
    s4 --> s6: sub-closed
    s5 --> s6: sub-closed
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Eligible? |  | choice | The privilege has preconditions checked by the office code. |  |
| Which title? |  | choice | Each master title has its own privilege. |  |
| d2_OpenTargetPicker |  | normal | Person picker whose pick is handled by d2_RunOfficeDismissalDialog. |  |
| d2_RunAmtChamberMenu (discord) |  | normal | Office chamber menu with d2_RunOfficeDiscordDialog as handler. |  |
| d2_RunAmtChamberMenu (feud) |  | normal | Office chamber menu with d2_RunOfficeFeudDialog as handler. |  |
| Returned |  | final | Control goes back to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Eligible? | The player uses the privilege action. |  | `amt_CheckHighOfficeEligibility` | `d2_RunHighOfficePrivilegeDialog:7` |
| 1 | Eligible? | automatic | `eligibility == -1` | Returned | The standard 'action failed' message is shown. |  | `d2_ShowModalMessageBox` | `d2_RunHighOfficePrivilegeDialog:10` |
| 2 | Eligible? | automatic | `eligibility != 1` | Returned | d2_CheckActionBlocker(player, 8) shows text 0x74 in a message box when the player has fewer than 8 points at +0x194 (result -2). For result 0 with 8 or more points nothing is shown and the function returns. |  | `d2_CheckActionBlocker` | `d2_RunHighOfficePrivilegeDialog:13` |
| 3 | Eligible? | automatic |  | Which title? | The player may use the privilege. The guild master title now decides which dialog opens. |  |  | `d2_RunHighOfficePrivilegeDialog:16` |
| 4 | Which title? | automatic | `grade == 0x1e` | d2_OpenTargetPicker | This master may dismiss an office holder. |  | `d2_OpenTargetPicker` | `d2_RunHighOfficePrivilegeDialog:22` |
| 5 | Which title? | automatic | `grade == 0x1f \|\| grade == 0x21` | d2_RunAmtChamberMenu (discord) | These masters may sow discord in an office chamber. |  | `d2_RunAmtChamberMenu` | `d2_RunHighOfficePrivilegeDialog:25` |
| 6 | Which title? | automatic | `grade == 0x20` | d2_RunAmtChamberMenu (feud) | This master may try to win the favour of an office group. The callee name d2_RunOfficeFeudDialog says feud, but the action raises relations. |  | `d2_RunAmtChamberMenu` | `d2_RunHighOfficePrivilegeDialog:28` |
| 7 | Which title? | automatic |  | Returned | Any other grade has no privilege; only the camera mode is ended. Not reachable in practice: eligibility 1 requires a grade from 0x1e to 0x21. |  | `d3_EndCameraAndUiMode` | `d2_RunHighOfficePrivilegeDialog:30` |
| 8 | d2_OpenTargetPicker | sub-closed |  | Returned | The privilege dialog has returned; camera and UI mode end and control goes back to the caller. |  | `d3_EndCameraAndUiMode` | `d2_RunHighOfficePrivilegeDialog:30` |
| 9 | d2_RunAmtChamberMenu (discord) | sub-closed |  | Returned | The privilege dialog has returned; camera and UI mode end and control goes back to the caller. |  | `d3_EndCameraAndUiMode` | `d2_RunHighOfficePrivilegeDialog:30` |
| 10 | d2_RunAmtChamberMenu (feud) | sub-closed |  | Returned | The privilege dialog has returned; camera and UI mode end and control goes back to the caller. |  | `d3_EndCameraAndUiMode` | `d2_RunHighOfficePrivilegeDialog:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunHighOfficePrivilegeDialog() | The game calls this function. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligibility` | input | int | 1 | 0 = no guild master title, no guild house of that class, house flagged (mask 1 at +0x5a) or house level below 3, 1 = may use the privilege, -1 = privilege already used this round (mask 0x10000000 at entity +0x1c8), -2 = fewer than 8 points at entity +0x194 | amt_CheckHighOfficeEligibility for the local player (amt_CheckHighOfficeEligibility:1, RELOC). |
| `grade` | input | int | 30 | 30 = 0x1e dismissal, 31 = 0x1f discord, 32 = 0x20 feud, 33 = 0x21 discord | role_flags[4] of the local player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunHighOfficePrivilegeDialog` | C source | RELOC | GOLDTL `0x005aac20` | [`d2_RunHighOfficePrivilegeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunHighOfficePrivilegeDialog.c) |

## Notes

- Guild offices 0x1e, 0x1f, 0x20 and 0x21 belong to building classes 0x17, 0x18, 0x19 and 0x1a in that order (gm_GetBuildingTypeCategory groups these four classes as category 5, gm_GetBuildingTypeCategory:32); the Gildenkasse dialog uses the same pairing.
- The English names dismissal, discord and feud come from the callee names. Dismissal and discord fit the effect; the feud dialog raises the relation to the office holders instead (see amt-zunft-office-action).
