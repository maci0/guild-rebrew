# Vote of one council member

Generated from [`data/cutscenes/cut-office-session-turn.json`](../../data/cutscenes/cut-office-session-turn.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](../ui/ui-overview.md) / [Office, title and council screens](../ui/map-ui-office.md) / [Council session cutscene sequence](../ui/ui-cut-office-sessions.md)

Asks one council member for his vote during an Aemtersitzung (office session). Human members see a dialog, computer characters follow their sympathies. A session first votes on motions to remove an office holder and then fills vacant offices.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-office-session-turn)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 7 | 13 | `m[0]` |

Reviewed: a second reader compared every transition with the code.

![Vote of one council member](../../svg/cutscenes/cut-office-session-turn.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "In session" as s0
    state "Entitled to vote?" as s1
    state "Removal dialog" as s2
    state "Computer votes on a removal" as s3
    state "Election dialog" as s4
    state "Computer elects" as s5
    state "Vote stored" as s6
    [*] --> s0
    s0 --> s1: ask
    s1 --> s6: [guest || holds_office == 0 || blocked]
    s1 --> s6: [request == 1 && parties_exist == 0]
    s1 --> s2: [request == 1 && human]
    s1 --> s3: [request == 1]
    s1 --> s6: [request == 2 && may_vote == 0]
    s1 --> s4: [request == 2 && human]
    s1 --> s5: [request == 2]
    s1 --> s6
    s2 --> s6: voted
    s3 --> s6: voted
    s4 --> s6: voted
    s5 --> s6: voted
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| In session |  | initial | The person follows the debate. |  |
| Entitled to vote? |  | choice | Not everybody in the room has a vote. |  |
| Removal dialog |  | normal | The player votes yes, no or abstains. | [Council vote dialog](../ui/ui-d2-council-vote-dialog.md) |
| Computer votes on a removal |  | normal | The character compares how much he likes both people. |  |
| Election dialog |  | normal | The player picks a candidate. | [Office candidate vote prompt](../ui/ui-d2-office-candidate-election.md) |
| Computer elects |  | normal | The character picks the candidate he prefers. |  |
| Vote stored |  | final | The vote will be read out, or the person had none. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | In session | ask |  | Entitled to vote? | The vote is called. | `vote = -1` |  | `cut_HandleOfficeSessionStep.c:26` |
| 1 | Entitled to vote? | automatic | `guest \|\| holds_office == 0 \|\| blocked` | Vote stored | Guests, people whose record is gone, people without office and blocked people have no vote; both answer fields stay -1. |  |  | `cut_HandleOfficeSessionStep.c:30` |
| 2 | Entitled to vote? | automatic | `request == 1 && parties_exist == 0` | Vote stored | One of the two people concerned is gone. |  |  | `cut_HandleOfficeSessionStep.c:36` |
| 3 | Entitled to vote? | automatic | `request == 1 && human` | Removal dialog | The player decides about the office holder. |  | `d2_RunCouncilVoteDialog` | `cut_HandleOfficeSessionStep.c:39` |
| 4 | Entitled to vote? | automatic | `request == 1` | Computer votes on a removal | The computer character decides about the office holder. |  | `ai_CompareOfficeCandidates` | `cut_HandleOfficeSessionEvent.c:48` |
| 5 | Entitled to vote? | automatic | `request == 2 && may_vote == 0` | Vote stored | The own office does not entitle to vote on this one. |  | `amt_IsNextOfficeStep` | `cut_HandleOfficeSessionStep.c:45` |
| 6 | Entitled to vote? | automatic | `request == 2 && human` | Election dialog | The player elects. |  | `cut_ShowSessionDialog` | `cut_HandleOfficeSessionStep.c:48` |
| 7 | Entitled to vote? | automatic | `request == 2` | Computer elects | The computer character elects. |  | `ai_SelectOfficeCandidate` | `cut_HandleOfficeSessionEvent.c:65` |
| 8 | Entitled to vote? | automatic |  | Vote stored | Nothing to vote on. |  |  | `cut_HandleOfficeSessionStep.c:53` |
| 9 | Removal dialog | voted |  | Vote stored | The vote is stored and will be read out. | `vote = choice` |  | `cut_HandleOfficeSessionStep.c:40` |
| 10 | Computer votes on a removal | voted |  | Vote stored | The vote is stored and will be read out. | `vote = choice` |  | `cut_HandleOfficeSessionEvent.c:54` |
| 11 | Election dialog | voted |  | Vote stored | The vote is stored and will be read out. | `vote = choice` |  | `cut_HandleOfficeSessionStep.c:49` |
| 12 | Computer elects | voted |  | Vote stored | The vote is stored and will be read out. | `vote = choice` |  | `cut_HandleOfficeSessionEvent.c:66` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ask` | Vote called | The council votes and this person is called. |
| `voted` | Vote cast | The person has decided, or his time ran out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `request` | input | int | 1 | 1 = remove an office holder (Absetzung), 2 = fill a vacant office (Wahl) | What the council votes on. |
| `human` | input | bool | 1 |  | The member is a human player. |
| `guest` | input | bool | 0 |  | The person only attends and has no vote (slot field +0x9c). |
| `holds_office` | input | bool | 1 |  | The person's record is found (gm_LookupEntityRecordById of slot field +0x10) and he holds an office (byte +0x166 not 0). |
| `blocked` | input | bool | 0 |  | Byte +0x1b1 of the person is above 0. It is the block counter that cm_ExBlockCharacter adds to (cm_SendBlockCharacter, used for prison sentences); a blocked person does not vote. |
| `parties_exist` | input | bool | 1 |  | The office holder in question and the one who made the motion both exist. |
| `may_vote` | input | bool | 1 |  | The own office entitles the person to vote on the vacant one. |
| `choice` | input | int | 0 | 0..100000 | Vote: 0 yes, 1 no, 2 abstention for a removal; the chosen candidate for an election. |
| `vote` | output | int | -1 | -1 = none | Vote stored in the answer slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_HandleOfficeSessionStep` | C source | RELOC | GOLDTL `0x004dc5f0` | [`cut_HandleOfficeSessionStep.c`](../../../../src/Develop/DieGildeAddOn/game/cut_HandleOfficeSessionStep.c) |
| `cut_HandleOfficeSessionEvent` | C source | RELOC | GOLDTL `0x004dc6e0` | [`cut_HandleOfficeSessionEvent.c`](../../../../src/Develop/DieGildeAddOn/game/cut_HandleOfficeSessionEvent.c) |

## Notes

- The whole session is described in ui-cut-office-sessions. That request 1 is a removal is confirmed by its native caller, which plays the _ABSETZEN voices and counts votes 0, 1 and 2 as yes, no and abstention (0x004db0e0 to 0x004db2e2).
