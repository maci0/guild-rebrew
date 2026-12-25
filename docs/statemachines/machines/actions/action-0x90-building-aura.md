# Action 0x90 fog of horror pulses

Generated from [`data/actions/action-0x90-building-aura.json`](../../data/actions/action-0x90-building-aura.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x90, the cemetery's "fog of horror", registered by he_RegisterFriedhofHandlers (Friedhof: cemetery). The request carries the target building (+0x58), the radius (+0x5c) and the intensity (+0x60). On creation it costs the owner action points, spawns a kind 0x91 companion action (necromancer fog) and then applies he_ApplyBuildingAura to the target building four times, 30 minutes apart. The dispatch 30 minutes after the fourth pulse sets state -1 and the record lingers 22 more hours before it ends, which blocks a second 0x90 on the same building for that time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x90-building-aura)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x90 fog of horror pulses](../../svg/actions/action-0x90-building-aura.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 Pulsing" as s1
    state "-1 Finished or cancelled" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s2: create [other_active]
    s0 --> s1: create
    s1 --> s1: tick [replica]
    s1 --> s2: tick [!building_found]
    s1 --> s1: tick [pulses ＜ 4]
    s1 --> s2: tick
    any_state --> s3: cancel
    s2 --> s4: tick
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | The request for this action was accepted and its create handler is about to run once. |  |
| 0 Pulsing | `0` | normal | One he_ApplyBuildingAura call per dispatch, next due in 30 minutes. |  |
| -1 Finished or cancelled | `-1` | normal | The aura has no effect any more. Set 30 minutes after the fourth pulse, the record then stays 22 hours and blocks a new aura on the same building. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The character who cast the aura no longer exists, so the pulses stop. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The building is free of the aura and can be hit by a new one. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `replica` | 0 Pulsing | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_StartAction0x90:7` |
| 1 | Being created | create | `other_active` | -1 Finished or cancelled | The building is already under such an aura. The new one is refused before it costs anything. |  | `he_StartHandlungSearch` `cm_SendSetHE` | `he_StartAction0x90:13` |
| 2 | Being created | create |  | 0 Pulsing | Levels +0xb0 and +0xb4 are clamped to 2. Cost in action points = (f_b4 + 2) * (f_b0 + 2). First pulse in 5 minutes. | `pulses = 0` | `cm_SendCopyEntityData` `gm_ModifyHealth` `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x90:39` |
| 3 | 0 Pulsing | tick | `replica` | 0 Pulsing | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_RunAction0x90:9` |
| 4 | 0 Pulsing | tick | `!building_found` | -1 Finished or cancelled | The target building was torn down. The aura ends early. |  | `cm_SendSetHE` | `he_RunAction0x90:16` |
| 5 | 0 Pulsing | tick | `pulses < 4` | 0 Pulsing | One pulse of the aura hits the building. The next one follows in half an hour. | `pulses++` | `he_ApplyBuildingAura` `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x90:31` |
| 6 | 0 Pulsing | tick |  | -1 Finished or cancelled | The dispatch 30 minutes after the fourth pulse applies nothing more: state -1 with due_time = now + 22 hours. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x90:36` |
| 7 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x90 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 8 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x90:7` |
| 9 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x90:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAction0x90 | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a replica and does not drive the action. |
| `other_active` | input | bool | 0 |  | Another kind 0x90 record with the same target (+0x10) exists at creation. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the building. |
| `pulses` | internal | int | 0 | 0..4 | f_b8 (+0xb8): aura pulses applied. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x90` | C source | RELOC | GOLDTL `0x0057ad50` | [`he_RunAction0x90.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x90.c) |
| `he_StartAction0x90` | C source | RELOC | GOLDTL `0x0057a700` | [`he_StartAction0x90.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x90.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Action 0x90: create decision](he-start-action0x90.md): Create handler of action kind 0x90, the cemetery's "fog of horror". Only one such action may exist per target building; otherwise the action spawns a kind 0x91 action, the acting house pays action points and the action is armed. Create step of the parent machine action-0x90-building-aura.

## Notes

- he_RunAction0x90:6-14 has no return after he_FreeAction: the handler goes on to read flags and, on the driving peer, writes due_time into the cleared record and may call cm_SendSetHE(-1) for a record whose kind is now 0. The model stops at freed.
