# Ehrerbietung (homage) dialog

Generated from [`data/ui/ui-d2-ehrerbietung-dialog.json`](../../data/ui/ui-d2-ehrerbietung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md) / [Zigeuner contact menu](ui-d2-contact-menu.md)

Zigeuner (gypsy camp) action that pays homage to a chosen person. The player picks a target, sets 2 to 8 points on a gauge and confirms; the target gains five times that in favour.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-ehrerbietung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Ehrerbietung (homage) dialog](../../svg/ui/ui-d2-ehrerbietung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Allowed?" as s1
    state "Target picked?" as s2
    state "Not opened" as s3
    state "Gauge shown" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s3: [!has_owner]
    s1 --> s3: [already_done]
    s1 --> s2
    s2 --> s3: [!target_picked]
    s2 --> s4
    s4 --> s5: click-ok [can_pay]
    s4 --> s4: click-ok
    s4 --> s5: click-cancel
    s4 --> s5: right-click
    s3 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Allowed? |  | choice | The building needs an owner and the player must not have used the action already. |  |
| Target picked? |  | choice | The target picker has run. |  |
| Not opened |  | final | No dialog: no owner, already used (a green message box says so) or no target picked. |  |
| Gauge shown |  | normal | Form Locations\zigeuner\blutrache. The text 0x420a is rewritten every frame with the target name and the current amount. |  |
| Closed |  | final | The form is destroyed and the camera mode ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Allowed? | The player clicks the homage contact. | `favour = 0` |  | `d2_RunEhrerbietungDialog.c:183` |
| 1 | Allowed? | automatic | `!has_owner` | Not opened | The building has no owner, so the action ends silently and the camera mode ends. |  | `d3_EndCameraAndUiMode` | `d2_RunEhrerbietungDialog.c:183` |
| 2 | Allowed? | automatic | `already_done` | Not opened | The player has paid homage already; a green message box says so. The camera mode is not ended on this path. |  | `d2_ShowGreenMessageBox` | `d2_RunEhrerbietungDialog.c:187` |
| 3 | Allowed? | automatic |  | Target picked? | The player is asked to pick a person. |  | `d2_OpenTargetPicker` | `d2_RunEhrerbietungDialog.c:198` |
| 4 | Target picked? | automatic | `!target_picked` | Not opened | The player picked nobody to pay homage to, so the dialog does not open. |  | `d3_EndCameraAndUiMode` | `d2_RunEhrerbietungDialog.c:199` |
| 5 | Target picked? | automatic |  | Gauge shown | The player picked a person and now sets how many points to spend on the homage. |  | `d2_LoadForm` `d2_AddWindowValueGauge` `d2_CreateButtonRow` | `d2_RunEhrerbietungDialog.c:203` |
| 6 | Gauge shown | click-ok | `can_pay` | Closed | The player spends the points. The used flag is set and a player controlled target gets message 0x420e. | `favour = amount * 5` | `d2_CheckActionBlocker` `cm_RequestChangeBits` `gm_ModifyHealth` `cm_RequestCopyEntityData` `he_PostEntityMessage` | `d2_RunEhrerbietungDialog.c:223` |
| 7 | Gauge shown | click-ok |  | Gauge shown | The player lacks the points; the dialog stays. |  |  | `d2_RunEhrerbietungDialog.c:223` |
| 8 | Gauge shown | click-cancel |  | Closed | The player presses the cancel button. |  |  | `d2_RunEhrerbietungDialog.c:253` |
| 9 | Gauge shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunEhrerbietungDialog.c:218` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunEhrerbietungDialog(entity) | The game calls this function. |
| `click-ok` | First row button | The player presses the OK entry. |
| `click-cancel` | Second row button | The player presses the second button of the row; the code compares d2_CurrentElementId with ids[1], not the action code. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_owner` | input | bool | 1 |  | The building owner slot is not 0xffff. |
| `already_done` | input | bool | 0 |  | Mask 0x20 of the local player's entity flags (+0x1cc): the player has paid homage already. |
| `target_picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `amount` | input | int | 2 | 2..8 | Gauge value. |
| `can_pay` | input | bool | 1 |  | d2_CheckActionBlocker(local player, amount) == 1. |
| `favour` | output | int | 0 |  | Value passed to cm_RequestCopyEntityData. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunEhrerbietungDialog` | C source | RELOC | GOLDTL `0x005e6360` | [`d2_RunEhrerbietungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunEhrerbietungDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The points are action points (+0x194): d2_CheckActionBlocker tests them and gm_ModifyHealth takes them off.
- GoldTL and GoldDETL at these addresses; GOLD has its own copy (0x005d96f0). Loop flags 0x677c7.
