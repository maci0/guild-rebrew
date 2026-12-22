# Engine open sequence (main_OpenEngine)

Generated from [`data/app/app-engine-open.json`](../../data/app/app-engine-open.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Client program flow (WinMain)](app-winmain-program-flow.md)

One pass that brings up the game subsystems behind the first loading form: text engine, static game tables, sound and music, frame timer, scene contexts, script engine. It ends with a fade to black driven by the frame loop.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-engine-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Engine open sequence (main_OpenEngine)](../../svg/app/app-engine-open.svg)

```mermaid
stateDiagram-v2
    state "Text engine" as s0
    state "Loading form" as s1
    state "Network stub and game tables" as s2
    state "Sound" as s3
    state "Music" as s4
    state "Timers, scenes, AI, alchemy, history" as s5
    state "Fade to black" as s6
    state "Script engine" as s7
    state "Return 1" as s8
    [*] --> s0
    s0 --> s1: next [compile_text]
    s0 --> s1: next
    s1 --> s2: next
    s2 --> s3: next
    s3 --> s4: [sound_enabled && sb_init_failed]
    s3 --> s4: [sound_enabled]
    s3 --> s4
    s4 --> s5: [music_on]
    s4 --> s5
    s5 --> s6: next
    s6 --> s6: frame [!fade_done]
    s6 --> s7: frame [fade_done]
    s7 --> s8: next
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Text engine |  | initial | d2_SuppressOverlay is set to 1 first. |  |
| Loading form |  | normal | Loads Misc\Loading_main, positions it and prints text 0x73 (GoldDETL prints a fixed version string). |  |
| Network stub and game tables |  | normal | The game starts offline and loads its fixed data: buildings, objects, character names and the first prices. Calls nt_ConnectTcp(0, 0), cm_ResetCommandQueue, gm_InitGameData, the character name loader and eval_ObjektPreis2Credits seven times for objects 0x1d4 to 0x1da. |  |
| Sound |  | choice | Decides whether effect sound is started. It depends on the sfx switch in game.INI. |  |
| Music |  | choice | Decides whether the music drivers are started. A failed sound start also switches music off. |  |
| Timers, scenes, AI, alchemy, history |  | normal | Starts the frame rate timer and resets scene contexts, the character action queue, AI goods lists, alchemy prototypes and the historical table. | [Frame rate sampling timer](app-frame-rate-timer.md) |
| Fade to black |  | normal | d2_StartScreenFade(..., "BLACK", 0x5a, 1); frames run until the sprite reports done. |  |
| Script engine |  | normal | Clears d2_MenuPlayerSetup (0x8c bytes), sets main_WindowActivated to 1, registers core, scene, character and sound script commands, sets d3_AnimCacheBudget to 0x400000. |  |
| Return 1 |  | final | The engine is open and the main menu can be shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Text engine | next | `compile_text` | Loading form | Developer path: the text definition is compiled from its source instead of being loaded. |  | `txt_OpenText` `txt_ResetHistoryTextBanks` | `main_OpenEngine.c:269` |
| 1 | Text engine | next |  | Loading form | A failed load only reports "main_OpenEngine(): could not open txt-engine!". |  | `txt_LoadTextFileDefinition` `txt_ResetHistoryTextBanks` | `main_OpenEngine.c:273` |
| 2 | Loading form | next |  | Network stub and game tables | The first loading picture appears with the version text at the bottom of the screen. |  | `d2_ClearScreen` `d2_LoadForm` `d2_PositionWindow` `d2_PositionControl` `io_AppendText` | `main_OpenEngine.c:279` |
| 3 | Network stub and game tables | next |  | Sound | Static game data (objects, buildings, names, base prices) is loaded while the loading picture is shown. |  | `nt_ConnectTcp` `cm_ResetCommandQueue` `main_ClearStartupBuffer` `gm_InitGameData` `gm_ResetSlot170Table` `init_LoadCharacterNames` `ls_FreeProdSettings` `eval_ObjektPreis2Credits` | `main_OpenEngine.c:292` |
| 4 | Sound | automatic | `sound_enabled && sb_init_failed` | Music | A failed sb_Init switches sound and music off but the remaining sound setup still runs. | `sound_on = 0`<br>`music_on = 0` | `msx_InitAIL` `sb_Init` `d3snd_InitSources` `d3sndw_Init` `sb_SetSampleBasePath` `sb_LoadSampleBank` `main_PreloadSound` | `main_OpenEngine.c:309` |
| 5 | Sound | automatic | `sound_enabled` | Music | Sound is enabled and the sound bank started, so effects and the system sample bank are loaded. | `sound_on = 1`<br>`music_on = music_enabled` | `msx_InitAIL` `sb_Init` `d3snd_InitSources` `d3sndw_Init` `sb_SetSampleBasePath` `sb_LoadSampleBank` `main_PreloadSound` | `main_OpenEngine.c:307` |
| 6 | Sound | automatic |  | Music | Sound is switched off in game.INI; no sound system is started. | `sound_on = 0`<br>`music_on = music_enabled` |  | `main_OpenEngine.c:307` |
| 7 | Music | automatic | `music_on` | Timers, scenes, AI, alchemy, history | Music is enabled; the music drivers start and the track path is set. |  | `msx_InitDrivers` `SetTrackPath` `msx_ApplyAudioSettings` | `main_OpenEngine.c:321` |
| 8 | Music | automatic |  | Timers, scenes, AI, alchemy, history | No music; only the stored volume settings are applied. |  | `msx_ApplyAudioSettings` | `main_OpenEngine.c:326` |
| 9 | Timers, scenes, AI, alchemy, history | next |  | Fade to black | The last game data is prepared and the loading picture starts to fade to black. The table of historical persons is first rebuilt from historical.ini by hmt_CreateBinaryFile, but only when ahm_ReloadProtoFlag is set; the flag is then cleared. |  | `main_InitFrameProfile` `d3_ResetSceneContextIndices` `ch_InitActionQueue` `d3_InitRenderVertexBuffers` `ai_InitContextAndGoodsLists` `ahm_ReloadAlchemyPrototypes` `hmt_CreateBinaryFile` `gm_LoadHistoricalTable` `cut_InitCombatActionWeights` `d2_DestroyForm` `d2_StartScreenFade` | `main_OpenEngine.c:327` |
| 10 | Fade to black | frame | `!fade_done` | Fade to black | The loading picture is still fading to black; another frame is drawn. |  | `main_RunFrameLoop` | `main_OpenEngine.c:342` |
| 11 | Fade to black | frame | `fade_done` | Script engine | The screen is black; the fade sprite is released. |  | `d2_ReleaseOverlaySprite` | `main_OpenEngine.c:344` |
| 12 | Script engine | next |  | Return 1 | Script commands are registered and settings applied; the function reports success. | `result = 1` | `evt_AllocScriptEngineBuffers` `evt_RegisterCoreCommands` `evt_RegisterSceneCommands` `ch_RegisterScriptCommands` `evt_RegisterSoundCommands` `gm_ApplyGameSettings` `main_PumpWindowMessages` | `main_OpenEngine.c:387` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `next` | Phase done | The current start-up phase of the engine finished and the next one begins. The player sees the loading screen during this. |
| `frame` | main_RunFrameLoop(0, 0x24087) | One frame of the fade loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `compile_text` | input | bool | 0 |  | main_SoundEnabledInitFlag. Nonzero compiles die_gilde_add_on_text.def with txt_OpenText instead of loading the definition. |
| `sound_enabled` | input | bool | 1 |  | d3snd_SoundEnabled, from game.INI [Sound] sfx. |
| `sb_init_failed` | input | bool | 0 |  | sb_Init(10000000, 0x30, 2, 0x10, 44100) returned nonzero. |
| `music_enabled` | input | bool | 1 |  | msx_MusicEnabled, from game.INI [Sound] msx. |
| `fade_done` | input | bool | 0 |  | Mask 4 of the first byte of the fade overlay sprite: set when the fade has finished. |
| `sound_on` | output | bool | 0 |  | d3snd_SoundEnabled after the sound phase. |
| `music_on` | output | bool | 0 |  | msx_MusicEnabled after the sound phase. |
| `result` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_OpenEngine` | C source | RELOC | GOLDTL `0x00538d00` | [`main_OpenEngine.c`](../../../../src/Develop/DieGildeAddOn/game/main_OpenEngine.c) |

## Sub-machines

- [Frame rate sampling timer](app-frame-rate-timer.md): A timer callback, main_SampleFrameCounter, copies the number of frames counted by main_RunFrameLoop into main_FrameRate and resets the counter. The callback is registered when the engine opens and removed at shutdown.

## Notes

- Gold (0x5321c0) runs the same phases with older helper names (txt_CompileTextResources, nt_ConnectToHost, main_InitFrameRateTimer, d3_InitSnowMipMaps, evt_InitScriptEngine, main_DrainWindowMessages).
- GoldDETL (0x520500) prints the literal "$ADie Gilde - Gold Edition - Version 2.05$X" on the loading form instead of text 0x73.
- The function always returns 1, so the engine_ok failure branch in WinMain is not reachable from this body.
