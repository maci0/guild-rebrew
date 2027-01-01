# Tavern deal direction bias

Generated from [`data/game-rules/wirtshaus-offer-direction.json`](../../data/game-rules/wirtshaus-offer-direction.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

When the player asks a tavern guest for a deal (d2_ShowWirtshausDialog), ain_InitWuerfelspiel prices it from the player's wealth and decides whether the player is the seller or the buyer. ENTITY_TABLE_ENTRY.tavern_deal_bias, the per-player float at +0x58, biases the choice: after the player sells it rises by 0.2 to 0.31, after the player buys it falls by the same amount, so deals tend to alternate.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/wirtshaus-offer-direction)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `ENTITY_TABLE_ENTRY.tavern_deal_bias` |

Reviewed: a second reader compared every transition with the code.

![Tavern deal direction bias](../../svg/game-rules/wirtshaus-offer-direction.svg)

```mermaid
stateDiagram-v2
    state "No deal" as s0
    state "Decide direction" as s1
    [*] --> s0
    s0 --> s0: offer [!valid]
    s0 --> s1: offer
    s1 --> s0: [roll ＞ bias]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No deal |  | initial | Between deals; only the bias is kept. |  |
| Decide direction |  | choice | The deal is priced and the direction is rolled against the bias. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No deal | offer | `!valid` | No deal | The request is not a player's deal of a known kind and nothing is offered. |  | `gm_GetEntityTableEntry` | `ain_InitWuerfelspiel:10` |
| 1 | No deal | offer |  | Decide direction | A guest is picked and the price is set from the player's wealth (at least 10000 units, damped by log10) times a quarter of the deal kind, with 10 percent tax. |  | `gm_GetEntityTableEntry` `ain_WSSetupAIPlayer` `gm_CalcPersonWealth` `gm_AmountToUnits` `gm_ConvertUnitsToAmount` | `ain_InitWuerfelspiel:15` |
| 2 | Decide direction | automatic | `roll > bias` | No deal | The player sells to the guest. The bias rises, so the next deal is more likely to be a purchase. | `player_sells = 1`<br>`bias = bias + 20` | `gm_RandomFloat01` | `ain_InitWuerfelspiel:30` |
| 3 | Decide direction | automatic |  | No deal | The player buys from the guest. The bias falls, so the next deal is more likely to be a sale. | `player_sells = 0`<br>`bias = bias - 20` | `gm_RandomFloat01` | `ain_InitWuerfelspiel:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `offer` | ain_InitWuerfelspiel(player, deal, kind) | The player picks one of the deal offers in the tavern dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | The entity is a player (kind 6), the deal buffer exists and the deal kind is 1, 2 or 4 (the three offer menu entries). |
| `roll` | input | int | 50 | 0..100 | gm_RandomFloat01 times 100. |
| `bias` | internal | int | 0 | -1000..1000 | ENTITY_TABLE_ENTRY.tavern_deal_bias times 100. The player sells when roll is above it; the simulator uses the 0.2 base step (20) without the random 0 to 0.11 extra. |
| `player_sells` | output | bool | 0 |  | 1 when the player is the seller of the deal, 0 when the player buys from the guest. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ain_InitWuerfelspiel` | C source | EXACT | GOLDTL `0x004927c0` | [`ai_entscheidungen.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_entscheidungen.c) |

## Notes

- The real step is 0.2 plus a random 0 to 0.11 in both directions (ain_InitWuerfelspiel:35,42).
