# Tutorial cue box placement

Generated from [`data/ui/ui-d2-tutorial-cue-form.json`](../../data/ui/ui-d2-tutorial-cue-form.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

Owns the cue box that explains one screen area at a time. Each cue names a side of the screen. The form is reused while consecutive cues use the same side and rebuilt when the side changes. Past the last cue the form is destroyed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-cue-form)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 6 | 11 | `d2_TutorialState[0x11]` |

Not yet reviewed by a second reader.

![Tutorial cue box placement](../../svg/ui/ui-d2-tutorial-cue-form.svg)

```mermaid
stateDiagram-v2
    state "4 No cue form" as s0
    state "0 Left form" as s1
    state "1 Right form" as s2
    state "2 Top form" as s3
    state "3 Bottom form" as s4
    state "Load form for side" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: show [past_last]
    s1 --> s1: show [kind == 0]
    s2 --> s2: show [kind == 1]
    s3 --> s3: show [kind == 2]
    s4 --> s4: show [kind == 3]
    any_state --> s0: show [kind ≥ 4]
    any_state --> s5: show
    s5 --> s1: [kind == 0]
    s5 --> s2: [kind == 1]
    s5 --> s3: [kind == 2]
    s5 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 4 No cue form | `4` | initial | No cue box exists. Form and button handles are -1. |  |
| 0 Left form | `0` | normal | The cue box tutorial\left_form is on screen. |  |
| 1 Right form | `1` | normal | The cue box tutorial\right_form is on screen. |  |
| 2 Top form | `2` | normal | The cue box tutorial\top_form is on screen. |  |
| 3 Bottom form | `3` | normal | The cue box tutorial\bottom_form is on screen. |  |
| Load form for side |  | choice | The old form is gone and the form for the cue's side is loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | show | `past_last` | 4 No cue form | All cues were shown: the lesson's cue callback runs and the cue box is destroyed. | `ret = 0` | `d2_DestroyForm` | `d2_ShowTutorialStep.c:50` |
| 1 | 0 Left form | show | `kind == 0` | 0 Left form | Same side as before: the box is cleared and filled with the new cue text, button and voice line. |  | `io_AppendText` `d3snd_PlaySoundEffect` | `d2_ShowTutorialStep.c:62` |
| 2 | 1 Right form | show | `kind == 1` | 1 Right form | Same side as before: the box is cleared and filled with the new cue text, button and voice line. |  | `io_AppendText` `d3snd_PlaySoundEffect` | `d2_ShowTutorialStep.c:62` |
| 3 | 2 Top form | show | `kind == 2` | 2 Top form | Same side as before: the box is cleared and filled with the new cue text, button and voice line. |  | `io_AppendText` `d3snd_PlaySoundEffect` | `d2_ShowTutorialStep.c:62` |
| 4 | 3 Bottom form | show | `kind == 3` | 3 Bottom form | Same side as before: the box is cleared and filled with the new cue text, button and voice line. |  | `io_AppendText` `d3snd_PlaySoundEffect` | `d2_ShowTutorialStep.c:62` |
| 5 | any state | show | `kind >= 4` | 4 No cue form | The cue names a side above 3. The old form is destroyed and the call fails with -4. | `ret = -4` | `d2_DestroyForm` | `d2_ShowTutorialStep.c:77` |
| 6 | any state | show |  | Load form for side | The cue uses a different side, so the old box is destroyed before a new one is loaded. |  | `d2_DestroyForm` | `d2_ShowTutorialStep.c:70` |
| 7 | Load form for side | automatic | `kind == 0` | 0 Left form | Side 0: the box is placed at the left edge. |  | `d2_LoadForm` `d2_CenterForm` | `d2_ShowTutorialStep.c:82` |
| 8 | Load form for side | automatic | `kind == 1` | 1 Right form | Side 1: the box is placed at the right edge. |  | `d2_LoadForm` `d2_CenterForm` | `d2_ShowTutorialStep.c:85` |
| 9 | Load form for side | automatic | `kind == 2` | 2 Top form | Side 2: the box is placed at the top edge. |  | `d2_LoadForm` `d2_CenterForm` | `d2_ShowTutorialStep.c:88` |
| 10 | Load form for side | automatic |  | 3 Bottom form | Side 3: the box is placed at the bottom edge. |  | `d2_LoadForm` `d2_CenterForm` | `d2_ShowTutorialStep.c:91` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_ShowTutorialStep() | The lesson sequencer asks for the current cue to be shown. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 | 0..4 | Side named by the current cue (cue record +4): 0 left, 1 right, 2 top, 3 bottom. |
| `past_last` | input | bool | 0 |  | The cue index reached the cue count of the lesson. |
| `ret` | output | int | 0 |  | Return value: 0, or -4 when the cue names a side above 3 or no lesson exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowTutorialStep` | C source | RELOC | GOLDTL `0x005806d0` | [`d2_ShowTutorialStep.c`](../../../../src/Develop/Units/d2.v1/d2_ShowTutorialStep.c) |

## Notes

- The state word is d2_TutorialState[0x11] (struct tutor field state at +0x44). 4 means no form.
- After filling the box the lesson's cue callback (lesson +0x54) runs, and a running voice line is stopped before the cue's own sound starts.
