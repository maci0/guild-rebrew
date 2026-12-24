# Random disaster scheduler

Generated from [`data/game-rules/disaster-scheduler.json`](../../data/game-rules/disaster-scheduler.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

Once per round the host adds a random amount to a disaster meter. When the meter passes its threshold a city wide disaster action is started: Pest (plague, kind 0x59), Brand (fire, kind 0x4e) or a storm (kind 0x50). While that action runs the scheduler waits, then starts over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/disaster-scheduler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 16 | `gm_DisasterState[7]` |

Reviewed: a second reader compared every transition with the code.

![Random disaster scheduler](../../svg/game-rules/disaster-scheduler.svg)

```mermaid
stateDiagram-v2
    state "Not set up" as s0
    state "0 Meter charging" as s1
    state "Choose the disaster" as s2
    state "1 Pest (plague) running" as s3
    state "2 Brand (fire) running" as s4
    state "3 Storm running" as s5
    state "Disabled" as s6
    [*] --> s0
    s0 --> s1: init
    s1 --> s2: round [meter + gain ＞ threshold]
    s1 --> s1: round
    s2 --> s5: [last == 0 || last ≥ 4]
    s2 --> s3: [pick == 1]
    s2 --> s4: [pick == 2]
    s2 --> s5
    s3 --> s3: round [running]
    s3 --> s1: round
    s4 --> s4: round [running]
    s4 --> s1: round
    s5 --> s5: round [running]
    s5 --> s1: round
    s1 --> s6: disable
    s6 --> s1: enable
    s6 --> s6: round
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not set up | `[0] == -1` | initial | A new game: no disaster state exists yet. |  |
| 0 Meter charging | `0` | normal | No disaster is active. Each round the meter grows by a random step until it passes the threshold. |  |
| Choose the disaster |  | choice | The meter is full. The kind depends on the last disaster so the same kind rarely repeats. |  |
| 1 Pest (plague) running | `1` | normal | A plague action (kind 0x59) was sent for the city; the scheduler waits until it is gone. |  |
| 2 Brand (fire) running | `2` | normal | A fire action (kind 0x4e) was sent for the city; the scheduler waits until it is gone. |  |
| 3 Storm running | `3` | normal | A storm action (kind 0x50) was sent for the city; the scheduler waits until it is gone. |  |
| Disabled | `[0] == 0` | normal | Disasters are switched off; the round update returns at once. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not set up | init |  | 0 Meter charging | The state is created: base step 1.0, random part 0.5, and a threshold of 10 - 2.5 * (4 - gm_DifficultyLevel), so lower levels (which also give more starting money) get disasters more often. | `enabled = 1`<br>`meter = 0`<br>`last = 0`<br>`count = 0`<br>`threshold = 1000 - (4 - difficulty) * 250` | `cm_SendRandomEventState` | `gm_RunRoundUpdate:148` |
| 1 | 0 Meter charging | round | `meter + gain > threshold` | Choose the disaster | The meter passed the threshold, so a disaster starts this round. | `meter += gain`<br>`count++` |  | `0x004fb82a` |
| 2 | 0 Meter charging | round |  | 0 Meter charging | Not yet: the higher meter is broadcast (tag "set ") and nothing else happens. | `meter += gain` | `cm_SendRandomEventState` | `0x004fb80f` |
| 3 | Choose the disaster | automatic | `last == 0 \|\| last >= 4` | 3 Storm running | The first disaster of a game is always a storm. It starts within 0 to 3 hours and 0 or 30 minutes (7 more hours if it is 23:00 or later). | `last = 3` | `gm_AddTime` `cm_SendCopyEntityData` `cm_SendRandomEventState` | `0x004fb86a` |
| 4 | Choose the disaster | automatic | `pick == 1` | 1 Pest (plague) running | Plague is drawn: 2 of 16 after a plague, 7 of 16 otherwise. It starts 0 to 3 hours and 0 or 30 minutes later, or 7 to 10 hours later when it is before 7:00 or from 23:00, with a random strength parameter of 0, 3 or 6. | `last = 1` | `gm_AddTime` `cm_SendCopyEntityData` `cm_SendRandomEventState` | `0x004fb91d` |
| 5 | Choose the disaster | automatic | `pick == 2` | 2 Brand (fire) running | Fire is drawn: 7 of 16 after a plague, 2 of 16 after a fire, 7 of 16 after a storm. It starts 0 to 3 hours and 0 or 30 minutes later (7 more hours from 23:00); its field +0x9c is 1000. | `last = 2` | `gm_AddTime` `cm_SendCopyEntityData` `cm_SendRandomEventState` | `0x004fba39` |
| 6 | Choose the disaster | automatic |  | 3 Storm running | Storm is drawn: 7 of 16 after a plague or a fire, 2 of 16 after a storm. Its field +0x9c is 1000. | `last = 3` | `gm_AddTime` `cm_SendCopyEntityData` `cm_SendRandomEventState` | `0x004fbb3c` |
| 7 | 1 Pest (plague) running | round | `running` | 1 Pest (plague) running | The plague is still in the city; nothing new is scheduled. |  |  | `0x004fb7fa` |
| 8 | 1 Pest (plague) running | round |  | 0 Meter charging | The plague is over and the meter starts from zero. | `meter = 0` | `cm_SendRandomEventState` | `0x004fb80a` |
| 9 | 2 Brand (fire) running | round | `running` | 2 Brand (fire) running | The fire is still burning; nothing new is scheduled. |  |  | `0x004fb7fa` |
| 10 | 2 Brand (fire) running | round |  | 0 Meter charging | The fire is over and the meter starts from zero. | `meter = 0` | `cm_SendRandomEventState` | `0x004fb80a` |
| 11 | 3 Storm running | round | `running` | 3 Storm running | The storm still rages; nothing new is scheduled. |  |  | `0x004fb7fa` |
| 12 | 3 Storm running | round |  | 0 Meter charging | The storm is over and the meter starts from zero. | `meter = 0` | `cm_SendRandomEventState` | `0x004fb80a` |
| 13 | 0 Meter charging | disable |  | Disabled | Disasters are switched off on every machine. | `enabled = 0` |  | `gm_DispatchDisasterCommand:10` |
| 14 | Disabled | enable |  | 0 Meter charging | Disasters are switched on again; the meter keeps its old value. | `enabled = 1` |  | `gm_DispatchDisasterCommand:7` |
| 15 | Disabled | round |  | Disabled | The round update leaves a disabled scheduler alone. |  |  | `0x004fb7b4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | gm_InitDisasterState | First round update with an unset state (head -1); broadcast with tag "init". |
| `round` | gm_UpdateDisasterState | Round update on the host. |
| `disable` | gm_DisableDisasterState | Broadcast with tag "dsbl": disasters are switched off. |
| `enable` | gm_EnableDisasterState | Broadcast with tag "enbl": disasters are switched on again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | internal | int | -1 | -1..1 | State int [0]. -1 means never set up, 1 on, 0 off. |
| `meter` | internal | int | 0 | 0..100000 | State float [5], scaled by 100 here: the accumulated disaster pressure. |
| `threshold` | internal | int | 1000 | 0..1000 | State float [6], scaled by 100: 10.0 minus 2.5 per difficulty step below 4. |
| `gain` | input | int | 125 | 100..150 | This round: rand01 * [4] + [3], scaled by 100. With the init values 0.5 and 1.0 it is between 100 and 150. |
| `running` | input | bool | 0 |  | he_StartHandlungSearch(1, 0, kind) finds an action of the started disaster kind still active. |
| `pick` | input | int | 0 | 1..3 | Kind chosen from the 16 entry weight table: 1 plague, 2 fire, 3 storm. |
| `last` | internal | int | 0 | 0..4 | State int [8]: kind of the last disaster, 0 before the first. |
| `count` | output | int | 0 |  | State int [1]: number of disasters started. |
| `difficulty` | input | int | 2 | 0..4 | gm_DifficultyLevel. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateDisasterState` | native disassembly | RELOC | GOLDTL `0x004fb7a0` | [`gm_UpdateDisasterState.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateDisasterState.c) |
| `gm_InitDisasterState` | C source | RELOC | GOLDTL `0x004fb650` | [`gm_disaster_state.c`](../../../../src/Develop/DieGildeAddOn/game/gm_disaster_state.c) |
| `gm_EnableDisasterState` | C source | RELOC | GOLDTL `0x004fb6e0` | [`gm_disaster_state.c`](../../../../src/Develop/DieGildeAddOn/game/gm_disaster_state.c) |
| `gm_DisableDisasterState` | C source | RELOC | GOLDTL `0x004fb740` | [`gm_disaster_state.c`](../../../../src/Develop/DieGildeAddOn/game/gm_disaster_state.c) |
| `gm_DispatchDisasterCommand` | C source | RELOC | GOLDTL `0x004fbc90` | [`gm_disaster_state.c`](../../../../src/Develop/DieGildeAddOn/game/gm_disaster_state.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |

## Notes

- gm_UpdateDisasterState was SIZE_MISMATCH at the time in every edition. The GoldTL native code at 0x004fb7a0 (1253 bytes) was read in full and agrees with the C body on every branch used here.
- The state is nine ints at gm_DisasterState (GoldTL 0x0099f5a0): [0] enabled, [1] count, [2] time of last start, [3] base step, [4] random scale, [5] meter, [6] threshold, [7] phase, [8] last kind. It is never written directly on the host: every change goes out through cm_SendRandomEventState and comes back through gm_DispatchDisasterCommand, which copies 0x24 bytes for tags "init" and "set " and sets [0] for "enbl" and "dsbl".
- Weight table (index from gm_RandomMod(16)): entries 0 and 1 plague; 2 to 6 fire after a plague, else plague; 7 and 8 fire; 9 to 13 storm after a plague or fire, else fire; 14 and 15 storm.
- The kind names come from the action machines action-plague-event (0x59), action-fire-event (0x4e) and he-run-weather-storm (0x50) of the actions slice.
- Disabling while a disaster runs is possible; the diagram shows it from the charging state only. enable and disable have no caller in this file set.
- The meter and threshold are floats in the game; they are scaled by 100 in this model.
