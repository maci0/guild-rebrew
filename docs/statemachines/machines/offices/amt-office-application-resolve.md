# AI resolution of one office group

Generated from [`data/offices/amt-office-application-resolve.json`](../../data/offices/amt-office-application-resolve.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Daily office election round](amt-office-election-round.md)

Resolves all open decisions of one office group without a council session. Pass 1 votes on every dismissal motion, pass 2 fills every vacant seat that has applicants. Each decision sends an office command and waits for it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-application-resolve)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![AI resolution of one office group](../../svg/offices/amt-office-application-resolve.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Any motions" as s1
    state "Pass 1∶ dismissal motions" as s2
    state "Any vacancies" as s3
    state "Pass 2∶ vacant seats" as s4
    state "Done" as s5
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: [left ＞ 0]
    s1 --> s3
    s2 --> s1: slot-done
    s3 --> s4: [left ＞ 0]
    s3 --> s5
    s4 --> s3: slot-done
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No group is being resolved. |  |
| Any motions |  | choice | Checks whether dismissal motions are left to vote on. |  |
| Pass 1: dismissal motions |  | normal | The office holders of the group vote on a dismissal motion against one of them. | [AI vote on a dismissal motion](amt-office-dismissal-vote.md) |
| Any vacancies |  | choice | Checks whether vacant seats are left to fill. |  |
| Pass 2: vacant seats |  | normal | The office holders of the group choose among the applicants of a vacant seat. | [AI vote among applicants for a vacant seat](amt-office-applicant-vote.md) |
| Done |  | final | Every motion and every vacancy of the group was handled for today. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Any motions | Resolution starts with the dismissal motions of the group. | `left = motions` |  | `0x004e99e0` |
| 1 | Any motions | automatic | `left > 0` | Pass 1: dismissal motions | A dismissal motion is still open and is voted on. |  |  | `0x004e9a29` |
| 2 | Any motions | automatic |  | Any vacancies | All motions are settled. The vacant seats come next. | `left = vacancies` |  | `0x004e9c27` |
| 3 | Pass 1: dismissal motions | slot-done |  | Any motions | The motion was settled and the next one is looked for. | `left--` |  | `0x004e9c05` |
| 4 | Any vacancies | automatic | `left > 0` | Pass 2: vacant seats | A vacant seat is still open and gets its election. |  |  | `0x004e9c66` |
| 5 | Any vacancies | automatic |  | Done | No vacant seat is left and the group is finished. |  |  | `0x004e9ed3` |
| 6 | Pass 2: vacant seats | slot-done |  | Any vacancies | The seat was handled and the next vacancy is looked for. | `left--` |  | `0x004e9eb3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | amt_ResolveOfficeApplications(group, count, slots) | The election round hands over one office group that involves no human player. |
| `slot-done` | One slot of the pass handled | One motion or one vacant seat was decided and its command has finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `motions` | input | int | 1 | 0..6 | Slots of the group snapshot with status 2. |
| `vacancies` | input | int | 1 | 0..6 | Slots of the group snapshot with status 3. |
| `left` | internal | int | 0 |  | Remaining slots of the current pass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ResolveOfficeApplications` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e99e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Sub-machines

- [AI vote among applicants for a vacant seat](amt-office-applicant-vote.md): Fills one vacant seat that has applicants. A single applicant is appointed directly. With several applicants the holders of the group who rank next to the seat vote through ai_SelectOfficeCandidate. A unique leader wins, a tie is broken by a random pick among the tied leaders.
- [AI vote on a dismissal motion](amt-office-dismissal-vote.md): Vote on one slot with status 2. Every office holder of the group votes through ai_CompareOfficeCandidates. If more votes fall on index 0 than on index 1 the holder is removed and the seat opens, otherwise the holder is confirmed. Voters then change their relation to the holder.

## Notes

- The C body is SIZE_MISMATCH. All transitions were read from GoldTL 0x004e99e0 to 0x004e9eda. The C body agrees with the native control flow.
- The slot list is the snapshot taken by the caller. A seat vacated in pass 1 still has status 2 in the snapshot and is not filled in pass 2 of the same call.
- Each pass ends early once its counter reaches 0. In pass 2 the counter is only lowered for status 3 slots with a nonzero applicant count (0x004e9c9e to 0x004e9caf), so the early exit only triggers when every vacant seat had applicants.
- Every command is followed by a loop on cm_GetCommandStatus and cm_StepCommandQueue unless amt_SendOfficeCommand returned -1.
