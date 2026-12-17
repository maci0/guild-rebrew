# Lager erweitern (warehouse extension) action

Generated from [`data/actions/action-lager-erweitern.json`](../../data/actions/action-lager-erweitern.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs the Lager erweitern (extend warehouse) action. After one setup call it adds one capacity unit to the warehouse object every 15 minutes until the counter at +0xb0 runs out, then reports completion to the owning house and frees the record. Kind 0x13 is HE_LAGER_ERWEITERN (extend the warehouse) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-lager-erweitern)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 9 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Lager erweitern (warehouse extension) action](../../svg/actions/action-lager-erweitern.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Extending" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: tick
    s1 --> s1: tick [!due]
    s1 --> s3: tick [due && !lager_found]
    s1 --> s1: tick [due && lager_found && steps_left ＞ 1]
    s1 --> s3: tick [due && lager_found && steps_left ≤ 1 && buildi…]
    s1 --> s3: tick [due && lager_found && steps_left ≤ 1 && !build…]
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | First call only advances the state. |  |
| 1 Extending | `1` | normal | Waits for the time at +0x52, then adds one unit per interval. |  |
| -1 / -2 Cancelled | `-1` | normal | States 0xffffffff and 0xfffffffe are set from outside this function. The next call frees the record. |  |
| Freed |  | final | The warehouse extension is complete or was dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Start | tick |  | 1 Extending | The first scheduler call only arms the action; building work starts on the next call. |  |  | `he_RunLagerErweitern.c:39` |
| 1 | 1 Extending | tick | `!due` | 1 Extending | Next update time not reached. |  |  | `he_RunLagerErweitern.c:51` |
| 2 | 1 Extending | tick | `due && !lager_found` | Freed | Reports "he_RunLagerErweitern():Wrong LagerID..." and frees the action. |  | `gm_ResolveEntityById` `ReportClientMessage` `he_FreeAction` | `he_RunLagerErweitern.c:112` |
| 3 | 1 Extending | tick | `due && lager_found && steps_left > 1` | 1 Extending | The warehouse grows by one capacity unit and the extension continues. The next unit follows 15 minutes after the current game time: gm_AddTime(t, 0, 0xf, 0). | `steps_left--`<br>`units_added++` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `he_RunLagerErweitern.c:106` |
| 4 | 1 Extending | tick | `due && lager_found && steps_left <= 1 && building_found` | Freed | Last unit. Formats text 0x1bbb and shows a quickjump message box to the house's entity, then frees the action. | `steps_left--`<br>`units_added++`<br>`message_id = owner_flag ? 0x60b : 0x606` | `gm_ResolveEntityById` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_StartFilteredEntitySearch` `gm_FindBuildingOwner` `gm_FindBuildingPrimarySlot` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunLagerErweitern.c:66` |
| 5 | 1 Extending | tick | `due && lager_found && steps_left <= 1 && !building_found` | Freed | Last unit, building not found: frees the action without a message. | `steps_left--`<br>`units_added++` | `gm_ResolveEntityById` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_StartFilteredEntitySearch` `he_FreeAction` | `he_RunLagerErweitern.c:117` |
| 6 | -1 / -2 Cancelled | tick |  | Freed | A cancelled extension is dropped without a message and its record is released. |  | `he_FreeAction` | `he_RunLagerErweitern.c:46` |
| 7 | 0 Start | cancel |  | -1 / -2 Cancelled | External write of -1 or -2 to action_state (not in this file). |  |  | `he_RunLagerErweitern.c:44` |
| 8 | 1 Extending | cancel |  | -1 / -2 Cancelled | External write of -1 or -2 to action_state (not in this file). |  |  | `he_RunLagerErweitern.c:44` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunLagerErweitern(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `due` | input | bool | 0 |  | gm_CompareGameTime(action+0x52, gm_GameTime) < 0: the next update time has passed. |
| `lager_found` | input | bool | 1 |  | gm_ResolveEntityById found the warehouse object named by +0xac. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0x10) found the building. Only read when the counter reaches 0. |
| `owner_flag` | input | bool | 0 |  | The building owner exists and bit 0 of its +0x1b4 byte is set. Selects message 0x60b instead of 0x606 (see character-script-flag). |
| `steps_left` | internal | int | 3 | 0.. | f_b0 (+0xb0): remaining capacity units. The start value is set by the code that creates the action; 3 is a simulator default. |
| `message_id` | output | int | 0 | 0 = none, 1542 = 0x606, 1547 = 0x60b | Message type passed to he_MessageBoxQuickjump when the extension completes (the text is always 0x1bbb). |
| `units_added` | output | int | 0 |  | Number of +1 attribute changes sent for the warehouse object (field +0xe). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunLagerErweitern` | C source | RELOC | GOLDTL `0x0055ffe0` | [`he_RunLagerErweitern.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunLagerErweitern.c) |

## Notes

- The code that writes -1 or -2 into action_state is outside this function; the cancel event stands for it.
- GOLD 0x00557dc0 and GOLDDETL 0x005461b0 are the same function with status RELOC.
