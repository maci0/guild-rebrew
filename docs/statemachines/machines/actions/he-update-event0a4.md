# Zigeuner event 0xa4: random reward

Generated from [`data/actions/he-update-event0a4.json`](../../data/actions/he-update-event0a4.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Run handler of action kind 0xa4. The single call rolls gm_RandomFloat01 and routes to one of three reward functions for the owner, then frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-event0a4)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 6 |  |

Not yet reviewed by a second reader.

![Zigeuner event 0xa4: random reward](../../svg/actions/he-update-event0a4.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Reward pending" as s0
    state "-1 / -2 End requested" as s1
    state "Freed" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s2: step [!owner_ok]
    s0 --> s2: step [roll_pct ＞ 80]
    s0 --> s2: step [roll_pct ＞ 40]
    s0 --> s2: step
    s1 --> s2: step
    any_state --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Reward pending |  | initial | A Zigeuner reward for the owner is waiting to be paid out. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The reward was paid or dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reward pending | step | `!owner_ok` | Freed | The character who should get the reward no longer exists. Nothing is paid. |  | `he_FreeAction` | `he_UpdateEvent0a4.c:28` |
| 1 | Reward pending | step | `roll_pct > 80` | Freed | Best result, one chance in five: the owner gets a random item or gold. | `reward = 1` | `he_RewardRandomItemOrGold0a4` `he_FreeAction` | `he_UpdateEvent0a4.c:19` |
| 2 | Reward pending | step | `roll_pct > 40` | Freed | Middle result, two chances in five: the owner gets a small skill or favor bonus. | `reward = 2` | `he_GrantSmallSkillOrFavor0a4` `he_FreeAction` | `he_UpdateEvent0a4.c:22` |
| 3 | Reward pending | step |  | Freed | Common result, two chances in five: the owner gets gold scaled to his situation. | `reward = 3` | `he_GrantScaledGold0a4` `he_FreeAction` | `he_UpdateEvent0a4.c:25` |
| 4 | -1 / -2 End requested | step |  | Freed | The cancelled reward is dropped. |  | `he_FreeAction` | `he_UpdateEvent0a4.c:28` |
| 5 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateEvent0a4.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_ok` | input | bool | 1 |  | gm_LookupEntityRecordById finds the owner (+0x0c). |
| `roll_pct` | input | int | 50 | 0..99 | gm_RandomFloat01() times 100. |
| `reward` | output | int | 0 | 0 = none, 1 = item or gold, 2 = skill or favor, 3 = scaled gold | Reward route taken. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateEvent0a4` | C source | RELOC | GOLDTL `0x0057dba0` | [`he_UpdateEvent0a4.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateEvent0a4.c) |

## Notes

- action_state is only tested against -1 and -2; the handler never advances it.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0057dba0 as RELOC.
