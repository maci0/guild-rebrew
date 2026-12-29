# Pakt mit dem Tod (death pact) debt collection, action 0x8e

Generated from [`data/actions/action-death-pact-collection.json`](../../data/actions/action-death-pact-collection.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Collects the death pact debt from the owner when the record comes due. The request comes from the third seance (d2_RunSeanceTreasureDialog, GOLDTL 0x0058e790): the player receives a quarter of his wealth (0.25 at 0x006628bc), held to 160000..800000, and this action collects the same amount 72 hours later. On the first dispatch the owner either pays the amount at +0xac from the treasury of the active town, or his living children (up to five ids at owner +0x68) take a health delta of -1001; without any children he takes it himself. The record is freed in the same call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-death-pact-collection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 10 | `*(int*) (action + 0x70)` |

Reviewed: a second reader compared every transition with the code.

![Pakt mit dem Tod (death pact) debt collection, action 0x8e](../../svg/actions/action-death-pact-collection.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Waiting for due time" as s1
    state "-2 Cancelled" as s2
    state "Record freed" as s3
    [*] --> s0
    s0 --> s1: create
    s1 --> s2: cancel
    s1 --> s3: tick [!owner_found]
    s1 --> s3: tick [treasury ＞ amount]
    s1 --> s3: tick [relatives_found]
    s1 --> s3: tick
    s2 --> s3: tick [!owner_found]
    s2 --> s3: tick [treasury ＞ amount]
    s2 --> s3: tick [relatives_found]
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled, but the create handler of this action has not run yet. |  |
| 0 Waiting for due time | `0` | normal | The pact debt is outstanding. Nothing happens until the grace period set at creation has passed. |  |
| -2 Cancelled | `-2` | normal | The handler treats -2, -1 and 0 alike. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Waiting for due time | The debtor of the Pakt mit dem Tod (pact with death) has three days before the debt is collected. due = now + 72 hours, action_state = 0. |  | `gm_AddTime` | `he_StartAction0x8e:5` |
| 1 | 0 Waiting for due time | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8e is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | 0 Waiting for due time | tick | `!owner_found` | Record freed | The debtor no longer exists, so there is nobody to collect from and the action is dropped. | `result = 4` | `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:42` |
| 3 | 0 Waiting for due time | tick | `treasury > amount` | Record freed | The debtor has enough money and pays, so nobody has to die. cm_RequestMoveCredits(-1, owner id, g_773d75, amount) takes the amount from the debtor and gives it to nobody. | `result = 1` | `gm_GetSeasonTreasury` `cm_RequestMoveCredits` `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:21` |
| 4 | 0 Waiting for due time | tick | `relatives_found` | Record freed | The debtor cannot pay, so his living children die: each resolvable child id at owner +0x68 gets gm_ApplyEntityHealthDelta(index, -1001). | `result = 2` | `gm_ApplyEntityHealthDelta` `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:30` |
| 5 | 0 Waiting for due time | tick |  | Record freed | The debtor cannot pay and has no living children: he takes the -1001 delta himself. | `result = 3` | `gm_ApplyEntityHealthDelta` `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:37` |
| 6 | -2 Cancelled | tick | `!owner_found` | Record freed | The debtor no longer exists, so the action is dropped. | `result = 4` | `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:42` |
| 7 | -2 Cancelled | tick | `treasury > amount` | Record freed | A cancelled record still collects: the handler runs the same path for any state from -2 to 0. | `result = 1` | `cm_RequestMoveCredits` `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:21` |
| 8 | -2 Cancelled | tick | `relatives_found` | Record freed | Death takes its due from the family: every listed child of the debtor receives a lethal health loss. | `result = 2` | `gm_ApplyEntityHealthDelta` `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:30` |
| 9 | -2 Cancelled | tick |  | Record freed | The debtor has no living children listed, so the debtor receives the lethal health loss. | `result = 3` | `gm_ApplyEntityHealthDelta` `he_FreeHandlungsEinheit` | `he_RunDeathPactCollection:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAction0x8e() | Create handler. |
| `tick` | he_RunDeathPactCollection() | One dispatch from he_Update, first possible when the due time has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner slot is no longer valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xc) found the owner. |
| `treasury` | input | int | 1000 |  | gm_GetSeasonTreasury(owner, g_773d75). |
| `amount` | input | int | 500 |  | Debt at +0xac. |
| `relatives_found` | input | bool | 1 |  | At least one of the five child ids at owner +0x68 is not -1 and resolves to a record. |
| `result` | output | int | 0 | 0 = pending, 1 = paid, 2 = relatives struck, 3 = owner struck, 4 = dropped | What the debtor paid with: the money itself, the lives of relatives, the debtor's own life, or nothing because the debtor no longer exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDeathPactCollection` | C source | EXACT | GOLDTL `0x0057a180` | [`he_friedhof.c`](../../../../src/Develop/DieGildeAddOn/messages/he_friedhof.c) |
| `he_StartAction0x8e` | C source | EXACT | GOLDTL `0x0057a130` | [`he_friedhof.c`](../../../../src/Develop/DieGildeAddOn/messages/he_friedhof.c) |
| `he_CancelInvalidBuildingAction` | C source | EXACT | GOLDTL `0x00546be0` | [`he.c`](../../../../src/Develop/DieGildeAddOn/messages/he.c) |

## Notes

- The handler returns without doing anything when action_state < -2 or > 0 (he_RunDeathPactCollection:9-14). No writer of such a value was found in the files read, so those states are not modelled.
- On the health penalty path he_FreeHandlungsEinheit is called twice (he_RunDeathPactCollection:39,42). The second call runs on the zeroed record and decrements he_ActiveActionCount a second time.
- The 0x8e request is created by the third seance, d2_RunSeanceTreasureDialog (GOLDTL 0x0058e790, RELOC): it credits the player with a quarter of his wealth (0x0058e813, factor 0.25) clamped to 160000 (0x27100) .. 800000 (0xc3500) through cm_RequestMoveCredits (0x0058e8cd) and requests action 0x8e with the same amount (0x0058e8f2). See ui-d2-seance-treasure-dialog.
- Addresses: GOLD 0x00571ce0, GOLDDE 0x005719e0, GOLDTL 0x0057a180 and GOLDDETL 0x0055ffe0.
