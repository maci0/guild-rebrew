# Mercenary plunder action, kind 0x57

Generated from [`data/actions/action-0x57-soeldner-pluendern.json`](../../data/actions/action-0x57-soeldner-pluendern.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x57, HE_EVT_SOELDNER_PLUENDERN (mercenaries plunder) in he_ActionNames. The history word SOELDNER_PLUENDERN creates one record per living person, due between 10:00 and 13:00. Half of the records are dropped at creation. When a remaining record comes due, mercenaries take a quarter of every ware from the storage of one random building of that person, the owner of a player character is told the value lost, and the record is freed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x57-soeldner-pluendern)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 | `((HE_ACTION_RECORD*) e)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Mercenary plunder action, kind 0x57](../../svg/actions/action-0x57-soeldner-pluendern.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Waiting" as s1
    state "-2 Cancelled" as s2
    state "Record freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s3: create [keep_roll != 0]
    s0 --> s1: create
    any_state --> s2: cancel
    s2 --> s3: tick
    s1 --> s3: tick [buildings == 0 || !has_storage]
    s1 --> s3: tick [player_kind && value_lost != 0]
    s1 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The history command has asked for a plunder of this person and the record slot is filled, but the create handler has not run yet. |  |
| 0 Waiting | `0` | normal | The plunder is scheduled. Nothing happens until the due hour, between 10:00 and 13:00 depending on the person's slot. |  |
| -2 Cancelled | `-2` | normal | The framework has cancelled the plunder. The next run only frees the record. |  |
| Record freed |  | final | The plunder is over or was dropped. The record slot is empty and can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `keep_roll != 0` | Record freed | The coin toss spares this person: the record is freed before it is ever due. The due time is copied from +0x44 to +0x52 first. |  | `he_FreeAction` | `he_AllocSellObjekt.c:20` |
| 1 | Record allocated | create |  | 0 Waiting | The person will be plundered. The requested time at +0x44 becomes the due time at +0x52. |  |  | `he_AllocSellObjekt.c:19` |
| 2 | any state | cancel |  | -2 Cancelled | The framework cancels the plunder. The run handler tests for -2 before anything else. |  |  | `cm_RequestSellObjekt.c:49` |
| 3 | -2 Cancelled | tick |  | Record freed | A cancelled plunder is freed without taking any wares. |  | `he_FreeAction` | `cm_RequestSellObjekt.c:119` |
| 4 | 0 Waiting | tick | `buildings == 0 \|\| !has_storage` | Record freed | The person owns no building of the plundered kinds, or the picked building has no storage. Nothing is taken and no message is shown. |  | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `gm_GetBuildingTypeCategory` `gm_RandomMod` `gm_QueryEntities` `he_FreeAction` | `cm_RequestSellObjekt.c:53` |
| 5 | 0 Waiting | tick | `player_kind && value_lost != 0` | Record freed | Mercenaries take a quarter of every ware in the storage, at least one unit each, through sell commands with no buyer and no price. A player character's owner gets message 0x10b7 naming the building and the value lost. | `messages++` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `gm_GetBuildingTypeCategory` `gm_RandomMod` `gm_QueryEntities` `gm_NextEntityQueryMatch` `gm_GetMsgField` `cm_SendSellObjekt` `gm_GetSeasonPrice` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `cm_RequestSellObjekt.c:89` |
| 6 | 0 Waiting | tick |  | Record freed | Wares are taken in the same way, but the person is not a kind 6 character or the storage was empty, so no message is shown. |  | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `gm_GetBuildingTypeCategory` `gm_RandomMod` `gm_QueryEntities` `gm_NextEntityQueryMatch` `gm_GetMsgField` `cm_SendSellObjekt` `gm_GetSeasonPrice` `he_FreeAction` | `cm_RequestSellObjekt.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_AllocSellObjekt() | Create handler of kind 0x57, run when the record made by he_ScheduleSellObjektForPersons arrives. |
| `tick` | cm_RequestSellObjekt() | Run handler of kind 0x57, called by he_RunDueActions when the due time at +0x52 has passed. |
| `cancel` | action_state = -2 | The action framework marks the record cancelled, for example because its owner no longer exists. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `keep_roll` | input | int | 1 | 0..1 | gm_RandomMod(2) in the create handler. 0 keeps the record, any other value frees it at once, so only about half of the people are plundered. |
| `buildings` | input | int | 1 | 0..16 | Number of buildings of the person that qualify: workshops (gm_GetBuildingTypeCategory 1: classes 0x08, 0x0E, 0x12 smiths, 0x14 masons, 0x15 carpenters, 0x16 taverns, 0x1D, 0x1F, 0x20) or the long-distance trader's warehouse (prototype class 9, building types 0x1A..0x1C). At most 16 are collected; one of them is picked at random. |
| `has_storage` | input | bool | 1 |  | The picked building holds a storage object of prototype 0x2a, or else one of prototype 0x116. |
| `player_kind` | input | bool | 1 |  | The person's entity record has kind 6 (entity_state == 6), the kind given to a player character created on this machine. |
| `value_lost` | output | int | 0 |  | Sum of season price times taken amount over all wares removed, as computed for the message. 0 means nothing was taken and no message is shown. |
| `messages` | output | int | 0 |  | Number of message boxes (text 0x10b7, kind 0x5ec, quick jump to the building) shown to the owner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_RequestSellObjekt` | C source | RELOC | GOLDTL `0x00550de0` | [`cm_RequestSellObjekt.c`](../../../../src/Develop/DieGildeAddOn/command/command_c/cm_RequestSellObjekt.c) |
| `he_AllocSellObjekt` | C source | RELOC | GOLDTL `0x00550da0` | [`he_AllocSellObjekt.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocSellObjekt.c) |
| `he_ScheduleSellObjektForPersons` | C source | RELOC | GOLDTL `0x004b1740` | [`he_ScheduleSellObjektForPersons.c`](../../../../src/Develop/DieGildeAddOn/game/he_ScheduleSellObjektForPersons.c) |

## Notes

- The C name cm_RequestSellObjekt is misleading: the function is the run handler registered for kind 87 (0x57) in he_RegisterEventHandlers.c:223, and it removes wares through cm_SendSellObjekt with target -1 and price 0 (see cm-sell-objekt).
- Any action_state other than 0 and -2 makes the run handler return at once and keep the record (cm_RequestSellObjekt.c:50). No code path that sets such a state for kind 0x57 was found, so it is not modeled.
- value_lost is the season price sum used only for the message text; no money is moved.
- The building filter mixes gm_GetBuildingTypeCategory(type) == 1, the workshop group (classes 0x08, 0x0E, 0x12 smiths, 0x14 masons, 0x15 carpenters, 0x16 taverns, 0x1D, 0x1F, 0x20; spiel.c:3404), with the prototype's own class byte == 9, the long-distance trader's warehouse (building types 0x1A..0x1C).
- The run handler does not test the replica flag or pending_command_id. Whether every peer or only the driving peer runs it is decided by he_RunDueActions and was not checked here.
- GOLD 0x00548e00 and GOLDDETL 0x005371d0 are the same 560-byte run handler; the create handler is 61 bytes in GOLD and GOLDTL.
