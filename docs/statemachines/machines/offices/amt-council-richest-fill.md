# Council offices 0x1c and 0x1d by wealth

Generated from [`data/offices/amt-council-richest-fill.json`](../../data/offices/amt-council-richest-fill.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Round update of the council offices](amt-council-office-reconcile.md)

Gives one of the two council offices 0x1c and 0x1d to the richest owner among two building classes. Only one of the two offices is held at a time. A richer candidate replaces the holder, and the office switches when the candidate belongs to the other class.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-council-richest-fill)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Council offices 0x1c and 0x1d by wealth](../../svg/offices/amt-council-richest-fill.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Enough buildings" as s1
    state "Pick by wealth" as s2
    state "Done" as s3
    [*] --> s0
    s0 --> s1: run
    s1 --> s3: [found ＜ 3 || candidates == 0]
    s1 --> s2
    s2 --> s3: [!richer]
    s2 --> s3: [has_holder && same_class]
    s2 --> s3: [has_holder]
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No review is running. |  |
| Enough buildings |  | choice | Checks that the town has enough businesses of the two classes. |  |
| Pick by wealth |  | choice | The richest candidate is compared with the current holder. |  |
| Done |  | final | The review of seats 0x1c and 0x1d is finished. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | Enough buildings | The owners of the two building classes are collected as candidates. | `office = 0`<br>`other_emptied = 0` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `amt_FillOffice0x1c0x1dFromRichest:27` |
| 1 | Enough buildings | automatic | `found < 3 \|\| candidates == 0` | Done | Fewer than three such buildings or no fitting owner: the seats are left as they are. |  |  | `amt_FillOffice0x1c0x1dFromRichest:81` |
| 2 | Enough buildings | automatic |  | Pick by wealth | Enough candidates exist. Their wealth is compared. |  | `gm_CalcPersonWealth` | `amt_FillOffice0x1c0x1dFromRichest:115` |
| 3 | Pick by wealth | automatic | `!richer` | Done | Nobody is richer than the current holder, so nothing changes. |  |  | `amt_FillOffice0x1c0x1dFromRichest:123` |
| 4 | Pick by wealth | automatic | `has_holder && same_class` | Done | Same class: the candidate gets the office of his class. The messages name the old holder's office byte. | `office = best_low_class ? 0x1c : 0x1d` | `amt_NotifyOfficeLost` `amt_NotifyOfficeAppointed` `amt_SendOfficeCommand` | `amt_FillOffice0x1c0x1dFromRichest:127` |
| 5 | Pick by wealth | automatic | `has_holder` | Done | Other class: the candidate gets the office of his class and the other office is emptied. | `office = best_low_class ? 0x1c : 0x1d`<br>`other_emptied = 1` | `amt_SendOfficeCommand` `amt_NotifyOfficeLost` `amt_NotifyOfficeAppointed` | `amt_FillOffice0x1c0x1dFromRichest:139` |
| 6 | Pick by wealth | automatic |  | Done | Both seats were empty. The richest candidate takes the seat of his class and players are told. | `office = best_low_class ? 0x1c : 0x1d` | `amt_SendOfficeCommand` `amt_NotifyOfficeAppointed` | `amt_FillOffice0x1c0x1dFromRichest:154` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | amt_FillOffice0x1c0x1dFromRichest() | The wealth based council seats 0x1c and 0x1d are reviewed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | int | 3 | 0..64 | Buildings of category 4 or 0x10 with an owner other than the city and mask 1 of +0x5a clear. Each scan stops once 16 candidates are collected. |
| `candidates` | input | int | 1 | 0..16 | Distinct owners with profession 1 to 6 (category 4) or 0x28 to 0x2d (category 0x10). |
| `has_holder` | input | bool | 0 |  | Office 0x1c has a holder, or else office 0x1d has one. |
| `richer` | input | bool | 1 |  | A candidate other than the holder is richer than the holder, or has wealth above 0 when both seats are empty. |
| `same_class` | input | bool | 0 |  | Profession bytes of holder and candidate differ by less than 6. |
| `best_low_class` | input | bool | 1 |  | The candidate has profession 1 to 6. |
| `office` | output | int | 0 |  | Office given to the candidate. |
| `other_emptied` | output | bool | 0 |  | The other office got a status 1 command without a character. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_FillOffice0x1c0x1dFromRichest` | C source | RELOC | GOLDTL `0x004ea620` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The current holder is the holder of 0x1c when that slot is held, otherwise the holder of 0x1d (amt_FillOffice0x1c0x1dFromRichest:106). When the chosen id has no record the seats count as empty.
- The commands are status 1 system commands and are not waited for.
- In the same class branch the candidate's office slot is chosen by the candidate's profession, while the notification texts use the old holder's +0x169 byte.
