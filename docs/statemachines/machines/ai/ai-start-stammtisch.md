# AI method 0x35 Stammtisch (pick)

Generated from [`data/ai/ai-start-stammtisch.json`](../../data/ai/ai-start-stammtisch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x35: the regulars' table (Stammtisch) in a tavern (building type 0x37 with object 0x12d). The entity is either seated at one of up to four sampled tables or not. Seated, it may leave ('leav') or stay ('noop') depending on the mean favor towards the other members. Not seated, it may join ('join') a table with a free seat.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-stammtisch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 19 | `membership in the four seat ids at object 0x12d +0x1c` |

Reviewed: a second reader compared every transition with the code.

![AI method 0x35 Stammtisch (pick)](../../svg/ai/ai-start-stammtisch.svg)

```mermaid
stateDiagram-v2
    state "Not seated" as s0
    state "Seated" as s1
    state "Preconditions" as s2
    state "Any table sampled?" as s3
    state "Seated∶ leave or stay?" as s4
    state "Not seated∶ join?" as s5
    state "Return" as s6
    [*] --> s0
    s0 --> s1: server-join [op == 0x6a6f696e]
    s1 --> s0: server-leave [op == 0x6c656176]
    s0 --> s2: start
    s1 --> s2: start
    s2 --> s6: [flag_25 || busy != 0 || pending != 0]
    s2 --> s3
    s3 --> s6: [tables == 0 && rnd_pct ＞ 33]
    s3 --> s6: [tables == 0]
    s3 --> s4: [seated]
    s3 --> s5
    s4 --> s6: [others == 0 && rnd4 == 0]
    s4 --> s6: [others == 0 || favor_pct ≤ 66]
    s4 --> s6: [rnd_pct + 17 ＜ favor_pct]
    s4 --> s6
    s5 --> s6: [!free_table]
    s5 --> s6: [rnd_pct ＞ 75]
    s5 --> s6
    s6 --> s1: [seated]
    s6 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not seated |  | initial | No sampled table lists the entity id. |  |
| Seated |  | normal | A sampled table lists the entity id in one of its four seats. |  |
| Preconditions |  | choice | Flag 0x2000000 at +0x1c8 (meaning not established) and nested calls keep the actor away from the regulars' table. |  |
| Any table sampled? |  | choice | Walks the 0x100 building records from a random index with a step from ai_SmallCellSearchSteps until four tables are found. |  |
| Seated: leave or stay? |  | choice | A seated actor judges the company by the mean favor it has for the other members. |  |
| Not seated: join? |  | choice | An actor without a seat joins a table with a free seat one time in four. |  |
| Return |  | choice | The callback returns. Membership itself is unchanged by the evaluation. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not seated | server-join | `op == 0x6a6f696e` | Seated | The character now has a seat at the regulars' table. The model applies the selected 'join' request at once. | `seated = 1`<br>`op = 0` |  | `ai_StartStammtisch.c:150` |
| 1 | Seated | server-leave | `op == 0x6c656176` | Not seated | The character has given up its seat at the regulars' table. The model applies the selected 'leav' request at once. | `seated = 0`<br>`op = 0` |  | `ai_StartStammtisch.c:115` |
| 2 | Not seated | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`op = 0` | `gm_RandomMod` | `ai_StartStammtisch.c:37` |
| 3 | Seated | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`op = 0` | `gm_RandomMod` | `ai_StartStammtisch.c:37` |
| 4 | Preconditions | automatic | `flag_25 \|\| busy != 0 \|\| pending != 0` | Return | The actor is barred or the call is nested, so nothing is offered. | returns `0` |  | `ai_StartStammtisch.c:58` |
| 5 | Preconditions | automatic |  | Any table sampled? | The actor may think about the Stammtisch and samples up to four taverns. |  | `gm_QueryEntities` | `ai_StartStammtisch.c:70` |
| 6 | Any table sampled? | automatic | `tables == 0 && rnd_pct > 33` | Return | No table: 'noop' with probability about 0.67. | `op = 0x6e6f6f70`<br>`ret = 0x35`<br>returns `0x35` | `gm_RandomFloat01` | `ai_StartStammtisch.c:157` |
| 7 | Any table sampled? | automatic | `tables == 0` | Return | No tavern with a table was found and the roll for doing nothing failed. | returns `0` |  | `ai_StartStammtisch.c:87` |
| 8 | Any table sampled? | automatic | `seated` | Seated: leave or stay? | The actor sits at one of the sampled tables. |  |  | `ai_StartStammtisch.c:100` |
| 9 | Any table sampled? | automatic |  | Not seated: join? | This test is passed and the evaluation moves on to the next question. |  | `gm_RandomMod` | `ai_StartStammtisch.c:133` |
| 10 | Seated: leave or stay? | automatic | `others == 0 && rnd4 == 0` | Return | Alone at the table: leave with chance 1 in 4. | `op = 0x6c656176`<br>`ret = 0x35`<br>returns `0x35` | `gm_LookupEntityRecordById` `gm_CalcEntityFavor` `gm_RandomMod` | `ai_StartStammtisch.c:113` |
| 11 | Seated: leave or stay? | automatic | `others == 0 \|\| favor_pct <= 66` | Return | Mean favor at most 0.666 (or the division result for an empty table): no action. | returns `0` |  | `ai_StartStammtisch.c:131` |
| 12 | Seated: leave or stay? | automatic | `rnd_pct + 17 < favor_pct` | Return | 'leav' when random + 0.166667 < mean favor. | `op = 0x6c656176`<br>`ret = 0x35`<br>returns `0x35` | `gm_RandomFloat01` | `ai_StartStammtisch.c:121` |
| 13 | Seated: leave or stay? | automatic |  | Return | The roll keeps the actor at the table. A 'noop' request is returned so the method still counts as chosen. | `op = 0x6e6f6f70`<br>`ret = 0x35`<br>returns `0x35` |  | `ai_StartStammtisch.c:126` |
| 14 | Not seated: join? | automatic | `!free_table` | Return | No sampled table has a free seat. | returns `0` |  | `ai_StartStammtisch.c:145` |
| 15 | Not seated: join? | automatic | `rnd_pct > 75` | Return | The character will take a free seat at the regulars' table. out = {type 4, tavern id, 'join'}, out2 = {type 0x12, tavern owner entity id, 0}. | `op = 0x6a6f696e`<br>`ret = 0x35`<br>returns `0x35` | `gm_RandomFloat01` | `ai_StartStammtisch.c:148` |
| 16 | Not seated: join? | automatic |  | Return | The roll failed. A 'noop' request is returned. | `op = 0x6e6f6f70`<br>`ret = 0x35`<br>returns `0x35` |  | `ai_StartStammtisch.c:157` |
| 17 | Return | automatic | `seated` | Seated | The actor is still a member of a table. |  |  | `ai_StartStammtisch.c:160` |
| 18 | Return | automatic |  | Not seated | The actor is not a member of any sampled table. |  |  | `ai_StartStammtisch.c:160` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartStammtisch() | ai_SelectEntityMethod calls the pick callback. |
| `server-join` | Join applied | The run callback and the server put the entity id into a seat. Outside this function. |
| `server-leave` | Leave applied | The server clears the seat. Outside this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag_25` | input | bool | 0 |  | Bit 0x2000000 of entity+0x1c8. |
| `busy` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `pending` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `tables` | input | int | 1 | 0..4 | Number of foreign taverns with a table object found in the stepped scan (at most 4). |
| `free_table` | input | bool | 1 |  | One of the sampled tables has a seat id of -1. |
| `others` | input | int | 2 | 0..3 | Seated: number of other members that resolve. |
| `favor_pct` | input | int | 50 |  | Seated: mean favor towards the other members as a percentage (sum / (others * 100) * 100). |
| `rnd_pct` | input | int | 50 | 0..99 | gm_RandomFloat01() * 100. |
| `rnd4` | input | int | 1 | 0..3 | gm_RandomMod(4). |
| `seated` | internal | bool | 0 |  | The entity id is one of the seat ids of a sampled table. |
| `op` | output | int | 0 | 1785686382 = 'join' 0x6a6f696e, 1818583414 = 'leav' 0x6c656176, 1852796784 = 'noop' 0x6e6f6f70 | Operation code written to out+8. |
| `ret` | output | int | 0 |  | Return value of ai_StartStammtisch: 0x35 or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartStammtisch` | C source | RELOC | GOLDTL `0x0049f290` | [`ai_StartStammtisch.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartStammtisch.c) |

## Notes

- The code leaves a table when the mean favor is high (line 119..124) and does nothing when it is 0.666 or lower. This is the comparison as written in the matched code.
- With others == 0 and no leave roll, line 118 divides by zero in float; the result is not greater than 0.666, so the function returns 0.
- Seat membership is only visible for the up to four tables sampled in this call. The seat arrays are written by code outside this slice part; the two server events model that effect.
- Percent inputs approximate the float comparisons 0.33, 0.666, 0.166667 and 0.75.
