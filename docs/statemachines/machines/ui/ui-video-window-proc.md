# Video window message dispatch

Generated from [`data/ui/ui-video-window-proc.json`](../../data/ui/ui-video-window-proc.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Window procedure of the movie playback window. It closes the video when the window is destroyed, when Space or Escape is pressed, or when the playback graph reports completion through message 0x9021.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-video-window-proc)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Video window message dispatch](../../svg/ui/ui-video-window-proc.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Video playing" as s0
    state "Video closed" as s1
    [*] --> s0
    s0 --> s1: wm-destroy [video_found]
    s0 --> s0: wm-destroy
    s0 --> s1: wm-keydown [(key == 32 || key == 27) && video_found]
    s0 --> s0: wm-keydown
    s0 --> s1: graph-notify [playback_done]
    s0 --> s0: graph-notify
    s0 --> s0: other
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Video playing |  | initial | A movie (intro, outro or cutscene video) plays in its own window. |  |
| Video closed |  | final | The video object is released. The game continues after the movie. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Video playing | wm-destroy | `video_found` | Video closed | Windows destroys the movie window, so the video that belongs to it is closed. |  | `FindVideoByWindow` `CloseVideo` | `VideoWindowProc.c:32` |
| 1 | Video playing | wm-destroy |  | Video playing | The window is destroyed but no video is registered for it. Nothing to close. |  |  | `VideoWindowProc.c:37` |
| 2 | Video playing | wm-keydown | `(key == 32 \|\| key == 27) && video_found` | Video closed | The player skips the movie with Space or Escape. Method 9 of the control interface stored at node +0x120 is called first (Stop, if the interface is IMediaControl), then the video and its window are closed. |  | `FindVideoByWindow` `CloseVideo` `DestroyWindow` | `VideoWindowProc.c:39` |
| 3 | Video playing | wm-keydown |  | Video playing | Another key, or no video for this window. The movie keeps playing. |  |  | `VideoWindowProc.c:49` |
| 4 | Video playing | graph-notify | `playback_done` | Video closed | The playback graph reports that the movie reached its end. Video and window are closed. |  | `PollVideoEvents` `CloseVideo` `DestroyWindow` | `VideoWindowProc.c:52` |
| 5 | Video playing | graph-notify |  | Video playing | The playback graph sent a notification that is not the end of the movie. |  | `PollVideoEvents` | `VideoWindowProc.c:57` |
| 6 | Video playing | other |  | Video playing | Messages the movie window does not care about get the Windows default handling. | `default_proc++` | `DefWindowProcA` | `VideoWindowProc.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `wm-destroy` | WM_DESTROY | Windows tells the movie window that it is being destroyed. |
| `wm-keydown` | WM_KEYDOWN | The player presses a key while a movie plays. |
| `graph-notify` | Message 0x9021 | lParam is the video id. |
| `other` | Any other message | Any window message other than WM_DESTROY, WM_KEYDOWN and the playback notification 0x9021. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `video_found` | input | bool | 1 |  | FindVideoByWindow(hwnd) returned a node. |
| `key` | input | int | 27 | 27 = VK_ESCAPE, 32 = VK_SPACE, 65 = other key | wParam of WM_KEYDOWN. |
| `playback_done` | input | bool | 0 |  | PollVideoEvents(id, &p1, &p2) == 1. |
| `default_proc` | output | int | 0 |  | Messages passed to DefWindowProcA. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `VideoWindowProc` | C source | RELOC | GOLDTL `0x0041e530` | [`VideoWindowProc.c`](../../../../src/Develop/Units/d2.v1/VideoWindowProc.c) |

## Notes

- Same code in GOLD 0x00422c90 and GOLDDETL 0x0041bf80 (all RELOC, 205 bytes).
