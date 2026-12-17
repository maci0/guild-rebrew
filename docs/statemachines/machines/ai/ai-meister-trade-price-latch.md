# Meister trade pricing latch (f_1b4 bit 0x200)

Generated from [`data/ai/ai-meister-trade-price-latch.json`](../../data/ai/ai-meister-trade-price-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

Bit 0x200 of the Meister entity field +0x1b4 limits the trade pricing pass to one run per odd game hour. ai_MeisterTrade and ai_MeisterTradeAllgemein test it on every call, set it while the hour is odd and clear it on an even hour.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-price-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `o->f_1b4 & 0x200` |

Reviewed: a second reader compared every transition with the code.

![Meister trade pricing latch (f_1b4 bit 0x200)](../../svg/ai/ai-meister-trade-price-latch.svg)

```mermaid
stateDiagram-v2
    state "Bit clear" as s0
    state "Bit set" as s1
    [*] --> s0
    s0 --> s1: call [hour % 2 == 1]
    s0 --> s0: call
    s1 --> s1: call [hour % 2 == 1]
    s1 --> s0: call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit clear | `0` | initial | No pricing has run in the current odd hour, or the hour is even. The next odd hour may price. |  |
| Bit set | `0x200` | normal | The pricing pass already ran in the current odd hour. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit clear | call | `hour % 2 == 1` | Bit set | Odd hour and bit clear: the pricing pass runs, then the bit is set. | `priced = 1` |  | `0x00489eaf` |
| 1 | Bit clear | call |  | Bit clear | Even hour: the bit is cleared again. | `priced = 0` |  | `0x00489ebd` |
| 2 | Bit set | call | `hour % 2 == 1` | Bit set | Odd hour and bit set: the pricing pass is skipped. | `priced = 0` |  | `0x00489b48` |
| 3 | Bit set | call |  | Bit clear | Even hour: the latch is released so that the next odd hour prices again. | `priced = 0` |  | `0x00489ebd` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | trade call | One call of ai_MeisterTrade or ai_MeisterTradeAllgemein for this Meister. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTimeHour (0x7f4c04). The test is hour % 2. |
| `priced` | output | bool | 0 |  | The pricing pass ran in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ai_MeisterTradeAllgemein` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048b220` | [`ai_MeisterTradeAllgemein.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeAllgemein.c) |

## Notes

- ai_MeisterTradeAllgemein has the same logic: hour test at 0x48b2a8, bit test at 0x48b2b7, set at 0x48b5d2, clear at 0x48b5e6.
- No other reader or writer of bit 0x200 of +0x1b4 was found in the reconstructed sources. ai_BuyStallGoods uses bit 0x400 of the same field, see ai-buy-stall-goods-hour-latch.
