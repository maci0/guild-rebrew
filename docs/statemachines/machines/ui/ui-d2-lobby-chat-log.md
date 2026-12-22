# Network lobby chat log ring

Generated from [`data/ui/ui-d2-lobby-chat-log.json`](../../data/ui/ui-d2-lobby-chat-log.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Network lobby setup screen](ui-d2-net-lobby-setup.md)

The network lobby keeps its last chat lines in lb_ChatLogRecords, a ring of 15 records of 0x6c bytes (chat text, sender name, target id and scene entry id). lb_AppendChatLog writes at lb_ChatLogWriteIndex, wraps it at 15 and counts up to 15 kept lines. d2_RefreshNetLobbyChatLog reads the ring through a cursor: d2_GetCurrentTextLogRecord puts it on the first line and d2_NextTextLogRecord walks forward until it reaches the write index. d2_ResetTextLog empties the ring when the lobby opens.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-lobby-chat-log)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 11 | `lb_ChatLogCount` |

Reviewed: a second reader compared every transition with the code.

![Network lobby chat log ring](../../svg/ui/ui-d2-lobby-chat-log.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Filling" as s1
    state "Full" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: reset
    s0 --> s1: append
    s1 --> s1: append [count ＜ 14]
    s1 --> s2: append [count == 14]
    s2 --> s2: append
    s0 --> s0: first
    s1 --> s1: first
    s2 --> s2: first
    s1 --> s1: next [cursor != write]
    s2 --> s2: next [cursor != write]
    any_state --> any_state: next [cursor == write]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `0` | initial | No line is kept; the reader gets 0 at once. |  |
| Filling |  | normal | Between 1 and 14 lines are kept in records 0 to count - 1 and write equals count. |  |
| Full | `15` | normal | 15 lines are kept; each new line overwrites the oldest one, at the write index. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | reset |  | Empty | The ring is emptied; the record contents stay in memory. | `write = 0`<br>`count = 0` |  | `d2_ResetTextLog.c:8` |
| 1 | Empty | append |  | Filling | The first line goes into record 0. | `write = 1`<br>`count = 1` |  | `lb_AppendChatLog.c:29` |
| 2 | Filling | append | `count < 14` | Filling | Another line is stored at the write index. | `write++`<br>`count++` |  | `lb_AppendChatLog.c:29` |
| 3 | Filling | append | `count == 14` | Full | The 15th line fills record 14 and the write index wraps to 0. | `write = 0`<br>`count = 15` |  | `lb_AppendChatLog.c:30` |
| 4 | Full | append |  | Full | The oldest line is overwritten and the count stays at 15. | `write = write == 14 ? 0 : write + 1` |  | `lb_AppendChatLog.c:30` |
| 5 | Empty | first |  | Empty | Returns 0 and leaves the cursor alone. |  |  | `d2_GetCurrentTextLogRecord.c:19` |
| 6 | Filling | first |  | Filling | write - count is 0, so reading starts at record 0, the oldest line. | `cursor = 0` |  | `d2_GetCurrentTextLogRecord.c:13` |
| 7 | Full | first |  | Full | write - 15 is negative, so reading starts one past the write index, which skips the oldest line at the write index. With write 14 the cursor becomes 15, one record past the 15 record array. | `cursor = write + 1` |  | `d2_GetCurrentTextLogRecord.c:15` |
| 8 | Filling | next | `cursor != write` | Filling | Moves to the next record and returns it, or returns 0 when the cursor reached the write index. | `cursor++` |  | `d2_NextTextLogRecord.c:20` |
| 9 | Full | next | `cursor != write` | Full | Moves to the next record, wrapping from 15 to 0. The stop test runs before the wrap, so with write 0 the cursor passes 15, wraps and returns record 0 as a last line. | `cursor = cursor + 1 == 15 ? 0 : cursor + 1` |  | `d2_NextTextLogRecord.c:20` |
| 10 | any state | next | `cursor == write` | same state | The reader has reached the write index and gets 0. |  |  | `d2_NextTextLogRecord.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | d2_ResetTextLog() | Called once when d2_RunNetLobbySetup opens the lobby (d2_RunNetLobbySetup.c:110). |
| `append` | lb_AppendChatLog(scene_id, target, text) | A chat line arrives through d3_ApplyLobbySceneUpdate. The sender's two name fields are formatted from the scene entry, or ??????? when it is missing. |
| `first` | d2_GetCurrentTextLogRecord() | The lobby chat refresh starts reading. |
| `next` | d2_NextTextLogRecord() | The lobby chat refresh asks for the following line. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0..15 | lb_ChatLogCount, the number of kept lines. |
| `write` | internal | int | 0 | 0..14 | lb_ChatLogWriteIndex, the record the next line goes into. |
| `cursor` | internal | int | 0 |  | d2_ChatLogReadCursor, the record last returned to the reader. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_GetCurrentTextLogRecord` | C source | RELOC | GOLDTL `0x004ce000` | [`d2_GetCurrentTextLogRecord.c`](../../../../src/Develop/Units/d2.v1/d2_GetCurrentTextLogRecord.c) |
| `d2_NextTextLogRecord` | C source | RELOC | GOLDTL `0x004ce040` | [`d2_NextTextLogRecord.c`](../../../../src/Develop/Units/d2.v1/d2_NextTextLogRecord.c) |
| `d2_ResetTextLog` | C source | RELOC | GOLDTL `0x004ce080` | [`d2_ResetTextLog.c`](../../../../src/Develop/Units/d2.v1/d2_ResetTextLog.c) |
| `lb_AppendChatLog` | C source | RELOC | GOLDTL `0x004cdf40` | [`lb_AppendChatLog.c`](../../../../src/Develop/DieGildeAddOn/command/lb_AppendChatLog.c) |
| `d2_RefreshNetLobbyChatLog` | C source | RELOC | GOLDTL `0x005941e0` | [`d2_profession_lobby_dialogs.c`](../../../../src/Develop/Units/d2.v1/d2_profession_lobby_dialogs.c) |

## Notes

- With a full ring the listing depends on the write index: with write 0 all 15 lines are listed, records 1 to 14 then record 0, so the oldest line comes last; with write 1 to 13 the oldest line (record write) is left out and 14 lines are listed.
- With a full ring and write 14 the first record read is index 15, past the 1620 byte lb_ChatLogRecords object, and d2_NextTextLogRecord never wraps from there because it only resets the cursor when it equals 15 after the increment. d2_RefreshNetLobbyChatLog loops until a 0 return, so it keeps reading memory past the ring. This follows from the C bodies, which are RELOC matches in all three editions; the behaviour was not observed in the running game.
- The record layout: chat text at +0 (0x40 bytes), the sender's formatted name at +0x40, the target id at +0x64 and the scene entry id at +0x68 (lb_AppendChatLog stores at 0x004cdfb5 and 0x004cdfbb). The refresh prints a whisper form with the local player's name when the target id is set and matches the local player.
