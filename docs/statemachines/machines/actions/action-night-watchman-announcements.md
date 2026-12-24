# Night watchman announcements (action 0x73)

Generated from [`data/actions/action-night-watchman-announcements.json`](../../data/actions/action-night-watchman-announcements.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x73. One record lives for one game day and steps through three announcements: the season's opening hour, the season's closing hour, and the night call at hour 22 or later with minutes 30 to 49. Outside the awaited window a tick sets the due time to now and calls gm_AddTime(&gm_GameTime, 0, 0, 1).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-night-watchman-announcements)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Night watchman announcements (action 0x73)](../../svg/actions/action-night-watchman-announcements.svg)

```mermaid
stateDiagram-v2
    state "0 Wait for opening hour" as s0
    state "1 Wait for closing hour" as s1
    state "2 Wait for night call" as s2
    state "-1 / -2 Cancelled" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: tick [!same_day]
    s0 --> s1: tick [open_hour]
    s0 --> s0: tick
    s1 --> s2: tick [close_hour]
    s1 --> s1: tick
    s2 --> s4: tick [night_window]
    s2 --> s2: tick
    s3 --> s4: tick
    s0 --> s3: cancel
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Wait for opening hour | `0` | initial | The night watchman waits to call out the start of the working day. he_StartNightWatchmanAnnouncements sets both timestamps to now, +0xac to gm_RandomMod(5) - 5 (the sound channel id) and the due hour to the season's opening hour. |  |
| 1 Wait for closing hour | `1` | normal | Due time is today at the closing hour. |  |
| 2 Wait for night call | `2` | normal | Due time is today 22:30; the call is made at any tick with hour 22 or later and minutes 30 to 49. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The night watchman has made his last call or the day has changed. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `!same_day` | Freed | The day changed: the record is freed in any state. |  | `he_FreeAction` | `he_RunNightWatchmanAnnouncements.c:45` |
| 1 | 0 Wait for opening hour | tick | `open_hour` | 1 Wait for closing hour | Signal sound, and with voice_roll the spoken morning lines chosen by the opening hour (7, 8 with a season 2 variant, 9) plus a 2 in 10 extra line. Due time = now with hour = closing hour, minute 0. | `announced += hud` | `gm_GetSeason` `d3snd_QueueSound` `gm_RandomMod` | `he_RunNightWatchmanAnnouncements.c:103` |
| 2 | 0 Wait for opening hour | tick |  | 0 Wait for opening hour | Not the opening hour: due time = now, then gm_AddTime(gm_GameTime, 0, 0, 1). |  | `gm_AddTime` | `he_RunNightWatchmanAnnouncements.c:56` |
| 3 | 1 Wait for closing hour | tick | `close_hour` | 2 Wait for night call | Evening lines chosen by the closing hour (19, 20 with a season 2 variant, 21). Due time = today 0x16:0x1e. | `announced += hud` | `gm_GetSeason` `d3snd_QueueSound` `gm_RandomMod` | `he_RunNightWatchmanAnnouncements.c:158` |
| 4 | 1 Wait for closing hour | tick |  | 1 Wait for closing hour | It is not closing time yet. The watchman stays silent; the due time is set to now and gm_AddTime(&gm_GameTime, 0, 0, 1) runs, as in state 0. |  | `gm_AddTime` | `he_RunNightWatchmanAnnouncements.c:111` |
| 5 | 2 Wait for night call | tick | `night_window` | Freed | Signal sound and, with voice_roll, NACHTWAECHTER_NACHTS_ENDE. | `announced += hud` | `d3snd_QueueSound` `gm_RandomMod` `he_FreeAction` | `he_RunNightWatchmanAnnouncements.c:171` |
| 6 | 2 Wait for night call | tick |  | 2 Wait for night call | The time is outside the night window (hour 22 or later, minutes 30 to 49). The watchman stays silent; the due time is set to now and gm_AddTime(&gm_GameTime, 0, 0, 1) runs, as in state 0. |  | `gm_AddTime` | `he_RunNightWatchmanAnnouncements.c:163` |
| 7 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `he_RunNightWatchmanAnnouncements.c:175` |
| 8 | 0 Wait for opening hour | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunNightWatchmanAnnouncements.c:173` |
| 9 | 1 Wait for closing hour | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunNightWatchmanAnnouncements.c:173` |
| 10 | 2 Wait for night call | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunNightWatchmanAnnouncements.c:173` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunNightWatchmanAnnouncements(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `same_day` | input | bool | 1 |  | First dword of gm_GameTime equals f_44, the day the action was started. |
| `open_hour` | input | bool | 0 |  | Current hour is inside [gm_BuildingOpenHours[season], +1). |
| `close_hour` | input | bool | 0 |  | Current hour is inside [gm_BuildingCloseHours[season], +1). |
| `night_window` | input | bool | 0 |  | Hour >= 0x16 and minute in 0x1e..0x31. |
| `hud` | input | bool | 1 |  | gm_InWorldHud: the player is in the world view. |
| `voice_roll` | input | bool | 0 |  | io_OptNightWatchman is on and gm_RandomMod(10) > 7 (2 in 10). |
| `announced` | output | int | 0 | 0..3 | Announcements whose sounds were queued so far (the signal sound needs hud, the spoken lines need voice_roll too). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunNightWatchmanAnnouncements` | C source | RELOC | GOLDTL `0x0056e980` | [`he_RunNightWatchmanAnnouncements.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunNightWatchmanAnnouncements.c) |
| `he_StartNightWatchmanAnnouncements` | C source | RELOC | GOLDTL `0x0056e8e0` | [`he_RunNightWatchmanAnnouncements.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunNightWatchmanAnnouncements.c) |

## Notes

- The sync_time path calls gm_AddTime on gm_GameTime itself (first argument is &gm_GameTime), not on the action's due time, as written in the C body (status RELOC).
- Sound names are addressed as offsets from str_NACHTWAECHTER_NACHTS_ENDE (GOLDTL 0x6a6bcc); the disassembly resolves them: +0x184 _NACHTWAECHTER_GLOCKEN_SFX_SHORT (the signal), +0x164 _NACHTWAECHTER_ANKUENDIGUNGEN, +0x144/+0x100/+0xe0 _NACHTWAECHTER_MORGENS_ZEIT_7/_8/_9, +0x120 _NACHTWAECHTER_MORGENS_ZEIT_HERBST (the season 2 variant for hour 8), +0xc0 _NACHTWAECHTER_MORGENS_SPRUECHE, +0xa0/+0x5c/+0x3c _NACHTWAECHTER_ABENDS_ZEIT_7/_8/_9, +0x7c _NACHTWAECHTER_ABENDS_ZEIT_8_HERBST, +0x1c _NACHTWAECHTER_ABENDS_SPRUECHE, +0 _NACHTWAECHTER_NACHTS_ENDE.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- he_RunNightWatchmanAnnouncements: GOLD 0x00566610, GOLDDE 0x00566370, GOLDTL 0x0056e980 and GOLDDETL 0x00554980, 1208 bytes each. he_StartNightWatchmanAnnouncements: GOLD 0x00566570, GOLDDE 0x005662d0, GOLDTL 0x0056e8e0 and GOLDDETL 0x005548e0.
