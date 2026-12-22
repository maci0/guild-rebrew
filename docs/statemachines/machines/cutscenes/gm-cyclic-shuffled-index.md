# Duel shuffled index pool

Generated from [`data/cutscenes/gm-cyclic-shuffled-index.json`](../../data/cutscenes/gm-cyclic-shuffled-index.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Duel (Duell)](cut-duel.md)

A table of shuffled indices with a draw cursor. The duel cutscene fills the pool with 10 shuffled values; each draw reads the entry at the cursor modulo the pool size, reduces it modulo the caller's range and advances the cursor, so the duel's random choices (moves, shots) cycle through the shuffled order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-cyclic-shuffled-index)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 2 | 3 | `cut_ShufflePoolPos (GOLDTL 0x772f60, GOLD 0x6f0db0)` |

Reviewed: a second reader compared every transition with the code.

![Duel shuffled index pool](../../svg/cutscenes/gm-cyclic-shuffled-index.svg)

```mermaid
stateDiagram-v2
    state "Not filled" as s0
    state "Pool ready" as s1
    [*] --> s0
    s0 --> s1: init
    s1 --> s1: init
    s1 --> s1: draw
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not filled |  | initial | No duel has filled the pool in this session; the table and size still hold their load-time values. |  |
| Pool ready |  | normal | The shuffled table holds count values and the cursor points at the next one to hand out. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not filled | init |  | Pool ready | The first duel fills the table with a shuffle of 0..9 and resets the cursor. | `count = 10`<br>`pos = 0` | `gm_GenerateShuffledIndices` | `cut_InitShufflePool.c:11` |
| 1 | Pool ready | init |  | Pool ready | A new duel reshuffles the table and starts handing out values from the first entry. | `count = 10`<br>`pos = 0` | `gm_GenerateShuffledIndices` | `cut_InitShufflePool.c:11` |
| 2 | Pool ready | draw |  | Pool ready | The next shuffled value is taken and reduced to the requested range; after count draws the order repeats. | `slot = pos % count`<br>`pos++` |  | `gm_NextCyclicShuffledIndex.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | cut_InitShufflePool(count) | The duel cutscene starts and refills the pool with a new shuffle. |
| `draw` | gm_NextCyclicShuffledIndex(range) | A duel step needs a random choice in 0..range-1 (6 to 9 in the duel code). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 10 | 1..1000 | Pool size (cut_ShufflePoolLimit). cut_MainDuell sets 10. |
| `pos` | internal | int | 0 | 0..100000 | Draw cursor (cut_ShufflePoolPos). It only grows; the pool index is pos modulo count. |
| `slot` | output | int | 0 |  | Pool index read by the last draw: pos modulo count before the increment. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_InitShufflePool` | C source | RELOC | GOLDTL `0x004dfef0` | [`cut_InitShufflePool.c`](../../../../src/Develop/DieGildeAddOn/game/cut_InitShufflePool.c) |
| `gm_NextCyclicShuffledIndex` | C source | EXACT | GOLDTL `0x004dff20` | [`gm_NextCyclicShuffledIndex.c`](../../../../src/Develop/DieGildeAddOn/game/gm_NextCyclicShuffledIndex.c) |
| `gm_InitShuffledIndexPool` | C source | RELOC | GOLD `0x004de5e0` | [`gm_InitShuffledIndexPool.c`](../../../../src/Develop/DieGildeAddOn/game/gm_InitShuffledIndexPool.c) |

## Notes

- The GOLD edition names the initializer gm_InitShuffledIndexPool and uses the globals 0x92bcc0 (table), 0x60d350 (size) and 0x6f0db0 (cursor); GOLDDETL uses 0x957e80, 0x636600 and 0x71c280.
- Callers of the draw: cut_PlayDuelIntroMove (ranges 7 and 8), cut_MainDuell (6) and cut_ResolveDuelShot (6 and 9).
