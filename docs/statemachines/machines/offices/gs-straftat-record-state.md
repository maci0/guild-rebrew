# Crime record state (Straftat)

Generated from [`data/offices/gs-straftat-record-state.json`](../../data/offices/gs-straftat-record-state.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

State of one of the 512 crime records. A record is created when a crime is committed, counts down while it is active, can be held by a running court action, and is freed when it expires, is pardoned or was tried. Freeing it also drops every evidence link that points to it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gs-straftat-record-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 13 | `cm_CrimeRecords[i].state (STRAFTAT_RECORD +0x25)` |

Reviewed: a second reader compared every transition with the code.

![Crime record state (Straftat)](../../svg/offices/gs-straftat-record-state.svg)

```mermaid
stateDiagram-v2
    state "0 Free" as s0
    state "1 Active" as s1
    state "Held by a court action" as s2
    [*] --> s0
    s0 --> s1: add [free_slot]
    s0 --> s0: add
    s1 --> s2: hold
    s2 --> s1: unhold
    s1 --> s1: remove [count ＞ 1 && !force]
    s1 --> s0: remove
    s2 --> s2: remove [count ＞ 1 && !force]
    s2 --> s2: remove [!force]
    s2 --> s0: remove
    s0 --> s0: remove
    s1 --> s1: prune
    s2 --> s2: prune [action_running]
    s2 --> s0: prune
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Free | `0` | initial | The record is unused. Its id and target are -1. |  |
| 1 Active | `1` | normal | The crime is on file. Witnesses may hold evidence for it and it can be brought to court. | [Evidence link slot (Beweis)](gs-evidence-link-slot.md) |
| Held by a court action |  | normal | The state holds the id of the Handlung that is trying the crime, a value above 1. The charge text for the trial is built in this state. | [Charge text by crime kind](gs-straftat-text-format.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Free | add | `free_slot` | 1 Active | The crime is stored with a new id, the neighbourhood's crime level rises, and every character whose running action of type 0x18 targets the offender (target_id) receives evidence, until gs_AddBeweis fails. When the command has an output buffer, each witness of type 6 or 7 also gets a message naming the offender. |  | `cm_FindFreeCrimeSlot` `gm_IncrementMissionActionCount` `gm_AddNeighborhoodLawEffect` `he_StartHandlungSearch` `gs_AddBeweis` `he_NotifyCrimeRecorded` | `command.c:5959` |
| 1 | 0 Free | add |  | 0 Free | All 512 records are in use, so the crime is not recorded. |  |  | `command.c:5954` |
| 2 | 1 Active | hold |  | Held by a court action | A trial starts: the crimes of the accused for which the accuser holds evidence are reserved for this trial. |  |  | `cm_UpdateStraftatState.c:34` |
| 3 | Held by a court action | unhold |  | 1 Active | The trial released the crime without a verdict on it, so it is on file again. |  |  | `cm_UpdateStraftatState.c:46` |
| 4 | 1 Active | remove | `count > 1 && !force` | 1 Active | Ageing: the crime loses one step of life and stays on file because some life is left. | `count--`<br>`ret = 2`<br>returns `2` |  | `gs_RemoveStraftat.c:38` |
| 5 | 1 Active | remove |  | 0 Free | The crime expired or the removal was forced. It is erased: the neighbourhood's crime level drops, all evidence for it is destroyed, and a local player who held evidence is told that it expired unless the removal was forced. | `count = count > 0 ? count - 1 : 0`<br>`ret = 0`<br>returns `0` | `cm_SubtractCrimeGrid` `he_NotifyStraftatExpired` | `gs_RemoveStraftat.c:60` |
| 6 | Held by a court action | remove | `count > 1 && !force` | Held by a court action | A crime that is being tried also ages, and stays while life is left. | `count--`<br>`ret = 2`<br>returns `2` |  | `gs_RemoveStraftat.c:38` |
| 7 | Held by a court action | remove | `!force` | Held by a court action | The crime has run out of life but a trial holds it, so ageing cannot erase it. Only a forced removal can. | `count = 0`<br>`ret = 1`<br>returns `1` |  | `gs_RemoveStraftat.c:41` |
| 8 | Held by a court action | remove |  | 0 Free | A forced removal erases the crime even during its trial, together with all evidence for it. Nobody is notified on a forced removal. | `count = count > 0 ? count - 1 : 0`<br>`ret = 0`<br>returns `0` | `cm_SubtractCrimeGrid` | `gs_RemoveStraftat.c:60` |
| 9 | 0 Free | remove |  | 0 Free | A free record has id -1, so no removal request can find it. The caller gets the code for an unknown crime id. | `ret = 3`<br>returns `3` |  | `gs_RemoveStraftat.c:32` |
| 10 | 1 Active | prune |  | 1 Active | The sweep sends a non forced removal for every active crime, which ages it. |  | `cm_SendRemoveStraftat` | `cm_PruneCompletedStraftaten.c:20` |
| 11 | Held by a court action | prune | `action_running` | Held by a court action | The trial is still running, so the sweep leaves the crime alone. |  |  | `cm_PruneCompletedStraftaten.c:24` |
| 12 | Held by a court action | prune |  | 0 Free | The trial that held the crime is over, so the sweep has the crime erased with a forced removal. | `ret = 0`<br>`count = 0` | `cm_SendRemoveStraftat` | `cm_PruneCompletedStraftaten.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | cm_ExAddStraftat() | A crime was committed and reported through the add crime command. |
| `hold` | cm_UpdateStraftatState(owner, target, id, 1) | A court action claims the crimes of the accused that the accuser has evidence for. |
| `unhold` | cm_UpdateStraftatState(.., id, 0) | The court action gives its crimes back. |
| `remove` | gs_RemoveStraftat(id, force) | Executed by the remove crime command, sent by ageing, pardons, confession, trials and character removal. |
| `prune` | cm_PruneCompletedStraftaten() | Periodic sweep over all records. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 2 | 0..100 | Remaining life of the record (short at +0x1a). Each non forced removal request lowers it by one. The starting value comes from the crime report. |
| `force` | input | bool | 0 |  | Second argument of the removal: 1 removes at once, 0 is the periodic ageing. |
| `free_slot` | input | bool | 1 |  | cm_FindFreeCrimeSlot found a record with state 0. |
| `action_running` | input | bool | 1 |  | A Handlung (action) with the id stored in the state still exists. |
| `ret` | output | int | 0 |  | Result of gs_RemoveStraftat: 0 removed, 1 kept because held or already free, 2 kept because life is left, 3 unknown id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gs_RemoveStraftat` | C source | RELOC | GOLDTL `0x004f5940` | [`gs_RemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/game/gs_RemoveStraftat.c) |
| `cm_UpdateStraftatState` | C source | RELOC | GOLDTL `0x004f5d00` | [`cm_UpdateStraftatState.c`](../../../../src/Develop/DieGildeAddOn/command/cm_UpdateStraftatState.c) |
| `cm_PruneCompletedStraftaten` | C source | RELOC | GOLDTL `0x004f5830` | [`cm_PruneCompletedStraftaten.c`](../../../../src/Develop/DieGildeAddOn/command/cm_PruneCompletedStraftaten.c) |
| `cm_InitCrimeRecords` | C source | RELOC | GOLDTL `0x004f6740` | [`cm_InitCrimeRecords.c`](../../../../src/Develop/DieGildeAddOn/command/cm_InitCrimeRecords.c) |
| `cm_ExAddStraftat` | C source | RELOC | GOLDTL `0x004c9a10` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExRemoveStraftat` | C source | RELOC | GOLDTL `0x004c9c30` | [`cm_ExRemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExRemoveStraftat.c) |
| `gs_ClearTargetStraftaten` | C source | RELOC | GOLDTL `0x004f5e20` | [`gs_ClearTargetStraftaten.c`](../../../../src/Develop/DieGildeAddOn/game/gs_ClearTargetStraftaten.c) |
| `gs_ClearStraftatenByIds` | C source | RELOC | GOLDTL `0x004f5f30` | [`gs_ClearStraftatenByIds.c`](../../../../src/Develop/DieGildeAddOn/game/gs_ClearStraftatenByIds.c) |
| `gs_RemoveEntityStraftaten` | C source | RELOC | GOLDTL `0x004f5c70` | [`gs_RemoveEntityStraftaten.c`](../../../../src/Develop/DieGildeAddOn/game/gs_RemoveEntityStraftaten.c) |
| `gs_CollectStraftatenByState` | C source | RELOC | GOLDTL `0x004f5740` | [`gs_CollectStraftatenByState.c`](../../../../src/Develop/DieGildeAddOn/game/gs_CollectStraftatenByState.c) |

## Sub-machines

- [Charge text by crime kind](gs-straftat-text-format.md): Builds the sentence that names a crime in the trial. The crime kind selects one of three range handlers and inside it one text id. Text ids come in pairs: the id as listed is used for a repeated offence and the next id for a single one.
- [Evidence link slot (Beweis)](gs-evidence-link-slot.md): One of 2048 pairs that say a character holds evidence for a crime. A pair is taken when a witness sees a crime and is released when the crime record is erased, when the evidence is used up in a duel challenge, or when the culprit dies.

## Notes

- gs_RemoveStraftat lowers a positive count first. A nonzero count without force returns 2. Then a state other than 1 returns 1 unless the removal is forced and the state is not 0.
- The state value of a new record is copied from the add request with the other 0x2d bytes. Every new record starts as active (1): the only sender, gm_TryRecordCrime (GoldTL 0x004f4f60, RELOC; gm_SubmitCrimeReport in Gold), writes 1 to request field +0x25 before cm_SendAddStraftat (gm_TryRecordCrime.c:101, GoldTL 0x004f50ce), and cm_SendAddStraftat has no other caller in GoldTL (0x004f50da). The sweep and the pardon functions treat 1 as active.
- Forced removals: gs_ClearTargetStraftaten (pardons: gm_HandleAbbitte, ai_RunAblassKaufen, d2_RunAblassDialog, d2_OpenBeichteDialog) erases up to a given number of active crimes of one culprit. gs_ClearStraftatenByIds erases the crimes tried in cut_RunProzess. gs_RemoveEntityStraftaten erases every crime found by gm_FindStraftatId for one key. The first two tell up to 8 other players who held evidence that it expired.
- cm_ExRemoveStraftat maps the result: 0 sets the output byte to 1 and returns 0, the codes 1, 2 and 3 are returned unchanged.
- cm_PruneCompletedStraftaten waits for the last command after every 32 removals.
- gs_CollectStraftatenByState(state, out) lists up to 32 record indexes with a given state. cut_RunProzess uses it with the action id to get the crimes of a trial.
- cm_InitCrimeRecords sets all 512 records to free and the id counter to 0.
- ls_LoadCrimeRecords also writes the state: it reads every record, state included, from the save game, so a loaded record can start in any state.
- The cm_ files are candidates of the commands slice. They are sources here because they write the same state field.
