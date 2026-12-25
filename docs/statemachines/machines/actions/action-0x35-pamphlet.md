# Action 0x35 (HE_PAMPHLET) smear campaign

Generated from [`data/actions/action-0x35-pamphlet.json`](../../data/actions/action-0x35-pamphlet.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x35 (decimal 53), HE_PAMPHLET: a pamphlet against the target at +0xbc. For 24 hours it walks the entity table (768 slots, at most 16 per dispatch, one dispatch per hour after the first) and lowers each living person's favor toward the target by an amount that grows with the owner's advantage in skill 4. When the 24 hours are over it ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x35-pamphlet)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 13 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x35 (HE_PAMPHLET) smear campaign](../../svg/actions/action-0x35-pamphlet.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 Spreading" as s1
    state "-1 Finished or cancelled" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: create [replica]
    s0 --> s2: create [!target_found]
    s0 --> s2: create [too_many]
    s0 --> s2: create [target_protected]
    s0 --> s1: create
    s1 --> s1: tick [replica || !cmd_done]
    s1 --> s2: tick [!target_found]
    s1 --> s2: tick [expired]
    s1 --> s1: tick [remaining ＞ 0]
    s1 --> s1: tick
    any_state --> s3: cancel
    s2 --> s4: tick
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | The request for this action was accepted and its create handler is about to run once. |  |
| 0 Spreading | `0` | normal | The pamphlet is going around town and reaches a group of people every hour. +0xc4 = current slot (random start), +0xc8 = step from ai_SlotSearchStepTable, +0xd0 = owner's skill 4. |  |
| -1 Finished or cancelled | `-1` | normal | The campaign has run its course or was refused. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The author of the pamphlet is gone or dead. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The campaign is over; the favor already lost is not given back. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `replica` | Being created | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_StartPamphlet:7` |
| 1 | Being created | create | `!target_found` | -1 Finished or cancelled | The person the pamphlet should attack no longer exists, so the campaign is cancelled at once. |  | `cm_SendSetHE` | `he_StartPamphlet:15` |
| 2 | Being created | create | `too_many` | -1 Finished or cancelled | Four pamphlet campaigns already exist besides this one (the count includes the new record, so at most four run at once). The new one is refused before it costs anything and its owner is told. |  | `cm_SendSetHE` `he_NotifyObjektMessage` | `he_StartPamphlet:26` |
| 3 | Being created | create | `target_protected` | -1 Finished or cancelled | The owner still pays 1 action point and crime 3 is recorded. | `blocked_msg = 1` | `gm_ModifyHealth` `gm_TryRecordCrime` `cm_SendSetHE` `he_NotifyAction0x35Blocked` | `he_StartPamphlet:67` |
| 4 | Being created | create |  | 0 Spreading | The pamphlets go out. The author loses 1 action point, the deed is recorded as a crime and the victim's side is told a campaign started. | `remaining = 768` | `gm_ModifyHealth` `gm_TryRecordCrime` `he_NotifyAction0x35Success` `cm_SendSetHE` | `he_StartPamphlet:73` |
| 5 | 0 Spreading | tick | `replica \|\| !cmd_done` | 0 Spreading | Either this peer only mirrors the action, or the last state change is still on its way through the network. Nothing happens. |  |  | `he_RunAction53:18` |
| 6 | 0 Spreading | tick | `!target_found` | -1 Finished or cancelled | The victim died or left during the campaign. The campaign ends. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction53:28` |
| 7 | 0 Spreading | tick | `expired` | -1 Finished or cancelled | The 24 hours are over. A last group of townspeople is reached and the campaign ends. | `remaining = max(remaining - 16, 0)` | `cm_RequestCopyEntityData` `gm_AddTime` `cm_SendSetHE` | `he_RunAction53:64` |
| 8 | 0 Spreading | tick | `remaining > 0` | 0 Spreading | The pamphlet reaches up to 16 more townspeople, who now like the victim less. For each person the favor delta = (int)(-gm_BlendWeights(owner skill, person skill 4) * 10 + 1) * mult, with mult = 2 when the owner holds special object 0x2c5. The loop stops after 16 slots; due_time = now + 1 hour is written, see notes. | `remaining = max(remaining - 16, 0)`<br>`batches++` | `gm_BlendWeights` `gm_GetEntitySkill` `cm_RequestCopyEntityData` `gm_AddTime` | `he_RunAction53:60` |
| 9 | 0 Spreading | tick |  | 0 Spreading | Everybody in town has been reached, but the 24 hours are not over. The campaign sleeps for 1 hour and checks again. |  | `gm_AddTime` | `he_RunAction53:60` |
| 10 | any state | cancel |  | -2 Owner invalid | The author of the pamphlet is gone or dead, so the campaign stops. Kind 0x35 is in the list of kinds also cancelled when the owner's health is <= 0. |  |  | `he_CancelInvalidBuildingAction:41` |
| 11 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction53:15` |
| 12 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction53:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartPamphlet | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches or is dead: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a replica and does not drive the action. |
| `cmd_done` | input | bool | 1 |  | cm_GetCommandStatus(pending_command_id) != 0, or no command pending. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xbc) != 0. |
| `too_many` | input | bool | 0 |  | More than 4 kind 0x35 records, the new one included, exist at creation. |
| `target_protected` | input | bool | 0 |  | gm_HasActiveSpecialObject(target, 0x15c) != 0 at creation. |
| `expired` | input | bool | 0 |  | gm_CompareGameTime(+0xac, gm_GameTime) != 1: the end time (creation + 24 hours) has passed. |
| `remaining` | internal | int | 768 | 0..768 | f_cc (+0xcc): entity slots still to visit, 0x300 at start. |
| `batches` | output | int | 0 |  | Dispatches that visited slots. |
| `blocked_msg` | output | bool | 0 |  | 1 after he_NotifyAction0x35Blocked. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction53` | C source | RELOC | GOLDTL `0x0054c500` | [`he_RunAction53.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction53.c) |
| `he_StartPamphlet` | C source | RELOC | GOLDTL `0x0054c240` | [`he_StartPamphlet.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartPamphlet.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Pamphlet: create decision (kind 0x35)](he-start-pamphlet.md): Create handler of the pamphlet (smear) action. It rejects a missing target, a fifth concurrent pamphlet and a protected target; otherwise it charges the actor, records the crime and arms the record. Kind 0x35 is HE_PAMPHLET (pamphlet) in he_ActionNames. Create step of the parent machine action-0x35-pamphlet.

## Notes

- The first dispatch comes 1 minute after creation. After each batch he_RunAction53:58-61 sets due_time = now + 1 hour while the end time has not passed, so about 25 * 16 = 400 of the 768 slots are reached before the 24 hours end. This reading is from the matched C (RELOC) and was not cross-checked in the binary.
- On a replica the create handler initialises nothing; the state stays 0 from he_CreateEventFromRequest and the handler returns at he_RunAction53:18 until cm_ExSetHE delivers -1.
