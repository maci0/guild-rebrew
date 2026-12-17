# New game, mission and network screens

Generated from [`data/ui/map-ui-session.json`](../../data/ui/map-ui-session.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

New game, mission and network screens: the 8 machines of this part of the game and what activates them. The player sets up or ends a game, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-session)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 9 | 16 |  |

![New game, mission and network screens](../../svg/ui/map-ui-session.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Create player wizard" as s1
    state "History mission end dialog" as s2
    state "LAN server browser" as s3
    state "New game∶ city choice entry points" as s4
    state "Tutorial lesson sequencer" as s5
    state "Tutorial main dialog∶ open and wait for" as s6
    state "Tutorial office step" as s7
    state "Tutorial step input dispatch" as s8
    [*] --> s0
    s0 --> s1: to-ui-d2-create-player-wizard
    s1 --> s0: done
    s0 --> s2: to-ui-d2-active-history-mission-dialog
    s2 --> s0: done
    s0 --> s3: to-ui-d2-server-browser
    s3 --> s0: done
    s0 --> s4: to-ui-d2-new-game-city-entry
    s4 --> s0: done
    s0 --> s5: to-ui-d2-tutorial-lesson
    s5 --> s0: done
    s0 --> s6: to-ui-d2-tutorial-main-dialog
    s6 --> s0: done
    s0 --> s7: to-ui-d2-tutorial-office-step
    s7 --> s0: done
    s0 --> s8: to-ui-d2-tutorial-input-dispatch
    s8 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Create player wizard |  | normal | Runs the player data wizard and the profession dialog for an existing player record, then copies name, coat of arms, gender, faith and profession back into the record. | [Create player wizard](ui-d2-create-player-wizard.md) |
| History mission end dialog |  | normal | Shown after a history mission briefing. Three list entries: take a random follow up mission, continue without one, or leave to the game loop. Each choice sends system message 10 and waits for the command. | [History mission end dialog](ui-d2-active-history-mission-dialog.md) |
| LAN server browser |  | normal | Multiplayer screen that lists games announced on the local network. The list is refreshed at entry, every 1500 game ticks and on demand. Join stores the chosen host in the ini file and returns 1; the third button asks for a host address by hand. | [LAN server browser (multiplayer join)](ui-d2-server-browser.md) |
| New game: city choice entry points |  | normal | The two main menu entries that lead into the city choice. The local session entry first asks for the number of players and then publishes a session on 127.0.0.1. The single player entry sets one player and goes straight to the city choice. | [New game: city choice entry points](ui-d2-new-game-city-entry.md) |
| Tutorial lesson sequencer |  | normal | Walks the linked list of tutorial lessons. | [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md) |
| Tutorial main dialog: open and wait for |  | normal | The tutorial explains each step in a popup with spoken text and a continue button. d2_OpenTutorialMainDialog creates the popup once, d2_PollTutorialVoiceDone is polled every frame and reports when the player pressed continue or Enter, stopping the voice. | [Tutorial main dialog: open and wait for continue](ui-d2-tutorial-main-dialog.md) |
| Tutorial office step |  | normal | Tutorial helper with two actions. Action 0 triggers office action type 1. Action 1 finds the first entity slot of type 5 and applies it for the first office candidate. | [Tutorial office step](ui-d2-tutorial-office-step.md) |
| Tutorial step input dispatch |  | normal | The tutorial reports player actions (a key, an opened window, a closed window) to the current tutorial step. | [Tutorial step input dispatch](ui-d2-tutorial-input-dispatch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-create-player-wizard |  | Create player wizard | The player sets up or ends a game. |  |  |  |
| 1 | Create player wizard | done |  | View shown | Create player wizard has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-d2-active-history-mission-dialog |  | History mission end dialog | The player sets up or ends a game. |  |  |  |
| 3 | History mission end dialog | done |  | View shown | History mission end dialog has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-server-browser |  | LAN server browser | The player sets up or ends a game. |  |  |  |
| 5 | LAN server browser | done |  | View shown | LAN server browser has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-new-game-city-entry |  | New game: city choice entry points | The player sets up or ends a game. |  |  |  |
| 7 | New game: city choice entry points | done |  | View shown | New game: city choice entry points has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-tutorial-lesson |  | Tutorial lesson sequencer | The player sets up or ends a game. |  |  |  |
| 9 | Tutorial lesson sequencer | done |  | View shown | Tutorial lesson sequencer has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-tutorial-main-dialog |  | Tutorial main dialog: open and wait for | The player sets up or ends a game. |  |  |  |
| 11 | Tutorial main dialog: open and wait for | done |  | View shown | Tutorial main dialog: open and wait for has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-d2-tutorial-office-step |  | Tutorial office step | The player sets up or ends a game. |  |  |  |
| 13 | Tutorial office step | done |  | View shown | Tutorial office step has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-d2-tutorial-input-dispatch |  | Tutorial step input dispatch | The player sets up or ends a game. |  |  |  |
| 15 | Tutorial step input dispatch | done |  | View shown | Tutorial step input dispatch has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-create-player-wizard` | Create player wizard | The player sets up or ends a game: Create player wizard. |
| `to-ui-d2-active-history-mission-dialog` | History mission end dialog | The player sets up or ends a game: History mission end dialog. |
| `to-ui-d2-server-browser` | LAN server browser | The player sets up or ends a game: LAN server browser (multiplayer join). |
| `to-ui-d2-new-game-city-entry` | New game: city choice entry points | The player sets up or ends a game: New game: city choice entry points. |
| `to-ui-d2-tutorial-lesson` | Tutorial lesson sequencer | The player sets up or ends a game: Tutorial lesson sequencer. |
| `to-ui-d2-tutorial-main-dialog` | Tutorial main dialog: open and wait for | The player sets up or ends a game: Tutorial main dialog: open and wait for continue. |
| `to-ui-d2-tutorial-office-step` | Tutorial office step | The player sets up or ends a game: Tutorial office step. |
| `to-ui-d2-tutorial-input-dispatch` | Tutorial step input dispatch | The player sets up or ends a game: Tutorial step input dispatch. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCreatePlayerWizard` | C source | RELOC | GOLDTL `0x005144a0` | [`d2_RunCreatePlayerWizard.c`](../../../../src/Develop/Units/d2.v1/d2_RunCreatePlayerWizard.c) |
| `d2_RunActiveHistoryMissionDialog` | C source | RELOC | GOLDTL `0x004b5b40` | [`d2_RunActiveHistoryMissionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunActiveHistoryMissionDialog.c) |
| `d2_ShowServerBrowser` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00539930` | [`d2_ShowServerBrowser.c`](../../../../src/Develop/Units/d2.v1/d2_ShowServerBrowser.c) |
| `d2_StartLocalSessionSetup` | C source | RELOC | GOLDTL `0x00539490` | [`d2_StartLocalSessionSetup.c`](../../../../src/Develop/Units/d2.v1/d2_StartLocalSessionSetup.c) |
| `d2_StepTutorialStateMachine` | native disassembly | NEAR_MATCHING | GOLDTL `0x0057e0a0` | [`d2_StepTutorialStateMachine.c`](../../../../src/Develop/Units/d2.v1/d2_StepTutorialStateMachine.c) |
| `d2_OpenTutorialMainDialog` | C source | RELOC | GOLDTL `0x0057ffd0` | [`d2_OpenTutorialMainDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenTutorialMainDialog.c) |
| `d2_RunTutorialOfficeStep` | C source | RELOC | GOLDTL `0x0057fea0` | [`d2_RunTutorialOfficeStep.c`](../../../../src/Develop/Units/d2.v1/d2_RunTutorialOfficeStep.c) |
| `d2_DispatchTutorialInput` | C source | RELOC | GOLDTL `0x0057e880` | [`d2_DispatchTutorialInput.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchTutorialInput.c) |

## Sub-machines

- [Create player wizard](ui-d2-create-player-wizard.md): Runs the player data wizard and the profession dialog for an existing player record, then copies name, coat of arms, gender, faith and profession back into the record.
- [History mission end dialog](ui-d2-active-history-mission-dialog.md): Shown after a history mission briefing. Three list entries: take a random follow up mission, continue without one, or leave to the game loop. Each choice sends system message 10 and waits for the command.
- [LAN server browser (multiplayer join)](ui-d2-server-browser.md): Multiplayer screen that lists games announced on the local network. The list is refreshed at entry, every 1500 game ticks and on demand. Join stores the chosen host in the ini file and returns 1; the third button asks for a host address by hand.
- [New game: city choice entry points](ui-d2-new-game-city-entry.md): The two main menu entries that lead into the city choice. The local session entry first asks for the number of players and then publishes a session on 127.0.0.1. The single player entry sets one player and goes straight to the city choice. Backing out repaints the menu backdrop.
- [Tutorial lesson sequencer](ui-d2-tutorial-lesson.md): Walks the linked list of tutorial lessons. Each lesson shows a page with a voice line, waits for the player to confirm it, then either waits for the player to perform the taught action, plays a chain of cue boxes, or just lingers before the next lesson. d2_StepTutorialStateMachine runs once per frame while the tutorial is active. Input handlers and per lesson callbacks write the same state word from outside.
- [Tutorial main dialog: open and wait for continue](ui-d2-tutorial-main-dialog.md): The tutorial explains each step in a popup with spoken text and a continue button. d2_OpenTutorialMainDialog creates the popup once, d2_PollTutorialVoiceDone is polled every frame and reports when the player pressed continue or Enter, stopping the voice.
- [Tutorial office step](ui-d2-tutorial-office-step.md): Tutorial helper with two actions. Action 0 triggers office action type 1. Action 1 finds the first entity slot of type 5 and applies it for the first office candidate.
- [Tutorial step input dispatch](ui-d2-tutorial-input-dispatch.md): The tutorial reports player actions (a key, an opened window, a closed window) to the current tutorial step. Depending on the step's kind and mode the report moves the step between waiting (4), action seen (5), window open (9, 10) and finished (0xb), or to the follow up state named by the step's configuration.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
