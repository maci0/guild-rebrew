# Church sermon dialog

Generated from [`data/ui/ui-d2-church-sermon-dialog.json`](../../data/ui/ui-d2-church-sermon-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Owner dialog of the Kirche (church) for the Predigt (sermon) object. The dialog state mirrors the sermon object: not prepared, prepared without target, or aimed at a person. Every 100 game ticks the state is read again from the object.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-church-sermon-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 9 | 20 | `local state` |

Reviewed: a second reader compared every transition with the code.

![Church sermon dialog](../../svg/ui/ui-d2-church-sermon-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Own church?" as s1
    state "Sermon object state?" as s2
    state "Returned at once" as s3
    state "0 Not prepared" as s4
    state "1 Prepared, no target" as s5
    state "2 Target chosen" as s6
    state "3 Object lost" as s7
    state "Closed" as s8
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: open
    s1 --> s3: [!is_owner]
    s1 --> s2
    s2 --> s4: [!prepared]
    s2 --> s6: [has_target]
    s2 --> s5
    s4 --> s5: click-prepare [not_blocked]
    s5 --> s6: click-choose [!busy && target_picked]
    s6 --> s5: click-withdraw [!busy]
    s4 --> s7: tick [!object_ok]
    s5 --> s7: tick [!object_ok]
    s6 --> s7: tick [!object_ok]
    s5 --> s4: tick [!prepared]
    s6 --> s4: tick [!prepared]
    s4 --> s6: tick [prepared && has_target]
    s5 --> s6: tick [has_target]
    s4 --> s5: tick [prepared]
    s7 --> s8
    any_state --> s8: click-cancel
    any_state --> s8: right-click
    s3 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Own church? |  | choice | Only the owner of the church may plan a sermon. |  |
| Sermon object state? |  | choice | Reads how far the sermon is planned. |  |
| Returned at once |  | final | The church is not the player's, so nothing is shown. |  |
| 0 Not prepared | `0` | normal | Text 0x19a5 and the prepare button. |  |
| 1 Prepared, no target | `1` | normal | Text 0x19a0 and the choose target button. |  |
| 2 Target chosen | `2` | normal | Text 0x198e with two random phrase indexes and the person card of the target. Withdraw button. |  |
| 3 Object lost | `3` | choice | The sermon object is gone or the church no longer belongs to the local player, so the dialog has nothing left to show. Set at refresh; the same frame requests the close. |  |
| Closed |  | final | d2_DestroyForm and d3_EndCameraAndUiMode. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Own church? | The game calls the function, which starts this dialog. |  |  | `d2_RunChurchSermonDialog.c:157` |
| 1 | Own church? | automatic | `!is_owner` | Returned at once | The church belongs to someone else. |  |  | `d2_RunChurchSermonDialog.c:157` |
| 2 | Own church? | automatic |  | Sermon object state? | A missing sermon object (entity kind 0x1b5 in the building inventory) is allocated first and a missing Handlung of type 0x2b is requested; both waits pump the command queue. |  | `gm_QueryEntities` `cm_RequestAllocThemaPredigt` `he_StartHandlungSearch` `cm_SendCopyEntityData` `d2_LoadForm` | `d2_RunChurchSermonDialog.c:166` |
| 3 | Sermon object state? | automatic | `!prepared` | 0 Not prepared | No Predigt (sermon) is prepared yet, so the dialog offers to prepare one. |  |  | `d2_RunChurchSermonDialog.c:195` |
| 4 | Sermon object state? | automatic | `has_target` | 2 Target chosen | A sermon against a person is already planned. |  | `gm_LookupEntityRecordById` | `d2_RunChurchSermonDialog.c:198` |
| 5 | Sermon object state? | automatic |  | 1 Prepared, no target | A sermon is prepared but has no target. |  |  | `d2_RunChurchSermonDialog.c:202` |
| 6 | 0 Not prepared | click-prepare | `not_blocked` | 1 Prepared, no target | Costs 1 action point and writes 1 to object byte +0x22. Waits for the command with main_RunFrameLoop(0, 0x677c7). |  | `d2_CheckActionBlocker` `gm_ModifyHealth` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `d2_RunChurchSermonDialog.c:310` |
| 7 | 1 Prepared, no target | click-choose | `!busy && target_picked` | 2 Target chosen | Picker filter type 0x400 with prompt 0x19a2. Writes the target id to +0x1e and two random values below 8 to +0x1c and +0x1d. |  | `d2_OpenTargetPicker` `gm_RandomMod` `cm_RequestChangeAttribute` | `d2_RunChurchSermonDialog.c:332` |
| 8 | 2 Target chosen | click-withdraw | `!busy` | 1 Prepared, no target | The player withdraws the target, so the sermon stays prepared but is aimed at nobody. Writes -1 to +0x1e, +0x1c and +0x1d. |  | `cm_RequestChangeAttribute` | `d2_RunChurchSermonDialog.c:364` |
| 9 | 0 Not prepared | tick | `!object_ok` | 3 Object lost | The sermon or the church was lost while the dialog was open. |  |  | `d2_RunChurchSermonDialog.c:217` |
| 10 | 1 Prepared, no target | tick | `!object_ok` | 3 Object lost | The sermon or the church was lost while the dialog was open. |  |  | `d2_RunChurchSermonDialog.c:217` |
| 11 | 2 Target chosen | tick | `!object_ok` | 3 Object lost | The sermon or the church was lost while the dialog was open. |  |  | `d2_RunChurchSermonDialog.c:217` |
| 12 | 1 Prepared, no target | tick | `!prepared` | 0 Not prepared | The sermon was held or reset elsewhere. |  |  | `d2_RunChurchSermonDialog.c:222` |
| 13 | 2 Target chosen | tick | `!prepared` | 0 Not prepared | The sermon was held or reset elsewhere. |  |  | `d2_RunChurchSermonDialog.c:222` |
| 14 | 0 Not prepared | tick | `prepared && has_target` | 2 Target chosen | The object now shows a prepared sermon with a target. |  |  | `d2_RunChurchSermonDialog.c:228` |
| 15 | 1 Prepared, no target | tick | `has_target` | 2 Target chosen | The object now shows a target. |  |  | `d2_RunChurchSermonDialog.c:228` |
| 16 | 0 Not prepared | tick | `prepared` | 1 Prepared, no target | Line 231 applies when the target id is set but does not resolve. With an unset target the refresh leaves the state unchanged. |  |  | `d2_RunChurchSermonDialog.c:231` |
| 17 | 3 Object lost | automatic |  | Closed | The dialog closes itself because there is nothing left to plan. |  |  | `d2_RunChurchSermonDialog.c:305` |
| 18 | any state | click-cancel |  | Closed | The player presses the cancel button. |  |  | `d2_RunChurchSermonDialog.c:379` |
| 19 | any state | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunChurchSermonDialog.c:305` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChurchSermonDialog(building) | The game calls this function. |
| `click-prepare` | First item of text 0x19a6 | The player clicks this control of the dialog. |
| `click-choose` | First item of text 0x19a1 | The player clicks this control of the dialog. |
| `click-withdraw` | First item of text 0x198f | The player clicks this control of the dialog. |
| `click-cancel` | Second list item | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `tick` | More than 0x64 game ticks since the last refresh | The periodic refresh is due: the dialog reads the sermon object again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_owner` | input | bool | 1 |  | The building exists and its owner slot is the local player. |
| `prepared` | input | bool | 0 |  | Sermon object byte +0x22, read at open and at each refresh. |
| `has_target` | input | bool | 0 |  | Object bytes +0x1c and +0x1d are not -1 and the target entity at +0x1e resolves. |
| `not_blocked` | input | bool | 1 |  | d2_CheckActionBlocker(player, 1) is nonzero: the player has at least 1 action point (field +0x194). Otherwise it shows text 0x74 and the state stays 0. |
| `target_picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a person and the sermon object still exists. |
| `object_ok` | input | bool | 1 |  | At refresh: the sermon object exists and the building is still owned by the local player. |
| `busy` | input | bool | 0 |  | Field +0x70 of the sermon Handlung is above 0. Disables the choose and withdraw buttons. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChurchSermonDialog` | C source | RELOC | GOLDTL `0x005ac2d0` | [`d2_RunChurchSermonDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChurchSermonDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The refresh has no branch for a prepared object without a target (lines 222 to 233), so state 2 is not left by the refresh when the target fields are cleared elsewhere; the withdraw click sets state 1 itself.
- A redraw flag rebuilds the two text windows after each state change or refresh.
- GOLD uses an absolute form address and other helper names (lines 92 to 109). Loop flags 0x677c7.
