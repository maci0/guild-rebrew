# Product reset latch at hours 8 and 13

Generated from [`data/ai/ai-plan-master-hour-latch.json`](../../data/ai/ai-plan-master-hour-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Graveyard Meister production pass](ai-plan-master-production.md)

Bit 0x100 of the Meister's flag word f_1b4 makes the graveyard Meister drop his remembered product (f_1bc) exactly once when the clock reaches hour 8 and once at hour 13. In all other hours the bit is cleared and the remembered product is kept as long as it can be produced.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-plan-master-hour-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `meister->f_1b4 & 0x100` |

Reviewed: a second reader compared every transition with the code.

![Product reset latch at hours 8 and 13](../../svg/ai/ai-plan-master-hour-latch.svg)

```mermaid
stateDiagram-v2
    state "Bit 0x100 clear" as s0
    state "Bit 0x100 set" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: pass [hour == 8 || hour == 13]
    s1 --> s1: pass [(hour == 8 || hour == 13) && f_1bc != 0 && kept…]
    s1 --> s1: pass [hour == 8 || hour == 13]
    any_state --> s0: pass [f_1bc != 0 && kept_ok]
    any_state --> s0: pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit 0x100 clear | `0` | initial | The clock is outside hours 8 and 13, or the first pass of such an hour has not happened yet. |  |
| Bit 0x100 set | `0x100` | normal | The product was already reset in the current hour 8 or 13. Further passes in that hour do not reset it again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit 0x100 clear | pass | `hour == 8 \|\| hour == 13` | Bit 0x100 set | First pass in hour 8 or 13: the remembered product is dropped and a fresh choice is made. | `f_1bc = new_good`<br>`fresh_choice = 1` |  | `0x00483642` |
| 1 | Bit 0x100 set | pass | `(hour == 8 \|\| hour == 13) && f_1bc != 0 && kept_ok` | Bit 0x100 set | Later pass in the same hour with a product that still works: it is kept. | `fresh_choice = 0` |  | `0x00483654` |
| 2 | Bit 0x100 set | pass | `hour == 8 \|\| hour == 13` | Bit 0x100 set | Later pass in the same hour without a working product: a fresh choice is made. | `f_1bc = new_good`<br>`fresh_choice = 1` |  | `0x0048365e` |
| 3 | any state | pass | `f_1bc != 0 && kept_ok` | Bit 0x100 clear | Any other hour with a product that still works: it is kept and the bit is cleared. | `fresh_choice = 0` |  | `0x004835d2` |
| 4 | any state | pass |  | Bit 0x100 clear | Any other hour without a working product: the bit is cleared and a fresh choice is made. | `f_1bc = new_good`<br>`fresh_choice = 1` |  | `0x004835dd` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | ai_PlanMasterProduction pass | One planning pass of the graveyard Meister. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 9 | 0..23 | Current game hour. |
| `kept_ok` | input | bool | 1 |  | The remembered good can still be produced from stock. |
| `new_good` | input | int | 300 | 0..1023 | Goods id a fresh choice would settle on, 0 when nothing can be made. |
| `f_1bc` | output | int | 0 |  | meister->f_1bc: remembered product, 0 for none. |
| `fresh_choice` | output | bool | 0 |  | This pass ran the owner wish and random scans. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |

## Notes

- ai_StartGrabpflege uses a separate latch of the same kind, bit 0x800 of f_1b4, for hours 7, 12 and 18. It is not part of this machine.
- The effect of the latch is that a graveyard changes product at most at two fixed times a day unless the product stops being producible.
