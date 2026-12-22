# Council vote dialog

Generated from [`data/ui/ui-d2-council-vote-dialog.json`](../../data/ui/ui-d2-council-vote-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Vote prompt during a council session cutscene. Three list items and a countdown gauge; when the gauge runs out the AI comparison of the two candidates is used as the vote.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-council-vote-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Council vote dialog](../../svg/ui/ui-d2-council-vote-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Countdown running" as s1
    state "Vote returned" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: timeout
    s1 --> s2: click-first
    s1 --> s2: click-second
    s1 --> s2: click-third
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Countdown running |  | normal | Form str_cutscenes_sitzungen, text 0x12c6 with both candidate names. The gauge is started with 0x5dc. |  |
| Vote returned |  | final | The player's vote is known to the session. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Countdown running | The player is asked to vote between two candidates and the time starts to run. The computer's comparison of the two is stored as the vote in case the time runs out. *out is cleared. | `ret = ai_vote` | `d2_LoadForm` `d2_AddWindowValueGauge` `d2_UpdateProgressBar` `ai_CompareOfficeCandidates` | `d2_RunCouncilVoteDialog.c:37` |
| 1 | Countdown running | timeout |  | Vote returned | The time ran out, so the computed preference is used as the vote. |  |  | `d2_RunCouncilVoteDialog.c:49` |
| 2 | Countdown running | click-first |  | Vote returned | The player votes with the first answer. | `ret = 0` |  | `d2_RunCouncilVoteDialog.c:53` |
| 3 | Countdown running | click-second |  | Vote returned | The player votes with the second answer. | `ret = 2` |  | `d2_RunCouncilVoteDialog.c:56` |
| 4 | Countdown running | click-third |  | Vote returned | The player votes with the third answer. | `ret = 1` |  | `d2_RunCouncilVoteDialog.c:56` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCouncilVoteDialog(a1, a2, a3, out) | The game calls this function. |
| `click-first` | First list item | The player clicks this control of the dialog. |
| `click-second` | Second list item | The player clicks this control of the dialog. |
| `click-third` | Third list item | The player clicks this control of the dialog. |
| `timeout` | d2_UpdateProgressBar returns 0 | The countdown gauge has run out before the player voted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ai_vote` | input | int | 0 | 0..2 | ai_CompareOfficeCandidates(a1, a2, a3) result, computed before the loop. |
| `ret` | output | int | 0 |  | Return value: the vote. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCouncilVoteDialog` | C source | RELOC | GOLDTL `0x004dc230` | [`d2_RunCouncilVoteDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCouncilVoteDialog.c) |

## Sub-machines

- [Council vote tally rows](ui-d2-vote-tally-rows.md): Three rows of vote markers in the council vote window. A reset writes the three row labels and clears the counters; each cast vote adds one marker (image 0x4df) to its row, 10 pixels right of the previous one.

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The loop flags are cut_EventLoopFlags. There is no right click handling.
- The meaning of the values 0, 1 and 2 is decided by the caller; this function only maps the items.
