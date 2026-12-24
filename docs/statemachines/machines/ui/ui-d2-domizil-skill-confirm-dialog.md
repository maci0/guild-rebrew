# Domizil skill confirm dialog

Generated from [`data/ui/ui-d2-domizil-skill-confirm-dialog.json`](../../data/ui/ui-d2-domizil-skill-confirm-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Yes or no question for one of four Domizil (residence) skill actions. Yes is greyed out while an action is already in progress or for kind 3; a yes sends action type 0x97 (the alchemist's essence boost) with a random work time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-domizil-skill-confirm-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Domizil skill confirm dialog](../../svg/ui/ui-d2-domizil-skill-confirm-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Question shown" as s1
    state "Returned 1" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-yes [!in_progress && kind != 3]
    s1 --> s2: click-no
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Question shown |  | normal | Form Locations\Domizil\skill with the action name and description. The cost line 0x4046 appears only when yes is allowed. |  |
| Returned 1 |  | final | The dialog is gone. The return value is 1 whatever was answered. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Question shown | The player picked a skill action in the residence. | `sent = 0` | `he_GetActionProgress` `d2_LoadForm` `d2_SetElementEnabled` | `d2_RunDomizilSkillConfirmDialog:12` |
| 1 | Question shown | click-yes | `!in_progress && kind != 3` | Returned 1 | The player starts the action. The request asks for 1000 to 2439 minutes of work: the value becomes the countdown of action 0x97 (+0xbc, copied to +0xb8 by he_StartAhmBoostEssence), not a delay before the start. ahm_ConsumeEssenceCapacity can lower it to the remaining essence capacity first. | `sent = 1` | `gm_RandomMod` `cm_SendCopyEntityData` | `d2_RunDomizilSkillConfirmDialog:41` |
| 2 | Question shown | click-no |  | Returned 1 | The player declines, so the action is not started. |  |  | `d2_RunDomizilSkillConfirmDialog:53` |
| 3 | Question shown | right-click |  | Returned 1 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunDomizilSkillConfirmDialog:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDomizilSkillConfirmDialog(entity, who, kind) | The game calls this function. |
| `click-yes` | First item of text 0x4047 | The player clicks this control of the dialog. |
| `click-no` | Second item of text 0x4047 | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_progress` | input | bool | 0 |  | he_GetActionProgress(entity) is nonzero: an action already runs. |
| `kind` | input | int | 0 | 0..3 | Third argument, selects texts 0x4172 + kind and 0x4176 + kind. |
| `sent` | output | bool | 0 |  | Message 0x97 was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDomizilSkillConfirmDialog` | C source | RELOC | GOLDTL `0x005865f0` | [`d2_RunDomizilSkillConfirmDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilSkillConfirmDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The guard on yes models the disabled button (d2_RunDomizilSkillConfirmDialog:33); the click handler itself does not test it.
- Why kind 3 can never be confirmed is not visible here. Loop flags 0x677c7.
