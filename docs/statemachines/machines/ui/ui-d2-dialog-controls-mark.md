# Hide and restore the controls of open forms

Generated from [`data/ui/ui-d2-dialog-controls-mark.json`](../../data/ui/ui-d2-dialog-controls-mark.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

d2_MarkDialogFormControls(1) hides every control that belongs to a used form with +0x1a0 set and is not hidden yet, and remembers those control ids in d2_MarkedDialogControlIds. d2_MarkDialogFormControls(0) shows exactly the remembered controls again. The progress overlay, the town view fade and the pause screen use it to clear open dialogs off the screen and bring them back.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-dialog-controls-mark)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 5 | `d2_MarkedDialogControlCount` |

Reviewed: a second reader compared every transition with the code.

![Hide and restore the controls of open forms](../../svg/ui/ui-d2-dialog-controls-mark.svg)

```mermaid
stateDiagram-v2
    state "Nothing remembered" as s0
    state "Controls hidden" as s1
    state "Controls shown again" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: mark [visible_controls ＞ 0]
    any_state --> s0: mark [visible_controls == 0]
    s1 --> s2: restore
    s2 --> s2: restore
    s0 --> s0: restore
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing remembered | `0` | initial | The id list is empty; a restore call changes nothing. |  |
| Controls hidden |  | normal | The remembered controls have their hide flag set (+0x48 in GoldTL and GoldDETL, +0x38 in GOLD), so the render loop skips them. |  |
| Controls shown again |  | normal | The hide flags of the remembered controls were cleared. The count is kept, so a second restore clears the same flags again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | mark | `visible_controls > 0` | Controls hidden | The list is restarted and every matching control is hidden and remembered. Controls that were already hidden are not remembered, so a restore leaves them hidden. | `marked = visible_controls` |  | `d2_MarkDialogFormControls.c:91` |
| 1 | any state | mark | `visible_controls == 0` | Nothing remembered | No form control is visible; the list is emptied. A second mark before a restore also ends here when the first mark hid everything, which drops the ids the first mark remembered. | `marked = 0` |  | `d2_MarkDialogFormControls.c:91` |
| 2 | Controls hidden | restore |  | Controls shown again | Every remembered control's hide flag is cleared. |  |  | `d2_MarkDialogFormControls.c:107` |
| 3 | Controls shown again | restore |  | Controls shown again | The same ids are shown again; ids that now belong to other controls are shown too. |  |  | `d2_MarkDialogFormControls.c:107` |
| 4 | Nothing remembered | restore |  | Nothing remembered | Nothing is remembered. |  |  | `d2_MarkDialogFormControls.c:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `mark` | d2_MarkDialogFormControls(1) | Called from ls_QuickSave.c:27, d2_UpdateProgressOverlay.c:107 and d2_EnterMenuScreen.c:33. |
| `restore` | d2_MarkDialogFormControls(0) | Called from d2_UpdateProgressOverlay.c:130, d2_RestoreHudAfterPause.c:47 and d2_RestoreHudAfterPause.c:46. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `marked` | internal | int | 0 | 0.. | d2_MarkedDialogControlCount, the number of control ids remembered by the last mark call. |
| `visible_controls` | input | int | 0 | 0.. | Number of controls with a nonzero kind whose owner form (+0x50) is a used form with +0x1a0 set and whose hide flag is 0 at the time of the mark call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_MarkDialogFormControls` | C source | RELOC | GOLDTL `0x00533cf0` | [`d2_MarkDialogFormControls.c`](../../../../src/Develop/Units/d2.v1/d2_MarkDialogFormControls.c) |

## Notes

- The restore does not check that the remembered controls still exist or still belong to the same form; a control slot freed and reused between mark and restore gets its hide flag cleared.
- All editions store the ids as 16 bit values (GoldTL 0x00533d49). GOLD scans 0x300 controls and reads the owner form at +0x40 and the hide flag at +0x38; GoldTL scans d2_ELEMENT_CAPACITY controls with owner +0x50 and hide flag +0x48.
- The +0x1a0 form field is set to 1 by d2_LoadForm together with the used flag; what else writes it was not traced.
