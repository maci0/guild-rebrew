# Special offices daily cycle (Amt = office)

Generated from [`data/actions/he-run-special-offices.json`](../../data/actions/he-run-special-offices.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0xa2, a permanent record that walks the special office routine in five timed steps and wraps around. Each step calls one amt_ routine, sets the next due time and requests the next state with cm_SendSetHE.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-special-offices)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 5 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Special offices daily cycle (Amt = office)](../../svg/actions/he-run-special-offices.svg)

```mermaid
stateDiagram-v2
    state "0 Retire expired rulers" as s0
    state "1 Spawn historical office holders" as s1
    state "2 Nominate candidates" as s2
    state "3 Vacate special office" as s3
    state "4 Assign special offices" as s4
    [*] --> s0
    s0 --> s1: step [!hold]
    s1 --> s2: step [!hold]
    s2 --> s3: step [!hold]
    s3 --> s4: step [!hold]
    s4 --> s0: step [!hold]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Retire expired rulers | `0` | initial | Start of the cycle: rulers whose term has run out are retired. |  |
| 1 Spawn historical office holders | `1` | normal | Historical office holders are put into the game. |  |
| 2 Nominate candidates | `2` | normal | Candidates for the special offices are nominated. |  |
| 3 Vacate special office | `3` | normal | The special office is vacated for the new holder. |  |
| 4 Assign special offices | `4` | normal | The special offices are assigned; afterwards the cycle starts over. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Retire expired rulers | step | `!hold` | 1 Spawn historical office holders | Rulers whose term has run out are retired. The next step follows two hours later. |  | `amt_RetireExpiredRulers` `gm_AddTime` `cm_SendSetHE` | `he_RunSpecialOffices.c:25` |
| 1 | 1 Spawn historical office holders | step | `!hold` | 2 Nominate candidates | Historical office holders enter the game. The next step follows two hours later. |  | `amt_SpawnHistoricalOfficeHolders` `gm_AddTime` `cm_SendSetHE` | `he_RunSpecialOffices.c:30` |
| 2 | 2 Nominate candidates | step | `!hold` | 3 Vacate special office | Special office candidates are nominated. sim_SetSyncParams(0x16, 0, 0) sets the due time to 22:00 of the same day. |  | `amt_NominateSpecialOfficeCandidates` `sim_SetSyncParams` `cm_SendSetHE` | `he_RunSpecialOffices.c:35` |
| 3 | 3 Vacate special office | step | `!hold` | 4 Assign special offices | The special office is vacated. sim_SetSyncParams(6, 5, 0) and the day increment set the due time to 06:05 of the next day. |  | `amt_VacateSpecialOffice` `sim_SetSyncParams` `cm_SendSetHE` | `he_RunSpecialOffices.c:41` |
| 4 | 4 Assign special offices | step | `!hold` | 0 Retire expired rulers | Special offices are assigned. sim_SetSyncParams(0xa, 0, 0) sets the due time to 10:00 of the same day, where the cycle starts again. |  | `amt_AssignSpecialOffices` `sim_SetSyncParams` `cm_SendSetHE` | `he_RunSpecialOffices.c:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunSpecialOffices() | One call of the run handler for this action record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. The handler returns while it is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSpecialOffices` | C source | RELOC | GOLDTL `0x0057baa0` | [`he_RunSpecialOffices.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSpecialOffices.c) |

## Notes

- The handler has no cancel case and never frees the record.
- sim_SetSyncParams(t, hour, minute, second) (EXACT, GOLDTL 0x00500c50) writes the hour word +4, the minute +6 and the second +0xa of the timestamp and keeps the day. The daily cycle is therefore 10:00 retire, 12:00 historical holders, 14:00 nominate, 22:00 vacate, 06:05 next day assign, 10:00 retire. The create handler he_InitSpecialOffices (RELOC, GOLDTL 0x0057ba50) is not covered by a transition: unless flag 4 is set, a record created while the hour is above 10 (11:00 or later) gets the due time 10:00:00 of the next day and action_state 0; one created before 11:00 keeps the request time.
