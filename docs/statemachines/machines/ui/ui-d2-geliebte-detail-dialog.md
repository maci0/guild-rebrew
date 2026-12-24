# Geliebte (lover) detail dialog

Generated from [`data/ui/ui-d2-geliebte-detail-dialog.json`](../../data/ui/ui-d2-geliebte-detail-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Card of one lover of the player with two buttons: end the affair, or use the lover to make a chosen person an enemy (_MN_GELIEBTE_VERFEINDEN, "Create enmity"). The dialog closes by itself when the affair Handlung or the lover no longer exists.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-geliebte-detail-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Geliebte (lover) detail dialog](../../svg/ui/ui-d2-geliebte-detail-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Lover card shown" as s1
    state "End affair confirmed?" as s2
    state "Target and confirmation?" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s4: affair-gone [!affair_exists]
    s1 --> s4: right-click
    s1 --> s2: click-end
    s2 --> s4: [confirmed]
    s2 --> s1
    s1 --> s3: click-send [cooldown_over]
    s3 --> s4: [target_picked && confirmed && can_act]
    s3 --> s1
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Lover card shown |  | normal | Form locations\wohnsitz\geliebte2 with the lover's name, person card and two buttons. |  |
| End affair confirmed? |  | choice | A yes/no box asked whether to leave the lover. Text 0x1a58 ("Your lover") is used when byte +0xa9 of the local player record is set, else 0x1a57 ("Your mistress"); the byte only picks the wording. |  |
| Target and confirmation? |  | choice | The player picked a person and was asked with text 0x1a5b ("Create enmity": use the lover to make the lover and that person enemies) whether to go ahead. |  |
| Closed |  | final | The form is destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Lover card shown | The player clicks a lover in the lover list. |  | `d2_LoadForm` `d2_CreateButtonRow` `d2_BuildPersonStatusDesc` `d2_DrawPersonCard` | `d2_RunGeliebteDetailDialog.c:70` |
| 1 | Lover card shown | affair-gone | `!affair_exists` | Closed | The lover died or the affair ended elsewhere, so there is nothing to show. |  |  | `d2_RunGeliebteDetailDialog.c:151` |
| 2 | Lover card shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunGeliebteDetailDialog.c:151` |
| 3 | Lover card shown | click-end |  | End affair confirmed? | The player wants to end the affair. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunGeliebteDetailDialog.c:100` |
| 4 | End affair confirmed? | automatic | `confirmed` | Closed | The affair Handlung is updated with command mode 1 and the dialog waits for the command before closing. |  | `cm_SendSetHE` `cm_GetCommandStatus` | `d2_RunGeliebteDetailDialog.c:108` |
| 5 | End affair confirmed? | automatic |  | Lover card shown | The player answers no and keeps the lover. The card stays open. |  |  | `d2_RunGeliebteDetailDialog.c:107` |
| 6 | Lover card shown | click-send | `cooldown_over` | Target and confirmation? | The player picks the person the lover should fall out with. Picker texts 0x1a53 and 0x1a54. |  | `d2_OpenTargetPicker` `d2_ShowModalMessageBox` | `d2_RunGeliebteDetailDialog.c:118` |
| 7 | Target and confirmation? | automatic | `target_picked && confirmed && can_act` | Closed | The order costs 2 action points; the Handlung is sent with mode 3 and gm_ModifyHealth is called with -2 for the player. The target's favour toward the lover drops by 33. |  | `cm_SendSetHE` `gm_ModifyHealth` `cm_RequestCopyEntityData` | `d2_RunGeliebteDetailDialog.c:135` |
| 8 | Target and confirmation? | automatic |  | Lover card shown | No target, no confirmation or too few action points. |  |  | `d2_RunGeliebteDetailDialog.c:127` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGeliebteDetailDialog(player, partner, action) | The game calls this function. |
| `click-end` | First button | The player clicks this control of the dialog. |
| `click-send` | Second button | The player clicks this control of the dialog. |
| `affair-gone` | Affair no longer exists | Checked every frame. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `affair_exists` | input | bool | 1 |  | The lover's entity record exists and the affair Handlung is still found. |
| `cooldown_over` | input | bool | 1 |  | The action record's time stamp f_bc is earlier than the current game time; enables the second button. |
| `confirmed` | input | bool | 1 |  | The modal yes/no box returned nonzero. |
| `target_picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a person. |
| `can_act` | input | bool | 1 |  | d2_CheckActionBlocker(player, 2) is nonzero: 2 action points are available. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGeliebteDetailDialog` | C source | RELOC | GOLDTL `0x0059fa80` | [`d2_RunGeliebteDetailDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGeliebteDetailDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The second button is disabled while the action record's f_bc is not in the past (lines 95 to 100). d2_SetElementEnabled(id, 0) sets control field +0x4c, and d2_HitTestGui (GOLDTL 0x0046aee0, RELOC) sets d2_CurrentElementId to -1 for a control with +0x4c set, so a click on the disabled button never matches id_b.
- gm_ModifyHealth(-2) sends cmdt_MODIFY_HEALTH; cm_ExModifyHealth (GOLDTL 0x004cd620, RELOC) adds the delta to entity field +0x194 clamped to 0..50, the field d2_CheckActionBlocker(player, 2) tests. cm_RequestCopyEntityData(target, lover, -33, 1) sends command 0x1b; the server handler cm_ExCopyEntityData (SERVER 0x1000ec00, EXACT), mode 1, adds -33 to g_relationship_matrix_primary[target slot * 0x300 + lover slot] clamped to -127..127, then adds that result to the same entry of g_relationship_matrix_secondary, clamped the same way.
- Loop flags 0x677c7.
