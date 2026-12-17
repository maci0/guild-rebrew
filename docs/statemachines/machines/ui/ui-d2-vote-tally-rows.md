# Council vote tally rows

Generated from [`data/ui/ui-d2-vote-tally-rows.json`](../../data/ui/ui-d2-vote-tally-rows.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Council vote dialog](ui-d2-council-vote-dialog.md)

Three rows of vote markers in the council vote window. A reset writes the three row labels and clears the counters; each cast vote adds one marker (image 0x4df) to its row, 10 pixels right of the previous one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-vote-tally-rows)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `d2_VoteRow0Count, d2_VoteRow1Count, d2_VoteRow2Count` |

Reviewed: a second reader compared every transition with the code.

![Council vote tally rows](../../svg/ui/ui-d2-vote-tally-rows.svg)

```mermaid
stateDiagram-v2
    state "No votes shown" as s0
    state "Votes shown" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: reset
    any_state --> s1: vote [row == 0]
    any_state --> s1: vote [row == 1]
    any_state --> s1: vote [row == 2]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No votes shown |  | initial | The window holds only the three labels. |  |
| Votes shown |  | normal | At least one marker is on screen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | reset |  | No votes shown | The window is cleared, the three labels are written in font 0x54 and all counters return to 0. | `n0 = 0`<br>`n1 = 0`<br>`n2 = 0` | `d2_ClearWindowChildren` `io_FormatTextBuffer` `d2_ShowTxt` `d2_SetElementFont` | `d2_UpdateVoteTallyIcons.c:31` |
| 1 | any state | vote | `row == 0` | Votes shown | A marker is added to the first row at x (count * 5 + 40) * 2. | `n0++` | `d2_AddElementToWindow` | `d2_UpdateVoteTallyIcons.c:48` |
| 2 | any state | vote | `row == 1` | Votes shown | A marker is added to the second row. | `n1++` | `d2_AddElementToWindow` | `d2_UpdateVoteTallyIcons.c:53` |
| 3 | any state | vote | `row == 2` | Votes shown | A marker is added to the third row. | `n2++` | `d2_AddElementToWindow` | `d2_UpdateVoteTallyIcons.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | d2_UpdateVoteTallyIcons(_, 1, _) | A new vote starts. |
| `vote` | d2_UpdateVoteTallyIcons(_, 0, row) | One council member's vote is shown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `row` | input | int | 0 | 0..2 | Row of the vote: 0, 1 or 2. |
| `n0` | output | int | 0 |  | d2_VoteRow0Count: markers in the row at y 0x20 (label text 0x12d3, English "Remove"). |
| `n1` | output | int | 0 |  | d2_VoteRow1Count: markers in the row at y 0x3e (label text 0x12d4, English "Do not remove"). |
| `n2` | output | int | 0 |  | d2_VoteRow2Count: markers in the row at y 0x2f (label text 0x12d5, English "Abstain"). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateVoteTallyIcons` | C source | RELOC | GOLDTL `0x004da510` | [`d2_UpdateVoteTallyIcons.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateVoteTallyIcons.c) |
| `d2_UpdateVoteTallyMarkers` | C source | RELOC | GOLD `0x004d8cb0` | [`d2_UpdateVoteTallyMarkers.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateVoteTallyMarkers.c) |

## Notes

- The row labels are the deposition vote texts _ABSETZUNG_ABSTIMMEN_STATUS in Text_X_Abstimmungen.res: row 0 is 0x12d3 Remove (for), row 1 is 0x12d4 Do not remove (against), row 2 is 0x12d5 Abstain. Screen order top to bottom is row 0, row 2, row 1: for, abstain, against.
- d2_UpdateVoteTallyMarkers is the GOLD build (0x004d8cb0) without the 16 bit truncation of x.
