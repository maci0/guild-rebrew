# Upkeep purchase done bit (f_1c8 bit 8)

Generated from [`data/ai/ai-buy-stall-goods-done-flag.json`](../../data/ai/ai-buy-stall-goods-done-flag.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md) / [AI Meister building upkeep purchases](ai-buy-stall-goods.md)

Bit 8 of the Meister entity field +0x1c8 is tested at the top of ai_UpgradeMasterBuilding and set when a pass reaches the component purchase step. While it is set every call returns at once.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-buy-stall-goods-done-flag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `actor->f_1c8 & 8` |

Reviewed: a second reader compared every transition with the code.

![Upkeep purchase done bit (f_1c8 bit 8)](../../svg/ai/ai-buy-stall-goods-done-flag.svg)

```mermaid
stateDiagram-v2
    state "Bit clear" as s0
    state "Bit set" as s1
    [*] --> s0
    s0 --> s0: call
    s0 --> s1: pass-complete
    s1 --> s1: call
    s1 --> s1: pass-complete
    s1 --> s0: round-change
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit clear | `0` | initial | The master has not completed its building purchases in this round. |  |
| Bit set | `8` | normal | The master has completed its building purchases; ai_UpgradeMasterBuilding returns at once. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit clear | call |  | Bit clear | The call did not find anything to decide about; the master may try again. | `skipped = 0` |  | `ai_UpgradeMasterBuilding:24` |
| 1 | Bit clear | pass-complete |  | Bit set | The master bought a component, or decided it could not. | `skipped = 0` |  | `ai_UpgradeMasterBuilding:176` |
| 2 | Bit set | call |  | Bit set | The master is done for this round; the call returns at once. | `skipped = 1` |  | `ai_UpgradeMasterBuilding:24` |
| 3 | Bit set | pass-complete |  | Bit set | Cannot be reached in the game: the call returns at the bit test first. | `skipped = 1` |  | `ai_UpgradeMasterBuilding:24` |
| 4 | Bit set | round-change |  | Bit clear | The new round clears the bit; the master may buy again. | `skipped = 0` |  | `gm_RunRoundUpdate:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_UpgradeMasterBuilding(actor) | A call that ends before the component purchase step. |
| `pass-complete` | component step reached | A call found a missing component and got past the purchase decision, with or without buying. |
| `round-change` | gm_RunRoundUpdate() | A new round (game year turn) begins. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `skipped` | output | bool | 0 |  | The last call returned at the bit test. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpgradeMasterBuilding` | C source | RELOC | GOLDTL `0x00487470` | [`ai_meister_ops.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister_ops.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`main_loop.c`](../../../../src/Develop/DieGildeAddOn/main/main_loop.c) |

## Notes

- The same bit is set by ai_CalcMeisterBank:144, ai_MeisterCollectTrans:147,180,236, ai_RequestAusbauUpgrade:43 and gm_TryAutoUpgradeBuildingSlots:95, and tested by ai_CalcMeisterBank:14, ai_MeisterCollectTrans:119,151,208, ai_RequestAusbauUpgrade:8 and gm_TryAutoUpgradeBuildingSlots:17. ai_ManageMeisterWorkers:93 and ai_TryHireWorker:36 also test it, so once it is set the Meister hires no further workers this round. Those functions are not sources of this machine.
- gm_RunRoundUpdate clears bit 8 of +0x1c8 at each round change (see round-entity-flag-reset), so the purchase happens at most once per round.
