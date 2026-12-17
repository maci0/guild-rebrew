# Markt supervisor (market stock and price tick)

Generated from [`data/actions/action-markt-supervisor.json`](../../data/actions/action-markt-supervisor.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x3b. Runs the city market once per hour of game time between its start and hour 0x14: refills and sells stock, moves the price pressure of every market slot and reprices slots. A negative state (-1 or -2) is not a cancel here: it binds the action to the city entity and switches to state 0. Kind 0x3b is HE_MARKT_SUPERVISOR (market supervisor) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-markt-supervisor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 10 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Markt supervisor (market stock and price tick)](../../svg/actions/action-markt-supervisor.svg)

```mermaid
stateDiagram-v2
    state "0 Hourly market pass" as s0
    state "-1 / -2 Rebind to city" as s1
    state "Other value∶ idle" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: tick [!market_exists]
    any_state --> s3: tick [hour ＞ 0x14]
    s0 --> s0: tick [!elapsed]
    s1 --> s1: tick [!elapsed]
    s2 --> s2: tick
    s0 --> s0: tick
    s1 --> s0: tick
    s0 --> s1: set-negative
    s0 --> s2: set-other
    s2 --> s1: set-negative
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Hourly market pass | `0` | initial | One tick runs the whole pass (see child machine) and schedules the next tick one hour later. | [Markt supervisor: phases of one market pass](action-markt-supervisor-pass.md) |
| -1 / -2 Rebind to city | `-1` | normal | 0x005680f2: values -2 and -1 take the branch at 0x00568dc1. |  |
| Other value: idle |  | normal | State > 0 or < -2: the function returns after the gates (0x005680f9, 0x00568107). |  |
| Freed |  | final | The market day is over, or the town has no market. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `!market_exists` | Freed | The town has no market, so there is nothing to supervise and the action ends. |  | `he_FreeAction` | `0x00568072` |
| 1 | any state | tick | `hour > 0x14` | Freed | After hour 0x14 the supervisor ends for the day. |  | `gm_GetElapsedMinutes` `he_FreeAction` | `0x005680a6` |
| 2 | 0 Hourly market pass | tick | `!elapsed` | 0 Hourly market pass | No game minute has passed since the last pass. |  |  | `0x005680c7` |
| 3 | -1 / -2 Rebind to city | tick | `!elapsed` | -1 / -2 Rebind to city | No game time has passed since the last tick, so the rebinding to the city waits for the next tick. |  |  | `0x005680c7` |
| 4 | Other value: idle | tick |  | Other value: idle | The state holds a value this function has no work for, so the market stands still. Purpose of such values is not clear from the code. |  |  | `0x00568107` |
| 5 | 0 Hourly market pass | tick |  | 0 Hourly market pass | The market restocks, sells surplus and reprices its goods, then rests for an hour. Due time = now + 1 hour and action_state = 0 (0x00568db0). The exit test 'hour >= 0x16 frees the action' at 0x00568d61 cannot fire in the call that passed the hour <= 0x14 gate unless the clock moved. | `passes++` | `gm_GetSeasonTreasury` `cm_RequestMoveCredits` `gm_FindCityItemHolder` `cm_SendSellObjekt` `gm_CalcMarketSlotPrice` `cm_SendMarktSlotDelta` `gm_FindKind47ByOwner` `gm_AddTime` | `0x00568db0` |
| 6 | -1 / -2 Rebind to city | tick |  | 0 Hourly market pass | The supervisor is tied to the city again and market work resumes. he_SetActionSubject(action, city entity index), action_state = 0. |  | `he_SetActionSubject` | `0x00568dc1` |
| 7 | 0 Hourly market pass | set-negative |  | -1 / -2 Rebind to city | The market's supervisor has to be tied to the city again before the next pass. he_CancelInvalidBuildingAction writes -2 before the dispatch when the owning player entity is gone from its slot or has type 0xf. |  |  | `0x005680ff` |
| 8 | 0 Hourly market pass | set-other |  | Other value: idle | The market stops working. Code outside this function writes a state above 0 or below -2; who does this and why is unknown. |  |  | `0x00568107` |
| 9 | Other value: idle | set-negative |  | -1 / -2 Rebind to city | A stopped market can start again by being tied to the city first. he_CancelInvalidBuildingAction writes -2 before the dispatch when the owning player entity is gone from its slot or has type 0xf. |  |  | `0x005680ff` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMarktSupervisor(action) | One call from the action scheduler. |
| `set-negative` | action_state = -1 / -2 | Code outside this function writes -1 or -2. |
| `set-other` | action_state > 0 or < -2 | Code outside this function writes any other value. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `market_exists` | input | bool | 1 |  | gm_MarketEntity (0x773d78) is nonzero. |
| `hour` | input | int | 8 | 0..23 | Hour word of gm_GameTime (0x7f4c04). |
| `elapsed` | input | bool | 1 |  | gm_GetElapsedMinutes(action+0x60, gm_GameTime) is nonzero. The timestamp at +0x60 is then set to now. |
| `passes` | output | int | 0 |  | Market passes run. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMarktSupervisor` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00568060` | [`he_RunMarktSupervisor.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMarktSupervisor.c) |
| `he_StartMarktSupervisor` | C source | RELOC | GOLDTL `0x00567ff0` | [`he_StartMarktSupervisor.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartMarktSupervisor.c) |

## Sub-machines

- [Markt supervisor: phases of one market pass](action-markt-supervisor-pass.md): The work he_RunMarktSupervisor does in one call while action_state is 0. The phases run in a fixed order inside that single call; the scale factor of every change is the number of game minutes since the last pass divided by 60. Kind 0x3b is HE_MARKT_SUPERVISOR (market supervisor) in he_ActionNames.

## Notes

- he_RunMarktSupervisor is SIZE_MISMATCH in all three editions (3459 bytes each). Gates, state tests and state writes were read from GOLDTL 0x00568060.
- he_StartMarktSupervisor does not write action_state; he_CreateEventFromRequest.c:62 (RELOC, GOLDTL 0x00545fe0) sets it to 0 before calling the create handler, so the record starts at 0. The create handler sets the due time through sim_SetSyncParams(t, 5, 0, 0) plus one hour and copies it to +0x60. The only creator is he_RestartMarktSupervisor (GOLDTL 0x00549130), which frees an existing kind 0x3b record and requests a new one with flags 1 and the local player's entity as owner.
- The negative state comes from he_CancelInvalidBuildingAction (RELOC, GOLDTL 0x00546be0), which runs before every dispatch: it writes -2 when the owner slot no longer holds the owning entity (the local player who created the record) or that entity has type 0xf. Kind 0x3b is not in its list for a dead owner. he_RunMarktSupervisor then binds the record to the city entity. No writer of -1 for kind 0x3b was found: he_RestartMarktSupervisor is the only code that searches for kind 0x3b.
