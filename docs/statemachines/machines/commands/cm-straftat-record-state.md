# Straftat (crime) record state

Generated from [`data/commands/cm-straftat-record-state.json`](../../data/commands/cm-straftat-record-state.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Each of the 512 crime records is free, open, or claimed by a court trial. Commands 0x22, 0x23 and 0x3c move a record between these states on every client. A claimed record stores the id of the trial Handlung (action) in its state field.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-straftat-record-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 12 | `cm_CrimeRecords[i].state` |

Reviewed: a second reader compared every transition with the code.

![Straftat (crime) record state](../../svg/commands/cm-straftat-record-state.svg)

```mermaid
stateDiagram-v2
    state "0 Free slot" as s0
    state "1 Open" as s1
    state "Claimed by a trial" as s2
    [*] --> s0
    s0 --> s1: add
    s1 --> s2: claim [linked]
    s1 --> s1: claim
    s2 --> s1: release
    s1 --> s1: remove [count ＞ 1 && !force]
    s1 --> s0: remove
    s2 --> s2: remove [count ＞ 1 && !force]
    s2 --> s2: remove [!force]
    s2 --> s0: remove
    s0 --> s0: remove
    s1 --> s0: init
    s2 --> s0: init
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Free slot | `0` | initial | id, owner_id and target_id are -1. |  |
| 1 Open | `1` | normal | Recorded and not part of a trial. |  |
| Claimed by a trial | `action id (> 1)` | normal | state holds the action id passed with the claim. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Free slot | add |  | 1 Open | Somebody commits a crime and it is recorded with culprit and victim, so it can be brought to court. The 0x2d byte record is copied from the packet. cm_SendAddStraftat writes 1 into the state field before sending (cm_SendAddStraftat.c:25). | `count = law_count` | `cm_FindFreeCrimeSlot` `gm_AddNeighborhoodLawEffect` `gs_AddBeweis` | `command.c:5960` |
| 1 | 1 Open | claim | `linked` | Claimed by a trial | A trial starts and takes this crime as one of its charges, because the accuser holds evidence for it. | `ret = 1` |  | `cm_UpdateStraftatState.c:34` |
| 2 | 1 Open | claim |  | 1 Open | A trial starts but the accuser has no evidence for this crime. It stays open. | `ret = 0` |  | `cm_UpdateStraftatState.c:33` |
| 3 | Claimed by a trial | release |  | 1 Open | The trial is over or was cancelled. Its charges become ordinary open crimes again. Every record whose state equals the given action id returns to 1. | `ret = 1` |  | `cm_UpdateStraftatState.c:46` |
| 4 | 1 Open | remove | `count > 1 && !force` | 1 Open | A round has ended and the crime is not yet old enough to expire. Its remaining lifetime drops by one and the record stays. | `count--`<br>`ret = 2` |  | `gs_RemoveStraftat.c:38` |
| 5 | 1 Open | remove |  | 0 Free slot | The crime is forgotten: it expired, was pardoned or was dealt with. Its evidence becomes worthless. | `count = 0`<br>`ret = 0` | `cm_SubtractCrimeGrid` `he_NotifyStraftatExpired` | `gs_RemoveStraftat.c:60` |
| 6 | Claimed by a trial | remove | `count > 1 && !force` | Claimed by a trial | A normal removal reaches a crime that a trial claimed. Its lifetime still drops by one, and while it is not used up the record stays. | `count--`<br>`ret = 2` |  | `gs_RemoveStraftat.c:38` |
| 7 | Claimed by a trial | remove | `!force` | Claimed by a trial | The lifetime of a claimed crime is used up, but a crime that is being tried cannot be removed in the normal way. | `count = 0`<br>`ret = 1` |  | `gs_RemoveStraftat.c:41` |
| 8 | Claimed by a trial | remove |  | 0 Free slot | The crime is removed by force although a trial claimed it, because the trial no longer exists. | `count = 0`<br>`ret = 0` | `cm_SubtractCrimeGrid` | `gs_RemoveStraftat.c:60` |
| 9 | 0 Free slot | remove |  | 0 Free slot | A removal names a crime that is already gone. No record with that id. | `ret = 3` |  | `gs_RemoveStraftat.c:32` |
| 10 | 1 Open | init |  | 0 Free slot | A new game starts with an empty crime list. | `count = 0` |  | `cm_InitCrimeRecords.c:21` |
| 11 | Claimed by a trial | init |  | 0 Free slot | A new game starts with an empty crime list. | `count = 0` |  | `cm_InitCrimeRecords.c:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | command 0x22 executes | A crime is committed and recorded. |
| `claim` | command 0x3c with mode != 0 | A court trial starts and collects its charges. |
| `release` | command 0x3c with mode 0 | A court trial ends or is cancelled. |
| `remove` | command 0x23 executes | A crime is to be deleted (expired, pardoned or punished). |
| `init` | cm_InitCrimeRecords() | A new game clears the crime list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `force` | input | bool | 0 |  | Second argument of the remove command. |
| `linked` | input | bool | 1 |  | An evidence link owned by the claiming actor names this record and the record's target matches. |
| `law_count` | input | int | 12 | 0.. | initial_count of the law entry that the new record was created with (see the count variable). |
| `count` | internal | int | 12 | 0.. | Record field 'count' at +0x1a: the number of round end prunes an open crime survives. A new record takes initial_count of its law entry: 12 for laws 0x10 to 0x1c, 10 for laws 4 and 0xe, 6 for laws 2 and 3, 0 for the rest. |
| `ret` | output | int | 0 |  | Result of gs_RemoveStraftat, or the number of records changed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExAddStraftat` | C source | RELOC | GOLDTL `0x004c9a10` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_UpdateStraftatState` | C source | RELOC | GOLDTL `0x004f5d00` | [`cm_UpdateStraftatState.c`](../../../../src/Develop/DieGildeAddOn/command/cm_UpdateStraftatState.c) |
| `cm_ExUpdateStraftatState` | C source | RELOC | GOLDTL `0x004cbda0` | [`cm_ExUpdateStraftatState.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExUpdateStraftatState.c) |
| `cm_RequestUpdateStraftatState` | C source | RELOC | GOLDTL `0x004c6040` | [`cm_RequestUpdateStraftatState.c`](../../../../src/Develop/DieGildeAddOn/command/cm_RequestUpdateStraftatState.c) |
| `cm_ExRemoveStraftat` | C source | RELOC | GOLDTL `0x004c9c30` | [`cm_ExRemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExRemoveStraftat.c) |
| `gs_RemoveStraftat` | C source | RELOC | GOLDTL `0x004f5940` | [`gs_RemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/game/gs_RemoveStraftat.c) |
| `cm_InitCrimeRecords` | C source | RELOC | GOLDTL `0x004f6740` | [`cm_InitCrimeRecords.c`](../../../../src/Develop/DieGildeAddOn/command/cm_InitCrimeRecords.c) |
| `cm_FindFreeCrimeSlot` | C source | RELOC | GOLDTL `0x004f57e0` | [`cm_FindFreeCrimeSlot.c`](../../../../src/Develop/DieGildeAddOn/command/cm_FindFreeCrimeSlot.c) |
| `cm_PruneCompletedStraftaten` | C source | RELOC | GOLDTL `0x004f5830` | [`cm_PruneCompletedStraftaten.c`](../../../../src/Develop/DieGildeAddOn/command/cm_PruneCompletedStraftaten.c) |
| `cm_SendAddStraftat` | C source | RELOC | GOLDTL `0x004c5820` | [`cm_SendAddStraftat.c`](../../../../src/Develop/DieGildeAddOn/command/cm_SendAddStraftat.c) |

## Notes

- cm_ExRemoveStraftat passes results 1, 2 and 3 of gs_RemoveStraftat through unchanged and writes status 1 only for result 0 (cm_ExRemoveStraftat.c:9-20).
- cm_ExUpdateStraftatState reports status 1 when at least one record changed, else 2 (cm_ExUpdateStraftatState.c:12-14).
- gs_RemoveStraftat decrements count first when it is positive, so the simulator's 'count > 1' guard stands for 'count is still nonzero after the decrement'. The initial count comes from the law table: gm_TryRecordCrime (GOLDTL 0x004f4f60, RELOC; GOLD twin gm_SubmitCrimeReport) copies initial_count of the law entry (gm_GetLawEntry, static table gm_LawEntries at GOLDTL 0x68ff68, 0x1d entries of 0x24 bytes, only .value is written at run time) into the record before cm_SendAddStraftat. The values are 12 for laws 0x10 to 0x1c, 10 for laws 4 and 0xe, 6 for laws 2 and 3 and 0 for the others; the simulator starts at 12. gm_RunRoundUpdate.c:192 calls cm_PruneCompletedStraftaten once per round on the synchronising machine, so an open crime expires after that many rounds, and one with count 0 at the first prune.
- cm_PruneCompletedStraftaten requests removal of every open record without force and of every claimed record whose action no longer exists with force. After 0x20 requests it steps the command queue until the last one has a status.
- On an offline client cm_ExAddStraftat numbers the record with its own counter. Online it takes the id the server wrote into the packet (command.c:5947-5951).
- When all 512 records are in use cm_FindFreeCrimeSlot returns -1 and cm_ExAddStraftat records nothing and returns -1 (command.c:5953-5954, command.c:6024); the crime id counter has already advanced.
- Removing a record also clears its evidence links in cm_CrimeEvidenceLinks (gs_RemoveStraftat.c:45-59).
- Callers of the claim: he_StartCourtTrial passes its action id. cut_NotifyProzess and he_ClearEntityActions send the release. Those files belong to other slices.
