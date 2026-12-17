# Worker training and regeneration dialog

Generated from [`data/ui/ui-d2-worker-training-dialog.json`](../../data/ui/ui-d2-worker-training-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Guard building dialog with three rows: two training kinds (action 0x16 with kind 2 and 3) and regeneration (action 0x6c). With workers selected, a row click assigns them, at most 3 trainees in total. Without a selection, a row click selects the workers already in that activity.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-worker-training-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Worker training and regeneration dialog](../../svg/ui/ui-d2-worker-training-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Form open" as s0
    state "Message g_14abc44∶ nobody could be assigned" as s1
    state "Message 0x1a4a∶ limit of 3" as s2
    state "Form destroyed" as s3
    [*] --> s0
    s0 --> s0: rmb [selected != 0]
    s0 --> s3: rmb
    s0 --> s1: row0 [row0 && selected != 0 && !workersSel && busy ==…]
    s0 --> s2: row0 [row0 && selected != 0 && workersSel && busy + s…]
    s0 --> s0: row0 [row0 && selected != 0]
    s0 --> s0: row0 [row0]
    s0 --> s1: row1 [row1 && selected != 0 && !workersSel && busy ==…]
    s0 --> s2: row1 [row1 && selected != 0 && workersSel && busy + s…]
    s0 --> s0: row1 [row1 && selected != 0]
    s0 --> s0: row1 [row1]
    s0 --> s1: row2 [row2 && selected != 0 && !workersSel && busy ==…]
    s0 --> s0: row2 [row2 && selected != 0]
    s0 --> s0: row2 [row2]
    s1 --> s0: ok
    s2 --> s0: ok
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open |  | initial | Each frame recounts the running actions 0x16 (per kind) and 0x6c of the building and prints the three counters. The background alpha fades in to 0.4. Loop flags 0x677c7. |  |
| Message g_14abc44: nobody could be assigned |  | normal | The player is told that nobody suitable is selected. |  |
| Message 0x1a4a: limit of 3 |  | normal | The player is told that only three people can train at once. |  |
| Form destroyed |  | final | d2_RestoreHudAfterDialog, d2_DestroyForm, d3_EndCameraAndUiMode, then the selection is cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open | rmb | `selected != 0` | Form open | With workers selected the right click only clears the selection. | `selected = 0` | `CountDisplayCounters` `sv_ClearObjectSelection` | `0x005c7bfc` |
| 1 | Form open | rmb |  | Form destroyed | With nobody selected, the right click closes the training dialog. |  | `d2_RestoreHudAfterDialog` `d2_DestroyForm` `d3_EndCameraAndUiMode` `sv_ClearObjectSelection` | `0x005c7bf0` |
| 2 | Form open | row0 | `row0 && selected != 0 && !workersSel && busy == 0` | Message g_14abc44: nobody could be assigned | The counter is 0 after the loop: nothing was running and no entity record had its selected byte set. | `sent = 0`<br>`textId = 0` | `d2_ShowModalMessageBox` | `0x005c7f1c` |
| 3 | Form open | row0 | `row0 && selected != 0 && workersSel && busy + selected > 3` | Message 0x1a4a: limit of 3 | The loop stops with the counter forced to 4 when the limit of 3 is reached before all selected workers are assigned. | `sent = max(0, 3 - busy)`<br>`textId = 0x1a4a`<br>`selected = 0` | `he_AssignActionSlot` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` `d2_ShowModalMessageBox` | `0x005c7eeb` |
| 4 | Form open | row0 | `row0 && selected != 0` | Form open | Command 0x16 with kind byte 2 for each selected worker. | `sent = workersSel ? selected : 0`<br>`selected = 0` | `he_AssignActionSlot` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` | `0x005c7eeb` |
| 5 | Form open | row0 | `row0` | Form open | No selection: every worker in training kind 2 gets its selected byte +0x188 set. |  | `he_StartHandlungSearch` `gm_LookupEntityRecordById` | `0x005c7fd4` |
| 6 | Form open | row1 | `row1 && selected != 0 && !workersSel && busy == 0` | Message g_14abc44: nobody could be assigned | The counter is 0 after the loop: nothing was running and no entity record had its selected byte set. | `sent = 0`<br>`textId = 0` | `d2_ShowModalMessageBox` | `0x005c7f1c` |
| 7 | Form open | row1 | `row1 && selected != 0 && workersSel && busy + selected > 3` | Message 0x1a4a: limit of 3 | The loop stops with the counter forced to 4 when the limit of 3 is reached before all selected workers are assigned. | `sent = max(0, 3 - busy)`<br>`textId = 0x1a4a`<br>`selected = 0` | `he_AssignActionSlot` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` `d2_ShowModalMessageBox` | `0x005c7eeb` |
| 8 | Form open | row1 | `row1 && selected != 0` | Form open | Command 0x16 with kind byte 3 for each selected worker. | `sent = workersSel ? selected : 0`<br>`selected = 0` | `he_AssignActionSlot` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` | `0x005c7eeb` |
| 9 | Form open | row1 | `row1` | Form open | No selection: every worker in training kind 3 gets its selected byte +0x188 set. |  | `he_StartHandlungSearch` `gm_LookupEntityRecordById` | `0x005c7fd4` |
| 10 | Form open | row2 | `row2 && selected != 0 && !workersSel && busy == 0` | Message g_14abc44: nobody could be assigned | The regeneration row was clicked but no worker is actually selected. | `sent = 0`<br>`textId = 0` | `d2_ShowModalMessageBox` | `0x005c7f1c` |
| 11 | Form open | row2 | `row2 && selected != 0` | Form open | Command 0x6c per selected worker until the counter reaches 3, carrying the selected building id unless its first word is 0xfd. No limit message on this row unless the counter was already above 3. | `sent = workersSel ? min(selected, max(0, 3 - busy)) : 0`<br>`selected = 0` | `he_AssignActionSlot` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` | `0x005c7de1` |
| 12 | Form open | row2 | `row2` | Form open | No selection: every worker in action 0x6c gets selected. |  | `he_StartHandlungSearch` `gm_LookupEntityRecordById` | `0x005c801d` |
| 13 | Message g_14abc44: nobody could be assigned | ok |  | Form open | The player acknowledges the message and the flow moves on. |  |  | `0x005c7f1c` |
| 14 | Message 0x1a4a: limit of 3 | ok |  | Form open | The player acknowledges the message and the flow moves on. |  |  | `0x005c7f6d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `row0` | Row 0 clicked (training kind 2, text 0x16b9) | The player clicks the first training row. |
| `row1` | Row 1 clicked (training kind 3, text 0x16ba) | The player clicks the second training row. |
| `row2` | Row 2 clicked (regeneration) | The player clicks the regeneration row. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selected` | input | int | 1 | 0..10 | CountDisplayCounters(): number of selected workers. |
| `busy` | input | int | 0 | 0..3 | Running trainings of kind 2 plus kind 3 in this building. |
| `row0` | input | bool | 1 |  | Upgrade 0x35 (straw dummy) present: row 0 enabled. |
| `row1` | input | bool | 1 |  | Upgrade 0x34 (target) present: row 1 enabled. |
| `row2` | input | bool | 1 |  | Row 2 enabled: building category 4 needs upgrade 0x5d, category 0x10 needs 0x5e, other categories always. |
| `workersSel` | input | bool | 1 |  | At least one entity record has its selected byte +0x188 set. |
| `sent` | output | int | 0 |  | Commands sent by the last row click. |
| `textId` | output | int | 0 |  | Last message box text id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWorkerTrainingDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c79a0` | [`d2_RunWorkerTrainingDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorkerTrainingDialog.c) |

## Findings

Native code differs from the recovered C source here.

- d2_RunWorkerTrainingDialog.c:221-226 counts each running action 0x6c twice per loop pass (two increments and two he_fn_Handlung calls); native GoldTL 0x005c7c60-0x005c7c68 increments once per record, so the regeneration row shows the true count. A matched fix was tried on 2026-12-18: with the single count, an int sum, the button test before CountDisplayCounters and sum passed to d2_ShowModalMessageBox the object is 1764 bytes (99.42%); the rest is the kind dispatch (native tests i against 0 then 1), and every C form producing it spills out[i*3] to the stack. Flag and qualifier sweeps were not tried.

## Notes

- Transitions were read from the GOLDTL native code (function status NEAR_MATCHING); the C body in the repository agrees with the native control flow where it was compared.
- The limit counter starts as kind 2 plus kind 3 trainings. For rows 0 and 1 a selected worker who is already in action 0x16 lowers the counter by one before the limit test; the guards here ignore that correction.
- The message g_14abc44 is shown only when the counter is 0 after the assignment loop.
- A disabled row has its control disabled by d2_SetElementEnabled; the click guards model that.
- GOLDDETL address is 0x005a9840; GOLD has no entry in functions.tsv.
