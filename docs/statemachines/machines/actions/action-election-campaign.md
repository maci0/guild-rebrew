# Stammtisch (regulars' table) campaign meeting, kind 42

Generated from [`data/actions/action-election-campaign.json`](../../data/actions/action-election-campaign.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Keeps a Stammtisch (regulars' table, the campaign meeting) session alive for the building named by +0xac. The phase is the int at +0xc0: 1 means a new session must be opened, 0 means a session is running. Each call waits for the pending network command, checks the building, its room object 0x12d and the owning dynasty, then sends the alliance command 'new ', 'exec' or the leave request 'cler' and reschedules itself. action_state is only tested for -1 and -2. Kind 0x2a is HE_STAMMTISCH (regulars' table) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-election-campaign)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 14 | `*(int*) (action + 0xc0)` |

Reviewed: a second reader compared every transition with the code.

![Stammtisch (regulars' table) campaign meeting, kind 42](../../svg/actions/action-election-campaign.svg)

```mermaid
stateDiagram-v2
    state "+0xc0 = 1 Open pending" as s0
    state "+0xc0 = 0 Session running" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [paused]
    s1 --> s1: tick [paused]
    s0 --> s0: tick [cmd_pending]
    s1 --> s1: tick [cmd_pending]
    s0 --> s0: tick [!building_found || !room_found]
    s1 --> s1: tick [!building_found || !room_found]
    s0 --> s1: tick [owner_valid]
    s1 --> s1: tick [owner_valid && deadline_open]
    s1 --> s1: tick [owner_valid && !deadline_open]
    s1 --> s0: tick [!owner_valid]
    s0 --> s0: tick [!owner_valid]
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| +0xc0 = 1 Open pending | `1` | initial | A new session must be opened. Set by he_StartElectionCampaign and after a clear. |  |
| +0xc0 = 0 Session running | `0` | normal | A session was opened with the 'new ' command. |  |
| -1 / -2 Cancelled | `-1` | normal | The campaign at the Stammtisch (regulars' table) was called off. action_state is -1 or -2. The next call frees the record. |  |
| Freed |  | final | No more campaign sessions are held through this action. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | +0xc0 = 1 Open pending | tick | `paused` | +0xc0 = 1 Open pending | The campaign table is not run by this peer, so it does not open a session. flags & 4: return. |  |  | `0x0054a231` |
| 1 | +0xc0 = 0 Session running | tick | `paused` | +0xc0 = 0 Session running | The session is run by another peer, so this one does nothing. flags & 4: return. |  |  | `0x0054a231` |
| 2 | +0xc0 = 1 Open pending | tick | `cmd_pending` | +0xc0 = 1 Open pending | Previous command not finished: return. |  | `cm_GetCommandStatus` | `0x0054a246` |
| 3 | +0xc0 = 0 Session running | tick | `cmd_pending` | +0xc0 = 0 Session running | Previous command not finished: return. |  | `cm_GetCommandStatus` | `0x0054a246` |
| 4 | +0xc0 = 1 Open pending | tick | `!building_found \|\| !room_found` | +0xc0 = 1 Open pending | Building (0x54a27c) or room 0x12d (0x54a2b7) missing: gm_AddTime(+0x52, 0, 5, 0) (5 minutes), cm_SendSetHE(-1, action), return. |  | `gm_ResolveEntityById` `gm_QueryEntities` `gm_AddTime` `cm_SendSetHE` | `0x0054a27c` |
| 5 | +0xc0 = 0 Session running | tick | `!building_found \|\| !room_found` | +0xc0 = 0 Session running | Same retry path as in phase 1. |  | `gm_ResolveEntityById` `gm_QueryEntities` `gm_AddTime` `cm_SendSetHE` | `0x0054a27c` |
| 6 | +0xc0 = 1 Open pending | tick | `owner_valid` | +0xc0 = 0 Session running | Sends gm_HandleAllianceCommand('new ', building, room, -1), decrements +0xc0, sets +0x52 to now + 1 hour and +0xb0 to now + 24 hours, then sets the deadline hour (+0xb4) to gm_RandomMod(4) + 0x13 and its minute (+0xb6) to 0, so the session runs until 19:00 to 22:00 of the next day, cm_SendSetHE(0, action). | `command = 1` | `gm_HandleAllianceCommand` `gm_AddTime` `gm_RandomMod` `cm_SendSetHE` | `0x0054a332` |
| 7 | +0xc0 = 0 Session running | tick | `owner_valid && deadline_open` | +0xc0 = 0 Session running | Deadline not reached: gm_AddTime(+0x52, 1, 0, 0) (1 hour), cm_SendSetHE(0, action). |  | `gm_GetElapsedMinutes` `gm_AddTime` `cm_SendSetHE` | `0x0054a3d3` |
| 8 | +0xc0 = 0 Session running | tick | `owner_valid && !deadline_open` | +0xc0 = 0 Session running | Sends gm_HandleAllianceCommand('exec', building, room, -1) and rearms +0x52 (now + 1 hour), +0xb0 (now + 24 hours), +0xb6 and +0xb4 as on open. | `command = 2` | `gm_HandleAllianceCommand` `gm_AddTime` `gm_RandomMod` `cm_SendSetHE` | `0x0054a3f4` |
| 9 | +0xc0 = 0 Session running | tick | `!owner_valid` | +0xc0 = 1 Open pending | No valid owner: logs "stammtisch clear HE", sends cm_RequestJoinLeaveElection({'cler', -1, building id}), increments +0xc0 and rearms the timers. | `command = 3` | `cm_SendLogAction` `cm_RequestJoinLeaveElection` `cm_SendTraceEnd` `gm_AddTime` `gm_RandomMod` `cm_SendSetHE` | `0x0054a4a4` |
| 10 | +0xc0 = 1 Open pending | tick | `!owner_valid` | +0xc0 = 1 Open pending | No valid owner and nothing to clear: only rearms the timers and calls cm_SendSetHE(0, action). |  | `gm_AddTime` `gm_RandomMod` `cm_SendSetHE` | `0x0054a4e5` |
| 11 | -1 / -2 Cancelled | tick |  | Freed | The cancelled campaign record is released on its next call. No leave request is sent on this path. |  | `he_FreeAction` | `0x0054a581` |
| 12 | +0xc0 = 1 Open pending | cancel |  | -1 / -2 Cancelled | External write of -1 or -2 to action_state. |  |  | `0x0054a220` |
| 13 | +0xc0 = 0 Session running | cancel |  | -1 / -2 Cancelled | External write of -1 or -2 to action_state. |  |  | `0x0054a220` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunElectionCampaign(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `paused` | input | bool | 0 |  | Mask 4 of flags (+0x78): the record is a copy on a peer that does not drive the action. The handler does nothing while it is set. |
| `cmd_pending` | input | bool | 0 |  | pending_command_id (+0x84) is not -1 and cm_GetCommandStatus returns 0. |
| `building_found` | input | bool | 1 |  | gm_ResolveEntityById found the building named by +0xac. |
| `room_found` | input | bool | 1 |  | gm_QueryEntities(building+0x5d, 2, 6, 0, 0x12d) found the room object. |
| `owner_valid` | input | bool | 1 |  | The building owner slot (+0x27) is not 0xffff, is not gm_CityEntity, has nonzero health byte (+8) and entity_type (+2) is not 0xf. |
| `deadline_open` | input | bool | 1 |  | gm_GetElapsedMinutes(&gm_GameTime, action+0xb0) > 0: the session deadline at +0xb0 lies in the future. Every writer sets it to now + 24 hours and then overwrites its hour (+0xb4) with gm_RandomMod(4) + 0x13 and its minute and second words (+0xb6) with 0, so the deadline is the next day at 19:00, 20:00, 21:00 or 22:00. gm_GetElapsedMinutes(start, end) returns end - start in minutes (EXACT, gm_GetElapsedMinutes.c), and the native call at 0x0054a3c7 passes gm_GameTime as start. |
| `command` | output | int | 0 | 0 = none, 1 = 'new ' 0x6e657720, 2 = 'exec' 0x65786563, 3 = 'cler' 0x636c6572 leave request | Last command sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunElectionCampaign` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0054a210` | [`he_RunElectionCampaign.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunElectionCampaign.c) |
| `he_StartElectionCampaign` | C source | RELOC | GOLDTL `0x00549b90` | [`he_StartElectionCampaign.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartElectionCampaign.c) |

## Notes

- Status of he_RunElectionCampaign is SIZE_MISMATCH in GOLD (0x00542340), GOLDTL (0x0054a210) and GOLDDETL (0x005306f0), all 897 bytes. The machine was read from the GOLDTL disassembly; the C body shows the same control flow.
- This function never writes action_state. The -1 and -2 values come from outside; the cancel event stands for that.
- With owner_valid the native code tests +0xc0 == 1 and treats every other value as the running phase. Only 0 and 1 are written by this function and he_StartElectionCampaign.
- he_StartElectionCampaign returns without initialising anything when flags & 4 is set (he_StartElectionCampaign.c:15). Otherwise it sets +0xc0 = 1 (line 24), +0x52 = now + 1 hour, +0xb0 = now + 24 hours and stores the cm_SendSetHE(0, action) command id in pending_command_id.
