# Random turn event dispatcher

Generated from [`data/game-rules/entity-turn-event-dispatch.json`](../../data/game-rules/entity-turn-event-dispatch.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

Routes one random turn event (Zufallsereignis) for an entity to one of 69 handlers. gm_SendRandomTurnEvents queues the events as action 0x42 packets and gm_DispatchEntityMessage runs the handler when the action fires.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-turn-event-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 14 | `msg->op` |

Reviewed: a second reader compared every transition with the code.

![Random turn event dispatcher](../../svg/game-rules/entity-turn-event-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Check time, message and entity" as s1
    state "Run handler 0x00 to 0x1b" as s2
    state "Run handler 0x1d to 0x2c, 0x31, 0x36 to 0x38" as s3
    state "Run handler 0x1c or 0x2d to 0x44" as s4
    state "Returned" as s5
    [*] --> s0
    s0 --> s0: send-random
    s5 --> s5: send-random
    s0 --> s1: dispatch
    s5 --> s1: dispatch
    s1 --> s5: [game_day ＜ 8]
    s1 --> s5: [msg_null]
    s1 --> s5: [!entity_found || x1b1 ＞ 0]
    s1 --> s2: [op ＜ 0x1c]
    s1 --> s3: [(op ≥ 0x1d && op ≤ 0x2c) || op == 0x31 || (op…]
    s1 --> s4: [op ＜ 0x45]
    s1 --> s5
    s2 --> s5
    s3 --> s5
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No random event is being processed for this entity. |  |
| Check time, message and entity |  | choice | Decides whether the event may happen at all: the game must be past its first 8 rounds and the person must exist and be present. |  |
| Run handler 0x00 to 0x1b |  | normal | Events about money and favor: the person gains or loses cash, is fined, or rises or falls in the esteem of others. | [Random turn event handlers 0x00 to 0x1b](entity-turn-event-handlers-00-1b.md) |
| Run handler 0x1d to 0x2c, 0x31, 0x36 to 0x38 |  | normal | Events about workers, transports and buildings: injuries, theft on the road, damage, fire or stock changes. | [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](entity-turn-event-handlers-1d-38.md) |
| Run handler 0x1c or 0x2d to 0x44 |  | normal | Events about staff, stored goods, skills and family: workers hurt or trained, goods lost, skills changed, sickness cured or plain news. | [Random turn event handlers 0x1c and 0x2d to 0x44](entity-turn-event-handlers-2d-44.md) |
| Returned |  | normal | The event was applied, declined or rejected and the result code went back to the action system. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | send-random |  | Idle | At the start of a turn the game rolls how many random events (0 to maxExtra) hit this person and queues each as an action 0x42 with a random opcode below 0x45. | `sent = min(roll, max_extra)` | `gm_NextRandMod` `cm_SendCopyEntityData` | `gm_SendRandomTurnEvents:7` |
| 1 | Returned | send-random |  | Returned | Same roll on a later turn: a new batch of random events is queued for the person. | `sent = min(roll, max_extra)` | `gm_NextRandMod` `cm_SendCopyEntityData` | `gm_SendRandomTurnEvents:7` |
| 2 | Idle | dispatch |  | Check time, message and entity | A queued random event comes due and is examined. |  |  | `gm_DispatchEntityMessage:1` |
| 3 | Returned | dispatch |  | Check time, message and entity | The next queued random event comes due and is examined. |  |  | `gm_DispatchEntityMessage:1` |
| 4 | Check time, message and entity | automatic | `game_day < 8` | Returned | Grace period: no random events strike during the first 8 rounds (two years), so the event is silently dropped. | `ret = 0`<br>returns `0` |  | `gm_DispatchEntityMessage:5` |
| 5 | Check time, message and entity | automatic | `msg_null` | Returned | Defensive check: a missing event record is reported as error -1. | `ret = -1`<br>returns `-1` |  | `gm_DispatchEntityMessage:8` |
| 6 | Check time, message and entity | automatic | `!entity_found \|\| x1b1 > 0` | Returned | The person no longer exists or is exempt (still away for some rounds, byte +0x1b1 above 0), so the event is declined with code 0x400. | `ret = 0x400`<br>returns `0x400` |  | `gm_DispatchEntityMessage:12` |
| 7 | Check time, message and entity | automatic | `op < 0x1c` | Run handler 0x00 to 0x1b | Event numbers 0x00 to 0x1b select a money or favor handler from the table. |  |  | `gm_DispatchEntityMessage:15` |
| 8 | Check time, message and entity | automatic | `(op >= 0x1d && op <= 0x2c) \|\| op == 0x31 \|\| (op >= 0x36 && op <= 0x38)` | Run handler 0x1d to 0x2c, 0x31, 0x36 to 0x38 | Event numbers 0x1d to 0x2c, 0x31 and 0x36 to 0x38 select a worker, transport or building handler. |  |  | `gm_DispatchEntityMessage:15` |
| 9 | Check time, message and entity | automatic | `op < 0x45` | Run handler 0x1c or 0x2d to 0x44 | The remaining valid event numbers, 0x1c and 0x2d to 0x44, select a staff, goods, skill or news handler. |  |  | `gm_DispatchEntityMessage:15` |
| 10 | Check time, message and entity | automatic |  | Returned | An event number outside the table is rejected with error -2. | `ret = -2`<br>returns `-2` |  | `gm_DispatchEntityMessage:18` |
| 11 | Run handler 0x00 to 0x1b | automatic |  | Returned | The handler reports whether the event took effect (0), the person was missing (1) or the event did not fit and was declined (0x400). | `ret = handler_ret` | `gm_EntityTurnEventHandlers[op]` | `gm_DispatchEntityMessage:16` |
| 12 | Run handler 0x1d to 0x2c, 0x31, 0x36 to 0x38 | automatic |  | Returned | The handler reports whether the event took effect (0), the person was missing (1) or the event did not fit and was declined (0x400). | `ret = handler_ret` | `gm_EntityTurnEventHandlers[op]` | `gm_DispatchEntityMessage:16` |
| 13 | Run handler 0x1c or 0x2d to 0x44 | automatic |  | Returned | The handler reports whether the event took effect (0), the person was missing (1) or the event did not fit and was declined (0x400). | `ret = handler_ret` | `gm_EntityTurnEventHandlers[op]` | `gm_DispatchEntityMessage:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `send-random` | gm_SendRandomTurnEvents() | Turn start: the game queues 0 to maxExtra random events for one person. |
| `dispatch` | gm_DispatchEntityMessage() | An action 0x42 packet fires. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `game_day` | input | int | 8 | 0..64 | First dword of gm_GameTime, the round counter (gm_GetSeason takes it modulo 4, so one round is one season). Events are ignored while it is below 8, the first two years. |
| `msg_null` | input | bool | 0 |  | The message pointer is null. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(msg->who) returned a record. |
| `x1b1` | input | int | 0 | 0..255 | Entity byte +0x1b1: rounds the person is still away (in jail, kidnapped or held for ransom), 0 while present. Command 0x5B (cm_ExModifyStamina, cm_ExModifyStamina:10) adds to it, clamped to 0..255, and each round start takes one off. Any value above 0 blocks the event. |
| `op` | input | int | 46 | 0..80 | Event opcode msg->op, index into gm_EntityTurnEventHandlers. |
| `handler_ret` | input | int | 0 | 0 = applied, 1 = entity missing, 1024 = 0x400 declined | Value the handler returns. |
| `max_extra` | input | int | 2 | 0..8 | Argument maxExtra of gm_SendRandomTurnEvents. |
| `roll` | input | int | 1 | 0..8 | Result of gm_NextRandMod(maxExtra + 1). |
| `sent` | output | int | 0 |  | Number of action 0x42 packets sent. |
| `ret` | output | int | 0 |  | Return value of gm_DispatchEntityMessage. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchEntityMessage` | C source | RELOC | GOLDTL `0x004bbbd0` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_SendRandomTurnEvents` | C source | RELOC | GOLDTL `0x004bbc30` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_NextRandMod` | C source | RELOC | GOLDTL `0x004bbce0` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_EntityTurnEventHandlers` | native disassembly | UNKNOWN | GOLDTL `0x006811b8` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |

## Sub-machines

- [Random turn event handlers 0x00 to 0x1b](entity-turn-event-handlers-00-1b.md): Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).
- [Random turn event handlers 0x1c and 0x2d to 0x44](entity-turn-event-handlers-2d-44.md): Outcome of each random turn event handler in this range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).
- [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](entity-turn-event-handlers-1d-38.md): Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).

## Notes

- Handler table read from the GoldTL image at 0x006811b8 (69 pointers): 0x00 gm_HandleMsg00DebitWealth, 0x01 gm_HandleMsg01DebitWealth, 0x02 gm_HandleMsg02PayOfficeHolder, 0x03 gm_HandleMsg03DebitWealth, 0x04 gm_HandleMsg04DebitWealth, 0x05 gm_ApplyEntityPercentDebit, 0x06 gm_HandleEntityMsg06, 0x07 gm_ApplyType16PercentDebit, 0x08 gm_HandleEntityMsg08, 0x09 gm_HandleDebitPercentMsg, 0x0a gm_HandleMsg0aGrantBonus, 0x0b gm_HandleMsg0bGrantBonus, 0x0c gm_HandleEntityMsg0c, 0x0d gm_HandleMsg0dGrantBonus, 0x0e gm_HandleMsg0eGrantBonus, 0x0f gm_ApplyEntityPercentCredit, 0x10 gm_ApplyOfficePercentCredit, 0x11 gm_HandleMsg11GrantBonus, 0x12 gm_ApplyWealthPercentCredit, 0x13 gm_ApplyWealthPercentDebit, 0x14 gm_HandleMsg14FineEntity, 0x15 gm_HandleMsg15BoostFavor, 0x16 gm_HandleMsg16BoostFavor, 0x17 gm_HandleEntityMsg17, 0x18 gm_HandleEntityMsg18, 0x19 gm_HandleMsg19GrantBonusAndFavor, 0x1a gm_HandleMsg1aDropFavor, 0x1b gm_HandleMsg1bDropFavor, 0x1c gm_HandleStenchFavorLoss, 0x1d gm_HandleDrainWorkerHealthMsg, 0x1e gm_HandleMsg1eDamageWorker, 0x1f gm_HandleMsg1fDrainHealth, 0x20 gm_HandleMsg20SpendActionPts, 0x21 gm_HandleMsg21ModifyHealth, 0x22 gm_SabotageHandlungItem, 0x23 gm_SabotageHandlungShipment, 0x24 gm_HandleMsg24PostHandlungNews, 0x25 gm_HandleMsg24FineWorkshop, 0x26 gm_HandleEntityMsg26, 0x27 gm_HandleMsg27PostTradeNews, 0x28 gm_HandleLocalTransportTheft, 0x29 gm_HandleLostLongDistanceTransport, 0x2a gm_PostRepairBuildingMessage, 0x2b gm_HandleMsg2aSendAction31, 0x2c gm_HandleMsg2cPostWorkerNews, 0x2d gm_HandleStaffRiot, 0x2e gm_HandleMsg2eSendAction4a, 0x2f gm_BoostRandomBuildingLevel, 0x30 gm_HandleMsg30DamageWorker, 0x31 gm_DamageRandomBuilding, 0x32 gm_HandleMsg32DeductGood, 0x33 gm_HandleMsg33DeductBuildingGood, 0x34 gm_NotifyEntityEventTarget, 0x35 gm_HandleMsgReturnUnsupported, 0x36 gm_HandleLeisureBuildingStockEvent, 0x37 gm_HandleBuildingFireEvent, 0x38 gm_HandleEntityMsg38, 0x39 gm_HandleMsg39DebitWealth, 0x3a gm_HandleMsg3aBoostSkill, 0x3b gm_HandleMsg3bReduceSkill, 0x3c gm_HandleMsgGrantPercentWealth, 0x3d gm_HandlePostSpouseSeasonMsg, 0x3e gm_HandleMsg3eGrantBonus, 0x3f gm_HandleMsg3fCheckState, 0x40 gm_HandleMsg40ConsumeSlotBit, 0x41 gm_HandleMsg41ClearSickness, 0x42 gm_HandleMsg42PostNews, 0x43 gm_HandleMsg43PostNews, 0x44 gm_HandleMsg44PostNews.
- The code makes one indexed call. The three handler states exist only so that each opcode range links the machine that documents it.
- gm_NextRandMod is a linear congruential generator on gm_LocalPrngState: state = state * 0x41c64e6d + 0x3039, result = (high word % 0x7fff) % n, and 0 when n is 0.
- Entity byte +0x1b1 counts the rounds the person is still away (jail, kidnapped, held for ransom); the dispatcher only tests it for being above 0. Command 0x5B (cm_ExModifyStamina, cm_ExModifyStamina:10) adds to it, clamped to 0..255; each round start takes one off.
- gm_HandleMsg42PostNews: GOLD 0x004bb630, GOLDDE 0x004bb630, GOLDTL 0x004bba20 and GOLDDETL 0x004a9a90. The GOLDDETL table was not dumped.
