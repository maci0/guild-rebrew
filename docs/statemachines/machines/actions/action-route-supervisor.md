# Trade cart route supervisor (action 0xa6)

Generated from [`data/actions/action-route-supervisor.json`](../../data/actions/action-route-supervisor.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0xa6, the supervisor of player trade cart routes. It stays in state 0 for the whole game: each dispatch visits every cart that has a route and hands it to he_ProcessTradeCartRoute, then reschedules itself. A cancel value frees it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-route-supervisor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 | `((HE_ACTION_RECORD*) h)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Trade cart route supervisor (action 0xa6)](../../svg/actions/action-route-supervisor.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "0 Supervising" as s1
    state "-2 Cancelled" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s2: cancel
    s1 --> s1: tick [!in_world]
    s1 --> s1: tick [!cmd_done]
    s1 --> s1: tick
    s2 --> s2: tick [!in_world || !cmd_done]
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | The action does not exist yet. A request for this kind has not been turned into a record. |  |
| 0 Supervising | `0` | normal | Each dispatch sweeps the carts. | [Trade cart route step](action-trade-cart-route-step.md) |
| -2 Cancelled | `-2` | normal | Also covers -1: the handler frees the record for any state from -2 to -1. |  |
| Freed |  | final | The action is over. Its record slot is cleared and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | create |  | 0 Supervising | The supervisor is set up once at game start with no command pending and its first sweep time. |  |  | `he_StartTradeCartRoutes:3` |
| 1 | any state | cancel |  | -2 Cancelled | The owning character no longer exists, so the framework calls the action off before the handler runs. Kind 0xa6 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | 0 Supervising | tick | `!in_world` | 0 Supervising | Nothing happens outside the world view. |  |  | `he_RunRouteSupervisor:6` |
| 3 | 0 Supervising | tick | `!cmd_done` | 0 Supervising | A cart step stored a cm_SendSetAttribute id in +0x84; the supervisor waits for it. |  |  | `he_RunRouteSupervisor:9` |
| 4 | 0 Supervising | tick |  | 0 Supervising | Every 15 minutes the supervisor moves each cart on a trade route one step along. he_TradeCartSearchList = gm_StartFilteredEntitySearch(1, 0, 0x44). he_ProcessTradeCartRoute is called for every entity from gm_QueryEntities(0, 2, 7, 4, 0x1d) with route_points != 0, (+0x20 & 1) == 0, (+0x13 & 0x20) == 0 and +0x33 != 0. Then due_time = now + 15 minutes. | `sweeps++` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `he_ProcessTradeCartRoute` `gm_NextEntityQueryMatch` `gm_AddTime` | `he_RunRouteSupervisor:18` |
| 5 | -2 Cancelled | tick | `!in_world \|\| !cmd_done` | -2 Cancelled | A command sent earlier has not been confirmed yet, so the handler waits and changes nothing. |  |  | `he_RunRouteSupervisor:6` |
| 6 | -2 Cancelled | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_RunRouteSupervisor:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest() | The create handler runs once with action_state = 0. |
| `tick` | dispatch from he_RunDueActions() | One call of the dispatch handler after due_time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework finds the owner entity gone and writes action_state = -2 with due_time = now. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_world` | input | bool | 1 |  | gm_InWorldHud is nonzero. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `sweeps` | output | int | 0 |  | Number of cart sweeps run. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartTradeCartRoutes` | C source | RELOC | GOLDTL `0x00570550` | [`he_StartTradeCartRoutes.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartTradeCartRoutes.c) |
| `he_RunRouteSupervisor` | C source | RELOC | GOLDTL `0x00570870` | [`he_ProcessTradeCartRoute.c`](../../../../src/Develop/DieGildeAddOn/game/he_ProcessTradeCartRoute.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Trade cart route step](action-trade-cart-route-step.md): Decides what one routed trade cart does on each supervisor sweep. The cart's route index (+0x2d) walks the route points in a ring. At point 0 the cart first dwells for a number of sweeps set by its step pattern. A cart at the door of its target building advances to the next point; otherwise it is sent a Transport action toward the target. A worn cart is sent to repair first.

## Notes

- he_RunRouteSupervisor lives in he_ProcessTradeCartRoute: GOLD 0x005684c0, GOLDDE 0x00568220, GOLDTL 0x00570870 and GOLDDETL 0x00556830. he_StartTradeCartRoutes: GOLD 0x005681a0, GOLDDE 0x00567f00, GOLDTL 0x00570550 and GOLDDETL 0x00556510.
- States below -2 and above 0 are ignored: the handler returns without freeing or sweeping.
- The create handler (he_StartTradeCartRoutes, RELOC) copies gm_GameTime to the due time at +0x52, then stores 6 in the hour word at +0x56 and 0 in the minute field at +0x58 (layout from gm_CompareGameTime, EXACT, GOLDTL 0x00500cb0: day +0, hour +4, minute +6, second +0xa). The first due time is today at 06:00 with the current seconds, so a supervisor created after 06:00 is already due on the next tick and one created earlier waits until 06:00.
