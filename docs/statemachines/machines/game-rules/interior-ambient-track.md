# Interior ambience track

Generated from [`data/game-rules/interior-ambient-track.json`](../../data/game-rules/interior-ambient-track.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

While the player is inside a building gm_UpdateAmbientAudio keeps one looping ambience track: tavern noise in the Wirtshaus guest room, a scriptorium track in room 0xf7, workshop noise in production buildings. The volume follows the number of people in the room.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/interior-ambient-track)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 8 | `msx_ActiveAmbientTrackIdx` |

Reviewed: a second reader compared every transition with the code.

![Interior ambience track](../../svg/game-rules/interior-ambient-track.svg)

```mermaid
stateDiagram-v2
    state "No track" as s0
    state "Track playing" as s1
    [*] --> s0
    s0 --> s1: frame [inside && place == 1]
    s0 --> s1: frame [inside && place == 2]
    s0 --> s1: frame [inside && place == 3 && producing]
    s0 --> s0: frame
    s1 --> s0: frame [!inside || place == 0]
    s1 --> s0: frame [place == 3 && !producing]
    s1 --> s1: frame [place == 1]
    s1 --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No track | `0` | initial | No interior ambience plays. |  |
| Track playing | `track index` | normal | One of Athmos\Athmo_Witshaus.mp3, Athmo_Schreibstube.mp3 or Athmo_Handwerk.mp3 loops. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No track | frame | `inside && place == 1` | Track playing | The player enters the tavern guest room and the tavern track starts quietly. | `volume = 5` | `msx_StartAmbientTrack` | `gm_UpdateAmbientAudio.c:301` |
| 1 | No track | frame | `inside && place == 2` | Track playing | The player enters the scriptorium room and its track starts. | `volume = min(64, people * 6)` | `msx_StartAmbientTrack` | `gm_UpdateAmbientAudio.c:316` |
| 2 | No track | frame | `inside && place == 3 && producing` | Track playing | The player enters a working workshop and the craft noise starts. | `volume = min(64, people * 6)` | `msx_StartAmbientTrack` | `gm_UpdateAmbientAudio.c:328` |
| 3 | No track | frame |  | No track | Outdoors, in a room without ambience, or in an idle workshop. |  |  | `gm_UpdateAmbientAudio.c:340` |
| 4 | Track playing | frame | `!inside \|\| place == 0` | No track | The player left the room: the track stops. | `volume = 0` | `msx_StopAmbientTrack` | `gm_UpdateAmbientAudio.c:343` |
| 5 | Track playing | frame | `place == 3 && !producing` | No track | Work in the workshop stopped, so the craft noise stops too. | `volume = 0` | `msx_StopAmbientTrack` | `gm_UpdateAmbientAudio.c:332` |
| 6 | Track playing | frame | `place == 1` | Track playing | A fuller tavern is louder: 9 volume steps per guest. | `volume = min(64, people * 9)` | `msx_SetTrackVolume` | `gm_UpdateAmbientAudio.c:304` |
| 7 | Track playing | frame |  | Track playing | Scriptorium and workshops: 6 volume steps per person. | `volume = min(64, people * 6)` | `msx_SetTrackVolume` | `gm_UpdateAmbientAudio.c:336` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | gm_UpdateAmbientAudio() | Called from main_RunFrameLoop every frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `inside` | input | bool | 0 |  | d2_VisitedBuilding is set and ambient sound is enabled. |
| `place` | input | int | 0 | 0 = none, 1 = tavern: category 0x16, room 0x120, 2 = scriptorium: category 7, room 0xf7, 3 = workshop: category 0x12, 0x14, 8, 0x15 or 0x0e | Which ambience applies. |
| `producing` | input | bool | 1 |  | Building field +0x95 is not -1. The same field holds the smoke effect id, so it reads as "the workshop is working". |
| `people` | input | int | 2 | 0..30 | ch_CountCharacters in the current scene. |
| `volume` | output | int | 0 | 0..64 | Track volume, capped at 64. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateAmbientAudio` | C source | RELOC | GOLDTL `0x004c16c0` | [`gm_UpdateAmbientAudio.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAudio.c) |

## Notes

- The track is not swapped when the place changes while one plays; the first track keeps running until a frame with no ambience stops it.
- Room ids 0x120 and 0xf7 are the same room object types as in gebaeude-visit-room-dispatch (0x120 tavern host, 0xf7 Schreibstube).
- Reading +0x95 as "working" is an inference from gm_UpdateBuildingSmokeEffect, which stores the smoke script id there.
