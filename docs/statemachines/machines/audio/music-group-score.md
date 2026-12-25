# Track group active flag and score

Generated from [`data/audio/music-group-score.json`](../../data/audio/music-group-score.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Background music scheduler](music-scheduler.md)

Each entry of msx_LocationTrackGroups has an active byte (+0x112) and a score. The score is the chance out of 128 that a location change interrupts the group's running track. Starts add to it and stops subtract from it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-group-score)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `msx_LocationTrackGroups[i].active` |

Reviewed: a second reader compared every transition with the code.

![Track group active flag and score](../../svg/audio/music-group-score.svg)

```mermaid
stateDiagram-v2
    state "0 Inactive" as s0
    state "1 Active" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: start-location
    any_state --> s1: start-outdoor
    s1 --> s0: replaced-by-location
    s1 --> s0: replaced-by-outdoor
    s1 --> s0: season-stop
    s1 --> s0: track-ended
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Inactive | `0` | initial | The group's music is not the current background music. |  |
| 1 Active | `1` | normal | The group's music is the current background music. Its score is the chance out of 128 that a change of location interrupts it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start-location |  | 1 Active | The group becomes the current music. It gains 30 points when it is tied to something the player owns, 20 otherwise, which makes it easier to interrupt later. | `score += owned ? 0x1e : 0x14` |  | `msx_StartLocationTrack.c:85` |
| 1 | any state | start-outdoor |  | 1 Active | The outdoor group becomes the current music and gains 30 points. | `score += 0x1e` |  | `msx_SelectOutdoorTrack.c:40` |
| 2 | 1 Active | replaced-by-location |  | 0 Inactive | A building's music is about to start, so the current group is no longer current and gives back its start points: 30 when the player owns one of its ids, 20 otherwise. The outdoor group (first id 0x2694) always loses 30. | `score -= owned ? 0x1e : 0x14` |  | `msx_StartLocationTrack.c:58` |
| 3 | 1 Active | replaced-by-outdoor |  | 0 Inactive | Outdoor music takes over. The group loses 30 points and is no longer current. | `score -= 0x1e` |  | `msx_SelectOutdoorTrack.c:30` |
| 4 | 1 Active | season-stop |  | 0 Inactive | The seasonal outdoor piece is stopped because the season changed. The outdoor group loses 30 points. | `score -= 0x1e` |  | `msx_StopOutdoorTrackOnSeason.c:65` |
| 5 | 1 Active | track-ended |  | 0 Inactive | No score change, so a group whose track plays to its end keeps the points it got at the start. |  |  | `msx_StopOutdoorTrackOnSeason.c:94` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start-location` | msx_StartLocationTrack starts or resumes this group | A building's music group is started or resumed. |
| `start-outdoor` | msx_SelectOutdoorTrack starts or resumes the outdoor group | The outdoor group is started or resumed. |
| `replaced-by-location` | msx_StartLocationTrack with this group active | Location music is about to start while this group is active. |
| `replaced-by-outdoor` | msx_SelectOutdoorTrack with this group active | Outdoor music is about to start while this group is active. |
| `season-stop` | season change stops the outdoor group | The season changed and the outdoor piece is faded out. |
| `track-ended` | scheduler: track reached its end | The piece of this group played to its end without the player leaving. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owned` | input | bool | 0 |  | The entity search for one of the group's ids succeeded (location groups only). |
| `score` | output | int | 0 |  | msx_LocationTrackGroups[i].score. The initial value comes from the data table and is not known here. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_StartLocationTrack` | C source | RELOC | GOLDTL `0x004c2100` | [`msx_StartLocationTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_StartLocationTrack.c) |
| `msx_SelectOutdoorTrack` | C source | RELOC | GOLDTL `0x004c2430` | [`msx_SelectOutdoorTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_SelectOutdoorTrack.c) |
| `msx_StopOutdoorTrackOnSeason` | C source | RELOC | GOLDTL `0x004c2860` | [`msx_StopOutdoorTrackOnSeason.c`](../../../../src/Develop/DieGildeAddOn/game/msx_StopOutdoorTrackOnSeason.c) |
| `msx_FindActiveGroup` | C source | RELOC | GOLDTL `0x004c27f0` | [`msx_FindActiveGroup.c`](../../../../src/Develop/DieGildeAddOn/game/msx_FindActiveGroup.c) |

## Notes

- msx_FindActiveGroup returns the first group whose active byte is nonzero, so at most one group is treated as active.
- msx_StartLocationTrack and msx_SelectOutdoorTrack first deactivate the active group and subtract its points, even when it is the group about to start, so restarting the current group leaves its score unchanged unless ownership changed in between.
