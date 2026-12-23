# Sound options dialog

Generated from [`data/ui/ui-d2-sound-options-dialog.json`](../../data/ui/ui-d2-sound-options-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Options page with four volume sliders (master, music, effects, voice) and a five step music frequency slider. While any of the four volume sliders is dragged, music and effect volume are reapplied at once (each times master value / 100); the voice level takes effect only after OK. OK stores the values in the ini file, everything else discards them.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-sound-options-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Sound options dialog](../../svg/ui/ui-d2-sound-options-dialog.svg)

```mermaid
stateDiagram-v2
    state "Dialog closed" as s0
    state "Sliders shown" as s1
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: drag-music [!preview_playing]
    s1 --> s1: drag-music
    s1 --> s1: drag-volume
    s1 --> s0: ok
    s1 --> s0: cancel
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog closed |  | initial | The sound page is not on screen. |  |
| Sliders shown |  | normal | The five sliders show the stored settings. The game runs frames under this dialog with mask 0x2000 cleared from the loop flags. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog closed | open |  | Sliders shown | The form is loaded, the sliders are filled from msx_AudioVolumeSettings and the OK and Cancel buttons are added. | `saved = 0`<br>`preview_playing = 0` | `d2_LoadForm` `d2_SetElementValue` `d2_CreateButtonRow` | `d2_ShowSoundOptions.c:66` |
| 1 | Sliders shown | drag-music | `!preview_playing` | Sliders shown | The mixer volumes follow the sliders and a test sample is played so the player hears the music level. The flag holds the handle sb_PlayVoice returns, so the sample is retried on later frames only if that handle was 0. | `preview_playing = 1` | `sb_SetMasterVolume` `SetMasterVolume` `sb_PlayVoice` | `d2_ShowSoundOptions.c:136` |
| 2 | Sliders shown | drag-music |  | Sliders shown | The mixer volumes follow the sliders. The test sample is not started again. |  | `sb_SetMasterVolume` `SetMasterVolume` | `d2_ShowSoundOptions.c:131` |
| 3 | Sliders shown | drag-volume |  | Sliders shown | Music and effect volume are recomputed as their slider value times master value / 100 and applied live. Dragging the voice slider also triggers this, but the voice level itself is not applied here. |  | `sb_SetMasterVolume` `SetMasterVolume` | `d2_ShowSoundOptions.c:131` |
| 4 | Sliders shown | ok |  | Dialog closed | The five slider values are stored, the ini file is saved and the audio settings are applied. | `saved = 1` | `io_SaveIniSettings` `msx_ApplyAudioSettings` `d2_DestroyForm` | `d2_ShowSoundOptions.c:141` |
| 5 | Sliders shown | cancel |  | Dialog closed | The dialog closes and the stored settings stay as they were. Volumes changed by dragging are not restored here. |  | `d2_DestroyForm` | `d2_ShowSoundOptions.c:117` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ShowSoundOptions() | The player opens the sound page from the options menu. |
| `drag-volume` | left button held on a volume slider | The player drags the master, music, effects or voice slider. |
| `drag-music` | left button held on the music slider | The player drags the music volume slider. |
| `ok` | OK button | The player clicks the button labelled with text 0x1ca2. |
| `cancel` | Cancel button, right click or Escape | The player clicks text 0x1ca3, releases the right mouse button or presses Escape (scancode 1). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `preview_playing` | internal | bool | 0 |  | A test sample was started for the music slider during this dialog. |
| `saved` | output | bool | 0 |  | 1 when the slider values were written to the settings and applied. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowSoundOptions` | C source | RELOC | GOLDTL `0x005e3150` | [`d2_ShowSoundOptions.c`](../../../../src/Develop/Units/d2.v1/d2_ShowSoundOptions.c) |

## Notes

- GOLD uses gauge helpers from d2_gold_gauge_calls.h for the labels; the flow is the same.
- Whether the live volume is restored after Cancel depends on code outside this function.
