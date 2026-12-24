# Hauch des Verfalls (breath of decay) action

Generated from [`data/actions/action-hauch-des-verfalls.json`](../../data/actions/action-hauch-des-verfalls.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x89, Hauch des Verfalls (a Friedhof character curses a victim). The agent at +0xb4 is bound to the action (0), walks to the building at +0xac (1), on arrival a skill duel against the victim at +0xb0 decides whether the curse lands (2), the agent walks home (3) and on arrival a second roll decides whether the house is identified, then the result is reported (4). The function writes -1 itself; the next call releases the agent and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-hauch-des-verfalls)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 29 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Hauch des Verfalls (breath of decay) action](../../svg/actions/action-hauch-des-verfalls.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Bind agent" as s1
    state "1 Depart" as s2
    state "2 Walking to target" as s3
    state "3 Return" as s4
    state "4 Walking home" as s5
    state "-1 / -2 Ending" as s6
    state "Freed" as s7
    [*] --> s0
    s0 --> s7: start [duplicate]
    s0 --> s7: start [!duplicate && !agent_found]
    s0 --> s1: start [!duplicate && agent_found]
    s6 --> s7: tick
    s1 --> s7: tick [!agent_found]
    s2 --> s7: tick [!agent_found]
    s3 --> s7: tick [!agent_found]
    s4 --> s7: tick [!agent_found]
    s5 --> s7: tick [!agent_found]
    s1 --> s2: tick
    s2 --> s6: tick [!target_found]
    s2 --> s3: tick [target_found]
    s3 --> s3: tick [moving]
    s3 --> s4: tick [!moving && victim_found && curse_roll]
    s3 --> s4: tick [!moving && victim_found && !curse_roll]
    s3 --> s4: tick [!moving && !victim_found]
    s4 --> s6: tick [!has_home]
    s4 --> s5: tick [has_home]
    s5 --> s6: tick [!has_home]
    s5 --> s5: tick [has_home && moving]
    s5 --> s6: tick [has_home && !moving && !victim_found]
    s5 --> s6: tick [has_home && !moving && victim_found && success …]
    s5 --> s6: tick [has_home && !moving && victim_found && success …]
    s5 --> s6: tick [has_home && !moving && victim_found && !success]
    s1 --> s6: cancel
    s2 --> s6: cancel
    s3 --> s6: cancel
    s4 --> s6: cancel
    s5 --> s6: cancel
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. |  |
| 0 Bind agent | `0` | normal | The first call ties the agent to this action so it cannot take other work. |  |
| 1 Depart | `1` | normal | The agent is about to leave for the target building. |  |
| 2 Walking to target | `2` | normal | The agent is on the way to the target; on arrival the curse is attempted. |  |
| 3 Return | `3` | normal | The curse attempt is over and the agent is about to walk home. |  |
| 4 Walking home | `4` | normal | The agent walks home; on arrival the house learns the outcome. |  |
| -1 / -2 Ending | `-1` | normal | The curse is finished or was cancelled; the next call releases the agent and frees the record. |  |
| Freed |  | final | The curse is over and the agent is free again. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `duplicate` | Freed | Duplicate curse: text 0x40a2 as message 0x5fa to the house when the victim exists, cm_SendSetHE(-1), free. |  | `he_StartHandlungSearch` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` `he_FreeAction` | `he_StartHauchDesVerfalls.c:46` |
| 1 | Created | start | `!duplicate && !agent_found` | Freed | The agent does not exist, so the curse is never started. |  | `he_FreeAction` | `he_StartHauchDesVerfalls.c:51` |
| 2 | Created | start | `!duplicate && agent_found` | 0 Bind agent | The house orders the curse, pays for it with action points and has committed a crime. First call at now + 1 minute, the house entity loses +0xb8 action points, action_state = 0, crime type 0x1b is recorded against the house. | `success = 0` | `gm_AddTime` `gm_ModifyHealth` `gm_TryRecordCrime` | `he_StartHauchDesVerfalls.c:61` |
| 3 | -1 / -2 Ending | tick |  | Freed | Release the agent if it exists (he_AssignActionSlot(0, 0, agent, 0)), free. |  | `he_AssignActionSlot` `he_FreeAction` | `0x00578dc8` |
| 4 | 0 Bind agent | tick | `!agent_found` | Freed | The agent no longer exists, so the curse is dropped. |  | `he_FreeAction` | `0x00578a40` |
| 5 | 1 Depart | tick | `!agent_found` | Freed | The agent no longer exists, so the curse is dropped. |  | `he_FreeAction` | `0x00578a40` |
| 6 | 2 Walking to target | tick | `!agent_found` | Freed | The agent no longer exists, so the curse is dropped. |  | `he_FreeAction` | `0x00578a40` |
| 7 | 3 Return | tick | `!agent_found` | Freed | The agent no longer exists, so the curse is dropped. |  | `he_FreeAction` | `0x00578a40` |
| 8 | 4 Walking home | tick | `!agent_found` | Freed | The agent no longer exists, so the curse is dropped. |  | `he_FreeAction` | `0x00578a40` |
| 9 | 0 Bind agent | tick |  | 1 Depart | The agent takes on the curse and is no longer free for other work. he_AssignActionSlot(0, 0, agent, action); pending_command_id = -1; action_state++. |  | `he_AssignActionSlot` | `0x00578a73` |
| 10 | 1 Depart | tick | `!target_found` | -1 / -2 Ending | The building where the victim should be cursed is gone, so the agent does not leave. action_state = -1. |  | `gm_StartFilteredEntitySearch` | `0x00578a92` |
| 11 | 1 Depart | tick | `target_found` | 2 Walking to target | Walk to the target building (tag "HAUCH DES VERFALLS", flag 1); action_state++. |  | `ch_StartMovement` | `0x00578c75` |
| 12 | 2 Walking to target | tick | `moving` | 2 Walking to target | Still walking: +0x52 = now + 4 minutes. |  | `gm_AddTime` | `0x00578b10` |
| 13 | 2 Walking to target | tick | `!moving && victim_found && curse_roll` | 3 Return | The agent has reached the target and the curse lands on the victim, who is told. +0x52 = now + 1 hour; +0xbc = 1; gm_IncreaseEntityStat(victim, gm_RandomMod(3) + 2 * prototype byte 0x247 of the agent's home building + its condition / 50, 3); he_NotifyFriedhof12(victim); action_state++. | `success = 1` | `gm_AddTime` `gm_CalcSkillDuelScore` `gm_RandomFloat01` `gm_RandomMod` `gm_IncreaseEntityStat` `he_NotifyFriedhof12` | `0x00578c08` |
| 14 | 2 Walking to target | tick | `!moving && victim_found && !curse_roll` | 3 Return | The victim withstands the curse and is told about the attempt. +0x52 = now + 1 hour; he_NotifyFriedhof13(victim), +0xbc = 0, action_state++. | `success = 0` | `gm_AddTime` `gm_CalcSkillDuelScore` `gm_RandomFloat01` `he_NotifyFriedhof13` | `0x00578c28` |
| 15 | 2 Walking to target | tick | `!moving && !victim_found` | 3 Return | The agent has arrived but the victim record is gone, so no curse is attempted. +0x52 = now + 1 hour; the duel score is still computed but unused; action_state++ with +0xbc unchanged. |  | `gm_AddTime` `gm_CalcSkillDuelScore` | `0x00578c28` |
| 16 | 3 Return | tick | `!has_home` | -1 / -2 Ending | The agent has no home building to return to, so the action ends without a report. action_state = -1. |  |  | `0x00578c40` |
| 17 | 3 Return | tick | `has_home` | 4 Walking home | Walk to the home building (flag 0); action_state++. |  | `ch_StartMovement` | `0x00578c75` |
| 18 | 4 Walking home | tick | `!has_home` | -1 / -2 Ending | The agent lost its home building while walking back, so the action ends without a report. |  |  | `0x00578c9c` |
| 19 | 4 Walking home | tick | `has_home && moving` | 4 Walking home | Still walking: +0x52 = now + 4 minutes. |  | `gm_AddTime` | `0x00578ce1` |
| 20 | 4 Walking home | tick | `has_home && !moving && !victim_found` | -1 / -2 Ending | The victim no longer exists when the agent gets home, so the action ends without a report. |  | `gm_StartFilteredEntitySearch` | `0x00578dbc` |
| 21 | 4 Walking home | tick | `has_home && !moving && victim_found && success && escape_roll` | -1 / -2 Ending | The agent is home and the house learns that the curse worked, without the extra detail about the agent's role. he_NotifyHauchDesVerfalls(house slot, agent, victim, 0); action_state = -1. | `report = 1` | `gm_StartFilteredEntitySearch` `gm_GetEntitySkill` `gm_RandomFloat01` `he_NotifyHauchDesVerfalls` | `0x00578da5` |
| 22 | 4 Walking home | tick | `has_home && !moving && victim_found && success && !escape_roll` | -1 / -2 Ending | The agent is home and the house learns that the curse worked; the report also names the agent's role. he_NotifyHauchDesVerfalls(house slot, agent, victim, 1); action_state = -1. | `report = 2` | `gm_StartFilteredEntitySearch` `gm_GetEntitySkill` `gm_RandomFloat01` `he_NotifyHauchDesVerfalls` | `0x00578d8b` |
| 23 | 4 Walking home | tick | `has_home && !moving && victim_found && !success` | -1 / -2 Ending | The agent is home and the house learns that the curse failed. he_ShowFriedhofMessage(house slot, agent, victim); action_state = -1. | `report = 3` | `gm_StartFilteredEntitySearch` `he_ShowFriedhofMessage` | `0x00578dbc` |
| 24 | 0 Bind agent | cancel |  | -1 / -2 Ending | The curse is called off before the agent takes it on. Other code writes -1 or -2. |  |  | `0x00578a2f` |
| 25 | 1 Depart | cancel |  | -1 / -2 Ending | The curse is called off before the agent leaves. Other code writes -1 or -2. |  |  | `0x00578a2f` |
| 26 | 2 Walking to target | cancel |  | -1 / -2 Ending | The curse is called off while the agent walks to the target, so the victim is spared. Other code writes -1 or -2. |  |  | `0x00578a2f` |
| 27 | 3 Return | cancel |  | -1 / -2 Ending | The action is stopped after the attempt, before the agent turns home. Other code writes -1 or -2; a curse that landed stays. |  |  | `0x00578a2f` |
| 28 | 4 Walking home | cancel |  | -1 / -2 Ending | The action is stopped while the agent walks home, so the house gets no report. Other code writes -1 or -2. |  |  | `0x00578a2f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartHauchDesVerfalls(action) | Start handler of kind 0x89. |
| `tick` | he_RunHauchDesVerfalls(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | Start only: another kind 0x89 action of the same house targets the same victim. |
| `agent_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb4) finds the agent. |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) finds the target building. |
| `moving` | input | bool | 0 |  | Field +0x128 of the agent's character instance is nonzero. |
| `victim_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) finds the victim. |
| `has_home` | input | bool | 1 |  | The agent has a home building (+0x16c). |
| `curse_roll` | input | bool | 1 |  | gm_CalcSkillDuelScore(agent, victim, 2) + gm_RandomFloat01() > 1.0. |
| `escape_roll` | input | bool | 1 |  | (1.0 - gm_GetEntitySkill(agent, 1)) + gm_RandomFloat01() > 1.0. Selects the last argument of he_NotifyHauchDesVerfalls. |
| `success` | internal | bool | 0 |  | +0xbc: the curse landed. he_StartHauchDesVerfalls sets 0. |
| `report` | output | int | 0 | 0 = none, 1 = success report (text 0x40ad), 2 = success report with role detail (texts 0x40ad and 0x40ae), 3 = he_ShowFriedhofMessage (curse failed) | Final report. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHauchDesVerfalls` | C source | RELOC | GOLDTL `0x00578a10` | [`he_RunHauchDesVerfalls.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHauchDesVerfalls.c) |
| `he_StartHauchDesVerfalls` | C source | RELOC | GOLDTL `0x00578860` | [`he_StartHauchDesVerfalls.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHauchDesVerfalls.c) |
| `he_NotifyHauchDesVerfalls` | C source | RELOC | GOLDTL `0x005b3000` | [`he_NotifyHauchDesVerfalls.c`](../../../../src/Develop/DieGildeAddOn/game/he_NotifyHauchDesVerfalls.c) |

## Sub-machines

- [Hauch des Verfalls: create decision (kind 0x89)](he-start-hauch-des-verfalls.md): Create handler of the Hauch des Verfalls (breath of decay) action. A duplicate cast by the same house on the same target is cancelled and freed; a missing f_b4 entity frees the record; otherwise the house pays action points and the crime is recorded. Create step of the parent machine action-hauch-des-verfalls.

## Notes

- he_RunHauchDesVerfalls was SIZE_MISMATCH at the time in GOLDTL and GOLDDETL; all run transitions were read from the GOLDTL disassembly at 0x00578a10 (jump table at 0x00578df0, five cases). The C body in he_RunHauchDesVerfalls.c has the same control flow.
- he_NotifyHauchDesVerfalls posts text 0x40ad as message 0x5fa (sound str_NACHRICHTEN_FRIEDHOF_00) to the house; a nonzero last argument appends text 0x40ae with the agent role title.
- In state 2 a second lookup of the agent failing writes -1 (0x00578ac9); the machine covers this with the per-call agent check.
- he_StartHauchDesVerfalls returns without doing anything when bit 4 of flags is set.
- he_RunHauchDesVerfalls: GOLD 0x00570570, GOLDDE 0x005702e0, GOLDTL 0x00578a10 and GOLDDETL 0x0055e8e0.
