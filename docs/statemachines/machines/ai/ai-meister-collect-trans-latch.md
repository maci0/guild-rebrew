# Meister cart check latch (f_1b4 bit 0x80)

Generated from [`data/ai/ai-meister-collect-trans-latch.json`](../../data/ai/ai-meister-collect-trans-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md)

Bit 0x80 of the Meister entity field +0x1b4 limits ai_MeisterCollectTrans to one cart check per odd game hour. In an odd hour with the bit clear the routine sets the bit, reports carts of the building that stand at a foreign building and may buy a new cart. In an even hour it only clears the bit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-collect-trans-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `e->f_1b4 & 0x80` |

Reviewed: a second reader compared every transition with the code.

![Meister cart check latch (f_1b4 bit 0x80)](../../svg/ai/ai-meister-collect-trans-latch.svg)

```mermaid
stateDiagram-v2
    state "Bit clear" as s0
    state "Bit set" as s1
    [*] --> s0
    s0 --> s1: call [hour % 2 == 1]
    s1 --> s1: call [hour % 2 == 1]
    s0 --> s0: call
    s1 --> s0: call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit clear | `0` | initial | No cart check has run in the current odd hour, or the hour is even. |  |
| Bit set | `0x80` | normal | The cart check already ran in the current odd hour. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit clear | call | `hour % 2 == 1` | Bit set | Odd hour and bit clear: the bit is set. Every object of prototype kind 0x1d owned by the building that is on no trade action (0x0b) or action 0x0f of the owner and resolves to a foreign building is sent as a kind 0x0f message with the object, that building and the home building. | `checked = 1` |  | `ai_MeisterCollectTrans.c:69` |
| 1 | Bit set | call | `hour % 2 == 1` | Bit set | Odd hour and bit set: the routine returns at once. | `checked = 0` |  | `ai_MeisterCollectTrans.c:66` |
| 2 | Bit clear | call |  | Bit clear | Even hour: the bit is cleared. | `checked = 0` |  | `ai_MeisterCollectTrans.c:277` |
| 3 | Bit set | call |  | Bit clear | Even hour: the latch is released so that the next odd hour checks again. | `checked = 0` |  | `ai_MeisterCollectTrans.c:277` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | collect call | One call of ai_MeisterCollectTrans for this Meister, from ai_RunResourceMaster, ai_CalcMeisterRaeuber or ai_CalcMeisterLager. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTimeHour. The test is hour % 2. |
| `checked` | output | bool | 0 |  | The cart check ran in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterCollectTrans` | C source | RELOC | GOLDTL `0x00489250` | [`ai_MeisterCollectTrans.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterCollectTrans.c) |

## Notes

- In the checked call a warehouse (building category 9) with no cart other than type 0x136 buys a cart of type 0x134. Otherwise, while bit 8 of +0x1c8 is clear, fewer carts than the building level exist, a 2 in 750 draw hits and the budget exceeds twice the price, it buys a cart (0x136, or 0x135 or 0x136 at random when a 0x136 already exists) and sets bit 8 of +0x1c8 (see ai-buy-stall-goods-done-flag).
- Other building categories buy cart 0x134 when they have none and cart 0x135 under the same bit 8, level, draw and budget tests; owners of slot kind 6 or 7 buy only while bit 4 of +0x1b4 is set.
- No other writer of bit 0x80 of +0x1b4 was found in the reconstructed sources.
