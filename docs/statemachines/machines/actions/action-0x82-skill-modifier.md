# Action 0x82 (timed skill modifier expiry)

Generated from [`data/actions/action-0x82-skill-modifier.json`](../../data/actions/action-0x82-skill-modifier.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x82. The create handler schedules the record +0xb8 hours ahead. On the first dispatch after that time the handler cancels the record, and the next dispatch frees it. The handlers themselves apply no modifier: while the record lives, gm_GetEntitySkill adds its two bonuses (+0xb0 to skill +0xac, +0xb4 to skill +0xad) to the owner's skills, so the record marks the duration of an item effect.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x82-skill-modifier)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 7 | `((HE_ACTION_RECORD*) u)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x82 (timed skill modifier expiry)](../../svg/actions/action-0x82-skill-modifier.svg)

```mermaid
stateDiagram-v2
    state "Not created" as s0
    state "0 Modifier running" as s1
    state "-1 Expired" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!replica]
    s0 --> s1: create
    any_state --> s3: cancel
    s1 --> s1: tick [replica]
    s1 --> s2: tick
    s2 --> s4: tick
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not created |  | initial | The action does not exist yet. A request for this kind has not been turned into a record. |  |
| 0 Modifier running | `0` | normal | Waits until due_time = creation time + the number of hours in +0xb8. |  |
| -1 Expired | `-1` | normal | The action has ended or was called off. It only waits for the next dispatch to be removed. |  |
| -2 Owner invalid | `-2` | normal | The framework called the action off because the character it belongs to no longer exists. It waits to be removed. |  |
| Freed |  | final | The action is over. Its record slot is cleared and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not created | create | `!replica` | 0 Modifier running | The modifier period starts. Its length in hours comes from the request (+0xb8) and is sent to all peers. |  | `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x82SkillModifier:3` |
| 1 | Not created | create |  | 0 Modifier running | This peer only mirrors the action and waits for the driving peer to set the period. |  |  | `he_StartAction0x82SkillModifier:3` |
| 2 | any state | cancel |  | -2 Owner invalid | The owning character no longer exists, so the framework calls the action off before the handler runs. Kind 0x82 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | 0 Modifier running | tick | `replica` | 0 Modifier running | This peer only mirrors the action. It waits for the driving peer to send the next state. |  |  | `he_HandleAction0x82SkillModifier:4` |
| 4 | 0 Modifier running | tick |  | -1 Expired | The modifier period is over, so the action is ended on all peers (cm_SendSetHE(-1)). The handler does not check the pending command. |  | `cm_SendSetHE` | `he_HandleAction0x82SkillModifier:7` |
| 5 | -1 Expired | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleAction0x82SkillModifier:11` |
| 6 | -2 Owner invalid | tick |  | Freed | The ended action is removed: its data is released and the slot is cleared. |  | `he_FreeAction` | `he_HandleAction0x82SkillModifier:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest() | The create handler runs once with action_state = 0. |
| `tick` | dispatch from he_RunDueActions() | One call of the dispatch handler after due_time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework finds the owner entity gone and writes action_state = -2 with due_time = now. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a copy of the record and does not drive it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartAction0x82SkillModifier` | C source | RELOC | GOLDTL `0x0055ab40` | [`he_StartAction0x82SkillModifier.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x82SkillModifier.c) |
| `he_HandleAction0x82SkillModifier` | C source | RELOC | GOLDTL `0x0055aba0` | [`he_HandleAction0x82SkillModifier.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleAction0x82SkillModifier.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- gm_GetEntitySkill (RELOC in all three clients) reads the live records: for every skill except index 1 it walks the kind 0x82 records of the character (he_StartHandlungSearch filter 2, owner slot +0x8) and adds +0xb0 when byte +0xac names the skill, else +0xb4 when byte +0xad names it; the sum is halved while special object 0x2c4 is active (gm_GetEntitySkill:17-27). The records come from item use callbacks: gm_ObjAdjustSkills (two records, skills 0 and 4 +1/6 and skills 3 and 2 -1/6, 24 hours each, gm_ObjAdjustSkills:5-24), gm_UseSkillModifier82Stats3And2, gm_UseSkillModifier82Stats0And4 and gm_UseSkillModifier82Stats3And5. The request fields +0x58, +0x59, +0x5c, +0x60 and +0x64 land at +0xac, +0xad, +0xb0, +0xb4 and +0xb8 of the record.
- Any state value other than -1 and -2 takes the expiry path, not only 0.
- Kind 0x82 is not in the dead-owner list of he_CancelInvalidBuildingAction, so -2 is only written when the owner slot no longer matches or has entity type 0xf.
