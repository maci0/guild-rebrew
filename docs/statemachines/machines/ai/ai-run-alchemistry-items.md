# Run: alchemy items (buy or use)

Generated from [`data/ai/ai-run-alchemistry-items.json`](../../data/ai/ai-run-alchemistry-items.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x48. Order kind 2 buys an alchemy item, either directly (mode 1) or from the stock of a building of type 0x1e (mode 2). Order kind 1 uses an item the character already owns on a target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-alchemistry-items)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Run: alchemy items (buy or use)](../../svg/ai/ai-run-alchemistry-items.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Item bought" as s1
    state "Item bought from seller" as s2
    state "Rejected" as s3
    state "Item used" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 2 && mode == 1]
    any_state --> s2: run [o1_kind == 2 && mode == 2 && o2_kind == 4 && se…]
    any_state --> s3: run [o1_kind == 2]
    any_state --> s4: run [o1_kind == 1 && item_owned && use_ok]
    any_state --> s3: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Item bought |  | normal | A purchase request for one unit was sent and bit 0x40000000 of flags_1cc was set on the character. |  |
| Item bought from seller |  | normal | One unit was bought from the seller's store. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Item used |  | normal | The special object was applied. The method's stored effect is scaled by the object's strength. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 2 && mode == 1` | Item bought | The character buys the item without a seller; the flag marks that it has done so. | `ret = 0x48`<br>returns `0x48` | `cm_SendSellObjekt` `cm_RequestChangeBits` | `ai_RunAlchemistryItems.c:34` |
| 1 | any state | run | `o1_kind == 2 && mode == 2 && o2_kind == 4 && seller_has_stock` | Item bought from seller | The character buys the item from an alchemist who has it in stock. | `ret = 0x48`<br>returns `0x48` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `cm_SendSellObjekt` | `ai_RunAlchemistryItems.c:54` |
| 2 | any state | run | `o1_kind == 2` | Rejected | Unknown buy mode, or the seller is gone or sold out. | `ret = 0`<br>returns `0` |  | `ai_RunAlchemistryItems.c:40` |
| 3 | any state | run | `o1_kind == 1 && item_owned && use_ok` | Item used | The character uses the item. Note that the routine reports method 0x1c (use object for Ansehen), not 0x48. | `ret = 0x1c`<br>`effect_sign = direction == 1 ? 2 : (direction == -1 ? -1 : 0)`<br>returns `0x1c` | `gm_LookupSpecialObject` `gm_UseSpecialObject` | `ai_RunAlchemistryItems.c:71` |
| 4 | any state | run |  | Rejected | Wrong order kind, item not owned, or the use failed. | `ret = 0`<br>returns `0` |  | `ai_RunAlchemistryItems.c:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunAlchemistryItems() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 2 | 0..32 | Kind of the first order: 2 buy item type, 1 use owned item. |
| `mode` | input | int | 1 | 0..3 | Field +0x10 of the first order when buying: 1 buy outright, 2 buy from a seller building. |
| `o2_kind` | input | int | 4 | 0..32 | Kind of the second order: 4 names the seller building in mode 2. |
| `seller_has_stock` | input | bool | 1 |  | The seller building of type 0x1e exists, has a goods store (object 0x2a) and more than one unit of the item. |
| `item_owned` | input | bool | 1 |  | The item is in the character's inventory and is a known special object. |
| `use_ok` | input | bool | 1 |  | gm_UseSpecialObject returned 1. |
| `direction` | input | int | 1 | -1..1 | effect_direction reported by the use: 1 helped, -1 backfired, 0 neutral. |
| `effect_sign` | output | int | 0 |  | Sign applied to the method's stored effect after use: 2 full, -1 half and negative, 0 unchanged. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunAlchemistryItems` | C source | RELOC | GOLDTL `0x0048ef30` | [`ai_RunAlchemistryItems.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunAlchemistryItems.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- On a backfire the stored effect becomes minus half the normal value (ai_RunAlchemistryItems.c:77).
- Bit 0x40000000 of flags_1cc is set here after a direct purchase (mode 1). gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset). Its reader is the pick callback ai_StartAlchemistryItems (RELOC, GOLDTL 0x0048eba0, ai_StartAlchemistryItems.c:105), which offers no further direct purchase while the bit is set, so the character buys at most one alchemy item directly per round.
