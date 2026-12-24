# Workshop chimney smoke

Generated from [`data/game-rules/building-smoke-effect.json`](../../data/game-rules/building-smoke-effect.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md)

A building smokes while someone works in it. gm_UpdateBuildingSmokeEffect starts the script effekte\Schornstein_dunkel.esc at the chimney marker when a worker of the building is in work state 4 during opening hours, and stops it when nobody works.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/building-smoke-effect)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 | `building + 0x95` |

Reviewed: a second reader compared every transition with the code.

![Workshop chimney smoke](../../svg/game-rules/building-smoke-effect.svg)

```mermaid
stateDiagram-v2
    state "No smoke" as s0
    state "Smoking" as s1
    [*] --> s0
    s0 --> s1: update [worker_busy && !worker_hidden && open && has_ch…]
    s0 --> s0: update
    s1 --> s0: update [!worker_busy || worker_hidden]
    s1 --> s1: update
    s1 --> s0: destroy
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No smoke | `-1` | initial | The chimney is cold: +0x95 is -1. |  |
| Smoking | `script id` | normal | A smoke script runs at the chimney marker; its id is stored in the building. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No smoke | update | `worker_busy && !worker_hidden && open && has_chimney` | Smoking | Work has started: the smoke script is started at the world position of the chimney marker. | `smoking = 1` | `d3_FindSceneObject` `evt_LoadGfxScript` `evt_CallScriptFunction` | `gm_UpdateBuildingSmokeEffect:61` |
| 1 | No smoke | update |  | No smoke | Nobody works, it is outside opening hours, or the building has no chimney marker. |  |  | `gm_UpdateBuildingSmokeEffect:47` |
| 2 | Smoking | update | `!worker_busy \|\| worker_hidden` | No smoke | Work has stopped: the script is asked to exit and the id is cleared. | `smoking = 0` | `evt_FindScriptById` `evt_RequestScriptExit` | `gm_UpdateBuildingSmokeEffect:34` |
| 3 | Smoking | update |  | Smoking | Still working; the running script is left alone, also after closing time. |  |  | `gm_UpdateBuildingSmokeEffect:43` |
| 4 | Smoking | destroy |  | No smoke | The building is destroyed: its smoke script is asked to exit and the id is cleared. | `smoking = 0` | `evt_FindScriptById` `evt_RequestScriptExit` | `cm_ExDestroyBuilding:60` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | gm_UpdateBuildingSmokeEffect(building) | Called for buildings from the world HUD loop (d2_RunWorldHudLoop), after the world scene is rebuilt (d3_RebuildWorldScene), by the command cm_ExUpdateBuildingSmoke and after a building upgrade (cm_ExUpgradeBuilding, cm_ExGebUpgrade). |
| `destroy` | cm_ExDestroyBuilding | The building is torn down; its scene object is destroyed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `worker_busy` | input | bool | 0 |  | Some living character (kind not 10) has this building as workplace (+0x16c) and work state byte +0x180 equal to 4. |
| `worker_hidden` | input | bool | 0 |  | The character object of the first busy worker found has field +0xc8 set. Its meaning is not established; when set the smoke is stopped even if another worker of the building is busy. |
| `open` | input | bool | 1 |  | The hour is inside gm_BuildingOpenHours and gm_BuildingCloseHours of the season. |
| `has_chimney` | input | bool | 1 |  | The building model has a marker dummy_RAUCH_0, the script loads and evt_CallScriptFunction returns nonzero; otherwise +0x95 stays -1 and the start is retried on the next update. |
| `smoking` | output | bool | 0 |  | Building +0x95 holds a script id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateBuildingSmokeEffect` | C source | RELOC | GOLDTL `0x0052db70` | [`gm_UpdateBuildingSmokeEffect.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateBuildingSmokeEffect.c) |
| `cm_ExDestroyBuilding` | C source | RELOC | GOLDTL `0x004cbc90` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Buildings of category 7 and buildings without a scene object (+0x61 is null) are skipped.
- The same field +0x95 gates the workshop ambience track in interior-ambient-track.
- The opening hours are only checked when starting. Smoke that is running at closing time stops when the worker leaves work state 4.
- +0x95 is also set to -1 when a building record is initialised (gm_AllocGebaeude:327) and after loading a save (ls_LoadBuildingEntityState:220), so smoke always restarts from off.
