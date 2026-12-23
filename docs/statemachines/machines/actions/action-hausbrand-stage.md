# Hausbrand fire stage counter

Generated from [`data/actions/action-hausbrand-stage.json`](../../data/actions/action-hausbrand-stage.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Hausbrand (house fire) action](action-hausbrand.md)

Byte +0xb4 of a Hausbrand action counts the fire stages lit so far. Each call of he_RunHausbrand in action_state 0 lights the next stage on the building and increments the byte; at 3 the action moves on to burning. Kind 0x4f is HE_EVT_BRAND (event: fire) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-hausbrand-stage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 3 | `((HE_ACTION_RECORD*) action)->f_b4.u8` |

Reviewed: a second reader compared every transition with the code.

![Hausbrand fire stage counter](../../svg/actions/action-hausbrand-stage.svg)

```mermaid
stateDiagram-v2
    state "0 Not burning" as s0
    state "1 Flash flame" as s1
    state "2 Smoke and helpers" as s2
    state "3 Full fire" as s3
    [*] --> s0
    s0 --> s1: tick
    s1 --> s2: tick
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not burning | `0` | initial | The building is about to catch fire, but no flame is visible yet. he_StartHausbrand sets the stage byte to 0. |  |
| 1 Flash flame | `1` | normal | Effect at dummy_FAHNE. |  |
| 2 Smoke and helpers | `2` | normal | Effect at dummy_RAUCH_0. Residents were sent for water. |  |
| 3 Full fire | `3` | final | Effect at dummy_BRAND. The next call in state 0 moves action_state to 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not burning | tick |  | 1 Flash flame | Sound str_Stichflamme_s on the building. For the local owner also the queued sound str_Brand_Betroffen and, when +0x104 is set, message 0x5ed. Effect script at dummy_FAHNE. | `message_shown = has_scene && local_owner && announce` | `sb_PrepareVoice` `d3snd_PlayObjectSound` `d3snd_QueueSound` `he_MessageBoxQuickjump` `evt_LoadGfxScript` | `he_RunHausbrand.c:200` |
| 1 | 1 Flash flame | tick |  | 2 Smoke and helpers | Looped sound str_Brand_l. Effect script at dummy_RAUCH_0. On the master instance the residents are collected as helpers (the helper block tests the stage before the increment, line 199). | `loop_sound = has_scene` | `sb_PrepareVoice` `d3snd_AttachSoundSource` `d3snd_PlaySource` `evt_LoadGfxScript` `gm_FindNearestBuildingByKind` `ch_StartMovement` | `he_RunHausbrand.c:200` |
| 2 | 2 Smoke and helpers | tick |  | 3 Full fire | Effect script at dummy_BRAND. |  | `evt_LoadGfxScript` | `he_RunHausbrand.c:200` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunHausbrand(action) in state 0 | One call while action_state is 0 and the building exists. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_scene` | input | bool | 1 |  | The building has a scene object. |
| `local_owner` | input | bool | 0 |  | The building slot is gm_LocalPlayerSlot. |
| `announce` | input | bool | 1 |  | Byte +0x104 of the action is nonzero. Gates the stage 0 message box. |
| `message_shown` | output | bool | 0 |  | Message 0x5ed with text 0x42d6 was shown to the local player. |
| `loop_sound` | output | bool | 0 |  | The looped fire sound str_Brand_l is attached to the building. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHausbrand` | C source | RELOC | GOLDTL `0x0056cfc0` | [`he_RunHausbrand.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHausbrand.c) |
| `he_StartHausbrand` | C source | RELOC | GOLDTL `0x0056ce70` | [`he_StartHausbrand.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHausbrand.c) |

## Notes

- Each effect is placed at the named dummy object, or at dummy_FAHNE when that is missing, with a random offset of up to 32 units in x and z and 20 units lower (he_RunHausbrand.c:126 to 177).
- Without a scene object no effect or sound starts but the byte still counts up on instances without flags bit 2.
