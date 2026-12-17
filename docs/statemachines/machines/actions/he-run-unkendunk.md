# Unkendunk event action (kind 119)

Generated from [`data/actions/he-run-unkendunk.json`](../../data/actions/he-run-unkendunk.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

While active, every tick sends about half of the characters that live in the Gebaeude at +0xac and are currently inside a building (slot +0x170 set, which may be the home itself) to the spot sim_StartEntityQueryByType returns for that building. Their current action and event are cleared even when that query returns nothing and no walk starts. The action repeats every 30 minutes until the end time at +0xb0 has passed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-unkendunk)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Unkendunk event action (kind 119)](../../svg/actions/he-run-unkendunk.svg)

```mermaid
stateDiagram-v2
    state "0 Active" as s0
    state "-1 / -2 End" as s1
    state "Freed" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: cancel
    s1 --> s2: step
    s0 --> s2: step [!building_found]
    s0 --> s2: step [expired]
    s0 --> s0: step
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Active | `0` | initial | The Unkendunk effect lies on a building: its residents keep getting driven out of the buildings they visit. What Unkendunk is in the game fiction is not stated in the code. |  |
| -1 / -2 End | `-1` | normal | The action was cancelled or told to end; the next handler call only cleans up. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1 / -2 End | The action is cancelled from outside before it finished its work. |  |  | `0x00558232` |
| 1 | -1 / -2 End | step |  | Freed | A cancelled action is dropped without doing anything more. |  | `he_FreeAction` | `0x00558361` |
| 2 | 0 Active | step | `!building_found` | Freed | The affected building no longer exists, so the effect ends. |  | `gm_SearchTable67` `he_FreeAction` | `0x00558253` |
| 3 | 0 Active | step | `expired` | Freed | The effect has run its time; one last round of residents is driven out and the effect ends. The pass over the slots still runs before the expiry test. | `ticks++` | `gm_RandomFloat01` `sim_StartEntityQueryByType` `cm_RequestChangePlayerHe` `cm_RequestCancelEntityEvent` `ch_StartMovement` `gm_AddTime` `gm_CompareGameTime` `he_FreeAction` | `0x00558359` |
| 4 | 0 Active | step |  | 0 Active | One round of the effect: about half of the affected residents drop what they are doing and walk out to the entrance of the building they are in. For each slot with health > 0, a character instance, home building == the Gebaeude, a current building, gm_RandomFloat01() > 0.5 and character instance +0x2c == +0xac: clear its action (cm_RequestChangePlayerHe(id, 0, 0)), cancel its event and walk it (tag "Unkendunk") to the current building. Due = now + 30 minutes. | `ticks++` | `gm_RandomFloat01` `sim_StartEntityQueryByType` `cm_RequestChangePlayerHe` `cm_RequestCancelEntityEvent` `ch_StartMovement` `gm_AddTime` | `0x00558340` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Something outside the handler (a cancel command or a cm_SendSetHE(-1) from another step) ends the action early. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_found` | input | bool | 1 |  | gm_SearchTable67(+0xac) finds the Gebaeude. |
| `expired` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, +0xb0) == 1. |
| `ticks` | output | int | 0 |  | Completed passes over the 768 entity slots. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunUnkendunk` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00558220` | [`he_RunUnkendunk.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunUnkendunk.c) |

## Notes

- SIZE_MISMATCH in GOLDTL 0x00558220 and GOLDDETL 0x0053e580. The control flow was read from GOLDTL native code and agrees with the C body.
- Values below -2 and above 0 return without effect.
- Allocated by he_AllocUnkendunk (he_RegisterEventHandlers.c:256), which is not covered by this machine.
