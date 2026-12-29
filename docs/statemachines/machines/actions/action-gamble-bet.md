# Beteiligung (share in a venture): payout, kind 0x56 (HE_EVT_BETEILIGUNG)

Generated from [`data/actions/action-gamble-bet.json`](../../data/actions/action-gamble-bet.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

A player has put money into a venture and now learns the result. Kind 0x56 (86), HE_EVT_BETEILIGUNG (taking a share) in he_ActionNames, created by the prompt of kind 0x55 when the player accepts. The first call comes 24 hours after creation. The byte at +0xac counts down one per call (the prompt sets 4). When it is 0 the result is rolled: gm_RandomMod(0x100) < slot byte (unk_07c[4]) * 0.5 + 64 pays twice the stake at +0xb0 (text 0x10b5), otherwise half the stake is paid back (text 0x10b6). The record is then freed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-gamble-bet)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Beteiligung (share in a venture): payout, kind 0x56 (HE_EVT_BETEILIGUNG)](../../svg/actions/action-gamble-bet.svg)

```mermaid
stateDiagram-v2
    state "0 Waiting / rolling" as s0
    state "-2 Cancelled" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s0: tick [delay ＞ 0]
    s0 --> s2: tick [delay == 0 && win]
    s0 --> s2: tick [delay == 0 && !win]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Waiting / rolling | `0` | initial | Other nonzero states except -2 make the handler return. |  |
| -2 Cancelled | `-2` | normal | Only -2 is tested. The next call frees the record. |  |
| Freed |  | final | The stake is paid out or was called off. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Waiting / rolling | tick | `delay > 0` | 0 Waiting / rolling | The venture has no result yet: the call counter drops by one and the player sees nothing. | `delay--` |  | `he_RunGambleBet:12` |
| 1 | 0 Waiting / rolling | tick | `delay == 0 && win` | Freed | The venture pays off and the player gets twice the stake. Text 0x10b5 (icon 0x5ff), cm_RequestMoveCredits(entity, -1, town, stake * 2), he_FreeHandlungsEinheit (he_RunGambleBet:61). | `payout_x2 = 4` | `gm_RandomMod` `io_sprintf` `he_PostEntityMessage` `cm_RequestMoveCredits` `he_FreeHandlungsEinheit` | `he_RunGambleBet:21` |
| 2 | 0 Waiting / rolling | tick | `delay == 0 && !win` | Freed | The venture fails and the player gets only half of the stake back. Text 0x10b6 (icon 0x5ff), cm_RequestMoveCredits(entity, -1, town, stake * 0.5), he_FreeHandlungsEinheit (he_RunGambleBet:61). | `payout_x2 = 1` | `gm_RandomMod` `io_sprintf` `he_PostEntityMessage` `cm_RequestMoveCredits` `he_FreeHandlungsEinheit` | `he_RunGambleBet:41` |
| 3 | -2 Cancelled | tick |  | Freed | The cancelled share is released without a payout or a message. |  | `he_FreeHandlungsEinheit` | `he_RunGambleBet:61` |
| 4 | 0 Waiting / rolling | cancel |  | -2 Cancelled | The share is called off and nothing is paid out. Other code writes -2. |  |  | `he_RunGambleBet:5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunGambleBet(action) | One call from he_UpdateRealTime through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `delay` | internal | int | 2 | 0..255 | f_ac.u8[0] (+0xac): calls left before the roll. he_RunMeisterpruefungExam sets 4; 2 is a simulator default. |
| `win` | input | bool | 0 |  | The venture succeeds: the random roll is below the threshold. |
| `payout_x2` | output | int | 0 | 0 = none, 1 = stake * 0.5, 4 = stake * 2 | Payout in half stakes: 4 = stake * 2, 1 = stake * 0.5. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGambleBet` | C source | EXACT | GOLDTL `0x00550be0` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |
| `he_InitAction0x56` | C source | EXACT | GOLDTL `0x00550ba0` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Notes

- Addresses: GOLD 0x00548c00, GOLDDE 0x005489b0, GOLDTL 0x00550be0 and GOLDDETL 0x00537010.
- A state of -1 is not handled: the handler returns and the record stays allocated.
- he_InitAction0x56 sets +0x52 to now + 24 hours (he_InitAction0x56:4). The handler does not rearm +0x52 while counting down, so the remaining calls follow on the next passes.
