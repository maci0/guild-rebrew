# Music override for cutscenes

Generated from [`data/audio/music-override.json`](../../data/audio/music-override.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Background music scheduler](music-scheduler.md)

msx_OverrideMusicTrack replaces the background music with a fixed track or ducks the master volume, and switches the 3D ambient sound off. msx_RestoreMusicVolume ends the override. cut_RunGfxCutscene and cut_CleanupCombatScene are the callers found.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-override)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 9 | `msx_MusicOverrideActive` |

Reviewed: a second reader compared every transition with the code.

![Music override for cutscenes](../../svg/audio/music-override.svg)

```mermaid
stateDiagram-v2
    state "0 Normal" as s0
    state "Apply track or duck" as s1
    state "1 Override active" as s2
    [*] --> s0
    s0 --> s1: override
    s2 --> s1: override
    s1 --> s2: [music_on && has_track]
    s1 --> s2: [music_on]
    s1 --> s2
    s2 --> s0: restore [music_on && !override_track]
    s2 --> s0: restore
    s0 --> s0: restore [music_on && !override_track]
    s0 --> s0: restore
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Normal | `0` | initial | Background music follows the scheduler and the 3D ambient sound is as the player configured it. |  |
| Apply track or duck |  | choice | The override is armed. Now either the given piece is started or the running music is turned down. |  |
| 1 Override active | `1` | normal | A cutscene or combat scene controls the music. Ambient 3D sound is off. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Normal | override |  | Apply track or duck | A scene takes over the music. The ambient sound setting is saved and ambient sound is switched off. | `saved = ambient`<br>`ambient = 0` |  | `msx_OverrideMusicTrack.c:16` |
| 1 | 1 Override active | override |  | Apply track or duck | A second override request during an override only changes the piece or ducks again. The saved ambient setting is kept. |  |  | `msx_OverrideMusicTrack.c:18` |
| 2 | Apply track or duck | automatic | `music_on && has_track` | 1 Override active | The current track is stopped with a fade and the new track becomes tp_msx_CurrentTrack and tp_msx_MusicTrack. | `override_track = 1` | `msx_StopTrack` `msx_StartTrack` | `msx_OverrideMusicTrack.c:23` |
| 3 | Apply track or duck | automatic | `music_on` | 1 Override active | No piece was named: the running music is turned down to 40 percent over 2 seconds. | `duck = 40` | `msx_FadeMasterVolumeIfTrackActive` | `msx_OverrideMusicTrack.c:26` |
| 4 | Apply track or duck | automatic |  | 1 Override active | Music is switched off in the options, so only the ambient sound was silenced. |  |  | `msx_OverrideMusicTrack.c:18` |
| 5 | 1 Override active | restore | `music_on && !override_track` | 0 Normal | The scene ends without an override piece playing: ambient sound comes back and the music returns to full loudness over 3 seconds. | `ambient = saved`<br>`duck = 100` | `msx_FadeMasterVolumeIfTrackActive` | `msx_RestoreMusicVolume.c:16` |
| 6 | 1 Override active | restore |  | 0 Normal | The scene ends while its own piece is still the current music (or music is off): ambient sound comes back and the loudness is left alone. | `ambient = saved` |  | `msx_RestoreMusicVolume.c:13` |
| 7 | 0 Normal | restore | `music_on && !override_track` | 0 Normal | A restore without an override still copies msx_SavedTrackState into d3snd_AmbientEnabled and fades the music back to full loudness over 3 seconds. | `ambient = saved`<br>`duck = 100` | `msx_FadeMasterVolumeIfTrackActive` | `msx_RestoreMusicVolume.c:16` |
| 8 | 0 Normal | restore |  | 0 Normal | A restore without an override still copies msx_SavedTrackState into d3snd_AmbientEnabled. | `ambient = saved` |  | `msx_RestoreMusicVolume.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `override` | msx_OverrideMusicTrack(snd) | A cutscene or combat scene starts and wants its own music or quieter music. |
| `restore` | msx_RestoreMusicVolume() | The cutscene or combat scene is over and the normal music returns. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `music_on` | input | bool | 1 |  | msx_MusicEnabled != 0 and msx_MusicFrequency != 0.0. |
| `has_track` | input | bool | 1 |  | The snd argument is a file name. 0 means duck only. |
| `ambient` | internal | bool | 1 |  | The 3D ambient sounds of the scene are switched on (d3snd_AmbientEnabled). |
| `saved` | internal | bool | 0 |  | The state of the background music was stored, so it can come back after the override (msx_SavedTrackState). |
| `override_track` | output | bool | 0 |  | tp_msx_CurrentTrack == tp_msx_MusicTrack: the override track is the current track. |
| `duck` | output | int | 0 |  | Last master fade request in percent, 0 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_OverrideMusicTrack` | C source | RELOC | GOLDTL `0x004c2c50` | [`msx_OverrideMusicTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_OverrideMusicTrack.c) |
| `msx_RestoreMusicVolume` | C source | RELOC | GOLDTL `0x004c2d50` | [`msx_RestoreMusicVolume.c`](../../../../src/Develop/DieGildeAddOn/game/msx_RestoreMusicVolume.c) |
| `msx_PlayOrFadeTrack` | C source | RELOC | GOLDTL `0x004c2ce0` | [`msx_PlayOrFadeTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_PlayOrFadeTrack.c) |

## Notes

- msx_RestoreMusicVolume tests only msx_MusicEnabled, not the frequency.
- msx_PlayOrFadeTrack is the same body without the override flag and the ambient switch.
- msx_StartMusicIfAllowed (GOLDTL 0x004e4e90, RELOC) also starts the override: when cut_SkipMode (0x00772f3c) is 0 it calls d3snd_StopTrackedVoices and then jumps to msx_OverrideMusicTrack, which receives the caller's track argument unchanged (0x004e4e9e). While a cutscene is being skipped it does nothing. Its callers are cutscenes: cut_RunProzess, cut_PlayHinrichtung, cut_RunAuction (track 0, so only the volume is ducked), cut_birth_death_events, cut_MainDuell, cut_PlayHochzeitCutscene, cut_RunPleiteCutscene, cut_PlayDeathCutscene, EvtSensenmann, and with track 0 he_salon_scenes and cut_RunOfficeSessions.
- The scheduler skips its location check while tp_msx_CurrentTrack == tp_msx_MusicTrack.
