# Birth event and cutscene (Geburt)

Generated from [`data/cutscenes/cut-birth-cutscene.json`](../../data/cutscenes/cut-birth-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md) / [Playing one cutscene](cut-execute-cutscene.md)

gm_NotifyGeburt checks a birth event: without a living spouse the child is killed again, otherwise players of kind 6 or 7 get message 0x11c1. cut_PlayBirthCutscene sets the child's kind byte to 8, plays the Geburt scene with a parent and child dependent birth sound and two to five cries, then shows a naming form until the player confirms a non-empty name, and writes the name into the child record. cut_CheckDeathCutscene reports whether the entity of a death event has no health left.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-birth-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Birth event and cutscene (Geburt)](../../svg/cutscenes/cut-birth-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Birth accepted" as s1
    state "Birth cancelled" as s2
    state "Birth scene" as s3
    state "Naming form" as s4
    state "Cutscene finished" as s5
    [*] --> s0
    s0 --> s2: notify [!both_found]
    s0 --> s2: notify [both_found && !spouse_ok]
    s0 --> s1: notify [both_found && spouse_ok]
    s0 --> s0: play [!both_found]
    s1 --> s0: play [!both_found]
    s0 --> s3: play [both_found]
    s1 --> s3: play [both_found]
    s3 --> s4: [!skipped]
    s3 --> s4: [skipped]
    s4 --> s4: [!confirmed && !loop_ended]
    s4 --> s5: [confirmed || loop_ended]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No birth is being handled. |  |
| Birth accepted |  | normal | gm_NotifyGeburt returned 1. |  |
| Birth cancelled |  | normal | gm_NotifyGeburt returned 0; when the spouse was missing the child was killed. |  |
| Birth scene |  | normal | Sample bank GEBURT.sbf, Geburt.mp3, Geburt.ed3 and enter_Geburt.esc are running; the cutscene waits 0x1964 units, plays the birth sound, waits 1000, queues two to five cries and waits 7000. |  |
| Naming form |  | normal | The cutscenes\geburt form asks for the name, text 0x1aae 'What should your son be named?' (child byte 9 clear) or 0x1aaf 'What should your daughter be named?' (set), and shows an edit field holding the child's current name. |  |
| Cutscene finished |  | final | The name was sent to the child record, the form destroyed, the script stopped, the voices and sample bank released and the cutscene cleaned up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | notify | `!both_found` | Birth cancelled | Parent or child is missing. | `ret = 0` |  | `cut_birth_death_events.c:58` |
| 1 | Idle | notify | `both_found && !spouse_ok` | Birth cancelled | The parent has no spouse or the spouse has kind 0xf, so the child is removed with cm_RequestKillSpieler. | `ret = 0` | `cm_RequestKillSpieler` | `cut_birth_death_events.c:62` |
| 2 | Idle | notify | `both_found && spouse_ok` | Birth accepted | The birth stands; parents of kind 6 or 7 are sent message 0x11c1. | `ret = 1` | `io_FormatTextBuffer` `he_SendCmdMessage` | `cut_birth_death_events.c:65` |
| 3 | Idle | play | `!both_found` | Idle | Parent or child is missing, so no cutscene is played. |  |  | `cut_birth_death_events.c:90` |
| 4 | Birth accepted | play | `!both_found` | Idle | Parent or child disappeared before the cutscene. |  |  | `cut_birth_death_events.c:90` |
| 5 | Idle | play | `both_found` | Birth scene | The child's kind byte is set to 8, the event loop flags become 0x702c6, the overlay is suppressed and the scene starts. |  | `cm_RequestChangeAttribute` `sb_LoadLocalizedSampleBankIfAllowed` `msx_StartMusicIfAllowed` `cut_StartSceneCutscene` `cut_PlayEventScript` | `cut_birth_death_events.c:96` |
| 6 | Birth accepted | play | `both_found` | Birth scene | The accepted birth is shown: the child's kind byte is set to 8 and the scene starts. |  | `cm_RequestChangeAttribute` `sb_LoadLocalizedSampleBankIfAllowed` `msx_StartMusicIfAllowed` `cut_StartSceneCutscene` `cut_PlayEventScript` | `cut_birth_death_events.c:96` |
| 7 | Birth scene | automatic | `!skipped` | Naming form | The birth sound _GEBURT variant 0 to 7 is picked from byte 9 of parent and child plus a random bit, then cut_RandMod(4) + 2 cries _GEBURT_GESCHREI are queued with random variant and delay, and the naming form opens after the 7000 wait. |  | `d3snd_QueueSoundIfAllowed` `cut_RandMod` `gm_RandomMod` `cut_WaitForTimeoutOrInput` `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `d2_GetWindowListItem` `d2_SetBildArgument` `d2_SelectControl` | `cut_birth_death_events.c:109` |
| 8 | Birth scene | automatic | `skipped` | Naming form | A right click during a wait skips the rest of the sounds and opens the naming form at once. |  | `cut_WaitForTimeoutOrInput` `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `d2_GetWindowListItem` `d2_SetBildArgument` `d2_SelectControl` | `cut_birth_death_events.c:128` |
| 9 | Naming form | automatic | `!confirmed && !loop_ended` | Naming form | The name is empty or not yet confirmed; the edit field is selected again and the next frame runs. |  | `d2_GetControlValue` `d2_SelectControl` `main_RunFrameLoop` | `cut_birth_death_events.c:147` |
| 10 | Naming form | automatic | `confirmed \|\| loop_ended` | Cutscene finished | The 16 byte name buffer is sent as a field change of the child (cm_AppendPacketFieldDelta(1, 0x10, 0x30, buf), the name at +0x30) and the cutscene is torn down. |  | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `d2_DestroyForm` `cut_FadeToBlack` `evt_StopScriptIfActive` `cut_WaitForScript` `d3snd_StopTrackedVoices` `cut_UnloadSampleBank` `cut_CleanupCutscene` `msx_RestoreMusicIfAllowed` | `cut_birth_death_events.c:153` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `notify` | gm_NotifyGeburt(event) | A birth event is checked before its cutscene. |
| `play` | cut_PlayBirthCutscene(event) | The birth cutscene is played. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `both_found` | input | bool | 1 |  | Parent (+0x34) and child (+0x38) of the event resolve with gm_LookupEntityRecordById. |
| `spouse_ok` | input | bool | 1 |  | The parent's spouse exists and its kind byte is not 0xf. |
| `parent_kind` | input | int | 6 |  | Kind byte (+2) of the parent; 6 and 7 get the birth message. |
| `skipped` | input | bool | 0 |  | A wait in the scene part returned nonzero (right click with no callback). |
| `confirmed` | input | bool | 0 |  | Enter (scancode 0x1c) was pressed or the name control lost the selection, and the name field is not empty. |
| `loop_ended` | input | bool | 0 |  | main_RunFrameLoop returned 0 or he_Event0x85Enabled is set. |
| `ret` | output | int | 0 |  | Result of gm_NotifyGeburt: 1 when the birth stands, 0 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_NotifyGeburt` | C source | RELOC | GOLDTL `0x004e27b0` | [`cut_birth_death_events.c`](../../../../src/Develop/DieGildeAddOn/game/cut_birth_death_events.c) |
| `cut_PlayBirthCutscene` | C source | RELOC | GOLDTL `0x004e2890` | [`cut_birth_death_events.c`](../../../../src/Develop/DieGildeAddOn/game/cut_birth_death_events.c) |
| `cut_CheckDeathCutscene` | C source | RELOC | GOLDTL `0x004e2b40` | [`cut_birth_death_events.c`](../../../../src/Develop/DieGildeAddOn/game/cut_birth_death_events.c) |

## Notes

- cut_CheckDeathCutscene returns 1 when gm_GetEntityHealth of the event's first entity is 0 or less, else 0 (cut_birth_death_events.c:174). It has no state of its own.
- The waits in the scene part pass no callback, so a right click only makes them return 1; the code then skips to the naming form instead of tearing down.
- The name edit field gets limit argument 15 through d2_SetBildArgument, matching the 16 byte buffer.
- When the frame loop ends or he_Event0x85Enabled is set before a name was confirmed, the name buffer holds an empty string if an empty name was tried before, otherwise uninitialised stack bytes, and that buffer is sent as the child's name (cut_birth_death_events.c:142-154).
- _GEBURT variants: 0 or 1 when parent byte 9 and child byte 9 are both 0, 2 or 3 when only the child's is set, 4 or 5 when only the parent's is set, 6 or 7 when both are set. Text 0x1aae is used when the child's byte 9 is 0, 0x1aaf otherwise; byte 9 is the gender flag: the game text data words 0x1aae (_CUT_GEBURT+0) as the question for a son and 0x1aaf (_CUT_GEBURT+1) for a daughter, so a set byte 9 means female.
