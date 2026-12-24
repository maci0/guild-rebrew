# Necromancer fog effect keeper

Generated from [`data/actions/he-update-necromancer-fog.json`](../../data/actions/he-update-necromancer-fog.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x91. Keeps the fog gfx script of a Nekromantenturm (necromancer tower) alive while the parent action exists: loads the script when none is running, restarts it when it disappears and stops it when the parent action or the building is gone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-necromancer-fog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) rec)->f_b0` |

Reviewed: a second reader compared every transition with the code.

![Necromancer fog effect keeper](../../svg/actions/he-update-necromancer-fog.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "No fog script" as s1
    state "Fog script running" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: start
    s1 --> s3: step [!valid]
    s1 --> s2: step [load_ok]
    s1 --> s1: step
    s2 --> s3: step [!valid]
    s2 --> s2: step [script_alive]
    s2 --> s2: step [load_ok]
    s2 --> s1: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The action record exists but its start handler has not run yet. |  |
| No fog script |  | normal | There is no fog over the tower at the moment. +0xb0 holds no live script id. |  |
| Fog script running |  | normal | Fog drifts over the tower. +0xb0 holds the id of the loaded script. |  |
| Freed |  | final | The tower no longer needs its fog. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start |  | No fog script | A necromancer tower gets its fog keeper, but no fog is visible yet. action_state = 0. Nothing else is set up. |  |  | `he_StartNecromancerFog.c:7` |
| 1 | No fog script | step | `!valid` | Freed | The tower or the necromancer action that owns the fog is gone before any fog was shown. The keeper ends. |  | `he_StartHandlungSearch` `gm_StartFilteredEntitySearch` `evt_FindScriptById` `he_FreeAction` | `he_UpdateNecromancerFog.c:39` |
| 2 | No fog script | step | `load_ok` | Fog script running | Tags the script with 'sPgf' and the building id, starts it 500 units above the building position and stores its id in +0xb0. |  | `he_StartHandlungSearch` `gm_StartFilteredEntitySearch` `evt_FindScriptById` `evt_LoadGfxScript` `d3_SelectSceneContext` `d3_TransformPoint` `evt_CallScriptFunction` | `he_UpdateNecromancerFog.c:72` |
| 3 | No fog script | step |  | No fog script | The fog script could not be loaded this time. The keeper tries again on its next call. |  |  | `he_UpdateNecromancerFog.c:61` |
| 4 | Fog script running | step | `!valid` | Freed | The tower or the owning necromancer action is gone, so the fog is switched off and the keeper ends. |  | `he_StartHandlungSearch` `gm_StartFilteredEntitySearch` `evt_FindScriptById` `d3_SelectSceneContext` `evt_RequestScriptExit` `he_FreeAction` | `he_UpdateNecromancerFog.c:39` |
| 5 | Fog script running | step | `script_alive` | Fog script running | The fog is still drifting over the tower. Nothing to do. |  |  | `he_UpdateNecromancerFog.c:46` |
| 6 | Fog script running | step | `load_ok` | Fog script running | Script lost: a new one is loaded in the same call. |  | `he_StartHandlungSearch` `gm_StartFilteredEntitySearch` `evt_FindScriptById` `evt_LoadGfxScript` `d3_SelectSceneContext` `d3_TransformPoint` `evt_CallScriptFunction` | `he_UpdateNecromancerFog.c:72` |
| 7 | Fog script running | step |  | No fog script | The fog script vanished and could not be reloaded. The keeper tries again on its next call. |  |  | `he_UpdateNecromancerFog.c:61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Building (+0x10) exists with a scene object and the parent action (+0xac) exists with action_state not -1 or -2. |
| `script_alive` | input | bool | 1 |  | evt_FindScriptById(+0xb0) returns a script tagged 'sPgf' whose owner field equals +0x10. |
| `load_ok` | input | bool | 1 |  | evt_LoadGfxScript returns a script. |
| `size` | input | int | 0 | 0 = NEBEL_DES_GRAUENS_KLEIN, 1 = NEBEL_DES_GRAUENS_MITTEL, 2 = NEBEL_DES_GRAUENS_GROSS | +0xb4: selects the script file. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateNecromancerFog` | C source | RELOC | GOLDTL `0x0057ae50` | [`he_UpdateNecromancerFog.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateNecromancerFog.c) |
| `he_StartNecromancerFog` | C source | EXACT | GOLDTL `0x0057ae40` | [`he_StartNecromancerFog.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartNecromancerFog.c) |

## Notes

- action_state is written once (0) and never read by this handler; the working state is the script id in +0xb0.
- When the stored id resolves to a script with a different tag or owner, +0xb0 is reset to -1 before reloading. When the id does not resolve at all, +0xb0 keeps the stale id until a load succeeds.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0057ae50 as RELOC.
- Registered in he_RegisterFriedhofHandlers.c:56.
