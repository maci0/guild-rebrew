# AI vote among applicants for a vacant seat

Generated from [`data/offices/amt-office-applicant-vote.json`](../../data/offices/amt-office-applicant-vote.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Daily office election round](amt-office-election-round.md) / [AI resolution of one office group](amt-office-application-resolve.md)

Fills one vacant seat that has applicants. A single applicant is appointed directly. With several applicants the holders of the group who rank next to the seat vote through ai_SelectOfficeCandidate. A unique leader wins, a tie is broken by a random pick among the tied leaders.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-applicant-vote)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![AI vote among applicants for a vacant seat](../../svg/offices/amt-office-applicant-vote.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Collect applicants" as s1
    state "Skipped" as s2
    state "Vote" as s3
    state "Applicant appointed" as s4
    [*] --> s0
    s0 --> s1: resolve
    s1 --> s2: [pcount == 0]
    s1 --> s2: [found == 0]
    s1 --> s4: [found == 1]
    s1 --> s3
    s3 --> s4: [!tie]
    s3 --> s4
    s2 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No vacant seat is being filled. |  |
| Collect applicants |  | choice | The applicants of the seat are gathered from the character table. |  |
| Skipped |  | final | Nobody can be appointed and the seat stays vacant. |  |
| Vote |  | choice | Voters are holders in the group snapshot for whom amt_IsNextOfficeStep(voter, role) is true and byte +0x1b1 is zero. Each returns the id of one applicant. |  |
| Applicant appointed |  | final | Status 1 system command with the applicant, then wait for the command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | resolve |  | Collect applicants | The election for one vacant seat begins. |  |  | `0x004e9c6e` |
| 1 | Collect applicants | automatic | `pcount == 0` | Skipped | The seat has no applicants and is left vacant. |  |  | `0x004e9ca7` |
| 2 | Collect applicants | automatic | `found == 0` | Skipped | The count was nonzero but no character carries the role in +0x168. |  |  | `0x004e9ce7` |
| 3 | Collect applicants | automatic | `found == 1` | Applicant appointed | A single applicant gets the office without a vote. | `how = 1` | `amt_SendOfficeCommand` | `0x004e9cef` |
| 4 | Collect applicants | automatic |  | Vote | Several applicants compete, so the superior office holders vote. |  | `amt_IsNextOfficeStep` `ai_SelectOfficeCandidate` | `0x004e9d62` |
| 5 | Vote | automatic | `!tie` | Applicant appointed | One applicant has more votes than any other and gets the office. | `how = 2` | `amt_SendOfficeCommand` | `0x004e9e1b` |
| 6 | Vote | automatic |  | Applicant appointed | Start index gm_RandomMod(found), then the first applicant in cyclic order whose votes equal the maximum. | `how = 3` | `gm_RandomMod` `amt_SendOfficeCommand` | `0x004e9e56` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `resolve` | Handle one status 3 slot | The AI election for one vacant seat is held. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pcount` | input | int | 2 | 0..4 | Applicant count of the slot. |
| `found` | input | int | 2 | 0..4 | Characters found with the role in +0x168, at most min(pcount, 4). |
| `tie` | input | bool | 0 |  | 1 when the highest vote count is shared, including the case of no votes. |
| `how` | output | int | 0 | 0 = none, 1 = sole applicant, 2 = vote winner, 3 = random among tied | How the winner was found: sole applicant, clear vote winner, or random pick among tied applicants. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ResolveOfficeApplications` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e99e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_IsNextOfficeStep` | C source | RELOC | GOLDTL `0x004e9180` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- Read from GoldTL 0x004e9c64 to 0x004e9eb3.
- amt_IsNextOfficeStep(voter, role) is true for a role 1 to 0x1b in the voter's own office group when, with level meaning template rank modulo 3: the seat is a top seat (0) and the voter is not, or the seat is a middle seat (2) and the voter holds the top seat, or the seat is a bottom seat (1) and the voter holds a middle seat.
- With no qualified voter all counts are 0, the maximum is 0 and shared, and the pick is random.
- Unused applicant entries are filled with id -1 and pointer 0 before ai_SelectOfficeCandidate is called (0x004e9d2d to 0x004e9d57).
