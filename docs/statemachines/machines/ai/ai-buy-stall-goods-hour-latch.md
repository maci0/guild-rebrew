# Upkeep purchase hour latch (f_1b4 bit 0x400)

Generated from [`data/ai/ai-buy-stall-goods-hour-latch.json`](../../data/ai/ai-buy-stall-goods-hour-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md) / [AI Meister building upkeep purchases](ai-buy-stall-goods.md)

Bit 0x400 of the Meister entity field +0x1b4 lets ai_UpgradeMasterBuilding run its purchase logic once in each of the game hours 7, 12 and 18. The bit is set on the first call in such an hour and cleared by a call in another hour while the done bit 8 of +0x1c8 is clear.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-buy-stall-goods-hour-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `actor->f_1b4 & 0x400` |

Reviewed: a second reader compared every transition with the code.

![Upkeep purchase hour latch (f_1b4 bit 0x400)](../../svg/ai/ai-buy-stall-goods-hour-latch.svg)

```mermaid
stateDiagram-v2
    state "Bit clear" as s0
    state "Bit set" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: call [done]
    s1 --> s1: call [done]
    any_state --> s0: call [hour != 7 && hour != 0xc && hour != 0x12]
    s1 --> s1: call
    s0 --> s1: call
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit clear | `0` | initial | The purchase check has not run in this hour, or it is not a purchase hour. |  |
| Bit set | `0x400` | normal | The purchase logic already ran in this hour. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit clear | call | `done` | Bit clear | The master is done for this round; the latch is not touched. | `ran = 0` |  | `ai_UpgradeMasterBuilding:24` |
| 1 | Bit set | call | `done` | Bit set | The master is done for this round; the latch is not touched. | `ran = 0` |  | `ai_UpgradeMasterBuilding:24` |
| 2 | any state | call | `hour != 7 && hour != 0xc && hour != 0x12` | Bit clear | Outside 07:00, 12:00 and 18:00 the latch is released. | `ran = 0` |  | `ai_UpgradeMasterBuilding:29` |
| 3 | Bit set | call |  | Bit set | The check already ran in this hour. | `ran = 0` |  | `ai_UpgradeMasterBuilding:32` |
| 4 | Bit clear | call |  | Bit set | The first call in a purchase hour runs the check and sets the latch. | `ran = 1` |  | `ai_UpgradeMasterBuilding:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_UpgradeMasterBuilding(actor) | A Meister routine (workshop, Diebe, Wache and other masters) calls ai_UpgradeMasterBuilding to check building repair and extension purchases. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Low word of gm_GameTimeHour. |
| `done` | input | bool | 0 |  | Bit 8 of +0x1c8. When set the function returns before it touches the latch. |
| `ran` | output | bool | 0 |  | The call went on to the owner checks and purchases. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpgradeMasterBuilding` | C source | RELOC | GOLDTL `0x00487470` | [`ai_meister_ops.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister_ops.c) |

## Notes

- The bit is set before the owner state and bit 8 checks at ai_UpgradeMasterBuilding:38,41, so a call that fails those checks still uses up the hour.
