# Random turn event dispatcher

Generated from [`data/game-rules/entity-turn-event-dispatch.json`](../../data/game-rules/entity-turn-event-dispatch.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

Routes one random turn event (Zufallsereignis) for an entity to one of 69 handlers. rndv_AllocRandomEvents queues the events as action 0x42 packets and rndv_ExecEvent runs the handler when the action fires.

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
| 0 | Idle | send-random |  | Idle | At the start of a turn the game rolls how many random events (0 to maxExtra) hit this person and queues each as an action 0x42 with a random opcode below 0x45. | `sent = min(roll, max_extra)` | `gm_NextRandMod` `cm_SendCopyEntityData` | `rndv_AllocRandomEvents:7` |
| 1 | Returned | send-random |  | Returned | Same roll on a later turn: a new batch of random events is queued for the person. | `sent = min(roll, max_extra)` | `gm_NextRandMod` `cm_SendCopyEntityData` | `rndv_AllocRandomEvents:7` |
| 2 | Idle | dispatch |  | Check time, message and entity | A queued random event comes due and is examined. |  |  | `rndv_ExecEvent:1` |
| 3 | Returned | dispatch |  | Check time, message and entity | The next queued random event comes due and is examined. |  |  | `rndv_ExecEvent:1` |
| 4 | Check time, message and entity | automatic | `game_day < 8` | Returned | Grace period: no random events strike during the first 8 rounds (two years), so the event is silently dropped. | `ret = 0`<br>returns `0` |  | `rndv_ExecEvent:5` |
| 5 | Check time, message and entity | automatic | `msg_null` | Returned | Defensive check: a missing event record is reported as error -1. | `ret = -1`<br>returns `-1` |  | `rndv_ExecEvent:8` |
| 6 | Check time, message and entity | automatic | `!entity_found \|\| x1b1 > 0` | Returned | The person no longer exists or is exempt (still away for some rounds, byte +0x1b1 above 0), so the event is declined with code 0x400. | `ret = 0x400`<br>returns `0x400` |  | `rndv_ExecEvent:12` |
| 7 | Check time, message and entity | automatic | `op < 0x1c` | Run handler 0x00 to 0x1b | Event numbers 0x00 to 0x1b select a money or favor handler from the table. |  |  | `rndv_ExecEvent:15` |
| 8 | Check time, message and entity | automatic | `(op >= 0x1d && op <= 0x2c) \|\| op == 0x31 \|\| (op >= 0x36 && op <= 0x38)` | Run handler 0x1d to 0x2c, 0x31, 0x36 to 0x38 | Event numbers 0x1d to 0x2c, 0x31 and 0x36 to 0x38 select a worker, transport or building handler. |  |  | `rndv_ExecEvent:15` |
| 9 | Check time, message and entity | automatic | `op < 0x45` | Run handler 0x1c or 0x2d to 0x44 | The remaining valid event numbers, 0x1c and 0x2d to 0x44, select a staff, goods, skill or news handler. |  |  | `rndv_ExecEvent:15` |
| 10 | Check time, message and entity | automatic |  | Returned | An event number outside the table is rejected with error -2. | `ret = -2`<br>returns `-2` |  | `rndv_ExecEvent:18` |
| 11 | Run handler 0x00 to 0x1b | automatic |  | Returned | The handler reports whether the event took effect (0), the person was missing (1) or the event did not fit and was declined (0x400). | `ret = handler_ret` | `rndv_ExFunc[op]` | `rndv_ExecEvent:16` |
| 12 | Run handler 0x1d to 0x2c, 0x31, 0x36 to 0x38 | automatic |  | Returned | The handler reports whether the event took effect (0), the person was missing (1) or the event did not fit and was declined (0x400). | `ret = handler_ret` | `rndv_ExFunc[op]` | `rndv_ExecEvent:16` |
| 13 | Run handler 0x1c or 0x2d to 0x44 | automatic |  | Returned | The handler reports whether the event took effect (0), the person was missing (1) or the event did not fit and was declined (0x400). | `ret = handler_ret` | `rndv_ExFunc[op]` | `rndv_ExecEvent:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `send-random` | rndv_AllocRandomEvents() | Turn start: the game queues 0 to maxExtra random events for one person. |
| `dispatch` | rndv_ExecEvent() | An action 0x42 packet fires. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `game_day` | input | int | 8 | 0..64 | First dword of gm_GameTime, the round counter (gm_time_GetRealSeason takes it modulo 4, so one round is one season). Events are ignored while it is below 8, the first two years. |
| `msg_null` | input | bool | 0 |  | The message pointer is null. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(msg->who) returned a record. |
| `x1b1` | input | int | 0 | 0..255 | Entity byte +0x1b1: rounds the person is still away (in jail, kidnapped or held for ransom), 0 while present. Command 0x5B (cm_ExModifyStamina, cm_ExModifyStamina:10) adds to it, clamped to 0..255, and each round start takes one off. Any value above 0 blocks the event. |
| `op` | input | int | 46 | 0..80 | Event opcode msg->op, index into rndv_ExFunc. |
| `handler_ret` | input | int | 0 | 0 = applied, 1 = entity missing, 1024 = 0x400 declined | Value the handler returns. |
| `max_extra` | input | int | 2 | 0..8 | Argument maxExtra of rndv_AllocRandomEvents. |
| `roll` | input | int | 1 | 0..8 | Result of gm_NextRandMod(maxExtra + 1). |
| `sent` | output | int | 0 |  | Number of action 0x42 packets sent. |
| `ret` | output | int | 0 |  | Return value of rndv_ExecEvent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `rndv_ExecEvent` | C source | EXACT | GOLDTL `0x004bbbd0` | [`gm_zufall_ereignisse.c`](../../../../src/Develop/DieGildeAddOn/ai/gm_zufall_ereignisse.c) |
| `rndv_AllocRandomEvents` | C source | EXACT | GOLDTL `0x004bbc30` | [`gm_zufall_ereignisse.c`](../../../../src/Develop/DieGildeAddOn/ai/gm_zufall_ereignisse.c) |
| `gm_NextRandMod` | C source | EXACT | GOLDTL `0x004bbce0` | [`gm_zufall_ereignisse.c`](../../../../src/Develop/DieGildeAddOn/ai/gm_zufall_ereignisse.c) |
| `rndv_ExFunc` | native disassembly | UNKNOWN | GOLDTL `0x006811b8` | [`gm_zufall_ereignisse.c`](../../../../src/Develop/DieGildeAddOn/ai/gm_zufall_ereignisse.c) |

## Sub-machines

- [Random turn event handlers 0x00 to 0x1b](entity-turn-event-handlers-00-1b.md): Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).
- [Random turn event handlers 0x1c and 0x2d to 0x44](entity-turn-event-handlers-2d-44.md): Outcome of each random turn event handler in this range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).
- [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](entity-turn-event-handlers-1d-38.md): Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).

## Notes

- Handler table read from the GoldTL image at 0x006811b8 (69 pointers): 0x00 rndm_ExSteuerplus, 0x01 rndm_ExSpekulationplus, 0x02 rndm_ExBestechung, 0x03 rndm_ExGluecksspiel, 0x04 rndm_ExKirchenzehntPlus, 0x05 rndm_ExErbschaft, 0x06 gm_HandleEntityMsg06, 0x07 rndm_ExMallorca, 0x08 gm_HandleEntityMsg08, 0x09 gm_HandleDebitPercentMsg, 0x0a rndm_ExSchmuggel, 0x0b rndm_ExScherben, 0x0c rndm_ExSteuermin, 0x0d rndm_ExSpekulationmin, 0x0e rndm_ExTaschendieb, 0x0f rndm_ExKirchenzehntMin, 0x10 rndm_ExWohltat, 0x11 rndm_ExLieder, 0x12 gm_ApplyWealthPercentCredit, 0x13 gm_ApplyWealthPercentDebit, 0x14 rndm_ExLaendereien, 0x15 rndm_ExAnschlag, 0x16 rndm_ExBeinkleid, 0x17 rndm_ExUeberfall, 0x18 rndm_ExWaisenhaus, 0x19 rndm_ExGildenausstellung, 0x1a rndm_ExKleidung, 0x1b rndm_ExTomate, 0x1c rndm_ExGestank, 0x1d rndm_ExPersonalUnfall, 0x1e rndm_ExPersonalTod, 0x1f rndm_ExSpielerUnfall, 0x20 rndm_ExSpielerApMinus, 0x21 rndm_ExSpielerApPlus, 0x22 rndm_ExFernUnwetter, 0x23 rndm_ExFernBrichtZusammen, 0x24 rndm_ExFernBauern, 0x25 rndm_ExFernAchsenbruch, 0x26 rndm_ExUmlandRadbruch, 0x27 rndm_ExUmlandGuteWege, 0x28 rndm_ExUmlandDiebstahl, 0x29 rndm_ExFernVerfahren, 0x2a rndm_ExFernWinde, 0x2b rndm_ExPersonalVerlaesst, 0x2c rndm_ExPersonalGeschenk, 0x2d gm_HandleStaffRiot, 0x2e rndm_ExGeselleKommt, 0x2f rndm_ExMeisterTalentPlus, 0x30 rndm_ExMeisterTalentMinus, 0x31 rndm_ExKarrenPlus, 0x32 rndm_ExMilitaerzwecke, 0x33 rndm_ExGammel, 0x34 rndm_ExWarendiebstahl, 0x35 gm_HandleMsgReturnUnsupported, 0x36 gm_HandleLeisureBuildingStockEvent, 0x37 gm_HandleBuildingFireEvent, 0x38 rndm_TaschendiebGelungen, 0x39 rndm_TaschendiebMisslungen, 0x3a rndm_TalentPlus, 0x3b rndm_TalentMinus, 0x3c rndm_GesundheitPlus1, 0x3d rndm_GesundheitPlus2, 0x3e rndm_Krankheit1, 0x3f rndm_Krankheit2, 0x40 rndm_Gesundung1, 0x41 rndm_Gesundung2, 0x42 gm_HandleMsg42PostNews, 0x43 gm_HandleMsg43PostNews, 0x44 rndm_Kaesetoast.
- The code makes one indexed call. The three handler states exist only so that each opcode range links the machine that documents it.
- gm_NextRandMod is a linear congruential generator on gm_LocalPrngState: state = state * 0x41c64e6d + 0x3039, result = (high word % 0x7fff) % n, and 0 when n is 0.
- Entity byte +0x1b1 counts the rounds the person is still away (jail, kidnapped, held for ransom); the dispatcher only tests it for being above 0. Command 0x5B (cm_ExModifyStamina, cm_ExModifyStamina:10) adds to it, clamped to 0..255; each round start takes one off.
- gm_HandleMsg42PostNews: GOLD 0x004bb630, GOLDDE 0x004bb630, GOLDTL 0x004bba20 and GOLDDETL 0x004a9a90. The GOLDDETL table was not dumped.
