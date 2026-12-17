# Grave plot upkeep decision

Generated from [`data/crafts/graveyard-plot-round-update.json`](../../data/crafts/graveyard-plot-round-update.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md)

The per plot part of gv_UpdateGraveyardPlots. A plot without a living holder is released unless bodies lie in it. A held plot decays, may cost the graveyard owner standing when it is in poor condition, and when its rent runs out today the holder renews it, is asked to renew it, or loses it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/graveyard-plot-round-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 11 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![Grave plot upkeep decision](../../svg/crafts/graveyard-plot-round-update.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Holder alive?" as s1
    state "No living holder" as s2
    state "Held plot decays" as s3
    state "Check neglect" as s4
    state "Rent due today?" as s5
    state "Renew tenancy" as s6
    state "Tenancy unchanged" as s7
    state "Plot released" as s8
    state "Tenancy extended" as s9
    state "Human holder asked" as s10
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: plot
    s1 --> s2: [!holder]
    s1 --> s3
    s2 --> s7: [bodies && decay ＞ 0 && even_turn]
    s2 --> s7: [bodies]
    s2 --> s8
    s3 --> s4: [decay ＞ 0 && even_turn]
    s3 --> s4
    s4 --> s7: [!graveyard_owned]
    s4 --> s5: [!holder_is_owner && neglected]
    s4 --> s5
    s5 --> s7: [!due]
    s5 --> s6
    s6 --> s9: [holder_is_owner]
    s6 --> s10: [holder_human]
    s6 --> s9: [can_pay]
    s6 --> s8
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The plot is not being handled. |  |
| Holder alive? |  | choice | The plot names its holder by entity id. The holder may have died or left the game. |  |
| No living holder |  | choice | Nobody holds the plot any more. What happens depends on whether bodies are buried in it. |  |
| Held plot decays |  | choice | A living holder exists. The plot's condition wears down a little. |  |
| Check neglect |  | choice | A foreign holder of a badly kept plot blames the graveyard owner. |  |
| Rent due today? |  | choice | Each plot is paid up to a certain game time. |  |
| Renew tenancy |  | choice | The tenancy ends today. Who the holder is decides how it continues. |  |
| Tenancy unchanged |  | normal | Nothing changes for the holder in this pass. |  |
| Plot released |  | normal | A set owner command with owner -1 was sent. gv_SetGraveHolder clears the holder so the plot can be rented again. |  |
| Tenancy extended |  | normal | An extend command adds 10 to the plot's paid-until time. With a price, gv_ExtendProductionTime takes the money from the holder and gives the graveyard owner his share. |  |
| Human holder asked |  | normal | The human holder receives message 0x92 (sub type 9) carrying the plot, the price and the 10 unit duration, and decides himself. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | plot |  | Holder alive? | The pass looks up who holds this plot. | `decayed = 0`<br>`penalty = 0`<br>`outcome = 0` | `gm_LookupEntityRecordById` | `0x004f3fa4` |
| 1 | Holder alive? | automatic | `!holder` | No living holder | The tenant of the plot no longer exists, so the plot has no living holder. |  |  | `0x004f3fb0` |
| 2 | Holder alive? | automatic |  | Held plot decays | The tenant is alive and the plot stays under contract for now. |  |  | `0x004f406e` |
| 3 | No living holder | automatic | `bodies && decay > 0 && even_turn` | Tenancy unchanged | Bodies lie in the abandoned plot, so it stays and only decays. | `decayed = 1` | `gv_RequestUpdateProductionProgress` | `0x004f4061` |
| 4 | No living holder | automatic | `bodies` | Tenancy unchanged | Bodies lie in the abandoned plot, and this is not its turn to decay (or the decay rounds to 0). |  |  | `0x004f4029` |
| 5 | No living holder | automatic |  | Plot released | The abandoned plot is empty, so it is given back to the graveyard. | `outcome = 1` | `gv_SendSetGraveOwner` | `0x004f3fe2` |
| 6 | Held plot decays | automatic | `decay > 0 && even_turn` | Check neglect | The plot's condition is lowered by the decay amount through an update command. | `decayed = 1` | `gv_RequestUpdateProductionProgress` | `0x004f40e9` |
| 7 | Held plot decays | automatic |  | Check neglect | No decay this time: it is the plot's off turn or the amount rounds to 0. |  |  | `0x004f40ae` |
| 8 | Check neglect | automatic | `!graveyard_owned` | Tenancy unchanged | The graveyard belongs to the city. Rent and standing are not handled. |  |  | `0x004f4102` |
| 9 | Check neglect | automatic | `!holder_is_owner && neglected` | Rent due today? | The plot is below two thirds condition. A value of -5 to -20 is sent from the holder toward the graveyard owner with cm_RequestCopyEntityData mode 1, which the pass counts as a neglect hit; the exact field changed was not traced. | `penalty = 1` | `gm_RandomMod` `cm_RequestCopyEntityData` | `0x004f416e` |
| 10 | Check neglect | automatic |  | Rent due today? | The plot is well kept, belongs to the owner himself, or it is not this holder's turn. |  |  | `0x004f418a` |
| 11 | Rent due today? | automatic | `!due` | Tenancy unchanged | The rent is paid beyond today. |  |  | `0x004f4197` |
| 12 | Rent due today? | automatic |  | Renew tenancy | The rent runs out today. The price of another period is calculated. |  | `gv_CalcGravePrice` | `0x004f41ac` |
| 13 | Renew tenancy | automatic | `holder_is_owner` | Tenancy extended | The graveyard owner's own plot is extended by 10 at no cost. | `outcome = 2` | `gv_SendExtendProductionTime` | `0x004f41d9` |
| 14 | Renew tenancy | automatic | `holder_human` | Human holder asked | A human holder is not charged automatically. He gets a message with the price. | `outcome = 4` | `cm_SendCopyEntityData` | `0x004f430b` |
| 15 | Renew tenancy | automatic | `can_pay` | Tenancy extended | A computer controlled holder who can afford it pays the price and keeps the plot for another 10. The payment is added to the owner's summary. | `outcome = 3` | `gm_GetSeasonTreasury` `gv_SendExtendProductionTime` | `0x004f4236` |
| 16 | Renew tenancy | automatic |  | Plot released | A computer controlled holder who cannot afford the price loses the plot. | `outcome = 1` | `gv_SendSetGraveOwner` | `0x004f4273` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `plot` | loop body for one plot | The upkeep pass of the round reaches this grave plot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `holder` | input | bool | 1 |  | gm_LookupEntityRecordById(entry[1]) finds the plot holder. |
| `bodies` | input | bool | 0 |  | One of the plot's burial places is used (not -1). A plot of type t has gm_PowerOfTwoMasks[t] places. |
| `decay` | input | int | 1 | 0..255 | Computed decay: condition / 255 * gv_GravePlotProgressDecayByType[type] * random(0.5..1.0), as an integer. |
| `even_turn` | input | bool | 1 |  | (plot index XOR gm_GameTime) & 1 == 0. Each plot decays only every second update. |
| `graveyard_owned` | input | bool | 1 |  | The graveyard has an owner other than the city (home != 0). |
| `holder_is_owner` | input | bool | 0 |  | The plot holder is the graveyard owner. |
| `neglected` | input | bool | 0 |  | gm_GameTime % 4 == holder id % 4 and condition / 255 < 0.66. |
| `due` | input | bool | 0 |  | The plot's paid-until word (+0xa) equals gm_GameTime. |
| `holder_human` | input | bool | 0 |  | The tenant of the plot is a player (person type 6 or 7) and not a computer character. |
| `can_pay` | input | bool | 1 |  | 44 percent of the holder's season treasury exceeds the price from gv_CalcGravePrice. |
| `decayed` | output | bool | 0 |  | The plot became a little more run down in this round. |
| `penalty` | output | bool | 0 |  | The graveyard owner lost standing because the plot is in poor condition. |
| `outcome` | output | int | 0 | 0 = unchanged, 1 = plot released, 2 = extended free for the owner, 3 = extended and paid, 4 = human holder asked to pay | What happened to the tenancy of the plot in this round. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gv_UpdateGraveyardPlots` | native disassembly | NEAR_MATCHING | GOLDTL `0x004f3ef0` | [`gv_UpdateGraveyardPlots.c`](../../../../src/Develop/DieGildeAddOn/game/gv_UpdateGraveyardPlots.c) |
| `gv_SendSetGraveOwner` | C source | RELOC | GOLDTL `0x004f2a10` | [`gv_SendSetGraveOwner.c`](../../../../src/Develop/DieGildeAddOn/game/gv_SendSetGraveOwner.c) |
| `gv_SendExtendProductionTime` | C source | RELOC | GOLDTL `0x004f2810` | [`gv_SendExtendProductionTime.c`](../../../../src/Develop/DieGildeAddOn/game/gv_SendExtendProductionTime.c) |

## Notes

- Read from GOLDTL 0x004f3ef0 (NEAR_MATCHING C). The native branch order equals the C body.
- The unit of the paid-until word and of the duration 10 is the unit of gm_GameTime (game rounds, inferred).
- gv_SendExtendProductionTime and gv_RequestUpdateProductionProgress have production names, but here they act on grave plots: the handlers are gv_ExtendProductionTime and gv_UpdateGraveCondition in friedhof_logic.c.
