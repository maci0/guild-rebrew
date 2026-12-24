# Background music scheduler

Generated from [`data/audio/music-scheduler.json`](../../data/audio/music-scheduler.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

Chooses the background music while the world HUD is shown. main_RunFrameLoop calls msx_StopOutdoorTrackOnSeason every frame while msx_MusicEnabled is set and frame flag mask 0x40000 is given. It stops the outdoor track when the season changes, starts a pause when a track ends, starts a location or outdoor track when the pause is over, and may interrupt the running track when the player moves to another building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-scheduler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 14 | `tp_msx_CurrentTrack, msx_PauseStartTime` |

Reviewed: a second reader compared every transition with the code.

![Background music scheduler](../../svg/audio/music-scheduler.svg)

```mermaid
stateDiagram-v2
    state "No current track" as s0
    state "Pick next track" as s1
    state "Location track" as s2
    state "Outdoor track" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: season-change [enabled && !season_known]
    s3 --> s0: season-change [enabled && outdoor_active]
    s2 --> s2: season-change [enabled]
    s3 --> s3: season-change [enabled]
    s0 --> s0: season-change [enabled]
    s2 --> s0: track-ended [enabled]
    s3 --> s0: track-ended [enabled]
    s0 --> s1: frame [enabled && pause_over]
    s2 --> s1: location-change [enabled && roll ＜ score && !covered]
    s3 --> s1: location-change [enabled && roll ＜ score && !covered]
    s2 --> s2: location-change [enabled]
    s3 --> s3: location-change [enabled]
    s1 --> s2: [in_building]
    s1 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No current track |  | initial | No background piece plays. Either nothing has been chosen yet or the scheduler waits out a silent pause before the next piece. |  |
| Pick next track |  | choice | A new piece is due. The scheduler chooses between the music of the building the player is in and the seasonal outdoor music. |  |
| Location track |  | normal | Music of the building the player visits is playing (chosen by msx_StartLocationTrack). | [Location track start](music-location-track-start.md) |
| Outdoor track |  | normal | A seasonal outdoor piece is playing (chosen by msx_SelectOutdoorTrack). | [Outdoor track selection by season](music-outdoor-track-select.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | season-change | `enabled && !season_known` | No current track | msx_LastMusicSeason is 0, either on the first call or because the season ending is spring: the new season is only recorded and no music is stopped. The state does not change in the game; the simulator starts in silence. | `season_known = !to_spring` |  | `msx_StopOutdoorTrackOnSeason.c:84` |
| 1 | Outdoor track | season-change | `enabled && outdoor_active` | No current track | The season has changed, so the outdoor piece of the old season fades out and a new one can follow. Outdoor group: score -= 0x1e, active = 0, remembered name cleared. The track fades out, its name goes to msx_LastOutdoorTrackName and msx_PauseStartTime is set to 1. | `paused = 1`<br>`season_known = !to_spring` | `msx_StopTrack` | `msx_StopOutdoorTrackOnSeason.c:71` |
| 2 | Location track | season-change | `enabled` | Location track | The outdoor group is not active. Only its remembered track name is cleared and the location track keeps playing. | `season_known = !to_spring` |  | `msx_StopOutdoorTrackOnSeason.c:78` |
| 3 | Outdoor track | season-change | `enabled` | Outdoor track | The season changed while outdoor music plays but the outdoor group is not marked active. Only the remembered outdoor piece is forgotten so the next outdoor start draws a piece for the new season. | `season_known = !to_spring` |  | `msx_StopOutdoorTrackOnSeason.c:78` |
| 4 | No current track | season-change | `enabled` | No current track | The season changed during silence. The remembered outdoor piece is forgotten so the next outdoor start fits the new season. | `season_known = !to_spring` |  | `msx_StopOutdoorTrackOnSeason.c:78` |
| 5 | Location track | track-ended | `enabled` | No current track | The building's piece has ended and a silent pause begins, longer when the player set music to play less often. Active group: active = 0, and the remembered name is cleared when fewer than 20000 ms were left. msx_PauseLengthMs = (1.0 - msx_MusicFrequency) * 240000. | `paused = 1` |  | `msx_StopOutdoorTrackOnSeason.c:103` |
| 6 | Outdoor track | track-ended | `enabled` | No current track | The outdoor piece played to its end. A silent pause starts whose length depends on the music frequency option: the lower the frequency, the longer the pause (up to 4 minutes). | `paused = 1` |  | `msx_StopOutdoorTrackOnSeason.c:103` |
| 7 | No current track | frame | `enabled && pause_over` | Pick next track | The silent pause is over, so the next piece is chosen. | `paused = 0` |  | `msx_StopOutdoorTrackOnSeason.c:174` |
| 8 | Location track | location-change | `enabled && roll < score && !covered` | Pick next track | The player has moved and chance decides that the running piece is interrupted. Random decision to interrupt the running track. msx_LastLocationCheckTick = now. |  |  | `msx_StopOutdoorTrackOnSeason.c:163` |
| 9 | Outdoor track | location-change | `enabled && roll < score && !covered` | Pick next track | The player entered a building while outdoor music plays and the random roll decided to interrupt it with fitting music. |  |  | `msx_StopOutdoorTrackOnSeason.c:163` |
| 10 | Location track | location-change | `enabled` | Location track | Roll failed: the next check is allowed 15000 ms earlier. When the roll passed but the group covers the location the check tick is not written. In every case msx_LastVisitedBuilding and msx_LastSelectedBuilding were already updated before the roll. |  |  | `msx_StopOutdoorTrackOnSeason.c:167` |
| 11 | Outdoor track | location-change | `enabled` | Outdoor track | The player changed location but the roll decided to keep the outdoor piece. The next check comes 15 seconds earlier than the normal 40 second spacing. |  |  | `msx_StopOutdoorTrackOnSeason.c:167` |
| 12 | Pick next track | automatic | `in_building` | Location track | The player is inside a building, so that building's music is started. |  | `msx_StartLocationTrack` | `msx_StopOutdoorTrackOnSeason.c:182` |
| 13 | Pick next track | automatic |  | Outdoor track | The player is in the open town, so seasonal outdoor music is started. |  | `msx_SelectOutdoorTrack` | `msx_StopOutdoorTrackOnSeason.c:185` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | msx_StopOutdoorTrackOnSeason() | Frame call with no season change and a running track that is not due for a location check. |
| `season-change` | frame: gm_GetSeason differs from msx_LastMusicSeason | The game calendar moved to another season since the last frame. |
| `track-ended` | frame: current track is neither active nor queued | The current piece finished and nothing is queued behind it. |
| `location-change` | frame: location check due | More than 40000 ms since msx_LastLocationCheckTick, the current track is not the override track, and the visited or interior building differs from msx_LastVisitedBuilding. Also taken when the selected building changed and the last visited building has category 2. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 1 |  | gm_InWorldHud != 0 and msx_MusicFrequency > 0.0. Nothing happens otherwise. |
| `in_building` | input | bool | 0 |  | d2_VisitedBuilding or d2_InteriorBuilding is set. |
| `outdoor_active` | input | bool | 1 |  | The group with id 0x2694 (outdoor) has active != 0. |
| `pause_over` | input | bool | 1 |  | msx_PauseStartTime == 0 or msx_PauseStartTime + msx_PauseLengthMs < now. |
| `roll` | input | int | 0 | 0..127 | gm_RandomMod(0x80) for the interrupt decision. |
| `score` | input | int | 30 |  | score of the active track group. See music-group-score. |
| `covered` | input | bool | 0 |  | The new location id is one of the ids of the active group, so the running track already fits. |
| `season_known` | internal | bool | 0 |  | msx_LastMusicSeason != 0. The code treats 0 as no season recorded, but season 0 is also spring (gm_GetSeason is game time % 4), so the value is 0 both before the first record and through all of spring. A change of season away from spring therefore only records the new season. |
| `to_spring` | input | bool | 0 |  | The new season is spring (0). Recording it sets msx_LastMusicSeason back to 0. |
| `paused` | output | bool | 0 |  | The scheduler is inside the silent pause between two pieces (msx_PauseStartTime is set). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_StopOutdoorTrackOnSeason` | C source | RELOC | GOLDTL `0x004c2860` | [`msx_StopOutdoorTrackOnSeason.c`](../../../../src/Develop/DieGildeAddOn/game/msx_StopOutdoorTrackOnSeason.c) |
| `msx_SelectOutdoorTrack` | C source | RELOC | GOLDTL `0x004c2430` | [`msx_SelectOutdoorTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_SelectOutdoorTrack.c) |
| `msx_StartLocationTrack` | C source | RELOC | GOLDTL `0x004c2100` | [`msx_StartLocationTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_StartLocationTrack.c) |

## Sub-machines

- [Location track start](music-location-track-start.md): msx_StartLocationTrack starts the music of the building the player visits. It settles the score of the previously active track group, finds the group for the building category, and either resumes the group's remembered track or draws a new one from msx_LocationTrackTable by category, owner and season.
- [Music override for cutscenes](music-override.md): msx_OverrideMusicTrack replaces the background music with a fixed track or ducks the master volume, and switches the 3D ambient sound off. msx_RestoreMusicVolume ends the override. cut_RunGfxCutscene and cut_CleanupCombatScene are the callers found.
- [Outdoor track selection by season](music-outdoor-track-select.md): msx_SelectOutdoorTrack starts the outdoor music. It resumes the remembered outdoor track when the outdoor group (id 0x2694) still has a name. Otherwise it draws a track for the current season and repeats the draw while the result equals the last outdoor track.
- [Track group active flag and score](music-group-score.md): Each entry of msx_LocationTrackGroups has an active byte (+0x112) and a score. The score is the chance out of 128 that a location change interrupts the group's running track. Starts add to it and stops subtract from it.

## Notes

- The two start functions can return without starting a track (no group for the key, no table row, empty name). tp_msx_CurrentTrack then keeps its old value. The simulator does not model that.
- After an interrupt the old track is not stopped here. msx_StartTrack queues the new track behind it and fades the old one out (see music-track-channel).
- On a season change with a running track that is not the outdoor track the code only logs "Track still running after seasonchange is %s".
- msx_PauseStartTime = 1 after a season stop makes the pause test compare 1 + msx_PauseLengthMs with the current time, so the old pause length still applies from time 1.
- A season change is ignored entirely when no group with key 0x2694 exists (msx_StopOutdoorTrackOnSeason.c:55); the season is still recorded.
- The second location test (selected building changed and the last visited building has category 2) is not gated by the 40000 ms spacing or by the override track test (msx_StopOutdoorTrackOnSeason.c:124-135).
- The interrupt score is read from msx_LocationTrackGroups[msx_FindActiveGroup()] without a check for -1.
