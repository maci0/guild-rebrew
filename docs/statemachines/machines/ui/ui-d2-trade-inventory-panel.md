# Handel/Transport panel (carts, storage and trade)

Generated from [`data/ui/ui-d2-trade-inventory-panel.json`](../../data/ui/ui-d2-trade-inventory-panel.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The trade and transport panel: the storage of a building or market on one side, up to 16 carts with three cargo places each, and the inventory of the player character. The player drags amounts between them, sends carts to a destination, sets escorts and trade routes, repairs, buys and sells carts. One function serves the own business, foreign buildings, the market, the market stalls and the import and export counters.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-inventory-panel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 9 | 24 |  |

Reviewed: a second reader compared every transition with the code.

![Handel/Transport panel (carts, storage and trade)](../../svg/ui/ui-d2-trade-inventory-panel.svg)

```mermaid
stateDiagram-v2
    state "Set up for the caller" as s0
    state "Panel open" as s1
    state "In d2_RunTradeRouteEditor" as s2
    state "Yes/no box∶ discard goods" as s3
    state "In d2_RunCityScrollMapDialog" as s4
    state "Yes/no box∶ repair price" as s5
    state "In d2_ShowNewCartDialog" as s6
    state "In d2_SellObjectsDialog" as s7
    state "Panel closed" as s8
    [*] --> s0
    s0 --> s1: call
    s1 --> s1: frame
    s1 --> s1: click-stall [stallMode]
    s1 --> s1: click-escort [cartBusy]
    s1 --> s1: click-escort
    s1 --> s2: click-route [!cartBusy]
    s2 --> s1: returned
    s1 --> s1: rmb [pending]
    s1 --> s1: rmb [listMode]
    s1 --> s8: rmb [tutClose]
    s1 --> s3: btn-clear
    s3 --> s1: answer [yes]
    s3 --> s1: answer
    s1 --> s4: btn-destination
    s4 --> s1: returned [cartsSelected ＞ 0]
    s4 --> s1: returned
    s1 --> s5: btn-repair [!multi && cartsSelected ＞ 0]
    s5 --> s1: answer [yes && canPay]
    s5 --> s1: answer
    s1 --> s6: btn-new-cart [!multi]
    s6 --> s1: returned
    s1 --> s7: btn-sell [!multi]
    s7 --> s1: returned
    s1 --> s8: exit
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Set up for the caller |  | initial | The panel is opened from a business, a market, a stall or a trade counter. The storage object and the allowed directions are worked out; see machine ui-d2-trade-panel-mode. | [Trade panel: who may move goods in which direction](ui-d2-trade-panel-mode.md) |
| Panel open |  | normal | Form Handel\Handel_Transport. Every frame the cart list is rebuilt (carts that left are removed), buttons are greyed out to match the selection, and clicks move goods; see machine ui-d2-trade-inventory-transfer. | [Trade panel: moving goods by click](ui-d2-trade-inventory-transfer.md) |
| In d2_RunTradeRouteEditor |  | normal | The panel is hidden while the player plans a standing trade route for one cart. | [Trade route editor (cart route map)](ui-d2-trade-route-editor.md) |
| Yes/no box: discard goods |  | normal | The player is asked (text at 0x14a5704, box flags 0x101) to confirm throwing away the picked up amounts. |  |
| In d2_RunCityScrollMapDialog |  | normal | The panel is hidden and the town map is shown with text 0xce so the player can pick the destination building for the marked carts. |  |
| Yes/no box: repair price |  | normal | Text 0xdd shows the repair price, the number of carts and the time the work will be finished. The price is the wear of each cart times its value times the factor at 0x665ee8; the finishing time is now plus 4 minutes per point of wear of the worst cart (gm_AddTime(time, 0, worst * 4, 0) at 0x005bd375). |  |
| In d2_ShowNewCartDialog |  | normal | The panel is hidden while the player chooses a cart to buy. | [New cart purchase dialog](ui-d2-new-cart-dialog.md) |
| In d2_SellObjectsDialog |  | normal | The marked carts are offered for sale in their own dialog. | [Sell objects confirmation](ui-d2-sell-objects-dialog.md) |
| Panel closed |  | final | The inventory panel and the form are destroyed, the pending cart cost display is cleared and the tutorial is told the panel closed (input 0x23, phase 1). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Set up for the caller | call |  | Panel open | The panel opens and the tutorial is told so (input 0x23). In market mode the stall list form panel_infopanel_marktstand is loaded first (0x005baa89). |  | `d2_LoadForm` `d2_DispatchTutorialInput` `d2_CreateButtonRow` | `0x005bacee` |
| 1 | Panel open | frame |  | Panel open | Each frame the panel checks whether the building is still open for trade, redraws carts and cargo, and shows what the pending cart loads would cost. Loop flags are 0x657c7. |  | `gm_IsGebaeudeOpen` `d2_UpdateActiveItemSlots` `d2_CalcTradeCartCost` `main_RunFrameLoop` | `0x005bb193` |
| 2 | Panel open | click-stall | `stallMode` | Panel open | The player picks another market stall. The stall building is looked up and a close is requested, so the caller can reopen the panel for that stall. | `stallPicked = 1` | `gm_QueryEntities` | `0x005bb279` |
| 3 | Panel open | click-escort | `cartBusy` | Panel open | The cart is occupied, so the escort cannot be changed and the banner txt_TradeInventoryBannerText says why. |  | `d2_ShowStatusBanner` | `0x005bb92f` |
| 4 | Panel open | click-escort |  | Panel open | The escort of the cart steps to the next level and wraps after the strongest. The new level is sent to the server; gm_CalcEscortCost supplies the price shown beside the cart. | `escort = (escort + 1) % 3` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` | `0x005bb8fb` |
| 5 | Panel open | click-route | `!cartBusy` | In d2_RunTradeRouteEditor | The player opens the route planner for a free cart. |  | `d2_SetFormVisibility` `d2_RunTradeRouteEditor` | `0x005bb987` |
| 6 | In d2_RunTradeRouteEditor | returned |  | Panel open | The route planner has closed and the panel is shown again. |  | `d2_SetFormVisibility` | `0x005bb98f` |
| 7 | Panel open | rmb | `pending` | Panel open | A right click with goods picked up puts everything back: all counters on carts, storage and inventory are zeroed and the selection is dropped. |  | `d2_ClearSelectedControl` `d2_SetElementValue` `ResetDisplayCounters` | `0x005bc052` |
| 8 | Panel open | rmb | `listMode` | Panel open | A right click with the inventory view switched on switches back to the storage view first. | `listMode = 0` | `d2_SetElementValue` | `0x005bc131` |
| 9 | Panel open | rmb | `tutClose` | Panel closed | A right click with nothing pending closes the panel. The camera mode is ended only when no stall was picked and no building is selected. |  | `d2_CanCloseWindowDuringTutorial` `d3_EndCameraAndUiMode` `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x005bc164` |
| 10 | Panel open | btn-clear |  | Yes/no box: discard goods | The player wants to throw goods away and is asked to confirm. |  | `d2_ShowModalMessageBox` | `0x005bcdbf` |
| 11 | Yes/no box: discard goods | answer | `yes` | Panel open | Confirmed. With amounts picked in the storage, each positive amount is removed from the storage (sent to target -1) and a negative amount clears the whole slot; this is skipped when the storage side charges a price. Without storage amounts, the picked amounts on cart cargo are removed instead (0x005bceb8). |  | `cm_SendSellObjekt` `cm_RequestClearLagerslot` | `0x005bcdeb` |
| 12 | Yes/no box: discard goods | answer |  | Panel open | The player answers no and keeps the goods. |  |  | `0x005bcdbf` |
| 13 | Panel open | btn-destination |  | In d2_RunCityScrollMapDialog | The player sends the marked carts on a trip and picks the target on the town map. |  | `d2_SetFormVisibility` `io_FormatTextBuffer` `d2_RunCityScrollMapDialog` | `0x005bd053` |
| 14 | In d2_RunCityScrollMapDialog | returned | `cartsSelected > 0` | Panel open | A target other than the current building was picked. Each marked cart drops its current order and is dispatched; banner 0xe3 reports how many left. A cart that is not of type 0x136 is refused for a target of type 0x47 with message 0xe9 (the names of both types were not read). The order voice is skipped inside buildings of type 0x1d and 0x1e. | `sent = sent + cartsSelected` | `d3snd_PlayWorkerOrderVoice` `cm_CompleteAction0x0f` `cm_DispatchCartTransfer` `d2_ShowStatusBanner` `d2_SetFormVisibility` | `0x005bd14f` |
| 15 | In d2_RunCityScrollMapDialog | returned |  | Panel open | The map was cancelled or the current building was picked, so no cart moves. |  | `d2_SetFormVisibility` | `0x005bd26b` |
| 16 | Panel open | btn-repair | `!multi && cartsSelected > 0` | Yes/no box: repair price | The repair price and finishing time for the marked carts are worked out and shown for confirmation. |  | `eval_ObjektPreis2Credits` `gm_AddTime` `gm_PackGameTime` `d2_ShowModalMessageBox` | `0x005bd3cf` |
| 17 | Yes/no box: repair price | answer | `yes && canPay` | Panel open | The player pays and each marked cart gets a repair order (building action 0x10 with kind 4 and the missing condition as amount). |  | `gm_CheckEntityStock` `cm_RequestMoveCredits` `cm_SendCopyEntityData` | `0x005bd431` |
| 18 | Yes/no box: repair price | answer |  | Panel open | The player declined or cannot pay; nothing is repaired. |  |  | `0x005bd3cf` |
| 19 | Panel open | btn-new-cart | `!multi` | In d2_ShowNewCartDialog | The player opens the cart purchase dialog. |  | `d2_SetFormVisibility` `d2_ShowNewCartDialog` | `0x005bd56f` |
| 20 | In d2_ShowNewCartDialog | returned |  | Panel open | The purchase dialog has closed; the panel form is shown again. If a second storage panel is open, its grid is read and drawn again: d2_SyncWareProduktionSlotGrid and d2_RefreshWorkshopInventoryGrids for an entity of type 5, d2_SyncProduktionSlotGrid and d2_DrawProduktionSlotGrid for type 0x11 (0x005bd57c..0x005bd5e5). |  | `d2_SetFormVisibility` `d2_SyncWareProduktionSlotGrid` `d2_RefreshWorkshopInventoryGrids` `d2_SyncProduktionSlotGrid` `d2_DrawProduktionSlotGrid` | `0x005bd574` |
| 21 | Panel open | btn-sell | `!multi` | In d2_SellObjectsDialog | The marked carts are handed to the sale dialog. |  | `d2_SellObjectsDialog` | `0x005bd62a` |
| 22 | In d2_SellObjectsDialog | returned |  | Panel open | The player has finished the cart sale and is back in the trade panel. |  |  | `0x005bd62f` |
| 23 | Panel open | exit |  | Panel closed | The frame loop ends, either through the close request above or because another screen took over. In market mode the stall form is destroyed too and the picked stall becomes the selected building. |  | `d2_CloseInventoryPanel` `ResetDisplayCounters` `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x005bd74d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Function called | Game code opens this dialog. |
| `frame` | Frame loop pass | One pass of the frame loop while this screen is active. |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |
| `click-escort` | Click the escort icon of a cart | The player clicks the escort symbol beside a cart to change its guard. |
| `click-route` | Click the trade route button of a cart | The player opens the route planner of one cart. |
| `click-stall` | Click a market stall button | In market mode the player clicks one of the seven stall names. |
| `btn-clear` | Trade control 0x527 | The player presses the control that throws away the picked up amounts. |
| `btn-destination` | Destination button | The player presses the first button of the row to send the marked carts somewhere. |
| `btn-repair` | Repair button | The player asks to repair the marked carts. |
| `btn-new-cart` | New cart button | The player wants to buy a cart. |
| `btn-sell` | Sell cart button | The player wants to sell the marked carts. |
| `answer` | Yes/no box answered | The player answers a confirmation box. |
| `returned` | Nested dialog returns | The nested dialog or screen has ended and control comes back here. |
| `exit` | Frame loop returns 0 | The frame loop ends because the player left the screen or a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ownBuilding` | input | bool | 1 |  | The building belongs to the local player. Only then the repair, new cart and sell cart buttons stay visible. |
| `stallMode` | input | bool | 0 |  | modeFlags bit 8: opened from the market, with a side form listing seven market stalls. |
| `cartMode` | input | bool | 1 |  | modeFlags bit 1: cart management with the button row destination, repair, new cart, sell. |
| `pending` | input | bool | 0 |  | CountDisplayCounters() != 0: some amount is picked up (shown as a counter) and not yet dropped. |
| `listMode` | internal | bool | 0 |  | The option control (image 0x528) is switched on, which swaps the storage view for the inventory window. |
| `tutClose` | input | bool | 1 |  | d2_CanCloseWindowDuringTutorial() == 1, the tutorial allows closing the panel now. |
| `cartsSelected` | input | int | 1 | 0..16 | Number of carts the player has marked. |
| `cartBusy` | input | bool | 0 |  | Mask 1 of cart byte +0x20: the cart is on the road or otherwise occupied. |
| `yes` | input | bool | 1 |  | The yes/no box returned nonzero. |
| `canPay` | input | bool | 1 |  | gm_CheckEntityStock finds enough money for the repair. |
| `multi` | input | bool | 0 |  | Sign bit of gm_ClientModeFlags is set. Repair, new cart and sell cart are ignored then; the meaning of the bit is not established (network client is likely). |
| `escort` | internal | int | 0 | 0 = no escort, 1 = light escort, 2 = strong escort | Escort level of the clicked cart (cart byte +0x28). |
| `sent` | output | int | 0 | 0..16 | Carts sent off in this visit. |
| `stallPicked` | output | bool | 0 |  | The player chose another market stall; sv_SelectedBuilding is switched to it when the panel closes. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTradeInventoryPanel` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005ba910` | [`d2_RunTradeInventoryPanel.c`](../../../../src/Develop/Units/d2.v1/d2_RunTradeInventoryPanel.c) |

## Sub-machines

- [Trade panel: moving goods by click](ui-d2-trade-inventory-transfer.md): What one click in the trade panel does with the amounts the player has picked up. Goods can sit in three places (storage, cart cargo, character inventory); the place holding picked amounts is the source and the clicked place is the target.
- [Trade panel: who may move goods in which direction](ui-d2-trade-panel-mode.md): Decides at panel start, and again every frame, what kind of counterpart the storage side is: the own business, a foreign building, the market, or the import and export counters. The result is three permission flags that the transfer code tests.

## Notes

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- GOLDDETL (0x0059d110) has the same size, 11948 bytes. GOLD carries the same panel as d2_RunTradeTransportPanel (0x005af320, 11961 bytes); neither was compared instruction by instruction.
- The per frame cart list rebuild (0x005bb30b to 0x005bbdd5) was compared with d2_RunTradeInventoryPanel.c:665-1042 statement by statement: release loop, fill loop, action rebinding, per slot refresh (escort cycle, route editor, selection frame, item removal, item value and text update, new item fields) agree. The button logic (0x005bbeb7 to 0x005bc052) was checked against the native code: it counts selected carts and notes whether one has byte +0x12 below 100; with a selection it writes 0 to control fields +0x4c and +0x60 of the destination and sell buttons, and in cart mode to the repair button if a damaged cart is selected, else 1. Without a selection it writes 1 to destination, and in cart mode to sell and repair. Native writes through row -1 when the repair button id is -1 (0x005bbfb8), as the C mirror does. d2_ShowNewCartDialog returns to 0x005bd574.
- The destination button is the only button of the row outside cart management mode. For a foreign building the repair, new cart and sell buttons are hidden again every frame (0x005bd632).
- Two dispatch loops exist for the destination (0x005bd0a1 and 0x005bd177), chosen by gm_CheckEntityType of the target and of the current building; their bodies are the same in the C mirror.
