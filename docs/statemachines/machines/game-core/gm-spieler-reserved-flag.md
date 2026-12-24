# Citizen reserved for hiring flag

Generated from [`data/game-core/gm-spieler-reserved-flag.json`](../../data/game-core/gm-spieler-reserved-flag.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md)

Bit 0x2000 of the slot flags at +0x1c8 marks a free citizen that has been picked as a candidate worker, so a second search does not offer the same person. The employ command clears it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-spieler-reserved-flag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 6 | `*(int*) (slot + 0x1c8) & 0x2000` |

Reviewed: a second reader compared every transition with the code.

![Citizen reserved for hiring flag](../../svg/game-core/gm-spieler-reserved-flag.svg)

```mermaid
stateDiagram-v2
    state "Available" as s0
    state "Reserved" as s1
    [*] --> s0
    s0 --> s1: claim [suitable]
    s0 --> s0: claim
    s1 --> s1: claim
    s1 --> s0: employ
    s1 --> s0: reset
    s0 --> s0: employ
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Available | `0` | initial | The citizen can be offered as a candidate worker. |  |
| Reserved | `0x2000` | normal | The citizen is spoken for and is skipped by further searches. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Available | claim | `suitable` | Reserved | The first suitable citizen in slot order is reserved and returned to the caller. | `reserved = 1` |  | `gm_FindAndReserveEntity:44` |
| 1 | Available | claim |  | Available | This citizen does not fit the job and is passed over. |  |  | `gm_FindAndReserveEntity:8` |
| 2 | Reserved | claim |  | Reserved | A reserved citizen is never offered again. |  |  | `gm_FindAndReserveEntity:9` |
| 3 | Reserved | employ |  | Available | The citizen starts work and the reservation ends. | `reserved = 0` |  | `cm_ExEmployWorker:95` |
| 4 | Reserved | reset |  | Available | The whole flag word is cleared. | `reserved = 0` |  | `gm_ChangePlayerIdentityImpl:150` |
| 5 | Available | employ |  | Available | Hiring a citizen that was not reserved leaves the flag clear. |  |  | `cm_ExEmployWorker:95` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `claim` | gm_FindAndReserveEntity(building, role, group) | A workshop looks for a citizen to hire. |
| `employ` | cm_ExEmployWorker | The hiring command is executed for the citizen. |
| `reset` | slot rewritten | The slot is cleared by a new allocation or the flags are zeroed by the identity swap. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suitable` | input | bool | 1 |  | Role 0 or 1, no workplace (+0x16c), matching occupation group, class fits the job (or the job takes any), and sympathy towards the building's owner above -30 (or no owner). With a worker kind the citizen must also have that kind or none and be adult (age at least +0x20); with kind 0 those two tests are skipped, and kind 0 with group 0 searches nothing and reserves no one. |
| `reserved` | output | bool | 0 |  | Bit 0x2000 of +0x1c8. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_FindAndReserveEntity` | C source | RELOC | GOLDTL `0x00500240` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_ClaimResident` | C source | UNKNOWN |  | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `cm_ExEmployWorker` | C source | EXACT | SERVER `0x1000f730` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `gm_ChangePlayerIdentityImpl` | C source | EXACT | SERVER `0x10018530` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- The client employ command cm_ClientExEmployWorker (GOLDTL 0x004cbde0, RELOC) was read in full. It clears the bit at cm_ClientExEmployWorker:111 on the citizen it employs. When the requested citizen no longer exists or already has a workplace (+0x16c set), it creates a new citizen through sim_CreateCitizen instead (cm_ClientExEmployWorker:25-33) and clears the bit on that one, so the originally reserved citizen keeps bit 0x2000.
- No path that releases a reservation when the hire does not happen was found in spiel.c or sim.c.
- sim_ClaimResident (sim_ClaimResident:1) is the server shaped twin; no target has a row for it.
