# Client program overview

Generated from [`data/app/app-overview.json`](../../data/app/app-overview.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md)

The client process outside the game rules: start and end of the program, one frame, window messages, input, text formatting and interior scene loading.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 11 | 20 |  |

![Client program overview](../../svg/app/app-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Windows calls the program" as s0
    state "Client program flow" as s1
    state "Dialog text directives" as s2
    state "Frame loop body" as s3
    state "Interior scene loading per building and" as s4
    state "Main window message dispatch" as s5
    state "Per-frame input polling order" as s6
    state "Person name layouts" as s7
    state "Registry key handle for display settings" as s8
    state "Text formatting directives" as s9
    state "math64.dll copy protection probe" as s10
    [*] --> s0
    s0 --> s1: to-app-winmain-program-flow
    s1 --> s0: done
    s0 --> s2: to-app-io-append-text-directives
    s2 --> s0: done
    s0 --> s3: to-app-frame-loop
    s3 --> s0: done
    s0 --> s4: to-app-init-scene-context
    s4 --> s0: done
    s0 --> s5: to-app-window-messages
    s5 --> s0: done
    s0 --> s6: to-app-io-input-frame-poll
    s6 --> s0: done
    s0 --> s7: to-app-io-entity-name-format
    s7 --> s0: done
    s0 --> s8: to-app-io-registry-key
    s8 --> s0: done
    s0 --> s9: to-app-io-format-text-directives
    s9 --> s0: done
    s0 --> s10: to-app-rainier-protection-check
    s10 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Windows calls the program |  | initial | The program waits for a message or for the current call to return. |  |
| Client program flow |  | normal | Top-level flow of the game client from process start to exit: read game.INI and the command line, create the window, start the runtime, play the intro, create the 3D device, open the engine, then alternate between the main menu and a game session until quit is requested. | [Client program flow (WinMain)](app-winmain-program-flow.md) |
| Dialog text directives |  | normal | io_AppendText(text, ...) expands a game text like io_FormatTextBuffer and appends it to the text of the current dialog window (d2 window index at 0x772514), then redraws the window when a parameter directive or X asks for it. | [Dialog text directives (io_AppendText)](app-io-append-text-directives.md) |
| Frame loop body |  | normal | One call of main_RunFrameLoop(handler, flags) is one frame of the client. Every modal loop in the game (world HUD, dialogs, fades, loading) calls it with its own flag word. | [Frame loop body (main_RunFrameLoop)](app-frame-loop.md) |
| Interior scene loading per building and |  | normal | Interior scenes are loaded on demand into scene contexts (universes). A table entry per Gebaeude category (d3_BuildingCategorySceneIndices) and per Objekt type (init_SceneContextIndices) remembers the context. | [Interior scene loading per building and Objekt type](app-init-scene-context.md) |
| Main window message dispatch |  | normal | The window procedure of the game window. It handles close, paint, background erase, application activation, the mouse wheel message, power requests and a private audio message itself and passes everything else to DefWindowProcA. | [Main window message dispatch (main_WindowProc)](app-window-messages.md) |
| Per-frame input polling order |  | normal | Order in which one frame reads input. At the start of the frame the oldest queued mouse snapshot becomes the frame's mouse state and the keyboard buffer is drained. | [Per-frame input polling order](app-io-input-frame-poll.md) |
| Person name layouts |  | normal | Builds the display name of a character in one of nine layouts selected by the format argument, from the first name, family name, sex, titles and offices stored in the entity slot. name_variant 2 produces the possessive form. | [Person name layouts (io_FormatEntityNameMarkup)](app-io-entity-name-format.md) |
| Registry key handle for display settings |  | normal | io_OpenRegistryKey(sub, mode) opens Software\Ahead Entertainment\<sub> under HKEY_CURRENT_USER for reading (mode 1) or creates it for writing (mode 2); io_CloseRegistryKey closes the handle. | [Registry key handle for display settings](app-io-registry-key.md) |
| Text formatting directives |  | normal | io_FormatTextBuffer(output, text, ...) expands a game text into a buffer. The text is a text number below 0x4800 or a string. | [Text formatting directives (io_FormatTextBuffer)](app-io-format-text-directives.md) |
| math64.dll copy protection probe |  | normal | main_RunRainierProtectionCheck loads math64.dll, calls its export _Rainier@0 and checks the returned number with a small fixed calculation. main_VerifyMath64Protection ends the process with exit(-1) when the check fails. | [math64.dll copy protection probe](app-rainier-protection-check.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Windows calls the program | to-app-winmain-program-flow |  | Client program flow | Windows starts the program. |  |  |  |
| 1 | Client program flow | done |  | Windows calls the program | Client program flow has finished its step and control returns to the caller. |  |  |  |
| 2 | Windows calls the program | to-app-io-append-text-directives |  | Dialog text directives | A dialog adds a game text to its window. |  |  |  |
| 3 | Dialog text directives | done |  | Windows calls the program | Dialog text directives has finished its step and control returns to the caller. |  |  |  |
| 4 | Windows calls the program | to-app-frame-loop |  | Frame loop body | A modal loop asks for the next frame. |  |  |  |
| 5 | Frame loop body | done |  | Windows calls the program | Frame loop body has finished its step and control returns to the caller. |  |  |  |
| 6 | Windows calls the program | to-app-init-scene-context |  | Interior scene loading per building and | An interior scene is needed for the first time. |  |  |  |
| 7 | Interior scene loading per building and | done |  | Windows calls the program | Interior scene loading per building and has finished its step and control returns to the caller. |  |  |  |
| 8 | Windows calls the program | to-app-window-messages |  | Main window message dispatch | Windows sends a message to the game window. |  |  |  |
| 9 | Main window message dispatch | done |  | Windows calls the program | Main window message dispatch has finished its step and control returns to the caller. |  |  |  |
| 10 | Windows calls the program | to-app-io-input-frame-poll |  | Per-frame input polling order | A frame reads the mouse and the keyboard. |  |  |  |
| 11 | Per-frame input polling order | done |  | Windows calls the program | Per-frame input polling order has finished its step and control returns to the caller. |  |  |  |
| 12 | Windows calls the program | to-app-io-entity-name-format |  | Person name layouts | A text needs the name of a person. |  |  |  |
| 13 | Person name layouts | done |  | Windows calls the program | Person name layouts has finished its step and control returns to the caller. |  |  |  |
| 14 | Windows calls the program | to-app-io-registry-key |  | Registry key handle for display settings | The display settings are read or written. |  |  |  |
| 15 | Registry key handle for display settings | done |  | Windows calls the program | Registry key handle for display settings has finished its step and control returns to the caller. |  |  |  |
| 16 | Windows calls the program | to-app-io-format-text-directives |  | Text formatting directives | The game fills names and numbers into a text. |  |  |  |
| 17 | Text formatting directives | done |  | Windows calls the program | Text formatting directives has finished its step and control returns to the caller. |  |  |  |
| 18 | Windows calls the program | to-app-rainier-protection-check |  | math64.dll copy protection probe | The game checks the copy protection library. |  |  |  |
| 19 | math64.dll copy protection probe | done |  | Windows calls the program | math64.dll copy protection probe has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-app-winmain-program-flow` | Client program flow | Windows starts the program: Client program flow (WinMain). |
| `to-app-io-append-text-directives` | Dialog text directives | A dialog adds a game text to its window: Dialog text directives (io_AppendText). |
| `to-app-frame-loop` | Frame loop body | A modal loop asks for the next frame: Frame loop body (main_RunFrameLoop). |
| `to-app-init-scene-context` | Interior scene loading per building and | An interior scene is needed for the first time: Interior scene loading per building and Objekt type. |
| `to-app-window-messages` | Main window message dispatch | Windows sends a message to the game window: Main window message dispatch (main_WindowProc). |
| `to-app-io-input-frame-poll` | Per-frame input polling order | A frame reads the mouse and the keyboard: Per-frame input polling order. |
| `to-app-io-entity-name-format` | Person name layouts | A text needs the name of a person: Person name layouts (io_FormatEntityNameMarkup). |
| `to-app-io-registry-key` | Registry key handle for display settings | The display settings are read or written: Registry key handle for display settings. |
| `to-app-io-format-text-directives` | Text formatting directives | The game fills names and numbers into a text: Text formatting directives (io_FormatTextBuffer). |
| `to-app-rainier-protection-check` | math64.dll copy protection probe | The game checks the copy protection library: math64.dll copy protection probe. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `WinMain` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00544c50` | [`WinMain.c`](../../../../src/Develop/DieGildeAddOn/game/WinMain.c) |
| `io_AppendText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00519190` | [`io_AppendText.c`](../../../../src/Develop/DieGildeAddOn/game/io_AppendText.c) |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |
| `init_LoadGebaeudeScene` | C source | RELOC | GOLDTL `0x005110d0` | [`init_LoadGebaeudeScene.c`](../../../../src/Develop/DieGildeAddOn/game/init_LoadGebaeudeScene.c) |
| `main_WindowProc` | C source | RELOC | GOLDTL `0x00538250` | [`main_WindowProc.c`](../../../../src/Develop/DieGildeAddOn/game/main_WindowProc.c) |
| `io_PopQueuedInputState` | C source | RELOC | GOLDTL `0x00412630` | [`client_state.c`](../../../../src/Develop/DieGildeAddOn/game/client_state.c) |
| `io_FormatEntityNameMarkup` | C source | RELOC | GOLDTL `0x005186c0` | [`io_FormatEntityNameMarkup.c`](../../../../src/Develop/DieGildeAddOn/game/io_FormatEntityNameMarkup.c) |
| `io_OpenRegistryKey` | C source | RELOC | GOLDTL `0x004112b0` | [`io_OpenRegistryKey.c`](../../../../src/Develop/DieGildeAddOn/game/io_OpenRegistryKey.c) |
| `io_FormatTextBuffer` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0051af00` | [`io_FormatTextBuffer.c`](../../../../src/Develop/DieGildeAddOn/game/io_FormatTextBuffer.c) |
| `main_RunRainierProtectionCheck` | C source | RELOC | GOLDTL `0x00544a90` | [`main_RunRainierProtectionCheck.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunRainierProtectionCheck.c) |

## Sub-machines

- [Client program flow (WinMain)](app-winmain-program-flow.md): Top-level flow of the game client from process start to exit: read game.INI and the command line, create the window, start the runtime, play the intro, create the 3D device, open the engine, then alternate between the main menu and a game session until quit is requested. Each call that returns advances the flow.
- [Dialog text directives (io_AppendText)](app-io-append-text-directives.md): io_AppendText(text, ...) expands a game text like io_FormatTextBuffer and appends it to the text of the current dialog window (d2 window index at 0x772514), then redraws the window when a parameter directive or X asks for it. It knows the same directives plus four that act on the window: W, X, l or t, and m.
- [Frame loop body (main_RunFrameLoop)](app-frame-loop.md): One call of main_RunFrameLoop(handler, flags) is one frame of the client. Every modal loop in the game (world HUD, dialogs, fades, loading) calls it with its own flag word. The phases always run in the same order; the flag bits and the modal overlay counter decide which ones do work. The return value tells the caller whether its loop may continue.
- [Interior scene loading per building and Objekt type](app-init-scene-context.md): Interior scenes are loaded on demand into scene contexts (universes). A table entry per Gebaeude category (d3_BuildingCategorySceneIndices) and per Objekt type (init_SceneContextIndices) remembers the context. The first request loads scenes/*gb_<name>.ed3 into a free context; a context marked dirty is reloaded in place and the characters living in it are put back on their positions.
- [Main window message dispatch (main_WindowProc)](app-window-messages.md): The window procedure of the game window. It handles close, paint, background erase, application activation, the mouse wheel message, power requests and a private audio message itself and passes everything else to DefWindowProcA. Mouse and keyboard input do not come through here; they are read from DirectInput.
- [math64.dll copy protection probe](app-rainier-protection-check.md): main_RunRainierProtectionCheck loads math64.dll, calls its export _Rainier@0 and checks the returned number with a small fixed calculation. main_VerifyMath64Protection ends the process with exit(-1) when the check fails.
- [Per-frame input polling order](app-io-input-frame-poll.md): Order in which one frame reads input. At the start of the frame the oldest queued mouse snapshot becomes the frame's mouse state and the keyboard buffer is drained. Near the end of the frame the DirectInput mouse buffer is drained event by event; each button or wheel event updates the click detectors, and changed states are queued as snapshots for later frames. So game code always sees one consistent mouse state per frame and no click is lost when several happen within one frame.
- [Person name layouts (io_FormatEntityNameMarkup)](app-io-entity-name-format.md): Builds the display name of a character in one of nine layouts selected by the format argument, from the first name, family name, sex, titles and offices stored in the entity slot. name_variant 2 produces the possessive form.
- [Registry key handle for display settings](app-io-registry-key.md): io_OpenRegistryKey(sub, mode) opens Software\Ahead Entertainment\<sub> under HKEY_CURRENT_USER for reading (mode 1) or creates it for writing (mode 2); io_CloseRegistryKey closes the handle. The display setup dialogs use the pair to store the chosen graphics device and mode.
- [Text formatting directives (io_FormatTextBuffer)](app-io-format-text-directives.md): io_FormatTextBuffer(output, text, ...) expands a game text into a buffer. The text is a text number below 0x4800 or a string. Markers %, $ and { followed by an optional digit and a letter are directives that insert arguments: numbers, money, names of people, buildings and items, season names, random variants, and German articles that agree with the following noun.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
