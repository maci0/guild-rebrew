# Gesetz (law change) dialog

Generated from [`data/ui/ui-d2-gesetz-dialog.json`](../../data/ui/ui-d2-gesetz-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Privilege action that changes one law value. An AI actor validates the requested value and applies it directly. A player actor gets a form whose control depends on the law category and confirms with button 2; the result code 0x80 reports an accepted change.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gesetz-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Gesetz (law change) dialog](../../svg/ui/ui-d2-gesetz-dialog.svg)

```mermaid
stateDiagram-v2
    state "Request checks" as s0
    state "Returned 0x60∶ bad request" as s1
    state "Returned 0x20∶ AI lacks action points" as s2
    state "AI path∶ law set, returned 0" as s3
    state "Returned 0∶ no law entry or unknown category" as s4
    state "Form privillegien\gesetz open" as s5
    state "Form destroyed" as s6
    [*] --> s0
    s0 --> s1: call [(kind != 3 && kind != 4) || (kind == 4 && !have…]
    s0 --> s2: call [!human && points ＜ 2]
    s0 --> s1: call [!human && (!lawFound || !aiValueOk)]
    s0 --> s3: call [!human]
    s0 --> s4: call [!lawFound || category ＞ 3]
    s0 --> s5: call
    s5 --> s6: rmb
    s5 --> s6: btn2 [blockerOk && cmdOk]
    s5 --> s6: btn2 [blockerOk]
    s5 --> s6: btn1
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Request checks |  | initial | An office holder uses the privilege to change a town law; the request is checked before anything is shown. |  |
| Returned 0x60: bad request |  | final | The request does not describe a usable office action. Code 0x60 tells the privilege system the call was invalid. |  |
| Returned 0x20: AI lacks action points |  | final | A computer controlled character tried this privilege without enough action points. Code 0x20 tells the privilege system the action failed for that reason. |  |
| AI path: law set, returned 0 |  | final | A computer controlled office holder changed the law directly, paid 2 action points and used up the privilege. |  |
| Returned 0: no law entry or unknown category |  | final | The law could not be found or has an unknown kind, so the player gets no dialog. |  |
| Form privillegien\gesetz open |  | normal | Text 0x1ba9. Category 0 uses text 0x13d0 with a numeric control, 1 text 0x13da, 2 text 0x13e3 (toggle, no second control), 3 text 0x13e9. While open, the second control is enabled only when the chosen value differs from the current one. Loop flags 0x657c7. |  |
| Form destroyed |  | final | The Gesetz (law) dialog is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Request checks | call | `(kind != 3 && kind != 4) \|\| (kind == 4 && !haveOther) \|\| (level != 1 && level != 2)` | Returned 0x60: bad request | The privilege request names neither the actor's own office nor a valid other office holder, so it is refused. The request must also say which of the two law privileges (level 1 or 2) is being used. | `result = 0x60` |  | `0x005d6540` |
| 1 | Request checks | call | `!human && points < 2` | Returned 0x20: AI lacks action points | A computer controlled office holder lacks the action points this privilege costs, so nothing happens. | `result = 0x20` |  | `0x005d65d3` |
| 2 | Request checks | call | `!human && (!lawFound \|\| !aiValueOk)` | Returned 0x60: bad request | The computer player asked for a value that is unchanged or outside the allowed range of the law. | `result = 0x60` | `gm_GetLawEntry` | `0x005d65d3` |
| 3 | Request checks | call | `!human` | AI path: law set, returned 0 | The computer player sets the new law value at once, without any dialog. | `result = 0`<br>`usedFlag = level == 1 ? 0x80000 : 0x100000` | `gm_SetLawValue` `cm_RequestModifyHealth` `cm_RequestChangeBits` | `0x005d6613` |
| 4 | Request checks | call | `!lawFound \|\| category > 3` | Returned 0: no law entry or unknown category | For an unknown category the form was already loaded and is not destroyed. | `result = 0` | `gm_GetLawEntry` | `0x005d667c` |
| 5 | Request checks | call |  | Form privillegien\gesetz open | The player sees the law with its current setting and a control to choose a new one. |  | `d2_LoadForm` `io_AppendText` `d2_SetElementValue` | `0x005d66a9` |
| 6 | Form privillegien\gesetz open | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `0x005d682b` |
| 7 | Form privillegien\gesetz open | btn2 | `blockerOk && cmdOk` | Form destroyed | The new value is 1 minus the current value for category 2, else the control value minus the list base. The queue is stepped until the command has a status, then 2 action points are charged. | `result = 0x80`<br>`usedFlag = level == 1 ? 0x80000 : 0x100000` | `d2_CheckActionBlocker` `d2_GetControlValue` `gm_SetLawValue` `cm_GetCommandStatus` `cm_StepCommandQueue` `cm_RequestModifyHealth` `cm_RequestChangeBits` `d2_DestroyForm` | `0x005d6897` |
| 8 | Form privillegien\gesetz open | btn2 | `blockerOk` | Form destroyed | The law is not changed and the player pays nothing, yet the caller is told that it worked. gm_SetLawValue returned -1, but the result is still 0x80. | `result = 0x80` | `gm_SetLawValue` `d2_DestroyForm` | `0x005d68f5` |
| 9 | Form privillegien\gesetz open | btn1 |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `0x005d68f5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn2` | Button action 2 (confirm) | The player presses the confirm button (dialog button action 2). |
| `btn1` | Button action 1 (cancel) | The player presses the cancel button (dialog button action 1). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 3 | 3 = own office, 4 = office of another person | First field of the privilege request: whose office the privilege comes from. |
| `haveOther` | input | bool | 1 |  | request[0x87] is not null (kind 4). |
| `level` | input | int | 1 | 0..3 | request[0x85]: 1 selects flag 0x80000, 2 selects 0x100000 in field 0x1c8. |
| `human` | input | bool | 1 |  | Actor type byte +2 equals 6. |
| `points` | input | int | 2 | 0..30 | Actor action points (+0x194). |
| `lawFound` | input | bool | 1 |  | gm_GetLawEntry(request[1], rec) != 0. |
| `aiValueOk` | input | bool | 1 |  | AI path: the requested value differs from the current value and lies within minimum and maximum. |
| `category` | input | int | 0 | 0 = number with range, 1 = choice list 0x13dd, 2 = on/off toggle, 3 = choice list 0x13ec | Law category byte. |
| `blockerOk` | input | bool | 1 |  | d2_CheckActionBlocker(actor, 2) != 0. |
| `cmdOk` | input | bool | 1 |  | gm_SetLawValue returned a command handle other than -1. |
| `usedFlag` | output | int | 0 |  | Flag set in field 0x1c8 of the office holder. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowGesetzDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005d6540` | [`d2_ShowGesetzDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowGesetzDialog.c) |

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The C body uses confirm code 0 for GOLD and 2 for the other editions; only the GOLDTL value 2 was verified natively.
- When the action blocker refuses, button 2 does nothing and the form stays open.
