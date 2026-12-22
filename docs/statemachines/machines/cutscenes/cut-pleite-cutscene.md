# Bankruptcy scene (Pleite)

Generated from [`data/cutscenes/cut-pleite-cutscene.json`](../../data/cutscenes/cut-pleite-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Shows the ruin of a family that has run out of money. In single player games the game ends, in network games the property is dissolved.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-pleite-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Bankruptcy scene (Pleite)](../../svg/cutscenes/cut-pleite-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Before the scene" as s0
    state "Ruined house" as s1
    state "First speech" as s2
    state "Rain" as s3
    state "Second speech" as s4
    state "Message" as s5
    state "Game over" as s6
    state "Property dissolved" as s7
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s1 --> s5: right-click
    s2 --> s5: right-click
    s3 --> s5: right-click
    s4 --> s5: right-click
    s5 --> s6: read [single]
    s5 --> s7: read
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before the scene |  | initial | The family is bankrupt. |  |
| Ruined house |  | normal | Six seconds under a dark sky. |  |
| First speech |  | normal | A speaker comments on the ruin for sixteen seconds. |  |
| Rain |  | normal | It begins to rain. Eleven seconds pass without words. |  |
| Second speech |  | normal | The speaker finishes his comment in 24 seconds. |  |
| Message |  | normal | A message tells that the family is bankrupt. Network games use a text of their own. |  |
| Game over |  | final | The main menu appears. |  |
| Property dissolved |  | final | The family is gone, the other players go on. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before the scene | start |  | Ruined house | The scene opens. |  | `gm_LookupEntityRecordById` `sb_LoadLocalizedSampleBank` `msx_StartMusicIfAllowed` `cut_StartSceneCutscene` `d3_BlendSceneLightingPreset` `d3_InterpolateSceneFog` `d3_InitSkyLayer` `evt_StartGfxScript` `cut_WaitForTimeoutOrInput` | `cut_RunPleiteCutscene.c:85` |
| 1 | Ruined house | step |  | First speech | The speaker begins. |  | `d3snd_QueueSoundIfAllowed` | `cut_RunPleiteCutscene.c:92` |
| 2 | First speech | step |  | Rain | The weather turns bad. |  | `d3_CreateSceneRain` | `cut_RunPleiteCutscene.c:98` |
| 3 | Rain | step |  | Second speech | The speaker goes on. |  | `d3snd_QueueSoundIfAllowed` | `cut_RunPleiteCutscene.c:101` |
| 4 | Second speech | step |  | Message | The scene is over. |  | `d2_ShowMessageBox` | `cut_RunPleiteCutscene.c:116` |
| 5 | Ruined house | right-click |  | Message | The player has seen enough. |  | `d2_ShowMessageBox` | `cut_RunPleiteCutscene.c:91` |
| 6 | First speech | right-click |  | Message | The player has seen enough. |  | `d2_ShowMessageBox` | `cut_RunPleiteCutscene.c:96` |
| 7 | Rain | right-click |  | Message | The player has seen enough. |  | `d2_ShowMessageBox` | `cut_RunPleiteCutscene.c:99` |
| 8 | Second speech | right-click |  | Message | The player has seen enough. |  | `d2_ShowMessageBox` | `cut_RunPleiteCutscene.c:104` |
| 9 | Message | read | `single` | Game over | The scene is torn down, the family head's health is set to 0 and the game is left for the main menu. | `game_over = 1` | `cut_FadeToBlack` `evt_StopScriptIfActive` `cut_WaitForScript` `d3_DestroySkyLayer` `d3_DestroySceneRain` `cut_CleanupCutscene` `d3snd_StopTrackedVoices` `sb_ReleaseSampleBank` `msx_RestoreMusicIfAllowed` `main_ExitToFrameHandler` | `cut_RunPleiteCutscene.c:130` |
| 10 | Message | read |  | Property dissolved | The scene is torn down and house and goods of the family are sold off. | `game_over = 1` | `cut_FadeToBlack` `evt_StopScriptIfActive` `cut_WaitForScript` `d3_DestroySkyLayer` `d3_DestroySceneRain` `cut_CleanupCutscene` `d3snd_StopTrackedVoices` `sb_ReleaseSampleBank` `msx_RestoreMusicIfAllowed` `gm_LiquidateEntityAssets` | `cut_RunPleiteCutscene.c:134` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Scene starts | The bankruptcy scene begins. |
| `step` | Continue | The current part of the scene has run its time. |
| `right-click` | Right click | The player skips the rest of the scene. |
| `read` | Message read | The player closes the message. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `single` | input | bool | 1 |  | Single player game (mask 8 of gm_ClientModeFlags). The message text is chosen by mask 4 (network game) instead. |
| `game_over` | output | bool | 0 |  | The game of this player is over. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunPleiteCutscene` | C source | RELOC | GOLDTL `0x004e3020` | [`cut_RunPleiteCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunPleiteCutscene.c) |
