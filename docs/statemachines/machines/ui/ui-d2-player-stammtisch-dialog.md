# Player Stammtisch dialog

Generated from [`data/ui/ui-d2-player-stammtisch-dialog.json`](../../data/ui/ui-d2-player-stammtisch-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog of a Stammtisch (regulars' table in the Wirtshaus) with up to four seats. Every frame it re-reads the four seat entity ids and classifies the local player's relation to the table in the local variable state. Only relation 3 (free seat, not seated anywhere) reacts to the button: it sends a join request, waits for the command and shows the result text. A right click closes the dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-player-stammtisch-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 16 | `state (stack local, recomputed each frame)` |

Reviewed: a second reader compared every transition with the code.

![Player Stammtisch dialog](../../svg/ui/ui-d2-player-stammtisch-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Classify relation" as s1
    state "1 Local player seated" as s2
    state "2 Table full" as s3
    state "3 Can join" as s4
    state "4 Seated at another table" as s5
    state "Closed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [local_seated && seated ＞ 0]
    s1 --> s3: [seated == 4]
    s1 --> s5: [at_other_table]
    s1 --> s4
    s4 --> s4: button-2 [join_button]
    s4 --> s4: button-other
    any_state --> s6: frame [close_requested]
    s2 --> s2: right-click
    s3 --> s3: right-click
    s4 --> s4: right-click
    s5 --> s5: right-click
    s2 --> s1: frame
    s3 --> s1: frame
    s4 --> s1: frame
    s5 --> s1: frame
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No Stammtisch dialog is on screen. |  |
| Classify relation |  | choice | Works out how the player relates to this table: member, shut out because it is full, free to join, or already seated elsewhere. The portrait cards and the lower line are redrawn only when a seat changed. |  |
| 1 Local player seated | `1` | normal | The player is a member of this table. A line with text 0x1890 is shown as a button, but this function does not react to it (the handler requires relation 3). Whether leaving is handled elsewhere is unknown. |  |
| 2 Table full | `2` | normal | All four seats are taken by other persons; the player only sees the members and text 0x1892. |  |
| 3 Can join | `3` | normal | A seat is free and the player sits at no table. The join button (text 0x188f) is offered if the lower line was last redrawn in this relation; at an always empty table it never is. |  |
| 4 Seated at another table | `4` | normal | The player already belongs to another Stammtisch and sees text 0x1891 instead of a join button. |  |
| Closed |  | final | The dialog was dismissed and its form destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Classify relation | The player looks at a Stammtisch in the tavern and the dialog opens. | `close_requested = 0`<br>`join_sent = 0`<br>`result_text = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `d2_InitWindowBounds` `d2_SetOverlayAnimation` | `0x005a2080` |
| 1 | Classify relation | automatic | `local_seated && seated > 0` | 1 Local player seated | One of the seated persons is the player's own character, so the player is a member of this table. | `has_button = seats_changed ? 1 : has_button`<br>`info_text = seats_changed ? 0x1890 : info_text`<br>`join_button = seats_changed ? 0 : join_button` | `gm_LookupEntityRecordById` | `0x005a2141` |
| 2 | Classify relation | automatic | `seated == 4` | 2 Table full | All four seats are taken by others; the player is told the table is full. | `has_button = seats_changed ? 0 : has_button`<br>`info_text = seats_changed ? 0x1892 : info_text`<br>`join_button = seats_changed ? 0 : join_button` |  | `0x005a2168` |
| 3 | Classify relation | automatic | `at_other_table` | 4 Seated at another table | A seat is free here, but a search through all taverns (building type 0x37) finds the player seated at another Stammtisch, so joining is refused. | `has_button = seats_changed ? 0 : has_button`<br>`info_text = seats_changed ? 0x1891 : info_text`<br>`join_button = seats_changed ? 0 : join_button` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_FindNextFilteredEntity` | `0x005a21e3` |
| 4 | Classify relation | automatic |  | 3 Can join | A seat is free and the player sits at no table. The join line (text 0x188f) is drawn only when a seat changed this frame; at a table that has been empty since the dialog opened nothing is drawn, so no join line appears. | `has_button = seats_changed ? 1 : has_button`<br>`info_text = seats_changed ? 0x188f : info_text`<br>`join_button = seats_changed ? 1 : join_button` |  | `0x005a2189` |
| 5 | 3 Can join | button-2 | `join_button` | 3 Can join | The player asks to join the table. A join request for the player's character and this tavern is sent, the game keeps rendering until the server answers, and a message box reports success (text 0x189e) or refusal (text 0x189f). A granted seat shows up through the next relation check. | `join_sent = 1`<br>`result_text = join_status == 1 ? 0x189e : 0x189f` | `cm_SendLogAction` `cm_RequestJoinLeaveElection` `cm_SendTraceEnd` `cm_GetCommandStatus` `main_RunFrameLoop` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005a2410` |
| 6 | 3 Can join | button-other |  | 3 Can join | The join button fired with an action code other than 2. Nothing is sent and no message appears. Which input produces such a code is unknown. |  |  | `0x005a2410` |
| 7 | any state | frame | `close_requested` | Closed | The dialog closes after the player dismissed it. |  | `d2_DestroyForm` | `0x005a24e2` |
| 8 | 1 Local player seated | right-click |  | 1 Local player seated | The player dismisses the dialog with the right mouse button at their own table; nothing is sent. | `close_requested = 1` |  | `0x005a23b6` |
| 9 | 2 Table full | right-click |  | 2 Table full | The player dismisses the dialog with the right mouse button at a full table; nothing is sent. | `close_requested = 1` |  | `0x005a23b6` |
| 10 | 3 Can join | right-click |  | 3 Can join | The player dismisses the dialog with the right mouse button at a table they could join; nothing is sent. | `close_requested = 1` |  | `0x005a23b6` |
| 11 | 4 Seated at another table | right-click |  | 4 Seated at another table | The player dismisses the dialog with the right mouse button while seated elsewhere; nothing is sent. | `close_requested = 1` |  | `0x005a23b6` |
| 12 | 1 Local player seated | frame |  | Classify relation | Next frame at their own table: the seats are read again, so other players sitting down or leaving change what is offered. |  |  | `0x005a24e2` |
| 13 | 2 Table full | frame |  | Classify relation | Next frame at a full table: the seats are read again, so other players sitting down or leaving change what is offered. |  |  | `0x005a24e2` |
| 14 | 3 Can join | frame |  | Classify relation | Next frame at a table they could join: the seats are read again, so other players sitting down or leaving change what is offered. |  |  | `0x005a24e2` |
| 15 | 4 Seated at another table | frame |  | Classify relation | Next frame while seated elsewhere: the seats are read again, so other players sitting down or leaving change what is offered. |  |  | `0x005a24e2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPlayerStammtischDialog(building, table) | The player opens a Stammtisch in a tavern. |
| `right-click` | Right mouse button released | The player dismisses the dialog. |
| `button-2` | Button pressed with action 2 | The player activates the line in the lower window and the UI reports action code 2. |
| `button-other` | Button pressed with another action | The line in the lower window fires with an action code other than 2. |
| `frame` | main_RunFrameLoop returns | One rendered frame has passed (handler d2_RunStammtischDialog, mask 0x677c7). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `seated` | input | int | 0 | 0..4 | How many of the four seats are occupied by an existing person. |
| `local_seated` | input | bool | 0 |  | The player's own character sits at this table. |
| `at_other_table` | input | bool | 0 |  | The player's character sits at a Stammtisch in some tavern (found by scanning buildings of type 0x37 for table objects of type 0x12d). |
| `join_status` | input | int | 1 | 1..2 | Server answer to the join request: 1 means accepted, any other nonzero value means refused. |
| `seats_changed` | input | bool | 1 |  | At least one of the four seat lookups differs from the record stored at the same position of the compacted member list (0x005a210d). Only then are the cards and the lower line redrawn and the button handle replaced. The stored list starts zeroed, so at a table that has had no member since the dialog opened this stays 0. |
| `join_button` | internal | bool | 0 |  | The button handle at esp+0x14 belongs to a join line (text 0x188f). It is -1 until the first redraw and is replaced only on a redraw. |
| `close_requested` | internal | bool | 0 |  | The dialog was asked to close (d2_DialogCloseRequested). |
| `has_button` | output | bool | 0 |  | The lower window shows a clickable line (member view and join view). |
| `info_text` | output | int | 0 | 0 = none, 6287 = 0x188f join button, 6288 = 0x1890 button for a seated player, 6289 = 0x1891 seated at another table, 6290 = 0x1892 table full | Which line the lower window shows. |
| `join_sent` | output | bool | 0 |  | A join request was sent to the server (tag 'join'). |
| `result_text` | output | int | 0 | 0 = none, 6302 = 0x189e joined, 6303 = 0x189f refused | Which result message the player saw after asking to join. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPlayerStammtischDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005a2080` | [`d2_RunPlayerStammtischDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPlayerStammtischDialog.c) |

## Notes

- GOLDTL and GOLDDETL are NEAR_MATCHING; the GOLDTL listing of 0x005a2080 was read in full and agrees with the C body in the #else branch.
- GOLD (0x00598ea0, RELOC) tests d2_DialogButtonAction == 0 instead of 2 for the join, and reads the window width as a short at +8 instead of an int at +0xc, according to the REBREW_GOLD branch of the C file.
- A right click takes priority: in the same frame the button is not evaluated (0x005a23c0).
- Value 0 of state exists only inside the classification pass and is never visible to the button code.
- The windows and the button handle are only rewritten when a seat pointer changed since the last frame (0x005a2213, modelled by seats_changed). The stored member list starts zeroed and is compacted, so an empty table never triggers a redraw: nothing is drawn, the handle stays -1 and the player cannot join it from this dialog. A table with a gap before an occupied seat triggers a redraw every frame. A relation change without a seat change (the player sits down at or leaves another table) keeps the old line and handle; the join code also requires relation 3.
