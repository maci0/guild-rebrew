# Graveyard helper picker: info pane refresh

Generated from [`data/ui/ui-d2-hire-candidate-rows.json`](../../data/ui/ui-d2-hire-candidate-rows.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Rebuilds the two panes of the graveyard helper picker for the selected grave slot: the scroll list of candidates and the info pane. The info pane shows an 'empty' text for a free slot, or name, year and a percentage for an occupied one, plus an action button in picker mode 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-hire-candidate-rows)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard helper picker: info pane refresh](../../svg/ui/ui-d2-hire-candidate-rows.svg)

```mermaid
stateDiagram-v2
    state "Panes outdated" as s0
    state "Candidate list rebuilt" as s1
    state "Info pane∶ free slot" as s2
    state "Info pane∶ occupied slot" as s3
    state "Info pane with action button" as s4
    [*] --> s0
    s0 --> s1: populate
    s1 --> s2: [slot_empty]
    s1 --> s4: [picker_mode == 1]
    s1 --> s3
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Panes outdated |  | initial | The panes still show the previously selected slot. |  |
| Candidate list rebuilt |  | choice | The candidates of the selected group are listed with portrait, name, role and five skill values. Unused rows are cleared and the action button id is reset. |  |
| Info pane: free slot |  | final | The pane shows the text for an unused slot (format 0x4100 with the slot's name from he_GraveSlotTextIds). |  |
| Info pane: occupied slot |  | final | The pane shows three lines: who is in the slot (0x4101), the year as 'AD n' (0x4102) and a value in percent (0x4103, meaning not named in the code). |  |
| Info pane with action button |  | final | As the occupied pane, plus a button at the bottom whose id is stored for the dialog loop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Panes outdated | populate |  | Candidate list rebuilt | The candidates whose id is not -1 are collected and drawn. The scroll position is kept when the same group is shown again. | `action_button = -1` | `d2_SetForm` `io_AppendText` `d2_CreateWindowScrollbar` `d2_AddElementToWindow` `d2_FormatWorkerFullName` `d2_FormatCandidateRolePair` `d2_ShowTxt` `d2_SetElementFont` `io_FormatTextBuffer` `d2_DrawSegmentedBar` | `0x0058b486` |
| 1 | Candidate list rebuilt | automatic | `slot_empty` | Info pane: free slot | Nobody occupies the selected slot, so only the 'free' text is shown. |  | `io_FormatTextBuffer` `io_AppendText` | `0x0058b7ff` |
| 2 | Candidate list rebuilt | automatic | `picker_mode == 1` | Info pane with action button | The slot is occupied and the picker was opened to act on it. The three info lines and the action button are added. | `action_button = 1` | `gm_LookupEntityRecordById` `io_FormatTextBuffer` `d2_FormatWorkerFullName` `io_AppendText` `d2_AddWindowTextButton` `d2_SetElementWidth` | `0x0058b96c` |
| 3 | Candidate list rebuilt | automatic |  | Info pane: occupied slot | The slot is occupied and the picker is view only. The name comes from the entity record or, if that is gone, from the matching candidate row. |  | `gm_LookupEntityRecordById` `io_FormatTextBuffer` `d2_FormatWorkerFullName` `io_AppendText` | `0x0058b92d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `populate` | d2_PopulateHireCandidateRows(state, prevGroup, mode) | The picker opens or the player selects another grave slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_empty` | input | bool | 1 |  | The selected group's person id (group[1]) is -1. |
| `picker_mode` | input | int | 0 | 0 = view only, 1 = with action button | Fourth argument ([esp+0x240] at 0x0058b923; the first argument is unused): 1 when the picker was opened to act on the selected slot, 0 for viewing only. |
| `action_button` | output | int | -1 |  | state[0x4e], dword at +0x138: id of the action button or -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PopulateHireCandidateRows` | native disassembly | NEAR_MATCHING | GOLDTL `0x0058b440` | [`d2_PopulateHireCandidateRows.c`](../../../../src/Develop/Units/d2.v1/d2_PopulateHireCandidateRows.c) |

## Notes

- Read from GOLDTL native code (status NEAR_MATCHING). Verified anchors: row filter cmp [edx], -1 at 0x0058b486, button id reset at 0x0058b4e6, slot empty test at 0x0058b7ff, gm_LookupEntityRecordById at 0x0058b83a, picker_mode == 1 test at 0x0058b92d, d2_AddWindowTextButton at 0x0058b96c and the store at 0x0058b977.
- The row layout 0x0058b4e6..0x0058b7ff was read natively and matches d2_PopulateHireCandidateRows.c:138-186: per row a frame 0x6c7 at height*row+2 (0x0058b5f1), the portrait from row record +0x3c at height*row+4 (0x0058b61f) with +0x5c = (mode == 0) and +0x1d0 = 3, name at height*row+0x38 and role 0x0d lower (font 0x54), then five "%s:" labels 0x16b7+i at x 0x28 with width 300 and d2_DrawSegmentedBar(0xa0, y, record byte +0x24+i, 0x4df), 0x0d apart (loop 0x0058b743..0x0058b7ae).
- action_button = 1 stands for 'holds a control id'. The real value is the id returned by d2_AddWindowTextButton.
- The row count is the number of entries of gm_PowerOfTwoMasks[group kind] whose id is not -1; the code does not cap it at the eight rows the state table holds (0x0058b46c..0x0058b4a6). Every exit also restores the scroll position and calls d2_UpdateWindowScroll (0x0058b985).
