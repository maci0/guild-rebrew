# Fire event (Brand) spread controller, kind 0x4e

Generated from [`data/actions/action-fire-event.json`](../../data/actions/action-fire-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Spreads a town fire over the building ids stored at +0xac (16 slots). State 0 plays the sound Brand_Beginn. State 1 picks the listed building nearest to the current one (+0xec). State 2 removes it from the list and queues a house fire action 0x4f for it, waits 10 minutes and returns to state 1. When no candidate is left, state 3 waits until no 0x4f action with this action's serial remains, plays Brand_Ende and frees the record. Kind 0x4e is HE_EVT_GROSS_BRAND (event: great fire) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-fire-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Fire event (Brand) spread controller, kind 0x4e](../../svg/actions/action-fire-event.svg)

```mermaid
stateDiagram-v2
    state "0 Fire starts" as s0
    state "1 Pick next building" as s1
    state "2 Ignite building" as s2
    state "3 Wait for fires to end" as s3
    state "-1 / -2 Cancelled" as s4
    state "Freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: tick
    s1 --> s2: tick
    s2 --> s1: tick [has_target]
    s2 --> s3: tick [!has_target]
    s3 --> s3: tick [fires_active]
    s3 --> s5: tick [!fires_active]
    s4 --> s5: tick
    any_state --> s4: cancel
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Fire starts | `0` | initial | The fire has just broken out; the next call plays the fire start sound. |  |
| 1 Pick next building | `1` | normal | The controller looks for the listed building closest to the one that burned last. |  |
| 2 Ignite building | `2` | normal | The chosen building is set on fire, or the spread ends when none was chosen. |  |
| 3 Wait for fires to end | `3` | normal | No building is left to ignite; the controller waits for the running house fires to burn out. |  |
| -1 / -2 Cancelled | `-1` | normal | The next call frees the record without the end sound. |  |
| Freed |  | final | The town fire is over or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Fire starts | tick |  | 1 Pick next building | d3snd_QueueSound(-8, 0, "Brand_Beginn", -1, 100); action_state++. | `sound = 1` | `d3snd_QueueSound` | `0x0056cb25` |
| 1 | 1 Pick next building | tick |  | 2 Ignite building | Scans the 16 ids, skipping -1 and the current building, and keeps the candidate with the smallest distance between the scene object positions (start value 1.0e8). Writes its id or -1 to +0xec (0x56cc28 / 0x56cc30), copies gm_GameTime to +0x52, action_state++ (0x56cc65). | `has_target = next_found` | `gm_StartFilteredEntitySearch` `d3_TransformPoint` | `0x0056cb4b` |
| 2 | 2 Ignite building | tick | `has_target` | 1 Pick next building | The fire jumps to the chosen building and spreads further 10 minutes later. If the building exists: every list slot equal to its id is set to -1 and a message with kind 0x4f, byte +0x36 = 2, +0x5c = 0x19, byte +0xb0 = 1 and +0xa4 = this action's serial is sent. Then +0x52 = now + 10 minutes and action_state = 1 (0x56cd91). | `fires_started += target_exists` | `gm_StartFilteredEntitySearch` `cm_SendCopyEntityData` `gm_AddTime` | `0x0056cc81` |
| 3 | 2 Ignite building | tick | `!has_target` | 3 Wait for fires to end | The fire finds no further building and stops spreading. +0xec is -1: action_state++. |  |  | `0x0056cda3` |
| 4 | 3 Wait for fires to end | tick | `fires_active` | 3 Wait for fires to end | Houses lit by this fire are still burning. The controller looks again in 10 minutes (+0x52 = now + 10 minutes). |  | `he_StartHandlungSearch` `he_fn_Handlung` `gm_AddTime` | `0x0056cdfe` |
| 5 | 3 Wait for fires to end | tick | `!fires_active` | Freed | d3snd_QueueSound(-8, 0, "Brand_Ende", -1, 100), he_FreeAction. | `sound = 2` | `he_StartHandlungSearch` `he_fn_Handlung` `d3snd_QueueSound` `he_FreeAction` | `0x0056cdd9` |
| 6 | -1 / -2 Cancelled | tick |  | Freed | The cancelled fire controller is released without playing the fire end sound. |  | `he_FreeAction` | `0x0056ce40` |
| 7 | any state | cancel |  | -1 / -2 Cancelled | Jump table entries for -2 and -1 both point to 0x56ce40. |  |  | `0x0056ce54` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunFireEvent(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `next_found` | input | bool | 1 |  | State 1: the current building (+0xec) still exists and another listed building was found. The nearest one becomes +0xec, otherwise +0xec = -1. |
| `target_exists` | input | bool | 1 |  | State 2: gm_StartFilteredEntitySearch(1, 1, +0xec) found the building. |
| `fires_active` | input | bool | 1 |  | State 3: an action of kind 0x4f whose field +0xf8 equals this action's serial exists. |
| `has_target` | internal | bool | 1 |  | +0xec != -1. |
| `fires_started` | output | int | 0 |  | Number of kind 0x4f actions queued. |
| `sound` | output | int | 0 | 0 = none, 1 = Brand_Beginn, 2 = Brand_Ende | Last sound queued. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunFireEvent` | native disassembly | NEAR_MATCHING | GOLDTL `0x0056caf0` | [`he_RunFireEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunFireEvent.c) |
| `he_StartFireEvent` | C source | RELOC | GOLDTL `0x0056c8f0` | [`he_StartFireEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartFireEvent.c) |

## Notes

- GOLDTL 0x0056caf0 and GOLDDETL 0x00552af0 are NEAR_MATCHING (892 bytes). GOLD 0x00564780 (STUB, 896 bytes) was disassembled: its 276 instructions equal the GOLDTL ones apart from addresses, and the 4 extra bytes are nop padding at 0x00564afc after the last instruction. The machine was read from the GOLDTL disassembly; the C body agrees with it.
- The dispatch is a 6-entry jump table at 0x56ce54 indexed by action_state + 2.
- In state 2, when the building named by +0xec no longer exists, no fire is queued and the id stays in the list, but state 1 then finds no current building and writes +0xec = -1, which ends the spread.
- he_StartFireEvent fills the list: slot 0 (+0xac) is the origin (random non-warehouse building with a scene object when +0xac was -1), further slots are buildings within the radius at +0xf0, and +0xec starts as the origin (he_StartFireEvent.c:43 and following). Because state 1 skips the current building, the origin itself is ignited only after the fire has moved on.
- Kind 0x4f is he_RunHausbrand (house fire), documented by another machine of this slice.
