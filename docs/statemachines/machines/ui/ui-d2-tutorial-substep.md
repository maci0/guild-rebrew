# Tutorial lesson sub-step counter

Generated from [`data/ui/ui-d2-tutorial-substep.json`](../../data/ui/ui-d2-tutorial-substep.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md) / [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md)

d2_TutorialState[14] (+0x38) counts how far the player got inside one tutorial lesson that needs several clicks. d2_StepTutorialStateMachine sets it to 0 when a lesson page is shown; the chapter 3 lesson filters raise it as the player opens the right panel, presses the right button and finally places or buys the right building. d2_GetTutSubStepIndex and d2_GetTutCh5SubStep read it so the cue arrows point at the next control.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-substep)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 11 | `d2_TutorialState[14]` |

Reviewed: a second reader compared every transition with the code.

![Tutorial lesson sub-step counter](../../svg/ui/ui-d2-tutorial-substep.svg)

```mermaid
stateDiagram-v2
    state "0 start" as s0
    state "1 first click" as s1
    state "2 second step" as s2
    state "3 bought" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: page
    any_state --> s1: build-event [msg == 0x25 && element == 0x155]
    s1 --> s2: build-event [msg == 0x24 && category == 0x0a]
    s2 --> s2: build-event [msg == 0x24 && category == 0x0a]
    any_state --> s1: buy-event [msg == 0x28 && element == 0x155]
    s1 --> s2: buy-event [msg == 0x27 && element == 0x1d0]
    s2 --> s2: buy-event [msg == 0x27 && element == 0x1d0]
    s3 --> s2: buy-event [msg == 0x27 && element == 0x1d0]
    s2 --> s3: buy-event [msg == 0x24 && category == 0x12]
    s3 --> s3: buy-event [msg == 0x24 && category == 0x12]
    any_state --> s1: node-event [msg == 0x26 && element == 0x1d0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 start | `0` | initial | The lesson page was just shown; the player has done none of the steps. |  |
| 1 first click | `1` | normal | The player clicked the first control the lesson asks for. |  |
| 2 second step | `2` | normal | Build lesson: a category 0x0a building was placed. Buy lesson: the second control 0x1d0 was used. |  |
| 3 bought | `3` | normal | Buy lesson: the player bought a category 0x12 building. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | page |  | 0 start | Every new lesson page starts the counter at 0 (d2_StepTutorialStateMachine.c:79, state 1 case). |  |  | `0x0057e0a0` |
| 1 | any state | build-event | `msg == 0x25 && element == 0x155` | 1 first click | The player used control 0x155, the first step of the build lesson. Any later repeat sets the counter back to 1. | `ret = 1` |  | `d2_CheckTutCh3Cat0aBuildGate.c:14` |
| 2 | 1 first click | build-event | `msg == 0x24 && category == 0x0a` | 2 second step | The player placed the asked-for building. | `ret = 1` |  | `d2_CheckTutCh3Cat0aBuildGate.c:19` |
| 3 | 2 second step | build-event | `msg == 0x24 && category == 0x0a` | 2 second step | Another building of the right category keeps the step at 2. | `ret = 1` |  | `d2_CheckTutCh3Cat0aBuildGate.c:19` |
| 4 | any state | buy-event | `msg == 0x28 && element == 0x155` | 1 first click | First step of the buy lesson: control 0x155. | `ret = 1` |  | `d2_CheckTutCh3Cat12BuyGate.c:16` |
| 5 | 1 first click | buy-event | `msg == 0x27 && element == 0x1d0` | 2 second step | Second step: control 0x1d0. | `ret = 1` |  | `d2_CheckTutCh3Cat12BuyGate.c:20` |
| 6 | 2 second step | buy-event | `msg == 0x27 && element == 0x1d0` | 2 second step | Using control 0x1d0 again keeps the step at 2; the test is 'at least 1'. | `ret = 1` |  | `d2_CheckTutCh3Cat12BuyGate.c:19` |
| 7 | 3 bought | buy-event | `msg == 0x27 && element == 0x1d0` | 2 second step | Using control 0x1d0 after the purchase sets the step back to 2. | `ret = 1` |  | `d2_CheckTutCh3Cat12BuyGate.c:19` |
| 8 | 2 second step | buy-event | `msg == 0x24 && category == 0x12` | 3 bought | The player bought a category 0x12 building of their own. | `ret = 1` |  | `d2_CheckTutCh3Cat12BuyGate.c:26` |
| 9 | 3 bought | buy-event | `msg == 0x24 && category == 0x12` | 3 bought | A further purchase of a category 0x12 building of their own is accepted and keeps the step at 3. | `ret = 1` |  | `d2_CheckTutCh3Cat12BuyGate.c:26` |
| 10 | any state | node-event | `msg == 0x26 && element == 0x1d0` | 1 first click | The player used control 0x1d0; this lesson has only the one step. | `ret = 1` |  | `d2_CheckTutCh3Msg26Node1d0Gate.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `page` | lesson page shown | d2_StepTutorialStateMachine leaves state 1 after showing a lesson page. |
| `build-event` | d2_CheckTutCh3Cat0aBuildGate(m) | An event while the chapter 3 build lesson is active. |
| `buy-event` | d2_CheckTutCh3Cat12BuyGate(m) | An event while the chapter 3 buy lesson is active. |
| `node-event` | d2_CheckTutCh3Msg26Node1d0Gate(m) | An event while the chapter 3 lesson that waits for element 0x1d0 is active. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `msg` | input | int | 0 |  | Tutorial event code m[0] given to the lesson filter. 0x24 a building was placed or bought (m[1] the building), 0x25 to 0x28 interface events whose element id is m[3]. The exact meaning of each code is not established. |
| `element` | input | int | 0 |  | m[3]: id of the interface element the event refers to. 0x155 and 0x1d0 are the controls the chapter 3 lessons ask for. |
| `category` | input | int | 0 |  | Prototype category of the building in m[1]: 0x0a in the build lesson, 0x12 in the buy lesson (which also needs the local player as owner). |
| `ret` | output | int | 0 |  | Filter result: 1 the event belongs to the lesson, 0 it is refused. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CheckTutCh3Cat0aBuildGate` | C source | RELOC | GOLDTL `0x0057fa40` | [`d2_CheckTutCh3Cat0aBuildGate.c`](../../../../src/Develop/Units/d2.v1/d2_CheckTutCh3Cat0aBuildGate.c) |
| `d2_CheckTutCh3Cat12BuyGate` | C source | RELOC | GOLDTL `0x0057fbc0` | [`d2_CheckTutCh3Cat12BuyGate.c`](../../../../src/Develop/Units/d2.v1/d2_CheckTutCh3Cat12BuyGate.c) |
| `d2_CheckTutCh3Msg26Node1d0Gate` | C source | RELOC | GOLDTL `0x0057fce0` | [`d2_CheckTutCh3Msg26Node1d0Gate.c`](../../../../src/Develop/Units/d2.v1/d2_CheckTutCh3Msg26Node1d0Gate.c) |
| `d2_GetTutSubStepIndex` | C source | RELOC | GOLDTL `0x0057fbb0` | [`d2_GetTutSubStepIndex.c`](../../../../src/Develop/Units/d2.v1/d2_GetTutSubStepIndex.c) |
| `d2_StepTutorialStateMachine` | native disassembly | NEAR_MATCHING | GOLDTL `0x0057e0a0` | [`d2_StepTutorialStateMachine.c`](../../../../src/Develop/Units/d2.v1/d2_StepTutorialStateMachine.c) |

## Notes

- Events that do not advance the counter are refused (0) or, for codes 0x1a and 0x1c, accepted without a change; d2_CheckTutCh3Cat0aBuildGate passes them to d2_CheckTutMsg1aNotCat12Node74.
- The '>= 0' guards on the first step are always true for the values written, so a repeated first click resets the counter to 1 from any step.
- d2_GetTutCh5SubStep (GOLDDETL 0x00565900) reads the counter as 0 to pick between two cue targets while a building of type 0x92 to 0x97 or 0x2db is selected.
