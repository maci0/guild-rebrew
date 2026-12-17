# Mission briefing dialog

Generated from [`data/ui/ui-d2-mission-briefing-dialog.json`](../../data/ui/ui-d2-mission-briefing-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows the special mission briefing as four timed pages in the form special_mission. Each page waits for its voice line to end, or for 0xfa game ticks when sound is not ready. The single button skips the current page.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-mission-briefing-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 21 |  |

Not yet reviewed by a second reader.

![Mission briefing dialog](../../svg/ui/ui-d2-mission-briefing-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Page 1 start" as s1
    state "Page 1 shown" as s2
    state "Page 2 start" as s3
    state "Page 2 shown" as s4
    state "Page 3 start" as s5
    state "Page 3 shown" as s6
    state "Page 4 start" as s7
    state "Page 4 shown" as s8
    state "Closed" as s9
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [sound_ready && !voice_started]
    s1 --> s2
    s2 --> s3: skip
    s2 --> s3: voice-end [sound_ready]
    s2 --> s3: timeout [!sound_ready]
    s3 --> s5: [sound_ready && !voice_started]
    s3 --> s4
    s4 --> s5: skip
    s4 --> s5: voice-end [sound_ready]
    s4 --> s5: timeout [!sound_ready]
    s5 --> s7: [sound_ready && !voice_started]
    s5 --> s6
    s6 --> s7: skip
    s6 --> s7: voice-end [sound_ready]
    s6 --> s7: timeout [!sound_ready]
    s7 --> s9: [sound_ready && !voice_started]
    s7 --> s8
    s8 --> s9: skip
    s8 --> s9: voice-end [sound_ready]
    s8 --> s9: timeout [!sound_ready]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Page 1 start |  | choice | The game puts up introduction text 1 and tries to play its narration. Text 0x1b9b. Plays AUFTRAEGE_ALLGEMEIN part 0 when the sound system is ready. |  |
| Page 1 shown |  | normal | The player reads and hears part 1 of the general mission introduction. Loops on main_RunFrameLoop(0, loopFlags \| 0x80) until the voice ends, 0xfa ticks pass, or the skip button is pressed. |  |
| Page 2 start |  | choice | The game puts up introduction text 2 and tries to play its narration. Text 0x1b9c. Plays AUFTRAEGE_ALLGEMEIN part 1 when the sound system is ready. |  |
| Page 2 shown |  | normal | The player reads and hears part 2 of the general mission introduction. Loops on main_RunFrameLoop(0, loopFlags \| 0x80) until the voice ends, 0xfa ticks pass, or the skip button is pressed. |  |
| Page 3 start |  | choice | The game puts up introduction text 3 and tries to play its narration. Text 0x1b9d. Plays AUFTRAEGE_ALLGEMEIN part 2 when the sound system is ready. |  |
| Page 3 shown |  | normal | The player reads and hears part 3 of the general mission introduction. Loops on main_RunFrameLoop(0, loopFlags \| 0x80) until the voice ends, 0xfa ticks pass, or the skip button is pressed. |  |
| Page 4 start |  | choice | The game puts up the mission specific text and tries to play its narration. Text 0x1b9e plus the mission text at mission+8. Plays AUFTRAEGE_ERFOLG_HS_<mission+0x10>. |  |
| Page 4 shown |  | normal | The player reads and hears the goal of this specific mission. |  |
| Closed |  | final | The briefing is over and the mission begins. d2_DestroyForm. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Page 1 start | A special mission starts. Running voices are stopped and the briefing form opens. | `page = 1` | `d3snd_StopTrackedVoices` `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `d2_GetWindowListItem` | `d2_RunMissionBriefingDialog.c:33` |
| 1 | Page 1 start | automatic | `sound_ready && !voice_started` | Page 2 start | Sound is on but the narration for page 1 did not start, so the page is passed over at once. The voice did not start, so the page is not waited on. | `page = 2` |  | `d2_RunMissionBriefingDialog.c:43` |
| 2 | Page 1 start | automatic |  | Page 1 shown | Page 1 of the general mission introduction appears and its narration starts. |  | `sbs_IsReady` `d3snd_PlaySoundEffect` `sb_CheckVoicePlaying` | `d2_RunMissionBriefingDialog.c:41` |
| 3 | Page 1 shown | skip |  | Page 2 start | The player presses the continue button. The narration is cut off and the next page follows. | `page = 2` | `sb_StopVoice` | `d2_RunMissionBriefingDialog.c:46` |
| 4 | Page 1 shown | voice-end | `sound_ready` | Page 2 start | The narrator has finished page 1 and the next page follows. | `page = 2` |  | `d2_RunMissionBriefingDialog.c:52` |
| 5 | Page 1 shown | timeout | `!sound_ready` | Page 2 start | Without sound the page was shown for 0xfa game ticks and the next page follows. | `page = 2` |  | `d2_RunMissionBriefingDialog.c:64` |
| 6 | Page 2 start | automatic | `sound_ready && !voice_started` | Page 3 start | Sound is on but the narration for page 2 did not start, so the page is passed over at once. The voice did not start, so the page is not waited on. | `page = 3` |  | `d2_RunMissionBriefingDialog.c:71` |
| 7 | Page 2 start | automatic |  | Page 2 shown | Page 2 of the general mission introduction appears and its narration starts. |  | `sbs_IsReady` `d3snd_PlaySoundEffect` `sb_CheckVoicePlaying` | `d2_RunMissionBriefingDialog.c:69` |
| 8 | Page 2 shown | skip |  | Page 3 start | The player presses the continue button. The narration is cut off and the next page follows. | `page = 3` | `sb_StopVoice` | `d2_RunMissionBriefingDialog.c:74` |
| 9 | Page 2 shown | voice-end | `sound_ready` | Page 3 start | The narrator has finished page 2 and the next page follows. | `page = 3` |  | `d2_RunMissionBriefingDialog.c:80` |
| 10 | Page 2 shown | timeout | `!sound_ready` | Page 3 start | Without sound the page was shown for 0xfa game ticks and the next page follows. | `page = 3` |  | `d2_RunMissionBriefingDialog.c:92` |
| 11 | Page 3 start | automatic | `sound_ready && !voice_started` | Page 4 start | Sound is on but the narration for page 3 did not start, so the page is passed over at once. The voice did not start, so the page is not waited on. | `page = 4` |  | `d2_RunMissionBriefingDialog.c:99` |
| 12 | Page 3 start | automatic |  | Page 3 shown | Page 3 of the general mission introduction appears and its narration starts. |  | `sbs_IsReady` `d3snd_PlaySoundEffect` `sb_CheckVoicePlaying` | `d2_RunMissionBriefingDialog.c:97` |
| 13 | Page 3 shown | skip |  | Page 4 start | The player presses the continue button. The narration is cut off and the next page follows. | `page = 4` | `sb_StopVoice` | `d2_RunMissionBriefingDialog.c:102` |
| 14 | Page 3 shown | voice-end | `sound_ready` | Page 4 start | The narrator has finished page 3 and the next page follows. | `page = 4` |  | `d2_RunMissionBriefingDialog.c:108` |
| 15 | Page 3 shown | timeout | `!sound_ready` | Page 4 start | Without sound the page was shown for 0xfa game ticks and the next page follows. | `page = 4` |  | `d2_RunMissionBriefingDialog.c:120` |
| 16 | Page 4 start | automatic | `sound_ready && !voice_started` | Closed | Sound is on but the mission narration did not start, so the briefing ends at once. | `page = 0` |  | `d2_RunMissionBriefingDialog.c:130` |
| 17 | Page 4 start | automatic |  | Page 4 shown | The last page shows the goal of this mission and its own narration starts. |  | `sbs_IsReady` `sprintf` `d3snd_PlaySoundEffect` `sb_CheckVoicePlaying` | `d2_RunMissionBriefingDialog.c:127` |
| 18 | Page 4 shown | skip |  | Closed | The player presses the continue button and the briefing ends. | `page = 0` | `sb_StopVoice` `d2_DestroyForm` | `d2_RunMissionBriefingDialog.c:137` |
| 19 | Page 4 shown | voice-end | `sound_ready` | Closed | The mission narration has finished and the briefing ends. | `page = 0` | `d2_DestroyForm` | `d2_RunMissionBriefingDialog.c:133` |
| 20 | Page 4 shown | timeout | `!sound_ready` | Closed | Without sound the mission page was shown for 0xfa game ticks and the briefing ends. | `page = 0` | `d2_DestroyForm` | `d2_RunMissionBriefingDialog.c:151` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunMissionBriefingDialog(mission, loopFlags) | The game calls this function to open the screen. |
| `skip` | Skip button | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the list item of text 0x7d. |
| `voice-end` | Voice line finished | sb_CheckVoicePlaying returns 0. |
| `timeout` | 0xfa ticks elapsed | gm_GameTicks reached the start tick plus 0xfa. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sound_ready` | input | bool | 1 |  | sbs_IsReady() is nonzero. |
| `voice_started` | input | bool | 1 |  | sb_CheckVoicePlaying is true right after d3snd_PlaySoundEffect. |
| `page` | output | int | 0 | 0..4 | Page being shown, 0 when not running. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMissionBriefingDialog` | C source | RELOC | GOLDTL `0x004b5630` | [`d2_RunMissionBriefingDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunMissionBriefingDialog.c) |

## Notes

- The loops pass handler 0 to main_RunFrameLoop and ignore its return value, so d2_DialogCloseRequested and right clicks do not end this dialog.
- Only GOLDTL and GOLDDETL addresses are recorded in the C file. functions.tsv also lists a GOLD RELOC entry at 0x004b5460.
