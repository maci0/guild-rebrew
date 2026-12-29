# Guild unrest (Aufruhr)

Generated from [`data/offices/amt-zunft-aufruhr.json`](../../data/offices/amt-zunft-aufruhr.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Guild master privileges (three tiers)](amt-zunft-privileges.md)

Execution of the tier 2 guild privilege. The guild master pays to incite the workers of another owner's building. Each worker's relation to the owner drops, the workers share the money, and the owner and all players are told.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-aufruhr)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Guild unrest (Aufruhr)](../../svg/offices/amt-zunft-aufruhr.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate target" as s1
    state "Pay and incite" as s2
    state "Nothing done" as s3
    state "Unrest carried out" as s4
    [*] --> s0
    s0 --> s1: exec
    s1 --> s3: [request_kind != 2]
    s1 --> s3: [!building_found]
    s1 --> s3: [!foreign_owned]
    s1 --> s2
    s2 --> s4: [workers ＞ 0]
    s2 --> s4
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No unrest is being carried out. |  |
| Validate target |  | choice | The target must be a building owned by somebody else. |  |
| Pay and incite |  | choice | The actor's money is taken and the workers turn against their employer. |  |
| Nothing done |  | final | Returns 0. No money is spent and the privilege stays unused. |  |
| Unrest carried out |  | final | Returns 1. The actor lost 5 action points and the tier 2 privilege is marked used. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Validate target | The request is checked before any money moves. | `ret = 0`<br>`share = 0` |  | `amt_ExecUseEhrenamtLevel2:10` |
| 1 | Validate target | automatic | `request_kind != 2` | Nothing done | The request is not an unrest request. |  |  | `amt_ExecUseEhrenamtLevel2:10` |
| 2 | Validate target | automatic | `!building_found` | Nothing done | The target building no longer exists. |  |  | `amt_ExecUseEhrenamtLevel2:14` |
| 3 | Validate target | automatic | `!foreign_owned` | Nothing done | A guild master cannot incite his own workers, and an ownerless building has nobody to harm. |  |  | `amt_ExecUseEhrenamtLevel2:17` |
| 4 | Validate target | automatic |  | Pay and incite | The actor pays the bribe. The relation loss per worker is ((random + 1) * skill 4 * 15 + 5) * 2.55. |  | `gm_GetEntitySkill` `gm_RandomFloat01` `cm_RequestTransferCurrencyNoKill` | `amt_ExecUseEhrenamtLevel2:22` |
| 5 | Pay and incite | automatic | `workers > 0` | Unrest carried out | Every worker's relation to the owner drops and each gets an equal share of the bribe plus 0x20. A player owner gets text 0x1663 with a jump to the building, other players get 0x1662, the acting player sees 0x1661. | `share = bribe / workers + 0x20`<br>`ret = 1`<br>returns `1` | `cm_RequestCopyEntityData` `cm_RequestTransferCurrencyNoKill` `gm_ModifyHealth` `cm_RequestChangeBits` `he_MessageBoxQuickjump` `he_PostEntityMessage` `sv_MessageBox` | `amt_ExecUseEhrenamtLevel2:38` |
| 6 | Pay and incite | automatic |  | Unrest carried out | The building has no workers. The bribe is spent without effect, but the action point cost, the used mark and the news still happen. | `ret = 1`<br>returns `1` | `gm_ModifyHealth` `cm_RequestChangeBits` `he_MessageBoxQuickjump` `he_PostEntityMessage` `sv_MessageBox` | `amt_ExecUseEhrenamtLevel2:53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | amt_ExecUseEhrenamtLevel2(actor, msg) | The level 2 guild dialog or the AI action starts the unrest against a chosen building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `request_kind` | input | int | 2 |  | msg[0]. Must be 2. |
| `building_found` | input | bool | 1 |  | msg[1] resolves to a building. |
| `foreign_owned` | input | bool | 1 |  | The building has an owner and the owner is not the actor. |
| `workers` | input | int | 3 | 0..768 | Characters whose workplace pointer (+0x16c) is the building, other than the owner. |
| `bribe` | input | int | 1000 | 0.. | msg[2], the money the actor spends. |
| `share` | output | int | 0 |  | Money each worker receives. |
| `ret` | output | int | 0 |  | 1 when the unrest was carried out. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ExecUseEhrenamtLevel2` | C source | EXACT | GOLDTL `0x004eb780` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The function exists in GoldTL (0x004eb780) and GoldDETL only.
- The bribe is taken from the actor before the worker count is known.
