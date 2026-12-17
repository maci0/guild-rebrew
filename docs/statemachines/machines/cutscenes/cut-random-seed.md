# Cutscene random seed

Generated from [`data/cutscenes/cut-random-seed.json`](../../data/cutscenes/cut-random-seed.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md) / [Playing one cutscene](cut-execute-cutscene.md)

Cutscenes draw their random numbers from a private linear congruential generator, cut_RandomSeed, so that every machine in a network game computes the same fight, duel or trial. cut_ExecuteCutscene seeds it from the cutscene record, each draw advances it once, and the turn round and the fight save and restore it around player decisions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-random-seed)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `cut_RandomSeed` |

Reviewed: a second reader compared every transition with the code.

![Cutscene random seed](../../svg/cutscenes/cut-random-seed.svg)

```mermaid
stateDiagram-v2
    state "Startup value" as s0
    state "Seeded" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: seed
    any_state --> any_state: seed
    any_state --> any_state: rand-mod [n == 0]
    any_state --> any_state: rand-mod
    any_state --> any_state: rand-float
    any_state --> any_state: get
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Startup value |  | initial | No cutscene has set a seed yet; draws use whatever value the global held at program start. |  |
| Seeded |  | normal | A cutscene has set the seed; every cutscene step reads and advances the same global value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Startup value | seed |  | Seeded | The first cutscene sets its fixed starting seed. | `seed = new_seed` |  | `cut_SetRandSeed.c:10` |
| 1 | any state | seed |  | same state | The cutscene gets its fixed starting seed, so all machines in a network game roll the same numbers. | `seed = new_seed` |  | `cut_SetRandSeed.c:10` |
| 2 | any state | rand-mod | `n == 0` | same state | A draw over an empty range returns 0 and leaves the seed alone. | `result = 0` |  | `cut_RandMod.c:13` |
| 3 | any state | rand-mod |  | same state | The seed advances one step and the caller gets a number below n taken from its high half. | `seed = seed * 0x41c64e6d + 0x3039`<br>`raw15 = ((seed >> 16) & 0xffff) % 0x7fff`<br>`result = raw15 % n` |  | `cut_RandMod.c:16` |
| 4 | any state | rand-float |  | same state | The seed advances one step and the caller gets raw15 / 32767 as a fraction. | `seed = seed * 0x41c64e6d + 0x3039`<br>`raw15 = ((seed >> 16) & 0xffff) % 0x7fff` |  | `cut_RandFloat.c:14` |
| 5 | any state | get |  | same state | The current seed is handed out unchanged so it can be restored later. | `result = seed` |  | `cut_GetRandSeed.c:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `seed` | cut_SetRandSeed(new_seed) | A cutscene starts with the seed stored in its record, or a caller puts back a saved seed after a decision so that thinking time does not change the outcome. |
| `rand-mod` | cut_RandMod(n) | A cutscene step draws a whole number below n, for example a duel move or a fight's damage spread. |
| `rand-float` | cut_RandFloat() | A cutscene step draws a fraction between 0 and 1. |
| `get` | cut_GetRandSeed() | A caller reads the seed to save it before a player decision. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `seed` | internal | int | 0 |  | cut_RandomSeed, the 32 bit generator state. Each draw replaces it with seed * 0x41c64e6d + 0x3039. |
| `new_seed` | input | int | 0 |  | Value passed to cut_SetRandSeed: the seed field +0x78 of the cutscene record when a cutscene starts, or a value saved earlier with cut_GetRandSeed. |
| `n` | input | int | 6 | 0.. | Range of a cut_RandMod draw. The result lies in 0..n-1; n = 0 returns 0 without advancing the seed. |
| `result` | output | int | 0 |  | Last integer result: cut_RandMod returns the high 16 bits of the new seed modulo 0x7fff, then modulo n; cut_GetRandSeed returns the seed itself. |
| `raw15` | output | int | 0 |  | High 16 bits of the seed after the last draw, modulo 0x7fff. cut_RandFloat returns raw15 / 32767 as a fraction between 0 and 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_SetRandSeed` | C source | RELOC | GOLDTL `0x004e6c60` | [`cut_SetRandSeed.c`](../../../../src/Develop/DieGildeAddOn/game/cut_SetRandSeed.c) |
| `cut_RandMod` | C source | RELOC | GOLDTL `0x004e6cb0` | [`cut_RandMod.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RandMod.c) |
| `cut_RandFloat` | C source | RELOC | GOLDTL `0x004e6d20` | [`cut_RandFloat.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RandFloat.c) |
| `cut_GetRandSeed` | C source | RELOC | GOLDTL `0x004e6c80` | [`cut_GetRandSeed.c`](../../../../src/Develop/DieGildeAddOn/game/cut_GetRandSeed.c) |
| `cut_SetCutsceneRandSeed` | C source | RELOC | GOLD `0x004e52a0` | [`cut_SetCutsceneRandSeed.c`](../../../../src/Develop/DieGildeAddOn/game/cut_SetCutsceneRandSeed.c) |

## Notes

- Callers that seed: cut_ExecuteCutscene.c:384 (from cutscene record +0x78); cut_RunTurnRound.c:260 and cut_RunCombatCutscene.c:166 restore a saved seed.
- Every draw and the seed calls format a debug string with sprintf into a local buffer that is never shown.
- cut_SetCutsceneRandSeed (Gold 0x4e52a0) has the same body as cut_SetRandSeed; GoldTL and GoldDeTL list only cut_SetRandSeed.
