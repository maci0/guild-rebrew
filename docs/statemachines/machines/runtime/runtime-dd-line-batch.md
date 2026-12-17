# 2D line batch

Generated from [`data/runtime/runtime-dd-line-batch.json`](../../data/runtime/runtime-dd-line-batch.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

dd_BeginLines, dd_Line and dd_EndLines draw screen space lines in one batch. Begin locks the line vertex buffer, each line adds two vertices, and End unlocks the buffer and draws all lines as a line list. The vertex counter is -1 outside of a batch, and calls in the wrong order report a message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-dd-line-batch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 12 | `dd_LineVertexCount` |

Reviewed: a second reader compared every transition with the code.

![2D line batch](../../svg/runtime/runtime-dd-line-batch.svg)

```mermaid
stateDiagram-v2
    state "No batch" as s0
    state "Batch open" as s1
    state "Batch full" as s2
    [*] --> s0
    s0 --> s1: begin
    s1 --> s1: begin
    s2 --> s1: begin
    s0 --> s1: line
    s1 --> s2: line [count + 2 ≥ 64]
    s1 --> s1: line
    s2 --> s2: line
    s1 --> s0: end [count ＞ 0 && scene_ok]
    s1 --> s0: end
    s2 --> s0: end [scene_ok]
    s2 --> s0: end
    s0 --> s0: end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No batch | `-1` | initial | The vertex buffer is not locked and lines cannot be queued properly. |  |
| Batch open | `0..62` | normal | The vertex buffer is locked and has room for more lines. |  |
| Batch full | `64` | normal | 32 lines are queued. Further lines are dropped with a message. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No batch | begin |  | Batch open | A new batch starts: the counter is reset and the vertex buffer locked for writing. | `count = 0`<br>`warned = 0` |  | `dd_BeginLines.c:19` |
| 1 | Batch open | begin |  | Batch open | A batch was started while another is still open. The message is reported, the queued lines are discarded and the buffer is locked again. | `count = 0`<br>`warned = 1` | `ReportClientMessage` | `dd_BeginLines.c:17` |
| 2 | Batch full | begin |  | Batch open | Same misuse with a full batch: its lines are discarded. | `count = 0`<br>`warned = 1` | `ReportClientMessage` | `dd_BeginLines.c:17` |
| 3 | No batch | line |  | Batch open | A line without a batch is reported but still written: the first vertex lands at index -1, in front of the buffer, and the counter ends at 1. The buffer is not locked in this case. | `count = 1`<br>`warned = 2` | `ReportClientMessage` | `d8_vesa.c:50` |
| 4 | Batch open | line | `count + 2 >= 64` | Batch full | The line takes the last two vertex places. | `count += 2`<br>`warned = 0` |  | `d8_vesa.c:53` |
| 5 | Batch open | line |  | Batch open | Start and end point are stored as two pre-transformed vertices (z 0, rhw 1) with the line colour. | `count += 2`<br>`warned = 0` |  | `d8_vesa.c:53` |
| 6 | Batch full | line |  | Batch full | The batch limit of 32 lines is reached. The line is dropped and the message names the constant to raise. | `warned = 3` | `ReportClientMessage` | `d8_vesa.c:67` |
| 7 | Batch open | end | `count > 0 && scene_ok` | No batch | The buffer is unlocked and all queued lines are drawn in one call as a line list with depth testing off. | `drawn = count / 2`<br>`count = -1`<br>`warned = 0` | `Unlock` `BeginScene` `SetVertexShader` `SetStreamSource` `SetRenderState` `DrawPrimitive` `EndScene` | `d8_vesa.c:87` |
| 8 | Batch open | end |  | No batch | Nothing to draw, or the device cannot begin a scene. The buffer is unlocked and the batch closed. | `drawn = 0`<br>`count = -1`<br>`warned = 0` | `Unlock` | `d8_vesa.c:91` |
| 9 | Batch full | end | `scene_ok` | No batch | A full batch draws its 32 lines. | `drawn = count / 2`<br>`count = -1`<br>`warned = 0` | `Unlock` `BeginScene` `SetVertexShader` `SetStreamSource` `SetRenderState` `DrawPrimitive` `EndScene` | `d8_vesa.c:87` |
| 10 | Batch full | end |  | No batch | The device cannot begin a scene. The lines are lost and the batch closed. | `drawn = 0`<br>`count = -1`<br>`warned = 0` | `Unlock` | `d8_vesa.c:91` |
| 11 | No batch | end |  | No batch | End without a batch is reported and nothing is drawn. | `drawn = 0`<br>`warned = 4` | `ReportClientMessage` | `d8_vesa.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | dd_BeginLines() | Drawing code starts a group of lines. The caller found is d3_DrawSelectionBox, the frame the player drags with the mouse. |
| `line` | dd_Line(x1, y1, x2, y2, color) | One line in screen pixels with a colour. |
| `end` | dd_EndLines() | The group is complete and should appear on screen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scene_ok` | input | bool | 1 |  | BeginScene on the Direct3D device succeeds. |
| `count` | internal | int | -1 | -1..65 | dd_LineVertexCount: vertices queued, -1 when no batch is open. |
| `warned` | output | int | 0 | 0 = none, 1 = Missing dd_EndLines!, 2 = dd_Line called w/o dd_BeginLines!, 3 = Too many lines in dd_Line(): Increase dd_MAX_LINES in d8_vesa.c!, 4 = dd_EndLines called w/o dd_BeginLines! | Message reported by the last call. |
| `drawn` | output | int | 0 |  | Lines drawn by the last dd_EndLines. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_BeginLines` | C source | RELOC | GOLDTL `0x0041b5b0` | [`dd_BeginLines.c`](../../../../src/Develop/Units/dd_vesa/dd_BeginLines.c) |
| `dd_Line` | C source | RELOC | GOLDTL `0x0041b5f0` | [`d8_vesa.c`](../../../../src/Develop/Units/d8_vesa/d8_vesa.c) |
| `dd_EndLines` | C source | RELOC | GOLDTL `0x0041b700` | [`d8_vesa.c`](../../../../src/Develop/Units/d8_vesa/d8_vesa.c) |

## Notes

- dd_LineVertexCount starts at -1: its initializer in .data is 0xffffffff in both GOLDTL (0x006777ac) and GOLDDETL (0x0062269c).
- A batch opened by the misuse case (count 1) keeps an odd counter. It passes the limit test at 63 and ends at 65, one vertex past the 64 the limit is meant for.
- ReportClientMessage produces no output with the client's handler flags 0x10, see runtime-err-report-dispatch.
- Render state 7 set to 0 is the depth buffer enable state in Direct3D 8. Vertex format 0x44 is position with rhw plus diffuse colour.
- GOLDDETL: dd_BeginLines 0x00419250, dd_Line 0x00419290, dd_EndLines 0x004193a0.
