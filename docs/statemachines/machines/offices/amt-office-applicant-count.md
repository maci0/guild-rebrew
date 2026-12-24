# Applicant counter of an office seat

Generated from [`data/offices/amt-office-applicant-count.json`](../../data/offices/amt-office-applicant-count.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Office application (Amtsbewerbung)](amt-office-application.md)

Counter of applicants on one vacant office seat. It is raised by each accepted application up to 4, lowered when an applicant is released or appointed to the twin seat, and zeroed when the seat is vacated.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-applicant-count)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 7 | `amt_OfficeSlots[i].pcount (OFFICE_SLOT +0x0c)` |

Reviewed: a second reader compared every transition with the code.

![Applicant counter of an office seat](../../svg/offices/amt-office-applicant-count.svg)

```mermaid
stateDiagram-v2
    state "0 applicants" as s0
    state "1 to 3 applicants" as s1
    state "4 applicants" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: accept
    s1 --> s2: accept [n == 3]
    s1 --> s1: accept
    s2 --> s1: applicant-gone
    s1 --> s0: applicant-gone [n == 1]
    s1 --> s1: applicant-gone
    any_state --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 applicants | `0` | initial | Nobody applies for the vacant office, so it cannot be filled yet. amt_ProcessOfficeElections ignores the seat. amt_FindOfficeWantingApplicants treats it as wanting applicants. |  |
| 1 to 3 applicants |  | normal | With exactly 1 applicant amt_FindOfficeWantingApplicants still reports the role. |  |
| 4 applicants | `4` | normal | Further applications are refused. amt_RankAvailableOffices reports the role as full instead of listing it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 applicants | accept |  | 1 to 3 applicants | The first applicant is counted. The seat now takes part in the next election. | `n++` |  | `0x004e8185` |
| 1 | 1 to 3 applicants | accept | `n == 3` | 4 applicants | The fourth applicant is counted and the seat stops taking applications. | `n++` |  | `0x004e8185` |
| 2 | 1 to 3 applicants | accept |  | 1 to 3 applicants | Another applicant is counted and the seat stays open for more. | `n++` |  | `0x004e8185` |
| 3 | 4 applicants | applicant-gone |  | 1 to 3 applicants | A full seat loses one applicant and can take applications again. | `n--` |  | `amt_ClearEntityOffices:30` |
| 4 | 1 to 3 applicants | applicant-gone | `n == 1` | 0 applicants | When the cause is an appointment to the twin seat the slot status also changes from 3 to 4. | `n--` |  | `amt_ClearEntityOffices:30` |
| 5 | 1 to 3 applicants | applicant-gone |  | 1 to 3 applicants | One of several applicants leaves and the others remain. | `n--` |  | `amt_ClearEntityOffices:30` |
| 6 | any state | reset |  | 0 applicants | Status 3 command, holder release, or the holder moving to another office. | `n = 0` |  | `amt_ApplyOfficeAssignment:160` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | Application accepted | An application for this seat passed the check. A combined application for two seats of the same role (arg[5] != 0xff) raises the count of both seats; the second seat must be vacant with fewer than 4 applicants but its status is not checked (0x004e810d to 0x004e8141). |
| `applicant-gone` | Applicant released or appointed to the twin seat | One applicant no longer competes for this seat. On release (amt_ClearEntityOffices, amt_ReleaseEntityOffices) every seat whose role equals the applicant's +0x168 byte and has a count above 0 is lowered, so both seats of a combined application lose one. |
| `reset` | Seat vacated | The seat is vacated or reopened and starts with no applicants. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | internal | int | 0 | 0..4 | pcount (+0x0c): number of characters applying for this seat. The client never raises it above 4. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ValidateOfficeApplication` | native disassembly | RELOC | GOLDTL `0x004e7ff0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ApplyOfficeAssignment` | C source | RELOC | GOLDTL `0x004e8360` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ClearEntityOffices` | C source | RELOC | GOLDTL `0x004e8940` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_FindOfficeWantingApplicants` | C source | RELOC | GOLDTL `0x004e9530` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ReleaseEntityOffices` | C source | RELOC | GOLDTL `0x004e89e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_RankAvailableOffices` | C source | RELOC | GOLDTL `0x004e8ee0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The election code collects at most min(pcount, 4) applicants by scanning all characters for a matching +0x168 byte.
- The decrement on the twin seat only happens while that seat has status 3 and a nonzero count (amt_ApplyOfficeAssignment:99).
- The count is also overwritten wholesale when a save game is loaded (amt_fio_LoadAemter, SERVER.amt_fio_LoadAemter:58); that writer is not modelled.
