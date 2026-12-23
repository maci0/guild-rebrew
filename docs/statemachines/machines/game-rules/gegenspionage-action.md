# Gegenspionage action

Generated from [`data/game-rules/gegenspionage-action.json`](../../data/game-rules/gegenspionage-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

Gegenspionage (counter espionage) costs 4 points and ends every spying action (type 0x18) aimed at the actor by setting its due time to now. Each exposed spy gets an action record of type 0x18.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gegenspionage-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Gegenspionage action](../../svg/game-rules/gegenspionage-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Modal dialog open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: start
    s1 --> s3: [!is_player && ap ＜ 4]
    s1 --> s3: [!is_player]
    s1 --> s2
    s2 --> s3: ok [blocker_ok]
    s2 --> s2: ok [!blocker_ok]
    s2 --> s3: cancel
    s2 --> s3: right-click
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Modal dialog open |  | normal | The player sees the confirmation form with text 0x1db7. |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | An office holder starts Gegenspionage (counter espionage) to uncover spies. |  |  | `gm_HandleGegenspionage.c:70` |
| 1 | NPC or player | automatic | `!is_player && ap < 4` | Returned | The AI person has fewer than the 4 action points needed. The AI person cannot afford the action. Code 0x20 reports that to the AI caller; the exact meaning of the bit was not established. | `ret = 0x20` |  | `gm_HandleGegenspionage.c:85` |
| 2 | NPC or player | automatic | `!is_player` | Returned | The AI person spends 4 points and every spying action against it is ended early. The result tells the AI whether a spy was found (0x12) or not (2). | `ap -= 4`<br>`ret = spy_found ? 0x12 : 2` | `cm_RequestModifyHealth` `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendSetHE` `cm_SendCopyEntityData` | `gm_HandleGegenspionage.c:94` |
| 3 | NPC or player | automatic |  | Modal dialog open | The human player is asked to confirm the counter espionage. |  | `d2_LoadForm` `io_AppendText` `d2_GetWindowListItem` | `gm_HandleGegenspionage.c:107` |
| 4 | Modal dialog open | ok | `blocker_ok` | Returned | The player confirms: 4 points are spent, spying actions against the player end, and a box lists each spy (text 0x1db9) or says none was found (text 0x1dba). | `ap -= 4`<br>`ret = 2` | `d2_CheckActionBlocker` `io_FormatTextBuffer` `cm_RequestModifyHealth` `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendSetHE` `cm_SendCopyEntityData` `d2_ShowModalMessageBox` | `gm_HandleGegenspionage.c:117` |
| 5 | Modal dialog open | ok | `!blocker_ok` | Modal dialog open | The player confirms with fewer than 4 action points: message 0x74 says so, nothing is spent and the form stays open. |  | `d2_CheckActionBlocker` `d2_ShowModalMessageBox` | `gm_HandleGegenspionage.c:118` |
| 6 | Modal dialog open | cancel |  | Returned | The player cancels. Nothing is spent. | `ret = 2` |  | `gm_HandleGegenspionage.c:147` |
| 7 | Modal dialog open | right-click |  | Returned | A right click closes the form like cancel. | `ret = 2` |  | `gm_HandleGegenspionage.c:151` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleGegenspionage(entity) | The privilege handler runs the action. |
| `ok` | OK button | The player confirms the dialog. |
| `cancel` | Cancel button | The player presses cancel. |
| `right-click` | right mouse button released | The game treats a right click as closing the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity kind byte +2 is 6 or 7 (human player). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, action points. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, 4) is nonzero: the player has the 4 action points. |
| `spy_found` | input | bool | 0 |  | Someone is spying on the actor: an action of type 0x18 has field +0xc4 equal to the actor's id. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleGegenspionage` | C source | RELOC | GOLDTL `0x005d71f0` | [`gm_HandleGegenspionage.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleGegenspionage.c) |

## Notes

- The player path always returns 2 (gm_HandleGegenspionage.c:156).
- The two paths end a spying action differently. The AI path sets both time fields +0x52 and +0xc8 of the action to the current game time and sends it with cm_SendSetHE(action +0x70, action) (gm_HandleGegenspionage.c:98-100); the player path sets only +0x52 and sends cm_SendSetHE(0, action) (lines 131-133).
