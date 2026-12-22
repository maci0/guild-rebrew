# Alchemist laboratory event picker

Generated from [`data/actions/he-trigger-ahm-lab-event.json`](../../data/actions/he-trigger-ahm-lab-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Called from he_RunAhmAction0x98 for a building of category 0x1e (alchemist domicile). Marks which of four outcomes are possible, picks one starting at a random index, runs it and stores the chosen number in the calling action's +0xac field.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-trigger-ahm-lab-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 6 | `selected (local), stored in ((HE_ACTION_RECORD*) owner)->f_ac` |

Reviewed: a second reader compared every transition with the code.

![Alchemist laboratory event picker](../../svg/actions/he-trigger-ahm-lab-event.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Pick outcome" as s1
    state "1 Discovery" as s2
    state "2 Accident" as s3
    state "3 Stat gain" as s4
    state "4 Recipe slot value loss" as s5
    [*] --> s0
    s0 --> s0: trigger [!is_lab]
    s0 --> s1: trigger
    s1 --> s5: [roll == 4 && elig4]
    s1 --> s2: [(roll == 1 || roll == 4) && elig1]
    s1 --> s3: [roll != 3 && elig2]
    s1 --> s4
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No laboratory event has been rolled for this call of the alchemist action yet. |  |
| Pick outcome |  | choice | Tries roll, roll+1, ... modulo 5, skipping 0, for at most five tries. Outcome 3 is always possible. |  |
| 1 Discovery | `1` | final | The alchemist makes a discovery and one of his special laboratory objects is unlocked. +0x1c = 1 and +0x20 = 3..6 are set on one eligible object and he_NotifyAlchemistDiscovery tells a player owner. |  |
| 2 Accident | `2` | final | An accident in the laboratory damages the building. Its condition (+0x5c, in percent) falls by 4 to 10: 4 to 6 at prototype level 3, 6 to 8 at level 2, 8 to 10 otherwise. The sent byte (0xfc, 0xfa or 0xf8 minus 0..2) is a negative number that cm_ExChangeAttribute adds. he_NotifyDomizilAccident tells a player owner. |  |
| 3 Stat gain | `3` | final | The alchemist learns from his work and one of his stats improves. gm_IncreaseEntityStat(city, 1..3) is called and he_NotifyDomizilEvent tells a player owner. |  |
| 4 Recipe slot value loss | `4` | final | Lowers the value of one eligible recipe slot by 0.05 to 0.15 through ahm_RequestSetMatchingSlotValue and calls he_NotifyDomizilSkillGain. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | trigger | `!is_lab` | Idle | Not an alchemist building: return. |  |  | `he_TriggerAhmLabEvent.c:41` |
| 1 | Idle | trigger |  | Pick outcome | The building is an alchemist laboratory, so one random laboratory incident is rolled. |  | `gm_QueryEntities` `gm_RandomMod` | `he_TriggerAhmLabEvent.c:69` |
| 2 | Pick outcome | automatic | `roll == 4 && elig4` | 4 Recipe slot value loss | The roll landed on the recipe mishap and the alchemist has a recipe slot that can lose quality. | `selected = 4` | `gm_RandomMod` `gm_RandomFloat01` `ahm_RequestSetMatchingSlotValue` `he_NotifyDomizilSkillGain` | `he_TriggerAhmLabEvent.c:129` |
| 3 | Pick outcome | automatic | `(roll == 1 \|\| roll == 4) && elig1` | 1 Discovery | The roll (or the fallback after an impossible outcome) gives a discovery: one of the special laboratory objects is unlocked and the owner is told. | `selected = 1` | `gm_RandomMod` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_NotifyAlchemistDiscovery` | `he_TriggerAhmLabEvent.c:78` |
| 4 | Pick outcome | automatic | `roll != 3 && elig2` | 2 Accident | The laboratory is in good enough condition to be damaged, so the incident is an accident that damages the building. | `selected = 2` | `gm_RandomMod` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `he_NotifyDomizilAccident` | `he_TriggerAhmLabEvent.c:102` |
| 5 | Pick outcome | automatic |  | 3 Stat gain | Fallback that is always possible: the alchemist simply gains a stat point and gets a message. | `selected = 3` | `gm_RandomMod` `gm_IncreaseEntityStat` `he_NotifyDomizilEvent` | `he_TriggerAhmLabEvent.c:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `trigger` | he_TriggerAhmLabEvent() | The laboratory action asks for one random incident in this alchemist building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_lab` | input | bool | 1 |  | Building prototype category is 0x1e. |
| `roll` | input | int | 1 | 1..4 | gm_RandomMod(4) + 1, the first outcome tried. |
| `elig1` | input | bool | 1 |  | One of the objects 0x24b, 0x256, 0x266 exists in the building with field +0x1c equal to 0. |
| `elig2` | input | bool | 1 |  | Building condition_percent is above 10. |
| `elig4` | input | bool | 1 |  | mode is not 2 and one of the six recipe slots has an id and a value above 0.2. |
| `selected` | output | int | 0 | 0 = none, 1 = discovery, 2 = accident, 3 = stat gain, 4 = slot value loss | Outcome number written to owner->f_ac. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_TriggerAhmLabEvent` | C source | RELOC | GOLDTL `0x00576750` | [`he_TriggerAhmLabEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_TriggerAhmLabEvent.c) |

## Notes

- The guards fold the retry loop at lines 69 to 75: from roll 1 the order is 1, 2, 3; from 2 it is 2, 3; from 3 it is 3; from 4 it is 4, 1, 2, 3.
- Outcome 1 picks its object starting at a random index of three; outcome 4 picks its recipe slot starting at a random index of six.
- The caller he_RunAhmAction0x98 belongs to another part of this slice; this machine is not linked from it.
