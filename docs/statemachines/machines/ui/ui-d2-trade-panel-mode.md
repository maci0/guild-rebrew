# Trade panel: who may move goods in which direction

Generated from [`data/ui/ui-d2-trade-panel-mode.json`](../../data/ui/ui-d2-trade-panel-mode.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Handel/Transport panel (carts, storage and trade)](ui-d2-trade-inventory-panel.md)

Decides at panel start, and again every frame, what kind of counterpart the storage side is: the own business, a foreign building, the market, or the import and export counters. The result is three permission flags that the transfer code tests.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-panel-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 7 | 10 | `v3c, v40, v4c` |

Reviewed: a second reader compared every transition with the code.

![Trade panel: who may move goods in which direction](../../svg/ui/ui-d2-trade-panel-mode.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not yet classified" as s0
    state "Import counter" as s1
    state "Export counter" as s2
    state "Own building" as s3
    state "Market" as s4
    state "Foreign building" as s5
    state "Foreign building, closed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: setup [mode == 2]
    s0 --> s2: setup [mode == 4]
    s0 --> s3: setup [own]
    s0 --> s4: setup [market]
    s0 --> s5: setup
    any_state --> s3: frame [own]
    any_state --> s6: frame [!open]
    any_state --> s4: frame [market]
    s1 --> s1: frame
    any_state --> s5: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not yet classified |  | initial | The panel was just called and the storage object is being looked up: object 0x1db for import, 0x1dc for export, otherwise types 5 or 0x11 of the selected building or 0x2a or 0x116 of the building itself. |  |
| Import counter | `2` | normal | The player buys foreign goods. Transfers are priced at the season price of the town of the counter (building byte +0x65). |  |
| Export counter | `4` | normal | The player delivers goods for export. Title text 0xcf. |  |
| Own building |  | normal | The storage belongs to the player; goods move freely between storage, carts and inventory. |  |
| Market |  | normal | The storage is the town market. The player buys and sells at 0.9 times the season price. |  |
| Foreign building |  | normal | Another owner. The player may deliver goods but the cart buttons for repair, purchase and sale are hidden. |  |
| Foreign building, closed |  | normal | The building is closed and not the player's, so no direction is allowed this frame. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not yet classified | setup | `mode == 2` | Import counter | Opened at the import counter: everything taken is bought. The level bonus of the player is fetched for the lucky sale rule. | `priced = 1` | `gm_CalcLevelProductionBonus` | `0x005bada3` |
| 1 | Not yet classified | setup | `mode == 4` | Export counter | Opened at the export counter: the player may deliver. | `deliver = 1` | `gm_CalcLevelProductionBonus` | `0x005bada3` |
| 2 | Not yet classified | setup | `own` | Own building | The building is the player's own. | `free = 1` |  | `0x005bada3` |
| 3 | Not yet classified | setup | `market` | Market | A foreign building of the market kind: priced trade in both directions. | `priced = 1`<br>`deliver = 1` | `gm_StartFilteredEntitySearch` `gm_CalcLevelProductionBonus` `d2_SetSlotVisibility` | `0x005bae4e` |
| 4 | Not yet classified | setup |  | Foreign building | Any other foreign building accepts deliveries only. | `deliver = 1` | `d2_SetSlotVisibility` | `0x005bae4e` |
| 5 | any state | frame | `own` | Own building | The own building is always usable, open or not. The test for special object 0x299 runs after the owner test in every case (0x005bb21d), so its holder also gets the delivery right here. | `free = 1`<br>`deliver = permit ? 1 : deliver` | `gm_IsGebaeudeOpen` `gm_HasActiveSpecialObject` | `0x005bb193` |
| 6 | any state | frame | `!open` | Foreign building, closed | A foreign building that closed for the night stops all trade while the panel is still up. Only the holder of special object 0x299 keeps the right to deliver. | `priced = 0`<br>`deliver = permit`<br>`free = 0` | `gm_IsGebaeudeOpen` `gm_HasActiveSpecialObject` | `0x005bb193` |
| 7 | any state | frame | `market` | Market | The open market keeps priced trade in both directions. | `priced = 1`<br>`deliver = 1` | `gm_IsGebaeudeOpen` `gm_HasActiveSpecialObject` | `0x005bb193` |
| 8 | Import counter | frame |  | Import counter | The open counter is a foreign building, so the per frame test adds the delivery right to the import setup. | `deliver = 1` | `gm_IsGebaeudeOpen` | `0x005bb193` |
| 9 | any state | frame |  | Foreign building | An open foreign building accepts deliveries. | `deliver = 1` | `gm_IsGebaeudeOpen` | `0x005bb193` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `setup` | Panel start | The panel is being opened (0x005bada3). |
| `frame` | Frame loop pass | One pass of the frame loop while this screen is active. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 0 = plain, 1 = cart management, 2 = import counter, 4 = export counter, 8 = market stall | modeFlags argument of the panel. |
| `own` | input | bool | 1 |  | Owner field +0x27 of the building equals the local player slot. |
| `market` | input | bool | 0 |  | Prototype kind of the building is 0xa, the market. |
| `open` | input | bool | 1 |  | gm_IsGebaeudeOpen reports the building open, or UI flag 0x200 is set. |
| `permit` | input | bool | 0 |  | The player holds the active special object 0x299. Its name was not read; it grants delivery to any building. |
| `free` | output | bool | 0 |  | Frame field v4c: goods move without payment because both sides belong to the player. |
| `deliver` | output | bool | 0 |  | Frame field v3c: the player may put goods into this storage. |
| `priced` | output | bool | 0 |  | Frame field v40: transfers are sales at a price. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTradeInventoryPanel` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005ba910` | [`d2_RunTradeInventoryPanel.c`](../../../../src/Develop/Units/d2.v1/d2_RunTradeInventoryPanel.c) |

## Notes

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- The per frame test does not clear flags set at setup except in the closed case, so the states describe the usual combinations, not every reachable one. The export state is left by the generic frame transitions.
- The meanings given to the frame fields v3c, v40 and v4c are inferred from how the transfer code uses them.
