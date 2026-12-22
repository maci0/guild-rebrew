# Action 0x79: periodic player ranking broadcast

Generated from [`data/actions/action-0x79-leaderboard.json`](../../data/actions/action-0x79-leaderboard.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

World event of kind 0x79 that repeatedly ranks the players (gm_RankPlayers) and broadcasts the ranking with wealth (Vermoegen) and victory points (Gewinnpunkte) through nt_SendBroadcast. It broadcasts on each step during the day and pauses over night.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x79-leaderboard)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 4 | `*(int*) (o + 0x70)` |

Reviewed: a second reader compared every transition with the code.

![Action 0x79: periodic player ranking broadcast](../../svg/actions/action-0x79-leaderboard.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 Broadcasting" as s1
    state "1 Done for today" as s2
    [*] --> s0
    s0 --> s1: create
    s1 --> s2: tick [late]
    s1 --> s1: tick
    s2 --> s1: tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | The record was just claimed for kind 0x79. |  |
| 0 Broadcasting | `0` | normal | Day phase: each step sends the current ranking of up to 8 players. |  |
| 1 Done for today | `1` | normal | The last broadcast of the day went out. The next step only schedules tomorrow's first one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create |  | 0 Broadcasting | The ranking event starts: the due time is today at 7:00 (hour field +0x56 set to 7, minute 0), so it runs at once when created later in the day. |  |  | `he_InitAction0x79Report.c:8` |
| 1 | 0 Broadcasting | tick | `late` | 1 Done for today | The ranking is sent: one header with the five column captions, the town name and the labels Vermoegen and Gewinnpunkte, then one row per ranked player with name, wealth, points and four status texts. The next due time falls at or after 21, so this was the last one today. | `broadcasts++` | `gm_RankPlayers` `nt_SendBroadcast` `gm_AmountToUnits` `gm_AddTime` | `he_BroadcastLeaderboard.c:99` |
| 2 | 0 Broadcasting | tick |  | 0 Broadcasting | The ranking is sent as above and the next broadcast is due one hour after the current game time. | `broadcasts++` | `gm_RankPlayers` `nt_SendBroadcast` `gm_AmountToUnits` `gm_AddTime` | `he_BroadcastLeaderboard.c:51` |
| 3 | 1 Done for today | tick |  | 0 Broadcasting | Night pause: the due time moves 24 hours ahead with the hour field +0x56 back at 7, so broadcasting resumes the next morning. |  | `gm_AddTime` | `he_BroadcastLeaderboard.c:45` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_InitAction0x79Report() | Create handler, called once from he_CreateEventFromRequest. |
| `tick` | he_BroadcastLeaderboard() | Run handler, called by he_RunDueActions when the due time has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `late` | input | bool | 0 |  | After the due time is set to the current game time plus one hour, its hour field at +0x56 is 21 or more. |
| `broadcasts` | output | int | 0 | 0.. | Number of ranking broadcasts sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_BroadcastLeaderboard` | C source | RELOC | GOLDTL `0x00559200` | [`he_BroadcastLeaderboard.c`](../../../../src/Develop/DieGildeAddOn/game/he_BroadcastLeaderboard.c) |
| `he_InitAction0x79Report` | C source | RELOC | GOLDTL `0x005591c0` | [`he_InitAction0x79Report.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAction0x79Report.c) |

## Notes

- The handler has no case for -1 or -2 and never calls he_FreeAction, so this record lives until the action table is reset. The framework can still write -2, after which every call does nothing.
- nt_SendBroadcast sends a UDP datagram to 255.255.255.255 on port 0x3039 (12345) through nt_BroadcastSocket, which only the hosting client opens after it has started the server DLL (main_RunGameLoop.c:270, nt_InitBroadcastSocket.c:41-56); on every other client the call does nothing. The only listener in the game is the server browser (nt_ListenForServerAnnouncements.c), which drops every packet whose length word is not 0x6a or whose subtype is not 1 or 4, so the ranking packets (type 1, subtype 3 header of 0xcf bytes, subtype 2 rows of 0xb9 bytes) have no receiver in the client or server code. They are meant for an outside listener on the LAN. The header comment of he_BroadcastLeaderboard.c (trade or shop inventory page) is wrong.
- The kind 0x79 handler pair is registered in he_RegisterEventHandlers.c (121, he_InitAction0x79Report, he_BroadcastLeaderboard).
