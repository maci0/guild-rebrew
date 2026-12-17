# Wedding cutscene (KIRCHE_HOCHZEIT)

Generated from [`data/cutscenes/cut-hochzeit-cutscene.json`](../../data/cutscenes/cut-hochzeit-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md) / [Playing one cutscene](cut-execute-cutscene.md)

cut_PlayHochzeitCutscene plays the church wedding of two entities: it loads the HOCHZEIT_NEU sample bank, the KIRCHE_HOCHZEIT scene, the wedding music and a subtitle form, then runs the scripts hochzeit-create, intro and reden1 to reden4 with five spoken parts, each shown as a subtitle. Every wait ends the cutscene early on a right mouse click; the normal end and the abort both go through cut_ReleaseSceneContexts, which plays hochzeit-exit.esc and cleans up.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-hochzeit-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Wedding cutscene (KIRCHE_HOCHZEIT)](../../svg/cutscenes/cut-hochzeit-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Intro scripts" as s1
    state "Opening words (_HOCHZEIT_NEU_MAIN_00)" as s2
    state "Question to the first partner (_HOCHZEIT_NEU_MAIN_03, _HOCHZEIT_NEU_M)" as s3
    state "Question to the second partner (_HOCHZEIT_NEU_MAIN_01, _HOCHZEIT_NEU_W)" as s4
    state "Closing words (_HOCHZEIT_NEU_MAIN_04)" as s5
    state "Released" as s6
    [*] --> s0
    s0 --> s0: play [!both_found]
    s0 --> s1: play [both_found]
    s1 --> s2: [!right_click]
    s2 --> s3: [!right_click && !voice_playing]
    s3 --> s4: [!right_click && !voice_playing]
    s4 --> s5: [!right_click && !voice_playing]
    s5 --> s6: [!right_click && !voice_playing]
    s1 --> s6: [right_click]
    s2 --> s6: [right_click]
    s3 --> s6: [right_click]
    s4 --> s6: [right_click]
    s5 --> s6: [right_click]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No wedding cutscene is playing. |  |
| Intro scripts |  | normal | Scene, music and form are loaded and the create, intro and reden1 scripts run; the cutscene waits 0x5dc units. |  |
| Opening words (_HOCHZEIT_NEU_MAIN_00) |  | normal | Subtitle 0x1aa9 'Dearly beloved!', the opening of the ceremony with both names, is shown while the voice plays; then the reden1 script is awaited. |  |
| Question to the first partner (_HOCHZEIT_NEU_MAIN_03, _HOCHZEIT_NEU_M) |  | normal | Script reden2 starts, subtitle 0x1aac (the groom is asked to take the bride as his wedded wife) and its voice play, then the answer 0x1aab 'Yes, I will!' with voice _HOCHZEIT_NEU_M; then reden2 is awaited. |  |
| Question to the second partner (_HOCHZEIT_NEU_MAIN_01, _HOCHZEIT_NEU_W) |  | normal | Script reden3 starts, subtitle 0x1aaa with the names swapped (the bride is asked to take the groom as her wedded husband) and its voice play, then the answer 0x1aab 'Yes, I will!' with voice _HOCHZEIT_NEU_W; then reden3 is awaited. |  |
| Closing words (_HOCHZEIT_NEU_MAIN_04) |  | normal | Script reden4 starts with subtitle 0x1aad 'I hereby declare you man and wife.' and its voice; then reden4 is awaited. |  |
| Released |  | final | cut_ReleaseSceneContexts faded out, stopped the voice, freed the sample bank and the form, ran hochzeit-exit.esc to its end and called cut_CleanupCutscene. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | play | `!both_found` | Not running | One of the two entities is gone, so nothing is played. |  |  | `cut_PlayHochzeitCutscene.c:40` |
| 1 | Not running | play | `both_found` | Intro scripts | Entities of kind 6 get mission counter 0x28 increased, both get change bit 0x40000 on field 0x1c8, the event loop flags become 0x702c6 and the overlay is suppressed. When the first entity's byte 9 is set the two are swapped, so the create script gets the names in a fixed order. |  | `gm_IncrementMissionActionCount` `cm_RequestChangeBits` `sb_LoadLocalizedSampleBankIfAllowed` `cut_StartSceneCutscene` `msx_StartMusicIfAllowed` `d2_LoadForm` `evt_StartGfxScript` | `cut_PlayHochzeitCutscene.c:52` |
| 2 | Intro scripts | automatic | `!right_click` | Opening words (_HOCHZEIT_NEU_MAIN_00) | After the intro wait the subtitle form is shown and the opening words start. |  | `cut_WaitForTimeoutOrInput` `io_AppendText` `d3snd_PlaySoundEffectIfAllowed` | `cut_PlayHochzeitCutscene.c:80` |
| 3 | Opening words (_HOCHZEIT_NEU_MAIN_00) | automatic | `!right_click && !voice_playing` | Question to the first partner (_HOCHZEIT_NEU_MAIN_03, _HOCHZEIT_NEU_M) | The voice has ended, the subtitle is cleared, the reden1 script has finished and a 1000 unit pause has passed. |  | `cut_WaitForScriptOrInput` `evt_StartGfxScript` | `cut_PlayHochzeitCutscene.c:104` |
| 4 | Question to the first partner (_HOCHZEIT_NEU_MAIN_03, _HOCHZEIT_NEU_M) | automatic | `!right_click && !voice_playing` | Question to the second partner (_HOCHZEIT_NEU_MAIN_01, _HOCHZEIT_NEU_W) | Both voices have ended and the reden2 script has finished. |  | `cut_WaitForScriptOrInput` `evt_StartGfxScript` | `cut_PlayHochzeitCutscene.c:143` |
| 5 | Question to the second partner (_HOCHZEIT_NEU_MAIN_01, _HOCHZEIT_NEU_W) | automatic | `!right_click && !voice_playing` | Closing words (_HOCHZEIT_NEU_MAIN_04) | Both voices have ended and the reden3 script has finished. |  | `cut_WaitForScriptOrInput` `evt_StartGfxScript` | `cut_PlayHochzeitCutscene.c:188` |
| 6 | Closing words (_HOCHZEIT_NEU_MAIN_04) | automatic | `!right_click && !voice_playing` | Released | The closing voice and the reden4 script have ended; the script handle is set to -1 and the scene is released normally. |  | `cut_WaitForScriptOrInput` `cut_ReleaseSceneContexts` | `cut_PlayHochzeitCutscene.c:209` |
| 7 | Intro scripts | automatic | `right_click` | Released | A right click during the intro wait ends the cutscene. |  | `cut_ReleaseSceneContexts` | `cut_PlayHochzeitCutscene.c:77` |
| 8 | Opening words (_HOCHZEIT_NEU_MAIN_00) | automatic | `right_click` | Released | A right click during the opening words ends the cutscene; the running voice is stopped. |  | `cut_ReleaseSceneContexts` | `cut_PlayHochzeitCutscene.c:86` |
| 9 | Question to the first partner (_HOCHZEIT_NEU_MAIN_03, _HOCHZEIT_NEU_M) | automatic | `right_click` | Released | A right click during the first question ends the cutscene. |  | `cut_ReleaseSceneContexts` | `cut_PlayHochzeitCutscene.c:111` |
| 10 | Question to the second partner (_HOCHZEIT_NEU_MAIN_01, _HOCHZEIT_NEU_W) | automatic | `right_click` | Released | A right click during the second question ends the cutscene. |  | `cut_ReleaseSceneContexts` | `cut_PlayHochzeitCutscene.c:156` |
| 11 | Closing words (_HOCHZEIT_NEU_MAIN_04) | automatic | `right_click` | Released | A right click during the closing words ends the cutscene. |  | `cut_ReleaseSceneContexts` | `cut_PlayHochzeitCutscene.c:194` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `play` | cut_PlayHochzeitCutscene(event) | A wedding event is executed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `both_found` | input | bool | 1 |  | Both entity ids of the event (+0x34, +0x38) resolve with gm_LookupEntityRecordById. |
| `right_click` | input | bool | 0 |  | io_RightButtonReleased during a wait; the wait then calls cut_ReleaseSceneContexts and returns its result 1. |
| `skip_mode` | input | bool | 0 |  | cut_SkipMode is set; every wait returns 0 at once, so the cutscene runs through without pauses. |
| `voice_playing` | input | bool | 0 |  | sb_CheckVoicePlaying reports the current spoken part still playing; the cutscene polls it in 1000 unit waits. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_PlayHochzeitCutscene` | C source | RELOC | GOLDTL `0x004e2090` | [`cut_PlayHochzeitCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PlayHochzeitCutscene.c) |
| `cut_ReleaseSceneContexts` | C source | RELOC | GOLDTL `0x004e1ff0` | [`cut_ReleaseSceneContexts.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ReleaseSceneContexts.c) |
| `cut_WaitForTimeoutOrInput` | C source | RELOC | GOLDTL `0x004e4d00` | [`cut_WaitForTimeoutOrInput.c`](../../../../src/Develop/DieGildeAddOn/game/cut_WaitForTimeoutOrInput.c) |
| `cut_WaitForScriptOrInput` | C source | RELOC | GOLDTL `0x004e4540` | [`cut_WaitForScriptOrInput.c`](../../../../src/Develop/DieGildeAddOn/game/cut_WaitForScriptOrInput.c) |

## Notes

- cut_WaitForTimeoutOrInput ends a wait when gm_GameTicks reaches the start plus the argument divided by 14, so the 0x5dc, 1000 and 500 arguments are about 107, 71 and 36 game ticks.
- With cut_SkipMode set every wait returns 0 at once; the voices are started but not awaited, and the scene is still released at the end.
- cut_ReleaseSceneContexts restores the music, clears cut_StartTick and d2_SuppressOverlay and always returns 1, which the waits pass back so the cutscene returns.
- Speech texts 0x1aa9, 0x1aac, 0x1aaa, 0x1aab and 0x1aad are passed to io_AppendText as resource ids. Their wording was read from the game's text data (key _CUT_HEIRAT, entries 0 to 4).
