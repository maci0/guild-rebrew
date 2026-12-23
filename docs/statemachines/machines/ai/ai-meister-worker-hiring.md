# Meister promotes and hires workers

Generated from [`data/ai/ai-meister-worker-hiring.json`](../../data/ai/ai-meister-worker-hiring.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md)

ai_ManageMeisterWorkers runs once at 07:00, 12:00 and 18:00 for each workshop master. It promotes (Befoerdern, action 0x32) employees of the workshop's worker role whose field +0x174 has reached 4, counts staff and open hiring actions, and posts a hiring action (kind 6) when the building has room, the budget covers the wage and a random test passes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-worker-hiring)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 7 | `meister->f_1b4 & 0x40` |

Reviewed: a second reader compared every transition with the code.

![Meister promotes and hires workers](../../svg/ai/ai-meister-worker-hiring.svg)

```mermaid
stateDiagram-v2
    state "Waiting for a staffing hour" as s0
    state "Checked this hour" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: visit [hour != 7 && hour != 0xc && hour != 0x12]
    s1 --> s1: visit [latched]
    s0 --> s1: visit [owner_human && !auto_manage]
    s0 --> s1: visit [staff ≥ capacity]
    s0 --> s1: visit [staff != 0 && (frozen || !can_pay || roll ＜ (0x…]
    s0 --> s1: visit [hiring_open]
    s0 --> s1: visit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a staffing hour |  | initial | Outside 07:00, 12:00 and 18:00 the latch is cleared and nothing happens. |  |
| Checked this hour |  | normal | The staffing check ran; further calls in the same hour do nothing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | visit | `hour != 7 && hour != 0xc && hour != 0x12` | Waiting for a staffing hour | Not a staffing hour: the latch is released for the next one. | `latched = 0`<br>`promoted = 0`<br>`hired = 0` |  | `ai_ManageMeisterWorkers.c:73` |
| 1 | Checked this hour | visit | `latched` | Checked this hour | Already handled in this hour. | `promoted = 0`<br>`hired = 0` |  | `ai_ManageMeisterWorkers.c:78` |
| 2 | Waiting for a staffing hour | visit | `owner_human && !auto_manage` | Checked this hour | A human owner who has not let the master manage the staff is left alone. | `latched = 1`<br>`promoted = 0`<br>`hired = 0` |  | `ai_ManageMeisterWorkers.c:82` |
| 3 | Waiting for a staffing hour | visit | `staff >= capacity` | Checked this hour | Experienced workers are promoted. The house is full, so nobody is hired. | `latched = 1`<br>`promoted = veterans`<br>`hired = 0` | `cm_SendCopyEntityData` | `ai_ManageMeisterWorkers.c:144` |
| 4 | Waiting for a staffing hour | visit | `staff != 0 && (frozen \|\| !can_pay \|\| roll < (0x12 - staff) * 2)` | Checked this hour | The workshop already has staff and the master holds back: the budget is frozen this round, the wage is not affordable, or the random test says skip. The fewer workers there are, the more often the master skips hiring on the random test. | `latched = 1`<br>`promoted = veterans`<br>`hired = 0` | `gm_GetHireWage` `gm_RandomMod` | `ai_ManageMeisterWorkers.c:150` |
| 5 | Waiting for a staffing hour | visit | `hiring_open` | Checked this hour | A hiring action is already open; no second one is posted. | `latched = 1`<br>`promoted = veterans`<br>`hired = 0` |  | `ai_ManageMeisterWorkers.c:161` |
| 6 | Waiting for a staffing hour | visit |  | Checked this hour | The master posts a job offer for one worker of the workshop's role and books the wage against its budget. | `latched = 1`<br>`promoted = veterans`<br>`hired = 1` | `gm_CheckEntityType` `cm_SendCopyEntityData` | `ai_ManageMeisterWorkers.c:164` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | ai_ManageMeisterWorkers(meister) | Called in every upkeep pass of the master. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 7 | 0..23 | Current game hour (0..23). |
| `latched` | internal | bool | 0 |  | f_1b4 bit 0x40: the check already ran in this hour. |
| `owner_human` | input | bool | 0 |  | The building's owner is a human player (kind 6 or 7). |
| `auto_manage` | input | bool | 0 |  | f_1b4 bit 2 of the master. For a human owner the master only hires when this bit is set (presumably the 'master manages staff' setting). |
| `veterans` | input | int | 0 | 0..8 | Employees of the worker role whose field +0x174 is 4 or more. They are due for promotion; the field's own meaning is not established. |
| `staff` | input | int | 2 | 0..20 | Employees plus workers already in an open hiring action. |
| `capacity` | input | int | 6 | 0..20 | Sum of the two capacity fields of the building type. |
| `hiring_open` | input | bool | 0 |  | An action of kind 6 for this building already exists. |
| `frozen` | input | bool | 0 |  | f_1c8 bit 8 of the master (set by the capacity upgrade and the stall purchase in the same round). |
| `can_pay` | input | bool | 1 |  | ai_spending_budget covers the wage from gm_GetHireWage. |
| `roll` | input | int | 40 | 0..71 | gm_RandomMod(0x48). |
| `promoted` | output | int | 0 |  | Promotion requests (action kind 0x32, Befoerdern) sent. |
| `hired` | output | bool | 0 |  | A hiring message (kind 6) was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_ManageMeisterWorkers` | C source | RELOC | GOLDTL `0x00487000` | [`ai_ManageMeisterWorkers.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ManageMeisterWorkers.c) |

## Notes

- GOLD 0x00487b30 is NEAR_MATCHING; GOLDTL 0x00487000 and GOLDDETL 0x00475fb0 are RELOC, so the C is the evidence for the TL clients.
- The random test 'roll < (0x12 - staff) * 2' returns early, so with few workers the master skips more often, not less. The transition doc states the test as coded; the direction looks inverted but is in the matched code.
- An empty workshop (staff == 0) skips the budget and random tests and hires at once.
