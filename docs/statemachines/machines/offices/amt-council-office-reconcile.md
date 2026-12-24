# Round update of the council offices

Generated from [`data/offices/amt-council-office-reconcile.json`](../../data/offices/amt-council-office-reconcile.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Runs once per round from gm_RunRoundUpdate. It checks the seven council offices (roles 0x1c to 0x22): a holder who died, no longer carries the office or changed to a profession outside the range of the office is removed. Then the guild master offices and the richest citizen offices are filled again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-council-office-reconcile)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Round update of the council offices](../../svg/offices/amt-council-office-reconcile.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Checking council holders" as s1
    state "Action 0x80 running" as s2
    state "Guild master offices 0x1e to 0x21" as s3
    state "Offices 0x1c and 0x1d" as s4
    state "Office 0x22" as s5
    state "Done" as s6
    [*] --> s0
    s0 --> s1: start
    s1 --> s1: check-slot [!slot_held]
    s1 --> s1: check-slot [holder_alive && office_byte_matches && professi…]
    s1 --> s1: check-slot
    s1 --> s2: slots-done
    s2 --> s4: [action_0x80_running]
    s2 --> s3
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No council check is running. |  |
| Checking council holders |  | normal | The game checks whether each council member still fits the office. amt_CollectOfficeGroup7(1, 7) returns slots 30 to 36. Profession ranges by role: 0x1c 1 to 6, 0x1d 0x28 to 0x2d, 0x1e 0x22 to 0x27, 0x1f 0x2e to 0x33, 0x20 0x3a to 0x3f, 0x21 0x40 to 0x45, 0x22 0xd to 0x12. |  |
| Action 0x80 running |  | choice | Decides whether the guild master seats may be refilled now. |  |
| Guild master offices 0x1e to 0x21 |  | normal | The four guilds choose their Zunftmeister (guild master). amt_calc_zuenfte is called for roles 0x1e, 0x1f, 0x20 and 0x21. | [Guild master selection (amt_calc_zuenfte)](amt-zunft-master-selection.md) |
| Offices 0x1c and 0x1d |  | normal | The seats 0x1c and 0x1d go to the richest owner of two business classes. | [Council offices 0x1c and 0x1d by wealth](amt-council-richest-fill.md) |
| Office 0x22 |  | normal | Seat 0x22 goes to the richest owner of a third business class. | [Council office 0x22 by wealth](amt-council-office-22-fill.md) |
| Done |  | final | The council seats are up to date for this round. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Checking council holders | The round update starts by listing the seven council seats. | `removed = 0` | `amt_CollectOfficeGroup7` | `amt_UpdateAllOffices:15` |
| 1 | Checking council holders | check-slot | `!slot_held` | Checking council holders | Nobody holds this council office, so there is nobody to check. |  |  | `amt_UpdateAllOffices:19` |
| 2 | Checking council holders | check-slot | `holder_alive && office_byte_matches && profession >= (role == 0x1c ? 1 : (role == 0x1d ? 0x28 : (role == 0x1e ? 0x22 : (role == 0x1f ? 0x2e : (role == 0x20 ? 0x3a : (role == 0x21 ? 0x40 : 0xd)))))) && profession <= (role == 0x1c ? 1 : (role == 0x1d ? 0x28 : (role == 0x1e ? 0x22 : (role == 0x1f ? 0x2e : (role == 0x20 ? 0x3a : (role == 0x21 ? 0x40 : 0xd)))))) + 5` | Checking council holders | The council member still has the right to the office and keeps it. | `lo = role == 0x1c ? 1 : (role == 0x1d ? 0x28 : (role == 0x1e ? 0x22 : (role == 0x1f ? 0x2e : (role == 0x20 ? 0x3a : (role == 0x21 ? 0x40 : 0xd)))))` |  | `amt_UpdateAllOffices:63` |
| 3 | Checking council holders | check-slot |  | Checking council holders | Players are told, then a status 4 system command empties the slot. The function waits for the command. | `lo = role == 0x1c ? 1 : (role == 0x1d ? 0x28 : (role == 0x1e ? 0x22 : (role == 0x1f ? 0x2e : (role == 0x20 ? 0x3a : (role == 0x21 ? 0x40 : 0xd)))))`<br>`removed++` | `amt_NotifyOfficeLost` `amt_SendOfficeCommand` `cm_GetCommandStatus` `cm_StepCommandQueue` | `amt_UpdateAllOffices:70` |
| 4 | Checking council holders | slots-done |  | Action 0x80 running | The holder checks are finished and the refill of the seats begins. |  |  | `amt_UpdateAllOffices:78` |
| 5 | Action 0x80 running | automatic | `action_0x80_running` | Offices 0x1c and 0x1d | The guild master step is skipped while an action of type 0x80 exists. |  |  | `amt_UpdateAllOffices:78` |
| 6 | Action 0x80 running | automatic |  | Guild master offices 0x1e to 0x21 | No action of type 0x80 is active, so the four guild master seats are refilled. |  | `amt_calc_zuenfte` | `amt_UpdateAllOffices:79` |
| 7 | Guild master offices 0x1e to 0x21 | step |  | Offices 0x1c and 0x1d | The guild masters are settled. The wealth based seats 0x1c and 0x1d follow. |  | `amt_FillOffice0x1c0x1dFromRichest` | `amt_UpdateAllOffices:84` |
| 8 | Offices 0x1c and 0x1d | step |  | Office 0x22 | Seats 0x1c and 0x1d are settled. Seat 0x22 follows. |  | `amt_FillOffice0x22FromRichest` | `amt_UpdateAllOffices:85` |
| 9 | Office 0x22 | step |  | Done | All council seats were refilled and the routine ends. |  |  | `amt_UpdateAllOffices:86` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | amt_UpdateAllOffices() | The round update checks the council seats, once per game round. |
| `check-slot` | Check one council slot | The holder of the next council seat is tested. |
| `slots-done` | All 7 council slots checked | All seven council seats were tested. |
| `step` | Sub step finished | The current refill step has returned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `role` | input | int | 28 | 28..34 | Role of the council slot being checked. |
| `slot_held` | input | bool | 1 |  | Slot holder id is not -1. |
| `holder_alive` | input | bool | 1 |  | Record exists and byte +8 is nonzero. |
| `office_byte_matches` | input | bool | 1 |  | Holder byte +0x169 equals the role. |
| `profession` | input | int | 1 | 0..69 | Holder byte +0x164 (stat category). |
| `action_0x80_running` | input | bool | 0 |  | he_StartHandlungSearch(1, 0, 0x80) found an action. |
| `lo` | output | int | 0 |  | Lower bound of the profession range of the role. |
| `removed` | output | int | 0 |  | Holders removed in this run. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_UpdateAllOffices` | C source | RELOC | GOLDTL `0x004eafe0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_UpdateAllOffices` | C source | RELOC | GOLD `0x004e9260` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_CheckZunftTaxLaw` | C source | RELOC | GOLDTL `0x004eb180` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_CollectOfficeGroup7` | C source | RELOC | GOLDTL `0x004e8cb0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Sub-machines

- [Council office 0x22 by wealth](amt-council-office-22-fill.md): Gives council office 0x22 to the richest owner of a building of category 7 whose profession lies in 0xd to 0x12. A richer candidate replaces the current holder.
- [Council offices 0x1c and 0x1d by wealth](amt-council-richest-fill.md): Gives one of the two council offices 0x1c and 0x1d to the richest owner among two building classes. Only one of the two offices is held at a time. A richer candidate replaces the holder, and the office switches when the candidate belongs to the other class.
- [Guild master selection (amt_calc_zuenfte)](amt-zunft-master-selection.md): Fills one guild master office (Zunftmeister, roles 0x1e to 0x21). It needs at least three buildings of the guild trade. If the guild house does not exist yet it orders its construction for the city. Otherwise the richest eligible building owner replaces the current master when richer.

## Notes

- amt_UpdateAllOffices (GOLD 0x004e9260) is the Gold body of the same routine with the same switch and call order.
- The switch on the role (amt_UpdateAllOffices:24) is a pure range table. Roles outside 0x1c to 0x22 are skipped by its default case.
- amt_CheckZunftTaxLaw (amt_CheckZunftTaxLaw:1, called from gm_CalcEntityTaxSlots) triggers the guild master step under the opposite condition: when an action of type 0x80 is running it calls amt_calc_zuenfte for the four guild roles and returns 0. Otherwise it maps its argument to a guild house category (1 to 0x18, 2 to 0x19, 3 to 0x1a, 4 to 0x17, 5 returns 0) and returns 1 when such a building exists and mask 1 of its byte +0x5a is clear. In Gold the cases 4 and 5 are exchanged.
- amt_NotifyOfficeLost is called even when the holder record is missing. It returns at once for a null pointer.
