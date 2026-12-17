# Water sound slot tables

Generated from [`data/runtime/runtime-d3sndw-tables.json`](../../data/runtime/runtime-d3sndw-tables.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

d3sndw_Init allocates three tables with one entry per sound slot: a sine table over one full turn (d3snd_ProbeSinTable), a table of water ids (d3sndw_SlotWaterIds) and a table of slot states (d3sndw_SlotStates). d3sndw_Shutdown frees them. d3snd_UpdateAmbientSources uses them to look for water in a circle around the camera and play its ambient sound. The files sit under Units/m_alloc by address.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-d3sndw-tables)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 10 | `d3snd_ProbeSinTable` |

Reviewed: a second reader compared every transition with the code.

![Water sound slot tables](../../svg/runtime/runtime-d3sndw-tables.svg)

```mermaid
stateDiagram-v2
    state "No tables" as s0
    state "Tables allocated" as s1
    [*] --> s0
    s0 --> s0: init [n ≤ 4]
    s0 --> s0: init [fail_alloc == 1]
    s0 --> s0: init [fail_alloc == 2]
    s0 --> s0: init [fail_alloc == 3]
    s0 --> s1: init
    s1 --> s1: init [n ＞ 4 && fail_alloc == 0]
    s1 --> s1: init [n ≤ 4]
    s1 --> s0: init
    s1 --> s0: shutdown
    s0 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No tables | `d3snd_ProbeSinTable == 0` | initial | The water sound slots do not exist. |  |
| Tables allocated | `d3snd_ProbeSinTable != 0` | normal | All three tables exist. The sine table holds sin(i * 2 pi / n) for each slot i, the other two are zeroed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No tables | init | `n <= 4` | No tables | Fewer than five slots are refused. | `ret = 0` |  | `d3sndw_Init.c:23` |
| 1 | No tables | init | `fail_alloc == 1` | No tables | No memory for the sine table. The slot count was already stored. | `slots = n`<br>`ret = 0` | `m_alloc` | `d3sndw_Init.c:28` |
| 2 | No tables | init | `fail_alloc == 2` | No tables | No memory for the water id table. The sine table is freed again. | `slots = n`<br>`ret = 0` | `m_alloc` `m_FreeTracked` | `d3sndw_Init.c:89` |
| 3 | No tables | init | `fail_alloc == 3` | No tables | No memory for the state table. The two earlier tables are freed again. | `slots = n`<br>`ret = 0` | `m_alloc` `m_FreeTracked` | `d3sndw_Init.c:82` |
| 4 | No tables | init |  | Tables allocated | All tables are allocated and the sine table filled in steps of 2 pi / n. | `slots = n`<br>`ret = 1` | `m_alloc` `sin` | `d3sndw_Init.c:80` |
| 5 | Tables allocated | init | `n > 4 && fail_alloc == 0` | Tables allocated | A second init has no guard: it allocates new tables and the old ones are leaked. | `slots = n`<br>`ret = 1` | `m_alloc` | `d3sndw_Init.c:27` |
| 6 | Tables allocated | init | `n <= 4` | Tables allocated | A second init with fewer than five slots is refused and the old tables stay. | `ret = 0` |  | `d3sndw_Init.c:23` |
| 7 | Tables allocated | init |  | No tables | A failed second init: the failed m_alloc result (0) overwrites the old table pointer and the cleanup clears the others, so no tables are left and the old ones are leaked. | `slots = n`<br>`ret = 0` | `m_alloc` `m_FreeTracked` | `d3sndw_Init.c:27` |
| 8 | Tables allocated | shutdown |  | No tables | The three tables are freed and their pointers cleared. |  | `m_FreeTracked` | `d3sndw_Shutdown.c:10` |
| 9 | No tables | shutdown |  | No tables | The water sounds were never set up, so there is nothing to free. |  |  | `d3sndw_Shutdown.c:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3sndw_Init(n) | The 3D sound setup asks for n slots. |
| `shutdown` | d3sndw_Shutdown() | The 3D sound teardown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 48 | 0..65535 | Requested number of slots. The engine start passes 0x30 (main_OpenEngine.c:123). |
| `fail_alloc` | input | int | 0 | 0 = none, 1 = sine table, 2 = water id table, 3 = state table | Which of the three allocations fails. |
| `slots` | internal | int | 0 |  | d3sndw_SlotCount. |
| `ret` | output | int | 0 |  | Return value of d3sndw_Init. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3sndw_Init` | C source | RELOC | GOLDTL `0x00419480` | [`d3sndw_Init.c`](../../../../src/Develop/Units/m_alloc/d3sndw_Init.c) |
| `d3sndw_Shutdown` | C source | RELOC | GOLDTL `0x004195f0` | [`d3sndw_Shutdown.c`](../../../../src/Develop/Units/m_alloc/d3sndw_Shutdown.c) |

## Notes

- d3sndw_Shutdown does not reset d3sndw_SlotCount.
- The cleanup after a failed state table allocation writes d3sndw_SlotWaterIds = 0 twice and d3snd_ProbeSinTable = 0 once (d3sndw_Init.c:83 to d3sndw_Init.c:86), as in the binary.
