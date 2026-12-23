# Zigeuner event 0xa0: circus theatre performance

Generated from [`data/actions/he-update-event0a0.json`](../../data/actions/he-update-event0a0.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Run handler of action kind 0xa0. State 0 announces the performance at the Zirkuszelt (circus tent) and starts its gfx script, state 1 awards the bonus and asks for the end of the action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-event0a0)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Zigeuner event 0xa0: circus theatre performance](../../svg/actions/he-update-event0a0.svg)

```mermaid
stateDiagram-v2
    state "0 Announce and start show" as s0
    state "1 Award bonus" as s1
    state "-1 / -2 End requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: step [!cmd_done]
    s0 --> s1: step
    s1 --> s1: step [!cmd_done || hold]
    s1 --> s2: step
    s2 --> s2: step [!cmd_done]
    s2 --> s3: step
    any_state --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Announce and start show | `0` | initial | A theatre performance at the Zirkuszelt (circus tent) is due. The owner gets a quick-jump message and the stage show script starts. |  |
| 1 Award bonus | `1` | normal | The show is running. When its time is up the owner receives the bonus for the performance. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The performance is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Announce and start show | step | `!cmd_done` | 0 Announce and start show | The previous state change has not been confirmed by the server yet, so the show does not start. |  |  | `he_UpdateEvent0a0.c:42` |
| 1 | 0 Announce and start show | step |  | 1 Award bonus | The theatre performance starts, the owner is told, and the show runs for two hours. gm_AddTime(+0x52, 2, 0, 0). The message 0x4205 and the script locations/zirkuszelt/theaterauffuehrung.esc are only used when stage_found. |  | `gm_SearchTable67` `gm_QueryEntities` `gm_AddTime` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `init_EnsureObjektSceneContext` `d3_SelectSceneContext` `evt_LoadGfxScript` `evt_CallScriptFunction` | `he_UpdateEvent0a0.c:82` |
| 2 | 1 Award bonus | step | `!cmd_done \|\| hold` | 1 Award bonus | The state change is still unconfirmed or the record is on hold: the bonus waits. |  |  | `he_UpdateEvent0a0.c:42` |
| 3 | 1 Award bonus | step |  | -1 / -2 End requested | The show is over and the owner gets the money it brought in. he_AwardEvent0a0Bonus pays, then cm_SendSetHE(-1). |  | `he_AwardEvent0a0Bonus` `cm_SendSetHE` | `he_UpdateEvent0a0.c:87` |
| 4 | -1 / -2 End requested | step | `!cmd_done` | -1 / -2 End requested | The end request has not been confirmed yet. |  |  | `he_UpdateEvent0a0.c:42` |
| 5 | -1 / -2 End requested | step |  | Freed | The performance is over and its record is removed. |  | `he_FreeAction` | `he_UpdateEvent0a0.c:45` |
| 6 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateEvent0a0.c:44` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus reports it done. |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. |
| `stage_found` | input | bool | 1 |  | The building (gm_SearchTable67 of +0x10) and its object 0x27f exist. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateEvent0a0` | C source | RELOC | GOLDTL `0x0057cbc0` | [`he_UpdateEvent0a0.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateEvent0a0.c) |

## Notes

- Start handler he_InitEvent0a0 (he_RegisterZigeunerHandlers.c:23) belongs to another part.
