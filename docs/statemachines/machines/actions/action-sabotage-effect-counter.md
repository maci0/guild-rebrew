# Sabotage explosion pass counter (+0xc2)

Generated from [`data/actions/action-sabotage-effect-counter.json`](../../data/actions/action-sabotage-effect-counter.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Sabotage action](action-sabotage.md)

Byte at +0xc2 of the Sabotage action record. State 4 clears it, state 5 plays the explosion once and increments it, and the next state 5 call sees it at 1 and moves on to state 6. Kind 0x19 is HE_SABOTAGE (sabotage) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-sabotage-effect-counter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `*(unsigned char*) (action + 0xc2)` |

Reviewed: a second reader compared every transition with the code.

![Sabotage explosion pass counter (+0xc2)](../../svg/actions/action-sabotage-effect-counter.svg)

```mermaid
stateDiagram-v2
    state "0 Not played" as s0
    state "1 Played" as s1
    [*] --> s0
    s0 --> s0: duel
    s1 --> s0: duel
    s0 --> s1: tick5 [target_found]
    s0 --> s0: tick5
    s1 --> s1: tick5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not played | `0` | initial | The explosion at the target building has not been shown yet for this sabotage. |  |
| 1 Played | `1` | normal | State 5 sets action_state to 6 without touching the counter. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not played | duel |  | 0 Not played | The outcome of the sabotage is about to be decided, so no explosion counts as shown. The counter is cleared at the start of the duel step. |  |  | `0x0056183a` |
| 1 | 1 Played | duel |  | 0 Not played | A new duel step resets the counter, so the explosion can play once after it. |  |  | `0x0056183a` |
| 2 | 0 Not played | tick5 | `target_found` | 1 Played | The target building still exists, so the explosion is shown once. The sound plays only while the scene context index at 0x6b8010 is 0; the 0x4f entity record and the smoke, debris and explosion emitters need the building's scene object, and the emitters also need that index to be 0. The counter is incremented in every case and the next run is 0 or 1 minute later. |  |  | `0x00562096` |
| 3 | 0 Not played | tick5 |  | 0 Not played | The target building is gone, so there is nothing to blow up and no explosion is shown. action_state = -1, the counter is unchanged. |  |  | `0x00561d51` |
| 4 | 1 Played | tick5 |  | 1 Played | Compare with 1 at function entry of case 5; leaves for state 6. |  |  | `0x00561c33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `duel` | State 4 runs | he_RunSabotage in action_state 4 once +0x52 is due. |
| `tick5` | State 5 runs | he_RunSabotage in action_state 5. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_found` | input | bool | 1 |  | The target building still exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSabotage` | native disassembly | NEAR_MATCHING | GOLDTL `0x00561380` | [`he_RunSabotage.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSabotage.c) |

## Notes

- Values above 1 are never written, because state 5 is left when the counter is 1.
