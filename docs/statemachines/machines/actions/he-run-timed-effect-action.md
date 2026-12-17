# Timed smoke or sparkle effect on a building

Generated from [`data/actions/he-run-timed-effect-action.json`](../../data/actions/he-run-timed-effect-action.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 118. Spawns a particle effect on a building (0x177 Rauch = smoke, 0x178 Punkte = points), lets it run until the end time at +0xb4, then stops the emitter, waits for the effect object to finish and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-timed-effect-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Timed smoke or sparkle effect on a building](../../svg/actions/he-run-timed-effect-action.svg)

```mermaid
stateDiagram-v2
    state "0 Spawn effect" as s0
    state "1 Effect running" as s1
    state "2 Fading out" as s2
    state "-1/-2 Cancel requested" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: cancel
    s3 --> s4: step
    s1 --> s1: pointer-lost
    s2 --> s2: pointer-lost
    s0 --> s4: step [!target_ok]
    s0 --> s1: step [spawn_ok]
    s0 --> s3: step
    s1 --> s2: step [expired]
    s1 --> s0: step [!effect_ptr]
    s1 --> s1: step
    s2 --> s3: step [!effect_ptr || effect_done]
    s2 --> s2: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Spawn effect | `0` | initial | The effect is not in the scene yet. The handler creates smoke or sparkles on the building. |  |
| 1 Effect running | `1` | normal | Smoke or sparkles are visible on the building until the end time. |  |
| 2 Fading out | `2` | normal | The effect is ending. The emitter was stopped by clearing the effect field +0x24. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Frees a still tracked effect object with d3_FreeMeshObject, then the record. |  |
| Freed |  | final | The action is over: he_FreeAction released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Someone outside the handler asks the action to stop: the game cancels it (-1) or the entity's actions are cleared (-2). The handler also writes -1 itself when the effect is finished. |  |  | `he_RunTimedEffectAction.c:55` |
| 1 | -1/-2 Cancel requested | step |  | Freed | The effect object is removed from the scene if it still exists and the record is released. | `effect_ptr = 0` | `m_is_tracked` `d3_SelectSceneContext` `d3_FreeMeshObject` `he_FreeAction` | `he_RunTimedEffectAction.c:65` |
| 2 | 1 Effect running | pointer-lost |  | 1 Effect running | The effect object is no longer referenced, for example after loading a saved game. | `effect_ptr = 0` |  | `he_RunTimedEffectAction.c:46` |
| 3 | 2 Fading out | pointer-lost |  | 2 Fading out | The effect object is no longer referenced while fading; the next call treats the fade as finished. | `effect_ptr = 0` |  | `he_RunTimedEffectAction.c:51` |
| 4 | 0 Spawn effect | step | `!target_ok` | Freed | The building is gone or not in the scene, so there is nothing to attach the effect to. |  | `he_FreeAction` | `he_RunTimedEffectAction.c:26` |
| 5 | 0 Spawn effect | step | `spawn_ok` | 1 Effect running | The effect was created on the building and starts playing. | `effect_ptr = 1` | `d3_SelectSceneContext` `he_SpawnTimedRauchEffect` `he_SpawnTimedPunkteEffect` | `he_RunTimedEffectAction.c:37` |
| 6 | 0 Spawn effect | step |  | -1/-2 Cancel requested | The smoke or sparkles could not be created, so the building shows nothing and the action ends. There is no effect object: action_state = -1. |  |  | `he_RunTimedEffectAction.c:37` |
| 7 | 1 Effect running | step | `expired` | 2 Fading out | The effect's time is up: new particles stop and the remaining ones fade out. |  | `m_is_tracked` | `he_RunTimedEffectAction.c:44` |
| 8 | 1 Effect running | step | `!effect_ptr` | 0 Spawn effect | Pointer lost before the end time: spawn again. |  |  | `he_RunTimedEffectAction.c:47` |
| 9 | 1 Effect running | step |  | 1 Effect running | The effect keeps playing; its end time has not come. |  |  | `he_RunTimedEffectAction.c:40` |
| 10 | 2 Fading out | step | `!effect_ptr \|\| effect_done` | -1/-2 Cancel requested | The last smoke or sparkles have faded, or the effect is already gone, so the action can end. action_state = -1. |  |  | `he_RunTimedEffectAction.c:52` |
| 11 | 2 Fading out | step |  | 2 Fading out | Particles are still fading out. |  |  | `he_RunTimedEffectAction.c:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunTimedEffectAction() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |
| `pointer-lost` | +0xb0 cleared | The effect pointer is zero while the record is in state 1 or 2, for example after a load. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_ok` | input | bool | 1 |  | The building f_ac resolves and has a scene object. |
| `spawn_ok` | input | bool | 1 |  | The spawn function returned an effect object (stored at +0xb0). False also when the type word at +0xc2 is neither 0x177 nor 0x178. |
| `expired` | input | bool | 0 |  | gm_CompareGameTime(now, end at +0xb4) == 1. |
| `effect_ptr` | internal | bool | 0 |  | The effect pointer at +0xb0 is nonzero. |
| `effect_done` | input | bool | 0 |  | Bit 0x02 (bit 1) of the effect object's byte +0x20 is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTimedEffectAction` | C source | RELOC | GOLDTL `0x00557fe0` | [`he_RunTimedEffectAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTimedEffectAction.c) |

## Notes

- The create handler he_AllocSmokeEffect is not covered by this machine.
- Only GOLDDETL is annotated in the file; functions.tsv lists GOLD 0x0054ff30, GOLDTL 0x00557fe0 and GOLDDETL 0x0053e340 as RELOC.
