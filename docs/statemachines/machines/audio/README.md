# audio: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

20 machines, 96 states, 275 transitions. 157 of 157 source files ruled on.

## Hierarchy

- [Sound and music overview](audio-overview.md) (dispatcher, level 1, 8 states)
  - [Background music scheduler](music-scheduler.md) (fsm, level 2, 4 states)
    - [Location track start](music-location-track-start.md) (sequence, level 3, 7 states)
    - [Music override for cutscenes](music-override.md) (fsm, level 3, 3 states)
    - [Outdoor track selection by season](music-outdoor-track-select.md) (dispatcher, level 3, 11 states)
    - [Track group active flag and score](music-group-score.md) (fsm, level 4, 2 states)
  - [Miles Sound System startup flag](msx-ail-lifecycle.md) (lifecycle, level 2, 2 states)
    - [Wave driver slot](msx-wave-driver.md) (lifecycle, level 3, 4 states)
      - [Sample handle slot](msx-sample-handle.md) (lifecycle, level 4, 4 states)
        - [Sample bank preview sample](sbs-preview-sample.md) (lifecycle, level 3, 3 states)
      - [Stream handle slot](msx-stream-handle.md) (lifecycle, level 4, 3 states)
  - [Music drivers and update thread](music-driver-lifecycle.md) (lifecycle, level 2, 5 states)
  - [Music master volume fade](music-master-fade.md) (fsm, level 2, 2 states)
  - [Music track channel (msx_Tracks slot)](music-track-channel.md) (fsm, level 2, 5 states)
    - [Music track fade ramp](music-track-fade.md) (fsm, level 3, 8 states)
  - [Sample voice playback](voice-playback.md) (fsm, level 2, 8 states)
    - [sb_StartVoice start sequence](voice-start.md) (sequence, level 3, 10 states)
    - [Stop all voices with fade](voice-stop-all-fade.md) (fsm, level 3, 2 states)
    - [Voice timed repeat](voice-repeat-timer.md) (fsm, level 4, 3 states)
  - [Sound effect sample bank](sb-sample-bank.md) (lifecycle, level 3, 2 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Background music scheduler](music-scheduler.md) | fsm | 2 | 4 | 14 | source | Chooses the background music while the world HUD is shown. main_RunFrameLoop calls msx_StopOutdoorTrackOnSeason every frame while msx_MusicEnabled is set and frame flag mask 0x40000 is given. It stops the outdoor track when the season changes, starts a pause when a track ends, starts a location or outdoor track when the pause is over, and may interrupt the running track when the player moves to another building. |
| [Location track start](music-location-track-start.md) | sequence | 3 | 7 | 10 | source | msx_StartLocationTrack starts the music of the building the player visits. It settles the score of the previously active track group, finds the group for the building category, and either resumes the group's remembered track or draws a new one from msx_LocationTrackTable by category, owner and season. |
| [Miles Sound System startup flag](msx-ail-lifecycle.md) | lifecycle | 2 | 2 | 6 | source | msx_Initialized guards every msx wrapper around the Miles Sound System (AIL). msx_InitAIL sets it to -1 after AIL_startup and msx_ShutdownAIL clears it after closing all streams, samples and wave drivers. The stream, sample and driver wrappers (for example msx_StartStream) return -1 while it is 0; msx_SetMasterVolume does not test it and checks only that the driver is in msx_WaveDrivers. |
| [Music drivers and update thread](music-driver-lifecycle.md) | lifecycle | 2 | 5 | 9 | source | msx_InitDrivers opens the track driver and the ambient driver and starts msx_RunTrackThread. The thread wakes every 23 ms and calls msx_UpdateTracks when more than 1/20 s has passed. msx_ShutdownDrivers sets the stop flag and releases both drivers. |
| [Music master volume fade](music-master-fade.md) | fsm | 2 | 2 | 7 | native | Scales the music master volume by msx_MasterFadeScale (0.0 to 1.0). FadeMasterVolume arms a linear ramp toward a target scale and msx_UpdateTracks advances it until the duration has passed. msx_MasterFadeTarget is -1.0 while no ramp runs. |
| [Music override for cutscenes](music-override.md) | fsm | 3 | 3 | 9 | source | msx_OverrideMusicTrack replaces the background music with a fixed track or ducks the master volume, and switches the 3D ambient sound off. msx_RestoreMusicVolume ends the override. cut_RunGfxCutscene and cut_CleanupCombatScene are the callers found. |
| [Music track channel (msx_Tracks slot)](music-track-channel.md) | fsm | 2 | 5 | 21 | native | One of the 10 music track slots in msx_Tracks. A slot is started by name, may wait behind the track that is still playing, fades in or out, and is closed when its stream ends or its fade out finishes. The music thread advances it every 50 ms through msx_UpdateTracks. |
| [Music track fade ramp](music-track-fade.md) | fsm | 3 | 8 | 19 | native | Volume ramp of one music track. fade_mode 1 raises current_volume from 0 to target_volume, fade_mode 2 lowers it to 0 and closes the stream. Each update derives the volume from the stream position, not from wall time. |
| [Outdoor track selection by season](music-outdoor-track-select.md) | dispatcher | 3 | 11 | 27 | source | msx_SelectOutdoorTrack starts the outdoor music. It resumes the remembered outdoor track when the outdoor group (id 0x2694) still has a name. Otherwise it draws a track for the current season and repeats the draw while the result equals the last outdoor track. |
| [Sample bank preview sample](sbs-preview-sample.md) | lifecycle | 3 | 3 | 12 | source | The sample bank functions play one sample file at a time for preview. sbs_ActivePreviewSample holds a sample handle allocated on first use and kept until sb_ShutdownAudio; sbs_PreviewSampleData holds the loaded file bytes, replaced on every play. A set name plays a random member of the set. |
| [Sample handle slot](msx-sample-handle.md) | lifecycle | 4 | 4 | 20 | source | A sample handle allocated on a wave driver is recorded in msx_SampleHandles[driver][slot]. The start, stop, resume and end wrappers only forward to AIL when the handle is in that table. Whether the sample plays is AIL state, read back with msx_GetSampleStatus (4 means playing). |
| [Sample voice playback](voice-playback.md) | fsm | 2 | 8 | 36 | source | One SOUND_VOICE of the sample bank voice pool (0x30 bytes, sb_Voices). A voice is taken from the pool, started with or without a fade in, and ends by itself, by a fade out or by an immediate stop. sb_UpdateVoices drives the fades, the timed repeat and the end callback. |
| [sb_StartVoice start sequence](voice-start.md) | sequence | 3 | 10 | 19 | source | sb_StartVoice makes sure the sample payload is loaded, picks the variation, selects the decoder by the entry type, hands the data to the sample handle, applies volume, pan and loop settings and starts the sample. Any failed step returns -1. |
| [Sound and music overview](audio-overview.md) | dispatcher | 1 | 8 | 14 | source | Music tracks, the music scheduler, the master fade, the sample voices and the start and stop of the Miles Sound System. |
| [Sound effect sample bank](sb-sample-bank.md) | lifecycle | 3 | 2 | 12 | source | One sample bank (.sbf file) in the list at sb_BankListHead. sb_LoadSampleBank reads the bank header and its sample slots once and counts further loads of the same path as references; sb_ReleaseSampleBank drops one reference and frees the bank with the last one. The sound data of each sample is read on demand by sb_LoadEntry and evicted oldest first by sb_EnsureSampleMemory when sb_MaxSampleMemory would be exceeded. |
| [Stop all voices with fade](voice-stop-all-fade.md) | fsm | 3 | 2 | 6 | source | sb_StopAllVoices(duration) with a nonzero duration switches sb_UpdateVoices into a global mode. In that mode the normal per voice handling is skipped. Every playing voice is stopped once the duration has passed, and the mode ends on the first update that finds no playing voice. |
| [Stream handle slot](msx-stream-handle.md) | lifecycle | 4 | 3 | 11 | source | A stream opened on a wave driver is recorded in msx_StreamHandles[driver][slot] and counted in the driver's active_handle_count. Every stream wrapper first checks that the handle is in that table. |
| [Track group active flag and score](music-group-score.md) | fsm | 4 | 2 | 6 | source | Each entry of msx_LocationTrackGroups has an active byte (+0x112) and a score. The score is the chance out of 128 that a location change interrupts the group's running track. Starts add to it and stops subtract from it. |
| [Voice timed repeat](voice-repeat-timer.md) | fsm | 4 | 3 | 6 | source | A voice started with a nonzero loopLimit plays its sample once and is started again repeat_interval ms after the update first saw it finished. repeat_start_tick is 0 until that first update. |
| [Wave driver slot](msx-wave-driver.md) | lifecycle | 3 | 4 | 11 | native | One of the 16 entries of msx_WaveDrivers (0x006b7ed0..0x006b7f0c in GOLDTL). msx_OpenDigOutput allocates the driver record, opens the wave output and allocates the per-driver sample and stream handle tables. msx_ReleaseWaveDriver closes the output and frees all three blocks. |
