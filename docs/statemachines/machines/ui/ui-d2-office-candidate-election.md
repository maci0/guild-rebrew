# Office candidate vote prompt

Generated from [`data/ui/ui-d2-office-candidate-election.json`](../../data/ui/ui-d2-office-candidate-election.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Timed prompt in a council session (form cutscenes\sitzungen). It lists up to four candidates for an office as buttons under a countdown gauge. The AI choice is computed first and stays the result unless the player clicks a candidate before the gauge runs out.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-office-candidate-election)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Office candidate vote prompt](../../svg/ui/ui-d2-office-candidate-election.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Countdown prompt" as s2
    state "Closed" as s3
    state "Returned -1" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!slot_found]
    s1 --> s4: [!template_found]
    s1 --> s4: [candidates == 0]
    s1 --> s2
    s2 --> s2: timeout
    s2 --> s2: pick [picked ＜ candidates]
    s2 --> s3: frame [close_requested]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Prechecks |  | choice | The office slot, its role and the candidate records are looked up before anything is shown. |  |
| Countdown prompt |  | normal | Gauge resource 0x75, d2_UpdateProgressBar(slider, 0x5dc, 1). Frame mask cut_EventLoopFlags, registered handler d2_RunCouncilVoteDialog. | [Countdown progress bar](ui-progress-bar-countdown.md) |
| Closed |  | final | The prompt is gone. The caller receives the chosen candidate. |  |
| Returned -1 |  | final | The office or its candidates could not be resolved. The caller receives -1 and no prompt was shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | A council session asks the local player to vote for an office candidate. | `chosen = -2`<br>`close_requested = 0` |  | `d2_RunOfficeCandidateElection.c:54` |
| 1 | Prechecks | automatic | `!slot_found` | Returned -1 | The office slot for the given key does not exist, so there is nothing to vote on. | `chosen = -1` |  | `d2_RunOfficeCandidateElection.c:55` |
| 2 | Prechecks | automatic | `!template_found` | Returned -1 | The role of the office has no template entry, so the vote cannot be described. | `chosen = -1` |  | `d2_RunOfficeCandidateElection.c:58` |
| 3 | Prechecks | automatic | `candidates == 0` | Returned -1 | None of the four candidate ids belongs to a living entity. | `chosen = -1` |  | `d2_RunOfficeCandidateElection.c:74` |
| 4 | Prechecks | automatic |  | Countdown prompt | Headline text 0x12dc when fewer than two holders qualify (amt_CollectOfficeCandidates looks at no more than two office slots of the kind named in the role template and counts the holders for whom this office is the next step), 0x12dd otherwise. d2_DialogButtonAction is reset to -1. | `chosen = 4` | `amt_CollectOfficeCandidates` `ai_SelectOfficeCandidate` `d2_LoadForm` `d2_CenterForm` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` `d2_AddWindowSlider` `d2_UpdateProgressBar` | `d2_RunOfficeCandidateElection.c:78` |
| 5 | Countdown prompt | timeout |  | Countdown prompt | The countdown ran out before the player clicked. The vote the AI computed for the player is used. | `close_requested = 1` |  | `d2_RunOfficeCandidateElection.c:112` |
| 6 | Countdown prompt | pick | `picked < candidates` | Countdown prompt | The result becomes the entity id of the clicked candidate (record +4). | `chosen = picked`<br>`close_requested = 1` |  | `d2_RunOfficeCandidateElection.c:117` |
| 7 | Countdown prompt | frame | `close_requested` | Closed | The prompt window is removed and the session continues. |  | `d2_FreeWindowSlot` | `d2_RunOfficeCandidateElection.c:126` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunOfficeCandidateElection(key, out, ids, flag) | A council session reaches a vote in which the local player may choose a candidate. |
| `pick` | Candidate button clicked | The player clicks one of the candidate buttons before the time is up. |
| `timeout` | d2_UpdateProgressBar returns 0 | The countdown gauge ran out. The choice computed for the computer player stands. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_found` | input | bool | 1 |  | amt_FindOfficeSlotByKey found the office slot. |
| `template_found` | input | bool | 1 |  | amt_GetRoleTemplate found the role. |
| `candidates` | input | int | 2 | 0..4 | Entity records found for the four ids, 0 to 4. |
| `picked` | input | int | 0 | 0..3 | Index of the clicked candidate button. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested as seen by this loop. |
| `chosen` | output | int | -2 | 0 = candidate 0, 1 = candidate 1, 2 = candidate 2, 3 = candidate 3, 4 = AI choice kept, -2 = not run, -1 = error return -1 | Candidate the vote goes to: an index 0 to 3 picked by the player, 4 when the precomputed choice is kept, -1 when the prompt could not run. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunOfficeCandidateElection` | C source | RELOC | GOLD `0x004dab50` | [`d2_RunOfficeCandidateElection.c`](../../../../src/Develop/Units/d2.v1/d2_RunOfficeCandidateElection.c) |

## Notes

- GOLD only (0x004dab50, RELOC).
- The loop passes d2_RunCouncilVoteDialog as the frame handler, not its own address.
- The unit of the 0x5dc gauge duration is defined by d2_UpdateProgressBar (ui-progress-bar-countdown).
