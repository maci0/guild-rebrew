# Trade message gate and per tick counter

Generated from [`data/ai/ai-meister-trade-dispatch-counter.json`](../../data/ai/ai-meister-trade-dispatch-counter.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

ai_DispatchedTradeCount counts the kind 0x0b trade messages the AI sent in the current game tick. All four trade functions check ai_MeisterTradeAbortFlag before sending, increment the counter after sending, and mark a message with the skip byte when the counted and running trade actions exceed the cap from ai_GetMaxActiveTradeActions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-dispatch-counter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `ai_DispatchedTradeCount` |

Reviewed: a second reader compared every transition with the code.

![Trade message gate and per tick counter](../../svg/ai/ai-meister-trade-dispatch-counter.svg)

```mermaid
stateDiagram-v2
    state "No trade sent this tick" as s0
    state "Trades sent this tick" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: game-tick
    s0 --> s0: trade-ready [abort_flag]
    s1 --> s1: trade-ready [abort_flag]
    any_state --> s1: trade-ready
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No trade sent this tick | `0` | initial | The AI masters have not sent any cart on a trade trip in this game tick. |  |
| Trades sent this tick |  | normal | Each sent trade raises the result of he_CountActiveTradeActions by gm_PlayerCount for the rest of the tick. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | game-tick |  | No trade sent this tick | Reset before the loop that calls ai_EvaluateMeister for every used entity slot. Both run only while ai_TickEnabled is nonzero; otherwise the count keeps its value. | `dispatched = 0`<br>`sent = 0`<br>`skip = 0` |  | `cm_ExAdvanceGameTick.c:41` |
| 1 | No trade sent this tick | trade-ready | `abort_flag` | No trade sent this tick | A trip was ready, but the abort flag stops it; the count stays at zero. | `skip = player_count * dispatched + open_actions > max(5, min(16, population * 6 / 1000))`<br>`sent = 0` |  | `0x0048b1a5` |
| 2 | Trades sent this tick | trade-ready | `abort_flag` | Trades sent this tick | A further trip was ready, but the abort flag stops it. | `skip = player_count * dispatched + open_actions > max(5, min(16, population * 6 / 1000))`<br>`sent = 0` |  | `0x0048b1a5` |
| 3 | any state | trade-ready |  | Trades sent this tick | A trade trip is sent and counted. It is marked as skipped when the town's limit of trips is exceeded. | `skip = player_count * dispatched + open_actions > max(5, min(16, population * 6 / 1000))`<br>`sent = 1`<br>`dispatched++` | `he_CountActiveTradeActions` `ai_GetMaxActiveTradeActions` `cm_SendCopyEntityData` | `0x0048b1ba` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `game-tick` | cm_ExAdvanceGameTick | The game time advanced and the AI tick is enabled. |
| `trade-ready` | trade message ready | A trade function has filled a kind 0x0b message for one cart. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `abort_flag` | input | bool | 0 |  | ai_MeisterTradeAbortFlag (0x100b0a4). |
| `player_count` | input | int | 1 | 1..8 | gm_PlayerCount. |
| `open_actions` | input | int | 0 | 0..64 | Action records of kind 0x0b whose byte +0xf1 is 0, counted by he_CountActiveTradeActions. |
| `population` | input | int | 1000 | 0..10000 | gm_TargetCityPopulation. The cap is population * 0.006 clamped to 5..16. |
| `dispatched` | internal | int | 0 |  | ai_DispatchedTradeCount (0x772620). |
| `sent` | output | bool | 0 |  | The kind 0x0b message was sent. |
| `skip` | output | bool | 0 |  | Byte +0x9d of the prepared message, which becomes byte +0xf1 of the kind 0x0b action record. A set byte parks the trade: the action is not counted as open and its cart is not sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ai_MeisterTradeAllgemein` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048b220` | [`ai_MeisterTradeAllgemein.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeAllgemein.c) |
| `ai_MeisterTradeFernEinkauf` | native disassembly | NEAR_MATCHING | GOLDTL `0x0048c5b0` | [`ai_MeisterTradeFernEinkauf.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeFernEinkauf.c) |
| `ai_RebalanceCityStock` | native disassembly | NEAR_MATCHING | GOLDTL `0x0048cdb0` | [`ai_RebalanceCityStock.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RebalanceCityStock.c) |
| `he_CountActiveTradeActions` | C source | RELOC | GOLDTL `0x0047d1e0` | [`he_CountActiveTradeActions.c`](../../../../src/Develop/DieGildeAddOn/game/he_CountActiveTradeActions.c) |
| `ai_GetMaxActiveTradeActions` | C source | RELOC | GOLDTL `0x0047d1b0` | [`ai_GetMaxActiveTradeActions.c`](../../../../src/Develop/DieGildeAddOn/game/ai_GetMaxActiveTradeActions.c) |
| `cm_ExAdvanceGameTick` | C source | RELOC | GOLDTL `0x004c9440` | [`cm_ExAdvanceGameTick.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExAdvanceGameTick.c) |

## Notes

- Gate and increment sites in GOLDTL: ai_MeisterTrade 0x48b190 and 0x48b1b1, ai_MeisterTradeAllgemein 0x48c51a and 0x48c53b, ai_MeisterTradeFernEinkauf 0x48cd49 and 0x48cd74, ai_RebalanceCityStock 0x48d59e and 0x48d5c9. The skip byte is written at 0x48a17b, 0x48b75f, 0x48c707 and 0x48ceff, before the cart is unloaded.
- A byte scan of the GOLDTL image for the address 0x100b0a4 finds only these four reads. No instruction writes ai_MeisterTradeAbortFlag through an absolute address, and the address lies in the zero filled part of .data, so the flag starts at 0. A write through a computed pointer cannot be ruled out and was not searched for.
- The other absolute references to ai_DispatchedTradeCount are the read in he_CountActiveTradeActions (0x47d212) and the reset in cm_ExAdvanceGameTick (0x4c94dd).
- The skip formula comes from he_CountActiveTradeActions.c:22 and ai_GetMaxActiveTradeActions.c, both byte matched. The simulator uses integer arithmetic for the float product population * 0.006.
- Receiver of byte +0x9d: message fields land in the action record 0x54 bytes further on (message +0x58 and +0x5c are read as record f_ac and f_b0, see he_RunUpgradeDummy), so the byte is record +0xf1 of the HE_AI_WATCH_TRANSPORT action (kind 0x0b, handlers he_StartHandelsrouteTrade and he_RunHandelsrouteTrade, he_RegisterCoreActionHandlers.c:69). While it is set, he_CountActiveTradeActions does not count the action (he_CountActiveTradeActions.c:18), he_StartHandelsrouteTrade (RELOC, line 56) does not send the kind 0x0f transport message and calls gm_AddTime(record +0x52, 1, 0x1e, 0) instead, and he_RunHandelsrouteTrade skips its gm_CanTradeWithObject test (GOLDTL 0x0057311c) and postpones the same way (0x005738d1..0x005738e4). The only direct writes of +0xf1 in GoldTL are 2 at 0x0055ee68 and 1 at 0x0055ee7a, both in the transport handler he_RunTransport; no write clears it. Writes through a copied record are not ruled out, so whether a parked trade is ever carried out is open.
