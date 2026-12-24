# Production share adjust

Generated from [`data/game-rules/production-share-adjust.json`](../../data/game-rules/production-share-adjust.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

gm_AdjustProductionShare sets the percentage of a workshop's capacity given to one product, as chosen on a slider of the production settings dialog. The difference is taken from or given to the other unlocked products one point at a time, round robin from a cursor that is kept between calls.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/production-share-adjust)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 9 | `HP_PROD_NODE.share_adjust_cursor` |

Reviewed: a second reader compared every transition with the code.

![Production share adjust](../../svg/game-rules/production-share-adjust.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Check request" as s1
    state "Redistribute" as s2
    [*] --> s0
    s0 --> s1: adjust
    s1 --> s0: [key == 0]
    s1 --> s0: [requested ＞ avail || free_products ＜ 2]
    s1 --> s0: [!product_found || requested == current]
    s1 --> s2: [requested ＞ current]
    s1 --> s2
    s2 --> s0: visit-slot [can_take && delta == 1]
    s2 --> s2: visit-slot [can_take]
    s2 --> s2: visit-slot
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The shares are consistent. The cursor remembers where the last redistribution stopped. |  |
| Check request |  | choice | Tests whether the requested share can be granted at all. |  |
| Redistribute |  | normal | The difference is being spread over the other products, one percentage point per visited slot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | adjust |  | Check request | A new share is requested for one product of the building. |  | `hp_FindProdSettingNode` | `gm_AdjustProductionShare:12` |
| 1 | Check request | automatic | `key == 0` | Idle | No product was named. Nothing changes. |  |  | `gm_AdjustProductionShare:15` |
| 2 | Check request | automatic | `requested > avail \|\| free_products < 2` | Idle | The request exceeds what the locked products leave over, or no second unlocked product exists to balance against. The slider change is ignored. |  |  | `gm_AdjustProductionShare:30` |
| 3 | Check request | automatic | `!product_found \|\| requested == current` | Idle | The product is not made here or already has that share. |  |  | `gm_AdjustProductionShare:37` |
| 4 | Check request | automatic | `requested > current` | Redistribute | The product gets more, so each point must be taken from another product (step -1). | `delta = requested - current` |  | `gm_AdjustProductionShare:40` |
| 5 | Check request | automatic |  | Redistribute | The product gets less, so each point is handed to another product (step +1). | `delta = current - requested` |  | `gm_AdjustProductionShare:40` |
| 6 | Redistribute | visit-slot | `can_take && delta == 1` | Idle | The last point is moved. The product receives its requested share and the cursor position is saved for the next call. | `delta = 0`<br>`cursor = (cursor + 1) % 7` |  | `gm_AdjustProductionShare:53` |
| 7 | Redistribute | visit-slot | `can_take` | Redistribute | One point is moved to or from the product under the cursor, then the cursor steps on. | `delta--`<br>`cursor = (cursor + 1) % 7` |  | `gm_AdjustProductionShare:47` |
| 8 | Redistribute | visit-slot |  | Redistribute | The slot under the cursor is empty, locked, the product itself or at its limit. It is skipped. | `cursor = (cursor + 1) % 7` |  | `gm_AdjustProductionShare:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `adjust` | gm_AdjustProductionShare(building, key, share) | The player moved a share slider in the production settings dialog. |
| `visit-slot` | loop step | The redistribution loop looks at the slot under the cursor. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `key` | input | int | 1 | 0..1000 | Product key, second argument. 0 means no product. |
| `requested` | input | int | 40 | 0..100 | New share in percent for the product. |
| `current` | input | int | 30 | 0..100 | The product's share before the call. |
| `avail` | input | int | 100 | 0..100 | 100 minus the shares of locked products. |
| `free_products` | input | int | 3 | 0..7 | Products in the 7 slots that are in use and not locked. |
| `product_found` | input | bool | 1 |  | A slot holds this product key. |
| `can_take` | input | bool | 1 |  | The slot under the cursor is another used, unlocked product whose share can move one point without leaving 0..avail. |
| `delta` | internal | int | 0 | 0..100 | Points still to be moved to or from other products. |
| `cursor` | internal | int | 0 | 0..6 | share_adjust_cursor of the production node, the slot where the next point is taken. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AdjustProductionShare` | C source | RELOC | GOLDTL `0x005b1ce0` | [`gm_AdjustProductionShare.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdjustProductionShare.c) |

## Notes

- The loop at gm_AdjustProductionShare:42-52 has no exit other than delta reaching 0. If no slot can take a point it does not terminate; the checks at gm_AdjustProductionShare:29 make that unlikely but do not exclude it.
- Callers are d2_RunProdSettingsDialog:92,169.
- The product being set is not tested for its own lock flag. A locked product can be changed; its old share was already subtracted from avail, so its request is limited to 100 minus its own old share and the other locked products (gm_AdjustProductionShare:23-33).
- Addresses: GOLD 0x005a8860, GOLDDE 0x005a8710, GOLDTL 0x005b1ce0 and GOLDDETL 0x005966e0.
