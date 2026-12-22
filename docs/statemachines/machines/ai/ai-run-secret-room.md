# Run: secret room actions

Generated from [`data/ai/ai-run-secret-room.json`](../../data/ai/ai-run-secret-room.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x41, the actions of the secret room (Geheimraum) in the Domizil. Field +0x10 of the first order selects one of four actions. All send action message 0x99 with a mode number; they differ in what the plotter pays (money, action points) and in how the place of the deed is found: the victim's current building, else its home, else a random building found by ai_FindEntityInFavorRange.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-secret-room)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Run: secret room actions](../../svg/ai/ai-run-secret-room.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Attack on a Domizil" as s1
    state "Assassin sent" as s2
    state "Evidence collector sent" as s3
    state "Spy killer" as s4
    state "Rejected" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s5: run [action ＞ 3]
    any_state --> s5: run [action != 3 && !victim_ok]
    any_state --> s1: run [action == 0]
    any_state --> s2: run [action == 1]
    any_state --> s3: run [action == 2]
    any_state --> s4: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Attack on a Domizil |  | normal | The plotter pays money and 16 action points and sends mode 4 against the victim. |  |
| Assassin sent |  | normal | The plotter pays only action points and sends mode 1: the hired man attacks the victim. |  |
| Evidence collector sent |  | normal | The plotter pays money and action points and sends mode 2: the hired man collects evidence against the victim. |  |
| Spy killer |  | normal | The plotter pays money and sends mode 3 with no victim; the place is a random building around the plotter. |  |
| Rejected |  | normal | Unknown action or the victim no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `action > 3` | Rejected | The order names no known secret room action. | `ret = 0`<br>`mode = -1`<br>`place = -1`<br>returns `0` |  | `ai_RunSecretRoom.c:22` |
| 1 | any state | run | `action != 3 && !victim_ok` | Rejected | The victim died or left before the plot could start. | `ret = 0`<br>`mode = -1`<br>`place = -1`<br>returns `0` |  | `ai_RunSecretRoomDomizilAttack.c:45` |
| 2 | any state | run | `action == 0` | Attack on a Domizil | The plotter orders an attack on the rival's residence. | `mode = 4`<br>`place = where`<br>`pays_money = 1`<br>`ap_cost = 1`<br>`ret = 0x41`<br>returns `0x41` | `cm_RequestTransferCurrencyNoKill` `gm_ModifyHealth` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `ai_RunSecretRoomDomizilAttack.c:48` |
| 3 | any state | run | `action == 1` | Assassin sent | The plotter sends an assassin after the victim. | `mode = 1`<br>`place = where`<br>`pays_money = 0`<br>`ap_cost = 1`<br>`ret = 0x41`<br>returns `0x41` | `gm_ModifyHealth` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `ai_RunSecretRoomMode1.c:48` |
| 4 | any state | run | `action == 2` | Evidence collector sent | The plotter has evidence collected against the victim. | `mode = 2`<br>`place = where`<br>`pays_money = 1`<br>`ap_cost = 1`<br>`ret = 0x41`<br>returns `0x41` | `cm_RequestTransferCurrencyNoKill` `gm_ModifyHealth` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `ai_RunSecretRoomMode2.c:48` |
| 5 | any state | run |  | Spy killer | The plotter hires a spy killer. | `mode = 3`<br>`place = 2`<br>`pays_money = 1`<br>`ap_cost = 0`<br>`ret = 0x41`<br>returns `0x41` | `cm_RequestTransferCurrencyNoKill` `ai_FindEntityInFavorRange` `cm_SendCopyEntityData` | `ai_RunSecretRoomSpyKiller.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunSecretRoom() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action` | input | int | 0 | 0 = 0 trigger Domizil attack, 1 = 1 attack the victim, 2 = 2 collect evidence, 3 = 3 spy killer | Field +0x10 of the first order. |
| `victim_ok` | input | bool | 1 |  | The victim named in field +0x0c exists (not needed for the spy killer). |
| `where` | input | int | 0 | 0 = 0 inside a building, 1 = 1 outdoors, has a home, 2 = 2 homeless | Where the victim is. |
| `mode` | output | int | -1 |  | Mode number written to the message (+0x68): 1 attack the victim, 2 collect evidence, 3 spy killer, 4 Domizil attack (the handler then starts action 0x9b). |
| `place` | output | int | -1 | 0 = victim's current building, 1 = victim's home, 2 = random building, -1 = none | Source of the building id in the message. |
| `pays_money` | output | bool | 0 |  | The plotter pays the amount in the second order. |
| `ap_cost` | output | int | 0 |  | 1 when action points are charged (16 for the Domizil attack, the order's amount otherwise). |
| `ret` | output | int | 0 |  | Executed method id: 0x41 when an order was sent, 0 when rejected. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunSecretRoom` | C source | RELOC | GOLDTL `0x0048e050` | [`ai_RunSecretRoom.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSecretRoom.c) |
| `ai_RunSecretRoomDomizilAttack` | C source | RELOC | GOLDTL `0x0048e0f0` | [`ai_RunSecretRoomDomizilAttack.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSecretRoomDomizilAttack.c) |
| `ai_RunSecretRoomMode1` | C source | RELOC | GOLDTL `0x0048e230` | [`ai_RunSecretRoomMode1.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSecretRoomMode1.c) |
| `ai_RunSecretRoomMode2` | C source | RELOC | GOLDTL `0x0048e360` | [`ai_RunSecretRoomMode2.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSecretRoomMode2.c) |
| `ai_RunSecretRoomSpyKiller` | C source | RELOC | GOLDTL `0x0048e4b0` | [`ai_RunSecretRoomSpyKiller.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSecretRoomSpyKiller.c) |

## Notes

- The four sub routines return 1; ai_RunSecretRoom converts that to 0x41.
- The meaning of the modes comes from the handler of action kind 0x99 (Assassin), documented in the actions slice.
- The random building search uses category mask 0x7b4c4a0 and favor range 0..100 (ai_RunSecretRoomDomizilAttack.c:72).
- The cast call to ai_FindEntityInFavorRange (ai_RunSecretRoomDomizilAttack.c:74) pushes the same seven dwords as the definition: at GOLDTL 0x0048e1f2..0x0048e202 the native pushes the victim record (esi, from gm_LookupEntityRecordById), kind 0, filterLo 0x7b4c4a0, filterHi 0, minimum 0.0, maximum 100.0 and &found. With minimum 0 and maximum 100 the favor test is off (ai_FindEntityInFavorRange.c checks favor only when minimum > 0 or maximum < 100), so the search returns a random building matching category mask 0x7b4c4a0.
