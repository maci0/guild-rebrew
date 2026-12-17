# Open mode letters

Generated from [`data/runtime/runtime-vfs-open-mode-flags.json`](../../data/runtime/runtime-vfs-open-mode-flags.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md)

vfs_Tfopen reads its mode string one letter at a time, ignoring case and unknown letters. The letters set three options: direction (R or W), binary or text (B or T) and gzip layer on or off (Z or N). Later letters override earlier ones.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-open-mode-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Open mode letters](../../svg/runtime/runtime-vfs-open-mode-flags.svg)

```mermaid
stateDiagram-v2
    state "Read" as s0
    state "Write" as s1
    [*] --> s0
    s0 --> s0: begin
    s1 --> s0: begin
    s0 --> s1: letter-w
    s1 --> s1: letter-w
    s1 --> s0: letter-r
    s0 --> s0: letter-r
    s0 --> s0: letter-b
    s0 --> s0: letter-t
    s0 --> s0: letter-z
    s0 --> s0: letter-n
    s1 --> s1: letter-b
    s1 --> s1: letter-t
    s1 --> s1: letter-z
    s1 --> s1: letter-n
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read | `read == 1` | initial | The file will be looked up in the directory tree and opened for reading. This is the default without any letter. |  |
| Write | `read == 0` | normal | The file will be created on disk below the data root, with missing folders made first. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read | begin |  | Read | Defaults for a new call: read, binary, gzip layer on. | `read = 1`<br>`binary = 1`<br>`packed = 1` |  | `0x0042ff90` |
| 1 | Write | begin |  | Read | Defaults for a new call: read, binary, gzip layer on. | `read = 1`<br>`binary = 1`<br>`packed = 1` |  | `0x0042ff90` |
| 2 | Read | letter-w |  | Write | W switches the call to writing. | `read = 0` |  | `0x0042ffe5` |
| 3 | Write | letter-w |  | Write | A repeated W changes nothing. |  |  | `0x0042ffe5` |
| 4 | Write | letter-r |  | Read | R after W switches the call back to reading. | `read = 1` |  | `0x0042ffda` |
| 5 | Read | letter-r |  | Read | A repeated R changes nothing. |  |  | `0x0042ffda` |
| 6 | Read | letter-b |  | Read | B asks for binary access, the default. | `binary = 1` |  | `0x0042ffcc` |
| 7 | Read | letter-t |  | Read | T asks for text access with line end translation. It is refused later for archive members. | `binary = 0` |  | `0x0042ffde` |
| 8 | Read | letter-z |  | Read | Z routes the file through the gzip layer, the default. | `packed = 1` |  | `0x0042ffe9` |
| 9 | Read | letter-n |  | Read | N turns the gzip layer off, so the bytes on disk are read or written as they are. | `packed = 0` |  | `0x0042ffd3` |
| 10 | Write | letter-b |  | Write | B asks for binary access, the default. | `binary = 1` |  | `0x0042ffcc` |
| 11 | Write | letter-t |  | Write | T asks for text access with line end translation. It is refused later for archive members. | `binary = 0` |  | `0x0042ffde` |
| 12 | Write | letter-z |  | Write | Z routes the file through the gzip layer, the default. | `packed = 1` |  | `0x0042ffe9` |
| 13 | Write | letter-n |  | Write | N turns the gzip layer off, so the bytes on disk are read or written as they are. | `packed = 0` |  | `0x0042ffd3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | Start of a mode string | A new vfs_Tfopen call starts from the defaults. |
| `letter-r` | Letter R | Open for reading. |
| `letter-w` | Letter W | Open for writing. |
| `letter-b` | Letter B | Binary access. |
| `letter-t` | Letter T | Text access. |
| `letter-z` | Letter Z | gzip layer on. |
| `letter-n` | Letter N | gzip layer off. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `binary` | output | bool | 1 |  | Binary access. Stored as mask 2 of the stream mode byte (+0x13c). |
| `packed` | output | bool | 1 |  | gzip layer in use. Stored as mask 8 of the stream mode byte (+0x13c). |
| `read` | output | bool | 1 |  | Direction. Stored as mask 1 of the stream mode byte (+0x13c). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_Tfopen` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0042ff50` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_OpenStream` | C source | RELOC | GOLDTL `0x00430cb0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Notes

- The letter switch is a jump table at 0x00430540 with the index bytes at 0x0043055c, applied to toupper of each character.
- vfs_OpenStream knows only R, W, Z and N (vfs.c:2843). There Z and N also switch off the gzip header autodetection of read streams.
- Fast chunk and net save code use "rb".
