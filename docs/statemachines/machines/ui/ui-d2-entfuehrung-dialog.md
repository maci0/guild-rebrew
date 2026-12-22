# Entfuehrung (kidnapping) dialog

Generated from [`data/ui/ui-d2-entfuehrung-dialog.json`](../../data/ui/ui-d2-entfuehrung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Diebesgilde action that kidnaps a person. After several checks a confirm dialog opens; confirming needs at least one available henchman, costs 3 action points and records a crime.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-entfuehrung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Entfuehrung (kidnapping) dialog](../../svg/ui/ui-d2-entfuehrung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Checks" as s1
    state "Returned 0 without dialog" as s2
    state "Confirmation shown" as s3
    state "Returned 1" as s4
    state "Returned 0" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [!allowed]
    s1 --> s2: [protected]
    s1 --> s2: [!hideout]
    s1 --> s3
    s3 --> s4: click-confirm [henchmen ＞ 0]
    s3 --> s3: click-confirm
    s3 --> s5: click-cancel
    s3 --> s5: right-click
    s2 --> [*]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Checks |  | choice | The entry checks decide whether a dialog appears. |  |
| Returned 0 without dialog |  | final | The action is not possible. A protected target is announced with text 0x19ba. |  |
| Confirmation shown |  | normal | Form locations\diebesgilde\diebesgilde_entfuehrung with the target name and the cost of 3. |  |
| Returned 1 |  | final | The kidnapping is under way; the worker voice plays and the selection is cleared. |  |
| Returned 0 |  | final | The player backed out. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Checks | The player chooses a victim. | `ret = 0` | `d2_CheckActionBlocker` | `d2_RunEntfuehrungDialog.c:61` |
| 1 | Checks | automatic | `!allowed` | Returned 0 without dialog | No target, too few action points, or the target is inside a building it owns; the function returns without a message. |  |  | `d2_RunEntfuehrungDialog.c:61` |
| 2 | Checks | automatic | `protected` | Returned 0 without dialog | The target is protected; message 0x19ba with the target's name says so. |  | `d2_ShowModalMessageBox` | `d2_RunEntfuehrungDialog.c:67` |
| 3 | Checks | automatic | `!hideout` | Returned 0 without dialog | The target has no building at +0x170 and none is found within range 100, so there is nowhere to take the victim; the function returns without a message. |  | `ai_FindEntityInFavorRange` | `d2_RunEntfuehrungDialog.c:72` |
| 4 | Checks | automatic |  | Confirmation shown | All checks passed, so the player is asked to confirm. |  | `gm_StartFilteredEntitySearch` `d2_LoadForm` | `d2_RunEntfuehrungDialog.c:84` |
| 5 | Confirmation shown | click-confirm | `henchmen > 0` | Returned 1 | Message 0x3c goes out with the victim, the hideout and the henchmen. Crime type 0x1a is recorded. The close request is 3, which also ends the two enclosing frame loops. | `ret = 1` | `cm_SendCopyEntityData` `cm_RequestModifyHealth` `gm_TryRecordCrime` `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` | `d2_RunEntfuehrungDialog.c:124` |
| 6 | Confirmation shown | click-confirm |  | Confirmation shown | No henchman is available; a message box says so and the dialog stays. |  | `d2_ShowModalMessageBox` | `d2_RunEntfuehrungDialog.c:120` |
| 7 | Confirmation shown | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunEntfuehrungDialog.c:142` |
| 8 | Confirmation shown | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunEntfuehrungDialog.c:94` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunEntfuehrungDialog(target) | The game calls this function. |
| `click-confirm` | First item of text 0x19b9 | The player clicks this control of the dialog. |
| `click-cancel` | Second item of text 0x19b9 | The player presses the cancel entry; the code compares d2_CurrentElementId with the second list item, not the action code. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `allowed` | input | bool | 1 |  | A target exists, d2_CheckActionBlocker(player, 3) passes and the target is not inside a building it owns. |
| `protected` | input | bool | 0 |  | Target byte +0x1b1 is nonzero. |
| `hideout` | input | bool | 1 |  | Target field +0x170 is set or ai_FindEntityInFavorRange finds a building. |
| `henchmen` | input | int | 1 | 0..8 | Persons with the selection mark (entity byte +0x188) set, scanned over all 768 slots; their ids fill the message slots from +0x38. |
| `ret` | output | int | 0 |  | Return value: 1 when the kidnapping was ordered. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunEntfuehrungDialog` | C source | RELOC | GOLDTL `0x005ae6a0` | [`d2_RunEntfuehrungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunEntfuehrungDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The henchman marker is byte 0x0c of the block at +0x17c, that is entity byte +0x188, the selection mark the worker rows of the player bar set when the player ticks a worker (ui-d2-building-worker-row). The kidnappers are therefore the persons the player has selected. The loop (d2_RunEntfuehrungDialog.c:113 to 116) has no upper bound: a ninth selected person would overwrite the message fields from +0x58 on (victim, hideout). With nobody selected the box txt_TextEntries[0x19e3] (pointer 0x14abaac) is shown.
- GoldTL and GoldDETL only. Loop flags 0x677c7.
