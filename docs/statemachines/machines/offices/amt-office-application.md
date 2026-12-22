# Office application (Amtsbewerbung)

Generated from [`data/offices/amt-office-application.json`](../../data/offices/amt-office-application.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

A character applies for a city office. The client picks the open seat or seats of the role and sends an assign office command. The command check counts the applicant on the seat and stores the applied role in the character. The application ends with an appointment, a release or the daily synchronisation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-application)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 5 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Office application (Amtsbewerbung)](../../svg/offices/amt-office-application.svg)

```mermaid
stateDiagram-v2
    state "No application" as s0
    state "Pick seats" as s1
    state "Command sent" as s2
    state "Check on execution" as s3
    state "Applicant registered" as s4
    [*] --> s0
    s0 --> s1: apply
    s1 --> s0: [applied]
    s1 --> s0: [!role_known]
    s1 --> s2: [twin_role && (seat_a_open || seat_b_open)]
    s1 --> s0: [twin_role]
    s1 --> s2: [seat_a_open]
    s1 --> s0
    s2 --> s3: validate
    s3 --> s0: [!record_ok || applied]
    s3 --> s4: [alt_named && seat_a_open && seat_b_open]
    s3 --> s0: [alt_named]
    s3 --> s4: [primary_b ? seat_b_open ∶ seat_a_open]
    s3 --> s0
    s4 --> s0: appointed
    s4 --> s0: dropped
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No application |  | initial | The character has no pending application and may apply. |  |
| Pick seats |  | choice | The client chooses which seat or seats of the office the application names. |  |
| Command sent |  | normal | Body: character id, seat id, alternate seat id or 0xff, role. The send is bracketed by cm_SendLogAction and cm_SendTraceEnd with the text Amtsbewerbung. |  |
| Check on execution |  | choice | The application is tested again when the command executes, because the seats may have changed. |  |
| Applicant registered |  | normal | The character is a candidate for the office and waits for the decision. +0x168 holds the role and the seat counts one more applicant. | [Applicant counter of an office seat](amt-office-applicant-count.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No application | apply |  | Pick seats | The character asks to apply for an office. |  |  | `amt_ApplyForOffice.c:35` |
| 1 | Pick seats | automatic | `applied` | No application | The character already has a pending application and cannot apply for a second office. | `ret = -1`<br>returns `-1` |  | `amt_ApplyForOffice.c:36` |
| 2 | Pick seats | automatic | `!role_known` | No application | No city office with that role exists, so nothing is sent. | `ret = -1`<br>returns `-1` |  | `amt_ApplyForOffice.c:44` |
| 3 | Pick seats | automatic | `twin_role && (seat_a_open \|\| seat_b_open)` | Command sent | Two seat role: an open first seat becomes the primary seat and an open second seat the alternate. If only the second seat is open it becomes the primary. | `alt_named = seat_a_open && seat_b_open`<br>`primary_b = !seat_a_open`<br>`ret = 1` | `cm_SendAssignOffice` | `amt_ApplyForOffice.c:77` |
| 4 | Pick seats | automatic | `twin_role` | No application | Neither seat of this office is open, so the character cannot apply. | `ret = -1`<br>returns `-1` |  | `amt_ApplyForOffice.c:83` |
| 5 | Pick seats | automatic | `seat_a_open` | Command sent | The office has one seat and it is vacant and open, so the application is sent. | `alt_named = 0`<br>`primary_b = 0`<br>`ret = 1` | `cm_SendAssignOffice` | `amt_ApplyForOffice.c:94` |
| 6 | Pick seats | automatic |  | No application | The seat is held, closed or already has 4 applicants, so the application is not sent. | `ret = -1`<br>returns `-1` |  | `amt_ApplyForOffice.c:83` |
| 7 | Command sent | validate |  | Check on execution | The application command reaches execution. |  | `amt_ValidateOfficeApplication` | `cm_ExAssignOffice.c:24` |
| 8 | Check on execution | automatic | `!record_ok \|\| applied` | No application | The applicant vanished or applied elsewhere in the meantime, so the application is refused. | `reply = 2`<br>`seats_counted = 0` |  | `0x004e8008` |
| 9 | Check on execution | automatic | `alt_named && seat_a_open && seat_b_open` | Applicant registered | With an alternate seat: both seats must share the role, the template id must equal the role and its two seat flag must be set. Primary: holder -1, status 3, count below 4. Alternate: holder -1 and count below 4, its status is not tested. Both counts are raised. | `applied = 1`<br>`seats_counted = 2`<br>`reply = 1` |  | `0x004e8125` |
| 10 | Check on execution | automatic | `alt_named` | No application | An alternate seat was named but one of the two seats no longer passes its test, so the whole application is refused. There is no fallback to the seat that is still open. | `reply = 2`<br>`seats_counted = 0` |  | `0x004e8038` |
| 11 | Check on execution | automatic | `primary_b ? seat_b_open : seat_a_open` | Applicant registered | No alternate seat: primary seat must have holder -1, status 3 and count below 4. | `applied = 1`<br>`seats_counted = 1`<br>`reply = 1` |  | `0x004e8179` |
| 12 | Check on execution | automatic |  | No application | The seat is no longer vacant and open, so the application is refused. | `reply = 2`<br>`seats_counted = 0` |  | `0x004e8038` |
| 13 | Applicant registered | appointed |  | No application | The applicant got the office, so the application is settled. amt_ApplyOfficeAssignment clears +0x168 when it equals the new role. | `applied = 0` |  | `aemter.c:1083` |
| 14 | Applicant registered | dropped |  | No application | The application is dropped without an appointment. Done by amt_ClearEntityOffices, amt_ReleaseEntityOffices or the attribute change sent by amt_SyncAllOfficeSlots. | `applied = 0` |  | `aemter.c:1587` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `apply` | amt_ApplyForOffice(character, role) | A player picks an office in the application dialog, or an AI character decides to apply. |
| `validate` | cm_ExAssignOffice() | The assign office command is executed and checked on all machines. |
| `appointed` | Appointed to the applied role | The applicant wins the seat in the election. |
| `dropped` | Released or daily synchronisation | The application ends without appointment: the applicant is released or the daily clean-up clears it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `applied` | internal | bool | 0 |  | Character byte +0x168 is nonzero. |
| `role_known` | input | bool | 1 |  | One of slots 0 to 29 has the role. |
| `twin_role` | input | bool | 0 |  | The role has two seats (template field +0x10 nonzero). |
| `seat_a_open` | input | bool | 1 |  | First seat: holder -1, status 3, fewer than 4 applicants. |
| `seat_b_open` | input | bool | 0 |  | Second seat of a two seat role, same test. |
| `record_ok` | input | bool | 1 |  | The character record exists and its index word is not 0xffff. |
| `alt_named` | internal | bool | 0 |  | The sent command names an alternate seat (byte 5 not 0xff): both seats of a two seat role were open when the client picked them. |
| `primary_b` | internal | bool | 0 |  | The primary seat of the sent command is the second seat of a two seat role, because only that seat was open when the client picked it. |
| `ret` | output | int | 0 |  | Return value of amt_ApplyForOffice: -1 or the command handle (shown as 1). |
| `seats_counted` | output | int | 0 |  | Number of seats whose applicant count was raised. |
| `reply` | output | int | 0 |  | Reply code of cm_ExAssignOffice: 1 accepted, 2 refused. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ApplyForOffice` | C source | RELOC | GOLDTL `0x004e7d40` | [`amt_ApplyForOffice.c`](../../../../src/Develop/DieGildeAddOn/game/amt_ApplyForOffice.c) |
| `amt_ValidateOfficeApplication` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e7ff0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SubmitOfficeApplication` | C source | RELOC | GOLD `0x004e6180` | [`amt_SubmitOfficeApplication.c`](../../../../src/Develop/DieGildeAddOn/game/amt_SubmitOfficeApplication.c) |
| `amt_ValidateAndAssignOffice` | C source | EXACT | SERVER `0x1000b290` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ValidateOfficeCandidate` | C source | RELOC | GOLDTL `0x004e7f20` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `cm_ExAssignOffice` | C source | RELOC | GOLDTL `0x004cc410` | [`cm_ExAssignOffice.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExAssignOffice.c) |

## Sub-machines

- [Applicant counter of an office seat](amt-office-applicant-count.md): Counter of applicants on one vacant office seat. It is raised by each accepted application up to 4, lowered when an applicant is released or appointed to the twin seat, and zeroed when the seat is vacated.

## Notes

- amt_ValidateOfficeApplication is SIZE_MISMATCH in C. The checks and writes were read from GoldTL 0x004e7ff0 and agree with the C body.
- amt_SubmitOfficeApplication (GOLD 0x004e6180) is the Gold twin of amt_ApplyForOffice with the same decisions.
- The server uses amt_ValidateAndAssignOffice (aemter.c:395) with the same tests and writes. amt_ValidateOfficeCandidate (aemter.c:342) is a read only pre-check used by cm_ValidateOfficeCandidateCmd and cm_ChkOfficeCandidateGold: it also requires the alternate seat to have status 3.
- In amt_ApplyForOffice, when a two seat role has no second slot, the loop index ends at 30 and the fallthrough test at lines 82 to 90 reads slot 30. With the fixed table every two seat role (1, 4 and 7) has two slots, so this path needs both seats closed and then tests the second seat again.
- Callers: d2_RunAmtsbewerbungDialog, ai_RunAmtsbewerbung, d2_RunTutorialOfficeStep and amt_PurchaseOfficeApplication.
- A character whose application is pending cannot apply again until +0x168 is cleared.
