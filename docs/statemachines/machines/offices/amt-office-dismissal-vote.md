# AI vote on a dismissal motion

Generated from [`data/offices/amt-office-dismissal-vote.json`](../../data/offices/amt-office-dismissal-vote.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Daily office election round](amt-office-election-round.md) / [AI resolution of one office group](amt-office-application-resolve.md)

Vote on one slot with status 2. Every office holder of the group votes through ai_CompareOfficeCandidates. If more votes fall on index 0 than on index 1 the holder is removed and the seat opens, otherwise the holder is confirmed. Voters then change their relation to the holder.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-dismissal-vote)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![AI vote on a dismissal motion](../../svg/offices/amt-office-dismissal-vote.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Look up holder and setter" as s1
    state "Skipped" as s2
    state "Tally" as s3
    state "Holder dismissed" as s4
    state "Holder confirmed" as s5
    [*] --> s0
    s0 --> s1: resolve
    s1 --> s2: [!holder_ok || !setter_ok]
    s1 --> s3
    s3 --> s4: [votes_0 ＞ votes_1]
    s3 --> s5
    s2 --> [*]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No motion is being voted on. |  |
| Look up holder and setter |  | choice | The challenged holder and the challenger are looked up. |  |
| Skipped |  | final | A missing record leaves the slot unchanged. |  |
| Tally |  | choice | Voters are the slots of the snapshot whose holder exists, holds a city office (+0x166 nonzero) and has byte +0x1b1 zero. A voter that does not qualify has score 3 and counts nowhere. |  |
| Holder dismissed |  | final | The holder lost the vote. His office is vacant and open for applications. |  |
| Holder confirmed |  | final | The motion failed. The holder keeps the office and the motion is cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | resolve |  | Look up holder and setter | The vote on one challenged office begins. |  | `gm_LookupEntityRecordById` | `0x004e9a48` |
| 1 | Look up holder and setter | automatic | `!holder_ok \|\| !setter_ok` | Skipped | Holder or challenger no longer exists, so no vote is held. |  |  | `0x004e9a63` |
| 2 | Look up holder and setter | automatic |  | Tally | Each qualified office holder of the group casts a vote for or against the dismissal. |  | `ai_CompareOfficeCandidates` | `0x004e9ab1` |
| 3 | Tally | automatic | `votes_0 > votes_1` | Holder dismissed | Relation change of each other voter toward the holder: score 0 gives -10 and then a further -4, score 1 gives +10, score 2 gives -4. Then a status 3 system command vacates the seat. | `cmd_status = 3` | `cm_RequestCopyEntityData` `amt_SendOfficeCommand` | `0x004e9adc` |
| 4 | Tally | automatic |  | Holder confirmed | Relation change: score 0 gives -20, score 1 gives +20, score 2 gives +4. Then a status 1 system command with the holder clears the motion. | `cmd_status = 1` | `cm_RequestCopyEntityData` `amt_SendOfficeCommand` | `0x004e9b83` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `resolve` | Handle one status 2 slot | The AI vote on one dismissal motion (Amtsenthebung) is held. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `holder_ok` | input | bool | 1 |  | Holder record found. |
| `setter_ok` | input | bool | 1 |  | Setter record found. |
| `votes_0` | input | int | 2 | 0..6 | Voters for whom ai_CompareOfficeCandidates returned 0. |
| `votes_1` | input | int | 1 | 0..6 | Voters for whom it returned 1. |
| `cmd_status` | output | int | 0 |  | Status byte of the command sent: 3 seat vacated, 1 holder confirmed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ResolveOfficeApplications` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e99e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- Read from GoldTL 0x004e9a31 to 0x004e9c05. The comparison is unsigned (jbe at 0x004e9ade). A tie keeps the holder.
- In the dismissed branch the test for score 1 is not chained with else to the test for score 0 (0x004e9b04 to 0x004e9b28), so a score 0 voter gets two relation requests, -10 and -4.
- The relation requests are cm_RequestCopyEntityData(voter id, holder id, delta, 1). They are skipped for the holder himself, for empty slots and for score 3.
- The meaning of the three vote indices comes from ai_CompareOfficeCandidates in the ai slice. Here only the counts of index 0 and 1 matter.
