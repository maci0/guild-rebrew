# Domizil skill payment dialog

Generated from [`data/ui/ui-d2-domizil-skill-dialog.json`](../../data/ui/ui-d2-domizil-skill-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Slider dialog that pays the owner of a workshop between a tenth and the full output score. The paid share sets a float value on the owner in proportion.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-domizil-skill-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 8 |  |

![Domizil skill payment dialog](../../svg/ui/ui-d2-domizil-skill-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Workshop has an owner?" as s1
    state "Amount slider shown" as s2
    state "Returned 1" as s3
    state "Returned 0" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s4: [!owner]
    s1 --> s2
    s2 --> s3: click-ok [can_pay]
    s2 --> s2: click-ok
    s2 --> s4: click-cancel
    s2 --> s4: right-click
    s2 --> s4: owner-lost
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Workshop has an owner? |  | choice | Without an owner there is nobody to pay. |  |
| Amount slider shown |  | normal | Text 0x403a with a slider from a tenth of the score up to the full score, in town currency units. |  |
| Returned 1 |  | final | The money went to the owner and the value was set. |  |
| Returned 0 |  | final | Nothing was paid. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Workshop has an owner? | The player asks for the service. | `ret = 0` | `ahm_CalcWorkshopOutputScore` `ahm_GetWorkshopOwner` | `d2_RunDomizilSkillDialog.c:48` |
| 1 | Workshop has an owner? | automatic | `!owner` | Returned 0 | The workshop has no owner, so there is nobody to pay and no dialog opens. |  |  | `d2_RunDomizilSkillDialog.c:51` |
| 2 | Workshop has an owner? | automatic |  | Amount slider shown | The workshop has an owner, so the player is asked how much to pay. The slider dialog opens. |  | `ahm_GetEssenceValue` `d2_LoadForm` `d2_SetElementValue` | `d2_RunDomizilSkillDialog.c:54` |
| 3 | Amount slider shown | click-ok | `can_pay` | Returned 1 | The player pays the chosen amount. The value sent is amount / score * essence value 3 * 0.75. | `ret = 1` | `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `ahm_SendSetFloatValue` `cm_RequestMoveCredits` | `d2_RunDomizilSkillDialog.c:86` |
| 4 | Amount slider shown | click-ok |  | Amount slider shown | The player cannot afford the chosen amount; the dialog stays. |  |  | `d2_RunDomizilSkillDialog.c:87` |
| 5 | Amount slider shown | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunDomizilSkillDialog.c:103` |
| 6 | Amount slider shown | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunDomizilSkillDialog.c:81` |
| 7 | Amount slider shown | owner-lost |  | Returned 0 | The dialog closes itself at once. |  | `main_RunFrameLoop` `d2_DestroyForm` | `d2_RunDomizilSkillDialog.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDomizilSkillDialog(e, unused) | The game calls this function. |
| `click-ok` | First item of text 0x403b | The player presses the OK entry. |
| `click-cancel` | Second item of text 0x403b | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `owner-lost` | ahm_GetWorkshopOwner returns null | The workshop loses its owner while the dialog is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner` | input | bool | 1 |  | ahm_GetWorkshopOwner(e) is not null. Read again every frame. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, slider amount, town). |
| `ret` | output | int | 0 |  | Return value: 1 when paid. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDomizilSkillDialog` | C source | RELOC | GOLDTL `0x00586800` | [`d2_RunDomizilSkillDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilSkillDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The ahm_ prefix and the float value are not explained by this file; the meaning of the service is unknown.
- Loop flags 0x677c7.
