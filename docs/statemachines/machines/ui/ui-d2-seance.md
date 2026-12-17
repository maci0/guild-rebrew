# Seance formula playback

Generated from [`data/ui/ui-d2-seance.json`](../../data/ui/ui-d2-seance.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Seance action flow](ui-d2-seance-action.md)

Shows the seance incantation before a result dialog. Eight formula lines are rolled, the crypt script is started, and the lines appear one by one. With sound ready each line follows its voice clip. Without sound a tick timer paces the lines and then closes the form.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Seance formula playback](../../svg/ui/ui-d2-seance.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Setup" as s1
    state "Voiced∶ waiting for clip start" as s2
    state "Voiced∶ line shown, clip playing" as s3
    state "Timed∶ waiting for the next line" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [sound_ready]
    s1 --> s4
    s2 --> s3: voice-started
    s3 --> s2: voice-ended [line ＜ 7]
    s3 --> s5: voice-ended
    s4 --> s4: timer-elapsed [line ＜ 8]
    s4 --> s4: timer-elapsed
    s4 --> s5: frame [close_requested]
    s4 --> s4: frame
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Setup |  | choice | The incantation is prepared: eight random formula lines are picked and the crypt scene script starts with the heads of the player and the summoned person. d2_RollSeanceAudioPairs(8, snd, ids, 0x40d7), form Locations\Friedhof\Seance2, script start with the head sets of the player and the subject. |  |
| Voiced: waiting for clip start |  | normal | The game waits for the narrator to begin the next formula line. All 8 clips SEANCE_FORMEL_PART_<n>_0<m> are queued first. Frames run with mask 0x743c7 and the return value is ignored. |  |
| Voiced: line shown, clip playing |  | normal | The player reads the current formula line while it is spoken. |  |
| Timed: waiting for the next line |  | normal | Without sound the formula lines appear on a timer. Frame loop with mask 0x743c7. |  |
| Closed |  | final | The incantation is over and the result dialog takes over. The crypt script keeps running until the result dialog stops it. d2_DestroyForm, returns the script handle. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Setup | The incantation screen opens and the crypt scene starts. | `line = 0`<br>`lines_shown = 0`<br>`close_requested = 0`<br>`script_running = script_loaded` | `d2_RollSeanceAudioPairs` `d2_LoadForm` `d2_SetOverlayAnimation` `d2_PositionFormWindows` `d2_SetForm` `evt_LoadGfxScript` `gm_FindOrAllocHeadSet` `evt_RunScriptLine` | `d2_RunSeance.c:60` |
| 1 | Setup | automatic | `sound_ready` | Voiced: waiting for clip start | Sound is available, so all eight formula lines are queued as speech. |  | `sbs_IsReady` `d3snd_QueueSound` | `d2_RunSeance.c:84` |
| 2 | Setup | automatic |  | Timed: waiting for the next line | Sound is not available, so the lines are paced by game ticks. |  |  | `d2_RunSeance.c:102` |
| 3 | Voiced: waiting for clip start | voice-started |  | Voiced: line shown, clip playing | The narrator starts a line and its text appears on screen. | `lines_shown++` | `d2_SetForm` `io_AppendText` | `d2_RunSeance.c:94` |
| 4 | Voiced: line shown, clip playing | voice-ended | `line < 7` | Voiced: waiting for clip start | The line is finished and the next one is awaited. | `line++` |  | `d2_RunSeance.c:96` |
| 5 | Voiced: line shown, clip playing | voice-ended |  | Closed | The eighth line is finished, which ends the incantation. | `line++` | `d2_DestroyForm` | `d2_RunSeance.c:127` |
| 6 | Timed: waiting for the next line | timer-elapsed | `line < 8` | Timed: waiting for the next line | The pause is over and the next formula line appears. | `line++`<br>`lines_shown++` | `d2_SetForm` `io_AppendText` | `d2_RunSeance.c:121` |
| 7 | Timed: waiting for the next line | timer-elapsed |  | Timed: waiting for the next line | All eight lines were shown and the last pause is over, so the screen is marked to close. | `close_requested = 1` |  | `d2_RunSeance.c:117` |
| 8 | Timed: waiting for the next line | frame | `close_requested` | Closed | The incantation screen is removed. |  | `d2_DestroyForm` | `d2_RunSeance.c:127` |
| 9 | Timed: waiting for the next line | frame |  | Timed: waiting for the next line | The screen stays up while the timer runs. |  |  | `d2_RunSeance.c:125` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeance(a1, subject) | A result dialog starts the incantation that precedes every seance result. |
| `voice-started` | sb_CheckVoicePlaying becomes nonzero | The spoken clip of the current formula line begins. |
| `voice-ended` | sb_CheckVoicePlaying becomes 0 | The spoken clip of the current formula line is over. |
| `timer-elapsed` | wait[line] + t0 < gm_GameTicks | The pause before the next formula line is over. The delay is 0x47 ticks before the first line and 0xf8 ticks for every later step. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sound_ready` | input | bool | 1 |  | sbs_IsReady() is nonzero. |
| `script_loaded` | input | bool | 1 |  | evt_LoadGfxScript found LOCATIONS\KRYPTA\SEANCE_KRYPTA. |
| `line` | internal | int | 0 | 0..8 | Index of the next formula line, 0 to 8. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `lines_shown` | output | int | 0 |  | Number of formula texts appended to the form. |
| `script_running` | output | bool | 0 |  | The script handle is returned to the caller, which later calls evt_RequestScriptExit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeance` | C source | RELOC | GOLDTL `0x0058e220` | [`d2_RunSeance.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeance.c) |

## Notes

- In the voiced branch nothing reads d2_DialogCloseRequested, so the playback cannot be skipped there.
- At line 72 a failed head set lookup for the player retries with variant 0 but discards the result, so p stays 0 and p+4 is passed to sprintf. This is what the RELOC matched C body does.
- The C file records GOLDTL 0x0058e220 and GOLDDETL 0x00573ee0. GOLD 0x00585c80 is also RELOC.
