# Abbitte action

Generated from [`data/game-rules/abbitte-action.json`](../../data/game-rules/abbitte-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

Abbitte (apology) clears recorded Straftaten (crimes) against the actor for a chosen number of points. NPCs apply it at once from the request. The local player picks 1 to 9 on a slider in a modal dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/abbitte-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Abbitte action](../../svg/game-rules/abbitte-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Modal dialog open" as s2
    state "Dialog closing" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: start
    s1 --> s4: [!is_local && (amount ＜ 1 || amount ＞ 9 || amoun…]
    s1 --> s4: [!is_local]
    s1 --> s2
    s2 --> s3: ok [blocker_ok]
    s2 --> s3: cancel
    s2 --> s3: right-click
    s3 --> s4
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Modal dialog open |  | normal | The player sees the confirmation form. main_RunFrameLoop runs until d2_DialogCloseRequested is set. |  |
| Dialog closing |  | choice | The player closed the form. The result is passed on. |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | An office holder starts an Abbitte (apology). | `result = 0` |  | `gm_HandleAbbitte.c:26` |
| 1 | NPC or player | automatic | `!is_local && (amount < 1 \|\| amount > 9 \|\| amount > ap)` | Returned | The AI asked for fewer than 1, more than 9, or more action points than the person has. Nothing is spent and 0x60 is returned, but the only caller, gm_HandleAbbittePrivilege, discards the value and still reports the privilege as used (2 or 10). | `ret = 0x60` |  | `gm_HandleAbbitte.c:40` |
| 2 | NPC or player | automatic | `!is_local` | Returned | The AI person apologises: one active crime record (state 1) naming the person as target is removed per point spent, oldest slot first, and witnesses linked to a removed record are told it expired. | `ap -= amount`<br>`ret = 0` | `gs_ClearTargetStraftaten` `cm_RequestModifyHealth` | `gm_HandleAbbitte.c:43` |
| 3 | NPC or player | automatic |  | Modal dialog open | The player sees the Abbitte form (privillegien\abbitte) with a slider from 1 to 9 action points. |  | `d2_LoadForm` `d2_SetElementValue` | `gm_HandleAbbitte.c:48` |
| 4 | Modal dialog open | ok | `blocker_ok` | Dialog closing | The player confirms: the chosen points are spent, up to that many active crime records against the player are removed, and a message box (text 0x1deb) shows how many were removed. | `ap -= amount`<br>`result = 1` | `cm_RequestModifyHealth` `gs_ClearTargetStraftaten` `d2_ShowModalMessageBox` | `gm_HandleAbbitte.c:60` |
| 5 | Modal dialog open | cancel |  | Dialog closing | The player backs out with the cancel button. Nothing is spent. |  |  | `gm_HandleAbbitte.c:70` |
| 6 | Modal dialog open | right-click |  | Dialog closing | A right click closes the dialog like cancel. Nothing is spent. |  |  | `gm_HandleAbbitte.c:74` |
| 7 | Dialog closing | automatic |  | Returned | The form is removed and 1 (carried out) or 0 (cancelled) is returned. gm_HandleAbbittePrivilege ignores this value and returns 2 or 10 either way. | `ret = result` | `d2_DestroyForm` | `gm_HandleAbbitte.c:78` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleAbbitte(entity, request) | The Abbitte privilege handler runs the action. |
| `ok` | OK button | The player confirms the dialog. |
| `cancel` | Cancel button | The player presses cancel. |
| `right-click` | right mouse button released | The game treats a right click as closing the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local` | input | bool | 1 |  | Entity kind byte +2 equals 6 (local player). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, the action points the action spends. cm_RequestModifyHealth takes them off. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, cost) is nonzero: the player has enough action points and nothing blocks the action. |
| `result` | internal | int | 0 |  | Local result variable. |
| `ret` | output | int | 0 |  | Return value of gm_HandleAbbitte: 1 when the player carried out the apology, 0 otherwise, 0x60 for a rejected AI request. The caller gm_HandleAbbittePrivilege.c:25,37 discards it. |
| `amount` | input | int | 1 | 0..12 | Action points to spend: request field +4 for NPCs, slider value for the player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleAbbitte` | C source | RELOC | GOLDTL `0x005d8e30` | [`gm_HandleAbbitte.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleAbbitte.c) |

## Notes

- OK with a failing d2_CheckActionBlocker leaves the dialog open (gm_HandleAbbitte.c:62).
- gs_ClearTargetStraftaten (GoldTL 0x004f5e20, RELOC) removes at most `max` records: it walks the 512 crime records in slot order and sends cm_SendRemoveStraftat for each with target_id equal to the actor and state 1, so one point clears one Straftat. Characters of entity type 6 or 7 owned by someone else that hold an evidence link to a removed record get he_NotifyStraftatExpired (gs_ClearTargetStraftaten.c:41-67). It returns the count, which the player's message shows.
