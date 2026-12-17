# Movie playback client

Generated from [`data/ui/ui-video-client-lifecycle.json`](../../data/ui/ui-video-client-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Each movie the game plays (the JoWooD, 4Head and intro movies at start, the outro at the end) is one node in the tp_VideoListHead list, identified by an id taken from main_NextVideoId. OpenMovieWindow or OpenVideo builds the DirectShow filter graph and the node, PlayVideo runs it, and CloseVideo releases the interfaces and frees the node. A modal movie (flag 0x100, set when the call creates its own window) blocks inside PlayVideo until its window closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-video-client-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 10 | `FindVideoById(id) != 0` |

Reviewed: a second reader compared every transition with the code.

![Movie playback client](../../svg/ui/ui-video-client-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No node" as s0
    state "Opened" as s1
    state "Running" as s2
    state "Paused or stopped" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: open [open_ok]
    s0 --> s0: open [!open_ok]
    s1 --> s2: play
    s3 --> s2: play
    s2 --> s3: pause
    s2 --> s3: stop
    s2 --> s0: end
    s2 --> s0: skip
    any_state --> s0: close
    any_state --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No node |  | initial | No movie with this id exists. Every video call on the id returns 0. |  |
| Opened |  | normal | The node is in the list with its filter graph built and the video window placed, but playback has not started. |  |
| Running |  | normal | The movie plays. For a modal movie the caller waits in PlayVideo's message loop. |  |
| Paused or stopped |  | normal | The graph was paused or stopped by an explicit call; the node stays. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No node | open | `open_ok` | Opened | The movie is loaded into a new list node and gets the next id. With flag 8 the graph will post message 0x9021 to the window for its events. | `id = id + 1` | `AllocVideoListNode` `CoCreateInstance` `RegisterClassExA` `CreateWindowExA` | `0x0041ebca` |
| 1 | No node | open | `!open_ok` | No node | A missing file, invalid window or failing DirectShow step releases what was built and returns 0; the movie is skipped. | `id = 0` | `ReleaseVideoInterfaces` `FreeVideoListNode` | `0x0041ebaf` |
| 2 | Opened | play |  | Running | The movie window comes to the front and the graph starts. |  | `ShowWindow` `BringWindowToTop` `SetWindowPos` `UpdateWindow` | `PlayVideo.c:63` |
| 3 | Paused or stopped | play |  | Running | Run resumes a paused or stopped graph. |  |  | `PlayVideo.c:63` |
| 4 | Running | pause |  | Paused or stopped | Playback is held. |  |  | `PauseVideo.c:14` |
| 5 | Running | stop |  | Paused or stopped | Playback is stopped without freeing the node. |  |  | `StopVideo.c:14` |
| 6 | Running | end |  | No node | The movie reached its end: the client is closed and its window destroyed, which ends a modal PlayVideo loop. |  | `PollVideoEvents` `CloseVideo` `DestroyWindow` | `VideoWindowProc.c:52` |
| 7 | Running | skip |  | No node | The player skips: the graph is stopped, the client closed and the window destroyed. |  | `CloseVideo` `DestroyWindow` | `VideoWindowProc.c:43` |
| 8 | any state | close |  | No node | All DirectShow and DirectDraw interfaces of the node are released and the node leaves the list. |  | `ReleaseVideoInterfaces` `FreeVideoListNode` | `CloseVideo.c:15` |
| 9 | any state | shutdown |  | No node | At client shutdown every remaining movie node is released. |  | `ReleaseVideoInterfaces` `FreeVideoListNode` `CoUninitialize` | `ShutdownVideo.c:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | OpenMovieWindow / OpenVideo | Prepare a movie file for playback. |
| `play` | PlayVideo(id) | Show the window topmost and run the filter graph. |
| `pause` | PauseVideo(id) | Pause the graph through IMediaControl. |
| `stop` | StopVideo(id) | Stop the graph through IMediaControl. |
| `end` | window message 0x9021, event 1 | The graph reports completion; VideoWindowProc reads it with PollVideoEvents. |
| `skip` | Space or Escape | The player skips the movie. |
| `close` | CloseVideo(id) / WM_DESTROY | The window is destroyed or the code closes the movie. |
| `shutdown` | ShutdownVideo() | Client shutdown frees every remaining movie node and uninitialises COM. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | The movie file exists, the window is valid, the node can be allocated and every DirectShow call (filter graph, interfaces, RenderFile, owner, style, position) succeeds. |
| `modal` | input | bool | 1 |  | Node flag 0x100: the open call created the MOVIEWNDCLASS window itself, so PlayVideo pumps messages until that window is destroyed. |
| `id` | output | int | 0 |  | Client id returned by the open call, 0 on failure. Ids come from main_NextVideoId, which only counts up. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `OpenMovieWindow` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0041e680` | [`OpenMovieWindow.c`](../../../../src/Develop/Units/d2.v1/OpenMovieWindow.c) |
| `OpenVideo` | native disassembly | NEAR_MATCHING | GOLDTL `0x0041ec50` | [`OpenVideo.c`](../../../../src/Develop/Units/d2.v1/OpenVideo.c) |
| `PlayVideo` | C source | RELOC | GOLDTL `0x0041f350` | [`PlayVideo.c`](../../../../src/Develop/Units/d2.v1/PlayVideo.c) |
| `PauseVideo` | C source | RELOC | GOLDTL `0x0041f460` | [`PauseVideo.c`](../../../../src/Develop/Units/d2.v1/PauseVideo.c) |
| `StopVideo` | C source | RELOC | GOLDTL `0x0041f490` | [`StopVideo.c`](../../../../src/Develop/Units/d2.v1/StopVideo.c) |
| `CloseVideo` | C source | RELOC | GOLDTL `0x0041f5f0` | [`CloseVideo.c`](../../../../src/Develop/Units/d2.v1/CloseVideo.c) |
| `ShutdownVideo` | C source | RELOC | GOLDTL `0x0041e650` | [`ShutdownVideo.c`](../../../../src/Develop/Units/d2.v1/ShutdownVideo.c) |
| `AllocVideoListNode` | C source | RELOC | GOLDTL `0x0041f8f0` | [`AllocVideoListNode.c`](../../../../src/Develop/Units/d2.v1/AllocVideoListNode.c) |
| `FreeVideoListNode` | C source | RELOC | GOLDTL `0x0041f940` | [`FreeVideoListNode.c`](../../../../src/Develop/Units/d2.v1/FreeVideoListNode.c) |
| `ReleaseVideoInterfaces` | C source | EXACT | GOLDTL `0x0041f7f0` | [`ReleaseVideoInterfaces.c`](../../../../src/Develop/Units/d2.v1/ReleaseVideoInterfaces.c) |

## Notes

- OpenMovieWindow (SIZE_MISMATCH) was checked in native code for the window creation with flag 0x100 (0x0041e7a6), the IsWindow test, the AllocVideoListNode call, the failure path through ReleaseVideoInterfaces and FreeVideoListNode, the id increment of main_NextVideoId (0x014cc5bc) and the 0x9021 notify window. The geometry branches were not compared line by line.
- OpenVideo (SIZE_MISMATCH) adds a DirectDraw surface and the overlay mixer before the same graph steps. Native code confirms the IsWindow test, AllocVideoListNode (0x0041ec98), the failure path (0x0041f226), the main_NextVideoId increment (0x0041f241) and the 0x9021 notify; the DirectDraw and geometry steps were not compared line by line.
- The game's callers are main_PlayIntroMovies and main_PlayOutroMovie with flags 0x8a and no parent window, so their movies are modal. VideoWindowProc is modelled in ui-video-window-proc.
- IsVideoWindowed, SetVideoFullscreen, SetVideoVisible, SetVideoVolume, SetVideoUserData and FitVideoToWindow act on an opened node without changing its lifecycle state.
