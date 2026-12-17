# Object base price cache

Generated from [`data/game-rules/objekt-price-cache.json`](../../data/game-rules/objekt-price-cache.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

Each object prototype caches its computed base price in price_cache (+0x38). The first eval_ObjektPreis2Credits call for an object computes the price from its capacity and divisor, the work cost bytes of the building that makes it and the prices of its ingredients, stores price * 0.06875 as an int and returns the price scaled by the percentage and 2.2. Later calls only scale the cache.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/objekt-price-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `lpObjektePROT[id].price_cache` |

Reviewed: a second reader compared every transition with the code.

![Object base price cache](../../svg/game-rules/objekt-price-cache.svg)

```mermaid
stateDiagram-v2
    state "Not computed" as s0
    state "Cached" as s1
    [*] --> s0
    s0 --> s0: price [kind_0x17]
    s0 --> s1: price [!kind_0x17]
    s1 --> s1: price [!subtype_3]
    s1 --> s1: price [subtype_3]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not computed | `0` | initial | The base price has not been computed since the prototypes were loaded. |  |
| Cached | `nonzero` | normal | The base price is stored and every query scales it without recursion. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not computed | price | `kind_0x17` | Not computed | Objects of kind 0x17 are priced from capacity and building cost alone, ignore the percentage and are never cached. | returns `computed_price * 2.2` |  | `eval_ObjektPreis2Credits.c:161` |
| 1 | Not computed | price | `!kind_0x17` | Cached | The first query computes the price, recursing into the ingredients (which caches them too), and stores it. | `price_cache = computed_price * 11 / 160`<br>returns `computed_price * percent * 0.01 * 2.2` | `eval_ObjektPreis2Credits` | `eval_ObjektPreis2Credits.c:182` |
| 2 | Cached | price | `!subtype_3` | Cached | Later queries scale the cached base price by the percentage. | returns `(price_cache << 5) * percent * 0.01` |  | `eval_ObjektPreis2Credits.c:139` |
| 3 | Cached | price | `subtype_3` | Cached | Objects of subtype 3 cost half as much again once their price is cached. | returns `(price_cache << 5) * percent * 0.01 * 1.5` |  | `eval_ObjektPreis2Credits.c:141` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `price` | eval_ObjektPreis2Credits(id, percent) | Any price query: market prices, AI trade and production planning, building values, and the seven warm-up calls for objects 0x1d4 to 0x1da at engine open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `price_cache` | internal | int | 0 |  | Cached base price of the object at prototype +0x38, in units of 1/32 of the returned price at 100 percent; 0 means not computed. |
| `computed_price` | input | int | 0 |  | capacity (+0x22) / divisor (+0x36) times half the summed cost bytes +0x233 and +0x234 of the producing building each times 1.2444 (the sum is 4 when no producing building is mapped), plus each ingredient's price at the same percentage times its amount over the divisor. |
| `percent` | input | int | 100 | 0..255 | Price percentage asked by the caller; only its low byte is used. |
| `kind_0x17` | input | bool | 0 |  | The prototype kind byte is 0x17. |
| `subtype_3` | input | bool | 0 |  | The prototype subtype byte +0x21 is 3. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `eval_ObjektPreis2Credits` | C source | RELOC | GOLDTL `0x0050b980` | [`eval_ObjektPreis2Credits.c`](../../../../src/Develop/DieGildeAddOn/game/eval_ObjektPreis2Credits.c) |

## Notes

- Since 0.06875 * 32 = 2.2, a cached price equals the first computed price at the same percentage apart from int truncation, except that the subtype 3 surcharge is not applied on the first, computing call.
- Ingredient prices are added at the caller's percentage before caching, so the cached base of a product depends on the percentage of the first query that reached it.
- No C code clears price_cache; it returns to the file value only when gm_InitGameData reloads the prototypes from A_Obj.dat.
- The producing building comes from the per-item table built by gm_InitItemBuildingMap (GOLD 0x919f80, GOLDTL g_99e0a0). The GOLD build uses the literal factor 896 * 0.0013888888888888887 where GOLDTL reads g_665be0 * g_665bd8.
- When the computed price times 0.06875 truncates to 0 (a price below about 14.5) the cache stays 0 and every query recomputes the price; the model's move to cached does not cover that case (eval_ObjektPreis2Credits.c:182).
- Ingredient amounts are divided by the raw divisor +0x36, not by the corrected divisor used for the capacity, so an object with ingredients and divisor 0 divides by zero (eval_ObjektPreis2Credits.c:171).
- An ingredient id 0xffff only formats an error message into a local buffer that is never shown.
