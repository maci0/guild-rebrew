# Office slot status

Generated from [`data/offices/amt-office-slot-status.json`](../../data/offices/amt-office-slot-status.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Status byte of one office slot (Amt). It tells whether the office is held, under a dismissal motion, vacant and open for applications, or vacant and closed. It changes when an office command is executed, when a character loses all offices, and in the daily synchronisation after the council session.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-slot-status)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 5 | 22 | `amt_OfficeSlots[i].status (OFFICE_SLOT +0x10)` |

Reviewed: a second reader compared every transition with the code.

![Office slot status](../../svg/offices/amt-office-slot-status.svg)

```mermaid
stateDiagram-v2
    state "0 Reset" as s0
    state "1 Held" as s1
    state "2 Dismissal motion pending" as s2
    state "3 Vacant, open" as s3
    state "4 Vacant, closed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: cmd-status-1
    s1 --> s2: cmd-status-2 [setter == 0]
    any_state --> s3: cmd-status-3
    any_state --> s4: cmd-status-4
    s3 --> s3: application-accepted [holder == 0 && pcount ＜ 4]
    s3 --> s4: twin-seat-filled [pcount == 1]
    s3 --> s3: twin-seat-filled [pcount ＞ 1]
    any_state --> s3: holder-released [holder && hour ≤ 11]
    any_state --> s4: holder-released [holder && hour ＞ 11]
    any_state --> s4: holder-took-other-office [holder]
    any_state --> s1: setter-released [setter]
    s1 --> s1: applicant-released [pcount ＞ 0]
    s2 --> s2: applicant-released [pcount ＞ 0]
    s3 --> s3: applicant-released [pcount ＞ 0]
    s4 --> s4: applicant-released [pcount ＞ 0]
    s2 --> s1: daily-sync [holder && holder_alive]
    s4 --> s3: daily-sync [!(holder && holder_alive)]
    s1 --> s3: daily-sync [!(holder && holder_alive)]
    s2 --> s3: daily-sync [!(holder && holder_alive)]
    s0 --> s3: daily-sync [!(holder && holder_alive)]
    s0 --> s1: daily-sync [holder && holder_alive]
    s4 --> s1: daily-sync [holder && holder_alive]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Reset | `0` | initial | Value after the table reset. No code tests for 0. City slots leave it when amt_InitOfficeHolders appoints the first holders. |  |
| 1 Held | `1` | normal | Normal state of an occupied office. Also written with holder -1 when a council or title slot is emptied by a status 1 command without a character. |  |
| 2 Dismissal motion pending | `2` | normal | The holder keeps the slot, msetter names the challenger. Resolved by a vote in the next election round. |  |
| 3 Vacant, open | `3` | normal | No holder. Up to 4 applicants are counted in pcount. |  |
| 4 Vacant, closed | `4` | normal | No holder and no applications until the daily synchronisation reopens the slot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cmd-status-1 |  | 1 Held | Slot holder = character or -1, setter = second id of the request, status = request byte 5. The applicant count is kept. | `holder = cmd_entity`<br>`setter = 0` |  | `amt_ApplyOfficeAssignment:156` |
| 1 | 1 Held | cmd-status-2 | `setter == 0` | 2 Dismissal motion pending | User commands (mode byte not 0xff) pass amt_ValidateOfficeRequest only when the slot has status 1 and no setter. amt_AssignEntityOfficeDefault is the only sender of status 2. | `setter = 1` |  | `amt_ValidateOfficeRequest:16` |
| 2 | any state | cmd-status-3 |  | 3 Vacant, open | Status 3 also zeroes the applicant count. | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `amt_ApplyOfficeAssignment:159` |
| 3 | any state | cmd-status-4 |  | 4 Vacant, closed | The holder is removed and the office is closed for the rest of the day. Senders include dismissals by guild privilege and the office audit, council holders who no longer qualify, a lost duel or trial punishment, and the election round when a motion's holder is gone but its setter lives (amt_ProcessOfficeElections:28). | `holder = 0`<br>`setter = 0` |  | `amt_ApplyOfficeAssignment:158` |
| 4 | 3 Vacant, open | application-accepted | `holder == 0 && pcount < 4` | 3 Vacant, open | Requires holder -1, status 3 and fewer than 4 applicants. | `pcount++` |  | `0x004e8125` |
| 5 | 3 Vacant, open | twin-seat-filled | `pcount == 1` | 4 Vacant, closed | The count drops to 0 and the slot closes. | `pcount = 0` |  | `amt_ApplyOfficeAssignment:103` |
| 6 | 3 Vacant, open | twin-seat-filled | `pcount > 1` | 3 Vacant, open | One of several applicants got the twin seat. The remaining applicants keep competing for this seat. | `pcount--` |  | `amt_ApplyOfficeAssignment:101` |
| 7 | any state | holder-released | `holder && hour <= 11` | 3 Vacant, open | Status becomes 3 up to hour 11. | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `amt_ClearEntityOffices:17` |
| 8 | any state | holder-released | `holder && hour > 11` | 4 Vacant, closed | After hour 11 the slot closes for the day. | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `amt_ClearEntityOffices:17` |
| 9 | any state | holder-took-other-office | `holder` | 4 Vacant, closed | When a character who already holds a city office is appointed to another one, the old slot is emptied with status 4. | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `amt_ApplyOfficeAssignment:64` |
| 10 | any state | setter-released | `setter` | 1 Held | A slot whose setter is released goes back to status 1 and loses the setter. | `setter = 0` |  | `amt_ClearEntityOffices:22` |
| 11 | 1 Held | applicant-released | `pcount > 0` | 1 Held | An applicant counted on a held seat is withdrawn. Normally a held seat has no applicants, the count is only lowered when above 0. | `pcount--` |  | `amt_ClearEntityOffices:30` |
| 12 | 2 Dismissal motion pending | applicant-released | `pcount > 0` | 2 Dismissal motion pending | An applicant counted on a seat under a dismissal motion is withdrawn. | `pcount--` |  | `amt_ClearEntityOffices:30` |
| 13 | 3 Vacant, open | applicant-released | `pcount > 0` | 3 Vacant, open | Every slot whose role equals the applied role of the released character loses one applicant. The status is not changed here. | `pcount--` |  | `amt_ClearEntityOffices:30` |
| 14 | 4 Vacant, closed | applicant-released | `pcount > 0` | 4 Vacant, closed | An applicant counted on a closed seat is withdrawn. | `pcount--` |  | `amt_ClearEntityOffices:30` |
| 15 | 2 Dismissal motion pending | daily-sync | `holder && holder_alive` | 1 Held | Holder alive and status not 1: status 1 command with the holder. | `setter = 0` |  | `0x004ea37b` |
| 16 | 4 Vacant, closed | daily-sync | `!(holder && holder_alive)` | 3 Vacant, open | No living holder and status not 3: amt_VacateOfficeSlot (status 3 command). | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `0x004ea399` |
| 17 | 1 Held | daily-sync | `!(holder && holder_alive)` | 3 Vacant, open | The holder died or vanished without a release: the daily clean-up opens the office for applications. | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `0x004ea399` |
| 18 | 2 Dismissal motion pending | daily-sync | `!(holder && holder_alive)` | 3 Vacant, open | A dismissal motion was still pending but the holder is gone: the daily clean-up opens the office. | `holder = 0`<br>`setter = 0`<br>`pcount = 0` |  | `0x004ea399` |
| 19 | 0 Reset | daily-sync | `!(holder && holder_alive)` | 3 Vacant, open | An office that never had a holder is opened for applications by the daily clean-up. | `pcount = 0` |  | `0x004ea399` |
| 20 | 0 Reset | daily-sync | `holder && holder_alive` | 1 Held | An office whose holder was written without a command is confirmed as held by the daily clean-up. |  |  | `0x004ea37b` |
| 21 | 4 Vacant, closed | daily-sync | `holder && holder_alive` | 1 Held | A closed office that has a living holder again is confirmed as held by the daily clean-up. |  |  | `0x004ea37b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `cmd-status-1` | Execute office command, status 1 | Appoint or confirm. Sent with a character by elections and fills, with -1 to empty a council or title slot. |
| `cmd-status-2` | Execute office command, status 2 | Dismissal motion: the holder stays, the setter is recorded. |
| `cmd-status-3` | Execute office command, status 3 | Vacate and open for applications (amt_VacateOfficeSlot). |
| `cmd-status-4` | Execute office command, status 4 | Vacate and close. |
| `application-accepted` | amt_ValidateOfficeApplication() accepts | An applicant is counted on this slot. |
| `twin-seat-filled` | Other seat of the same role filled | Roles with two seats: one applicant was appointed to the other seat. |
| `applicant-released` | Applicant loses all offices | A character who applied for this office dies, is blocked or changes identity, so his application is withdrawn. |
| `holder-released` | Holder loses all offices | amt_ClearEntityOffices, or amt_ReleaseEntityOffices with a nonzero flag. |
| `holder-took-other-office` | Holder appointed to another city office | The holder of this office was appointed to a different city office and leaves this one behind. |
| `setter-released` | Setter loses all offices | The character who filed the dismissal motion dies or loses all offices, so the motion lapses. |
| `daily-sync` | amt_SyncAllOfficeSlots() | Slots 0 to 29 only. Runs after the council session or when no session is needed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `holder` | internal | bool | 0 |  | 1 when mplayerid (+0x04) names a character, 0 when it is -1. |
| `setter` | internal | bool | 0 |  | 1 when msetter (+0x14) names the character who filed the dismissal motion. |
| `pcount` | internal | int | 0 | 0..4 | Applicant count (+0x0c). |
| `cmd_entity` | input | bool | 1 |  | 1 when the status 1 command carries a character id, 0 when it carries -1. |
| `hour` | input | int | 8 | 0..23 | Game hour when a holder is released. |
| `holder_alive` | input | bool | 1 |  | Holder record exists and its byte +8 is nonzero. Read by the daily synchronisation. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ApplyOfficeAssignment` | C source | RELOC | GOLDTL `0x004e8360` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ClearEntityOffices` | C source | RELOC | GOLDTL `0x004e8940` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ReleaseEntityOffices` | C source | RELOC | GOLDTL `0x004e89e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ValidateOfficeRequest` | C source | RELOC | GOLDTL `0x004e82d0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ValidateOfficeApplication` | native disassembly | RELOC | GOLDTL `0x004e7ff0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SyncAllOfficeSlots` | native disassembly | RELOC | GOLDTL `0x004ea350` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ApplyOfficeAssignment` | C source | RELOC | SERVER `0x1000b4d0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ClearEntityOffices` | C source | RELOC | SERVER `0x1000b990` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ReleaseEntityOffices` | C source | RELOC | SERVER `0x1000ba30` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- amt_ApplyOfficeAssignment copies request byte 5 into the status without a range check. The game code in this slice only sends 1, 2, 3 and 4.
- amt_ReleaseEntityOffices with flag 0 keeps the holder: only setter references and the application of the character are dropped. cm_ExBlockCharacter passes the flag.
- amt_ClearEntityOffices has one body for the servers, GOLD and GOLDDE (GOLD.amt_ClearEntityOffices:1) and one for GOLDTL and GOLDDETL (amt_ClearEntityOffices:1). Both walk amt_OfficeSlots and write the same values.
- The daily synchronisation also clears the applied office byte (+0x168) of every character and the held office byte (+0x166) of a dead or missing holder record.
- Slots 30 to 41 (council, title and ruler slots) are never touched by the daily synchronisation. Their status only changes through commands.
- The transitions of amt_SyncAllOfficeSlots and amt_ValidateOfficeApplication were read from the GoldTL code at 0x004ea350 and 0x004e7ff0.
