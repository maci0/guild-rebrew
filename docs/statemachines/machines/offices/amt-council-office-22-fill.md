# Council office 0x22 by wealth

Generated from [`data/offices/amt-council-office-22-fill.json`](../../data/offices/amt-council-office-22-fill.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Round update of the council offices](amt-council-office-reconcile.md)

Gives council office 0x22 to the richest owner of a building of category 7 whose profession lies in 0xd to 0x12. A richer candidate replaces the current holder.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-council-office-22-fill)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Council office 0x22 by wealth](../../svg/offices/amt-council-office-22-fill.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Enough buildings" as s1
    state "Pick by wealth" as s2
    state "Done" as s3
    [*] --> s0
    s0 --> s1: run
    s1 --> s3: [total ＜ 3 || candidates == 0]
    s1 --> s2
    s2 --> s3: [richer && has_holder]
    s2 --> s3: [richer]
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No review is running. |  |
| Enough buildings |  | choice | Checks that the town has enough buildings of category 7. |  |
| Pick by wealth |  | choice | The richest candidate is compared with the current holder. |  |
| Done |  | final | The review of seat 0x22 is finished. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | Enough buildings | The owners of category 7 buildings are collected as candidates. | `appointed = 0` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `amt_FillOffice0x22FromRichest:22` |
| 1 | Enough buildings | automatic | `total < 3 \|\| candidates == 0` | Done | Fewer than three such buildings or no fitting owner: the seat is left as it is. |  |  | `amt_FillOffice0x22FromRichest:38` |
| 2 | Enough buildings | automatic |  | Pick by wealth | Enough candidates exist. Their wealth is compared. |  | `gm_CalcPersonWealth` | `amt_FillOffice0x22FromRichest:56` |
| 3 | Pick by wealth | automatic | `richer && has_holder` | Done | A richer candidate replaces the holder. Players are told who lost and who got the seat. | `appointed = 1` | `amt_SendOfficeCommand` `amt_NotifyOfficeLost` `amt_NotifyOfficeAppointed` | `amt_FillOffice0x22FromRichest:65` |
| 4 | Pick by wealth | automatic | `richer` | Done | The seat was empty and the richest candidate takes it. Players are told. | `appointed = 1` | `amt_SendOfficeCommand` `amt_NotifyOfficeAppointed` | `amt_FillOffice0x22FromRichest:70` |
| 5 | Pick by wealth | automatic |  | Done | The current holder is still the richest, so nothing changes. |  |  | `amt_FillOffice0x22FromRichest:63` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | amt_FillOffice0x22FromRichest() | The wealth based council seat 0x22 is reviewed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `total` | input | int | 3 | 0..64 | Category 7 buildings with an owner and mask 1 of +0x5a clear. The scan stops once 16 candidates are collected. |
| `candidates` | input | int | 1 | 0..16 | Distinct owners of category 7 buildings whose profession byte lies in 0xd to 0x12. |
| `has_holder` | input | bool | 0 |  | Council seat 0x22 currently has a holder. |
| `richer` | input | bool | 1 |  | A candidate other than the holder is richer than the holder, or has wealth above 0 when the office is empty. |
| `appointed` | output | bool | 0 |  | 1 when the call gave the seat to a new holder. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_FillOffice0x22FromRichest` | C source | RELOC | GOLDTL `0x004ea9a0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- Unlike the 0x1c and 0x1d fill, this scan does not exclude buildings owned by the city character.
- amt_NotifyOfficeAppointed and amt_NotifyOfficeLost only act for characters of type 5, 6 or 7 and post the text to every character of type 6 (message class 0x5fd) and 7 (0x5fe).
