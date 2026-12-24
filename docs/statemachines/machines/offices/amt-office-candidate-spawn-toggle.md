# Alternating spawn argument of office candidates

Generated from [`data/offices/amt-office-candidate-spawn-toggle.json`](../../data/offices/amt-office-candidate-spawn-toggle.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Outside candidates for unwanted offices](amt-office-npc-candidate.md)

A static value that alternates between 0 and 1 on every outside candidate spawned, so that consecutive candidates alternate in gender. It starts at 2, which means not yet seeded, and is seeded with a random 0 or 1 on first use.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-candidate-spawn-toggle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 4 | `dword at GoldTL 0x0068de28 (GoldDETL 0x006383a8, Gold 0x0060f0f8), initial value 2` |

Reviewed: a second reader compared every transition with the code.

![Alternating spawn argument of office candidates](../../svg/offices/amt-office-candidate-spawn-toggle.svg)

```mermaid
stateDiagram-v2
    state "2 Not seeded" as s0
    state "0" as s1
    state "1" as s2
    [*] --> s0
    s0 --> s2: spawn [rnd == 0]
    s0 --> s1: spawn
    s1 --> s2: spawn
    s2 --> s1: spawn
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 2 Not seeded | `2` | initial | Initial data value. No candidate was spawned in this session. |  |
| 0 | `0` | normal | The next candidate is spawned with argument 0. |  |
| 1 | `1` | normal | The next candidate is spawned with argument 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2 Not seeded | spawn | `rnd == 0` | 1 | The first candidate of the session gets a random 0 and the next one will get 1. | `passed = 0` |  | `amt_SpawnOfficeCandidate:12` |
| 1 | 2 Not seeded | spawn |  | 0 | The first candidate of the session gets a random 1 and the next one will get 0. | `passed = 1` |  | `amt_SpawnOfficeCandidate:12` |
| 2 | 0 | spawn |  | 1 | This candidate gets 0 and the value flips for the next one. | `passed = 0` |  | `amt_SpawnOfficeCandidate:28` |
| 3 | 1 | spawn |  | 0 | This candidate gets 1 and the value flips for the next one. | `passed = 1` |  | `amt_SpawnOfficeCandidate:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `spawn` | amt_SpawnOfficeCandidate() | One outside candidate is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `rnd` | input | bool | 0 |  | Result of gm_RandomMod(2) on the first use. |
| `passed` | output | int | 0 |  | Value passed as last argument of cm_RequestAllocSpieler for this candidate: the gender written to byte +9. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_SpawnOfficeCandidate` | C source | RELOC | GOLDTL `0x004e9730` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The last argument of cm_RequestAllocSpieler is the gender of the new character: gm_AllocSpieler writes it to byte +9, and the value 2 makes it roll gm_RandomMod(2) instead (gm_AllocSpieler:235-239, SERVER 0x10018850 EXACT). The toggle therefore alternates the gender of outside candidates; amt_InitOfficeHolders passes 0, 1 or 2 (random) in the same position.
- The value is not saved. It restarts at 2 with each program start.
- When amt_GetRankLimits fails the function returns before touching the value.
