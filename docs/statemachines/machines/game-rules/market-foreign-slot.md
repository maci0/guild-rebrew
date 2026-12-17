# Foreign town goods availability

Generated from [`data/game-rules/market-foreign-slot.json`](../../data/game-rules/market-foreign-slot.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

For towns other than the active one, each of the 85 goods slots of the market table has a byte counter that decides whether the good is on offer there. Every market update adds 24 to 31 to the counter with byte wrap around; the good is offered while the counter is at most 0x80.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/market-foreign-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 14 | `slot.value, slot.active` |

Reviewed: a second reader compared every transition with the code.

![Foreign town goods availability](../../svg/game-rules/market-foreign-slot.svg)

```mermaid
stateDiagram-v2
    state "Counter not seeded" as s0
    state "On offer" as s1
    state "Not on offer" as s2
    state "Not traded there" as s3
    [*] --> s0
    s0 --> s3: update [!listed]
    s0 --> s1: update [seed ≤ 0x80]
    s0 --> s2: update
    s1 --> s3: update [!listed]
    s1 --> s2: update [value + step ＞ 0x80]
    s1 --> s1: update
    s2 --> s3: update [!listed]
    s2 --> s1: update [value + step ＞ 255]
    s2 --> s2: update
    s3 --> s1: update [listed && value == 0 && seed ≤ 0x80]
    s3 --> s2: update [listed && value == 0]
    s3 --> s1: update [listed && ((value + step) & 255) ≤ 0x80]
    s3 --> s2: update [listed]
    s3 --> s3: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Counter not seeded | `value == 0` | initial | A new slot: the counter has no value yet. |  |
| On offer | `value <= 0x80` | normal | The good is available in the foreign town. |  |
| Not on offer | `value > 0x80` | normal | The good is temporarily unavailable in the foreign town. |  |
| Not traded there |  | normal | The town does not trade this good at all. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Counter not seeded | update | `!listed` | Not traded there | The good is in neither list of the trading post. | `active = 0` |  | `0x00501c6d` |
| 1 | Counter not seeded | update | `seed <= 0x80` | On offer | First update: a random start value in the lower half puts the good on offer. | `value = seed`<br>`active = 1` |  | `0x00501c86` |
| 2 | Counter not seeded | update |  | Not on offer | First update: a random start value in the upper half withholds the good. | `value = seed`<br>`active = 0` |  | `0x00501c86` |
| 3 | On offer | update | `!listed` | Not traded there | The good left the lists of the trading post. | `active = 0` |  | `0x00501c6d` |
| 4 | On offer | update | `value + step > 0x80` | Not on offer | The counter crosses 0x80 and the good disappears from the offer. | `value += step`<br>`active = 0` |  | `0x00501cad` |
| 5 | On offer | update |  | On offer | The player can still buy the good in that town. The counter rises but stays at or below 0x80. | `value += step` |  | `0x00501cad` |
| 6 | Not on offer | update | `!listed` | Not traded there | The good left the lists of the trading post. | `active = 0` |  | `0x00501c6d` |
| 7 | Not on offer | update | `value + step > 255` | On offer | The byte wraps around and the good is on offer again. | `value = value + step - 256`<br>`active = 1` |  | `0x00501cad` |
| 8 | Not on offer | update |  | Not on offer | The player still cannot buy the good in that town. The counter rises but does not wrap around yet. | `value += step` |  | `0x00501cad` |
| 9 | Not traded there | update | `listed && value == 0 && seed <= 0x80` | On offer | The good is listed again and its counter was never seeded: a random start value in the lower half puts it on offer. | `value = seed`<br>`active = 1` |  | `0x00501c86` |
| 10 | Not traded there | update | `listed && value == 0` | Not on offer | The good is listed again and its counter was never seeded: a random start value in the upper half withholds it. | `value = seed`<br>`active = 0` |  | `0x00501c86` |
| 11 | Not traded there | update | `listed && ((value + step) & 255) <= 0x80` | On offer | The good is listed again: its old counter gets the normal step and lands in the lower half. | `value = (value + step) & 255`<br>`active = 1` |  | `0x00501cad` |
| 12 | Not traded there | update | `listed` | Not on offer | The good is listed again: its old counter gets the normal step and lands in the upper half. | `value = (value + step) & 255`<br>`active = 0` |  | `0x00501cad` |
| 13 | Not traded there | update |  | Not traded there | The town still does not trade this good, because neither goods list of its trading post names it. |  |  | `0x00501c6d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | gm_UpdateMarketStockSlots(town), town != active town | Called per town from the season price update, at map load and at network game start. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `listed` | input | bool | 1 |  | The good is found in one of the two goods lists (objects 0x1db and 0x1dc) of the trading post of that town. |
| `seed` | input | int | 40 | 0..254 | gm_RandomMod(0xff) for a counter that is still 0. |
| `step` | input | int | 27 | 24..31 | gm_RandomMod(8) + 0x18. |
| `value` | internal | int | 0 | 0..255 | The counter byte. |
| `active` | output | bool | 0 |  | The good can be bought in that town. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateMarketStockSlots` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005017a0` | [`gm_UpdateMarketStockSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateMarketStockSlots.c) |

## Notes

- gm_UpdateMarketStockSlots is SIZE_MISMATCH (GoldTL 0x005017a0). The foreign town branch (0x00501bbc to 0x00501cfd) was read natively and agrees with the C body: seed with rand(0xff) when the counter is 0, else add (byte) rand(8) + 0x18, active = value <= 0x80.
- A seed or wrap that lands exactly on 0 makes the slot look unseeded again (on offer, since 0 <= 0x80) and it is seeded anew on the next update.
- With a mean step of 27.5 a full cycle takes about nine updates, a little more than half of them on offer.
- The branch for the active town (0x00501835 to 0x00501bba) was read natively too and agrees with C: it marks a slot active when some production building of the town holds the good or a good made from it, creates or removes the matching sale objects at the market building, and trims the counters of the market stands 0x92 to 0x97 and 0x2db.
- Changed slots are sent with cm_SendUpdateSlot80 inside a command sync block.
- If the town has no trading post (gm_FindKind47ByOwner) or either goods list object 0x1db or 0x1dc is missing, the function returns before the loop and no slot changes.
