# Building upgrade (Gebaeude = building), kind 0x1e

Generated from [`data/actions/he-run-set-geb-upgrade.json`](../../data/actions/he-run-set-geb-upgrade.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

A building grows to its next stage when its building time is over. Runs action kind 0x1e, HE_GEB_UPGRADEN (upgrade a building) in he_ActionNames. he_StartAction0x1e sets the due time: (value at prototype +0x243 of the next stage minus that of the current one) * 24 hours, at least 24 hours, or 30 minutes when gm_AllEntitiesControllable is set. Then cm_SendSetGebUpgrade applies the upgrade, the owner and the other human players are told, the building's upgrade bit 0x40 is cleared and the record is freed. A cancel only clears the bit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-set-geb-upgrade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Building upgrade (Gebaeude = building), kind 0x1e](../../svg/actions/he-run-set-geb-upgrade.svg)

```mermaid
stateDiagram-v2
    state "0 Upgrade pending" as s0
    state "-1/-2 Cancel requested" as s1
    state "Freed" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: cancel
    s1 --> s2: step [building_ok]
    s1 --> s2: step
    s0 --> s2: step [building_ok]
    s0 --> s2: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Upgrade pending | `0` | initial | A building upgrade was ordered and its build time is running, at least 24 hours. Waits for the due time set by the create handler he_StartAction0x1e. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Clears bit 0x40 and frees. |  |
| Freed |  | final | The action is over: he_FreeHandlungsEinheit released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Code outside the handler requests a stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `he_RunGebUpgraden:87` |
| 1 | -1/-2 Cancel requested | step | `building_ok` | Freed | Upgrade cancelled: the building's upgrade-pending mark is removed and nothing is upgraded. | `upgrade_bit = 0` | `cm_RequestChangeBits` `he_FreeHandlungsEinheit` | `he_RunGebUpgraden:92` |
| 2 | -1/-2 Cancel requested | step |  | Freed | Upgrade cancelled and the building no longer exists, so only the action record is freed. |  | `he_FreeHandlungsEinheit` | `he_RunGebUpgraden:90` |
| 3 | 0 Upgrade pending | step | `building_ok` | Freed | Owner in state 6 gets message 0x17e7 (icon 0x5f6, or 0x60b when the building owner has bit 0 of +0x1b4 set, see character-script-flag). If the owner is in state 5 or 6 every other slot in state 6 or 7 gets message 0x1c32 with icon 0x607. | `upgraded = 1`<br>`upgrade_bit = 0` | `gm_FindBuildingOwner` `he_MessageBoxQuickjump` `cm_SendSetGebUpgrade` `cm_RequestChangeBits` `he_FreeHandlungsEinheit` | `he_RunGebUpgraden:82` |
| 4 | 0 Upgrade pending | step |  | Freed | The building no longer exists, so nothing is upgraded and nobody is told. |  | `he_FreeHandlungsEinheit` | `he_RunGebUpgraden:85` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunGebUpgraden() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_ok` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, f_ac) finds the building. |
| `owner_state` | input | int | 6 | 5 = 5, 6 = 6 human player, 7 = 7 | entity_state of the acting house slot. |
| `upgraded` | output | bool | 0 |  | cm_SendSetGebUpgrade was issued. |
| `upgrade_bit` | output | bool | 1 |  | Bit 0x40 of the building word at +0x5a, set while the upgrade is pending. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGebUpgraden` | C source | EXACT | GOLDTL `0x00563cc0` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |

## Notes

- States below -2 and above 0 return without doing anything (he_RunGebUpgraden:14-20).
- owner_state is shown for documentation; it only selects which messages are posted.
