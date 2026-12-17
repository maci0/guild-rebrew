# BMP pixel loader with RLE8 decoder

Generated from [`data/ui/ui-bmp-rle8-decode.json`](../../data/ui/ui-bmp-rle8-decode.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Loads the pixel data of an 8 bit BMP file into a caller buffer. Uncompressed files are read in one block. RLE8 files are decoded pair by pair: a nonzero first byte is a run, a zero first byte is an escape whose second byte selects end of line, end of bitmap, a position delta or a literal run. The rows can be flipped afterwards.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-bmp-rle8-decode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 12 | `rowIndex, rowOffset, rlePair` |

Reviewed: a second reader compared every transition with the code.

![BMP pixel loader with RLE8 decoder](../../svg/ui/ui-bmp-rle8-decode.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "RLE8 decode loop" as s1
    state "Loop test" as s2
    state "Close and flip" as s3
    [*] --> s0
    s0 --> s0: load [!fileOk]
    s0 --> s2: load [compression == 1]
    s0 --> s3: load
    s1 --> s2: pair [count != 0]
    s1 --> s2: pair [code == 0]
    s1 --> s2: pair [code == 1]
    s1 --> s2: pair [code == 2]
    s1 --> s2: pair
    s2 --> s1: [row ＜ abs(height)]
    s2 --> s3
    s3 --> s0: [flipRows && height ＞ 0]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No load is running. |  |
| RLE8 decode loop |  | normal | Reads one pair per pass while row < abs(height). |  |
| Loop test |  | choice | While test of the decode loop: row < abs(biHeight). |  |
| Close and flip |  | choice | After the pixel read: close the file and flip the rows if asked. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | load | `!fileOk` | Idle | The file could not be opened: return 0 without touching the buffer. | `ret = 0` |  | `d2_GetBMPData.c:101` |
| 1 | Idle | load | `compression == 1` | Loop test | Header: 0x28 bytes from offset 0x0e. biClrUsed 0 counts as 0x100. The pixel data starts at biClrUsed * 4 + 0x36. | `row = 0`<br>`col = 0`<br>`flipped = 0` | `fopen` `fseek` `fread` | `d2_GetBMPData.c:30` |
| 2 | Idle | load |  | Close and flip | Not RLE8: one fread of biWidth items of biHeight bytes. | `flipped = 0` | `fopen` `fseek` `fread` | `d2_GetBMPData.c:77` |
| 3 | RLE8 decode loop | pair | `count != 0` | Loop test | Encoded run: count bytes of color code at buffer[width * row + col]. | `col += count` | `memset` | `d2_GetBMPData.c:71` |
| 4 | RLE8 decode loop | pair | `code == 0` | Loop test | The current row of the picture is complete and decoding goes on with the next row. This is escape 0, end of line. | `col = 0`<br>`row++` |  | `d2_GetBMPData.c:37` |
| 5 | RLE8 decode loop | pair | `code == 1` | Loop test | Escape 1, end of bitmap: in d2_GetBMPData rowIndex jumps to the signed biHeight. vfs_LoadBmpBuffer sets the column to 0 and the row to abs(biHeight) instead (0x0040194a). | `row = height` |  | `d2_GetBMPData.c:41` |
| 6 | RLE8 decode loop | pair | `code == 2` | Loop test | Escape 2, delta: a second pair gives the column and row offsets. | `col += dx`<br>`row += dy` | `fread` | `d2_GetBMPData.c:44` |
| 7 | RLE8 decode loop | pair |  | Loop test | Escape 3 to 255, literal run: code bytes are read into the buffer. An odd code reads code + 1 bytes to consume the pad byte. | `col += code` | `fread` | `d2_GetBMPData.c:49` |
| 8 | Loop test | automatic | `row < abs(height)` | RLE8 decode loop | More rows remain: read the next pair. |  |  | `d2_GetBMPData.c:33` |
| 9 | Loop test | automatic |  | Close and flip | All rows are done or end of bitmap was read: leave the loop. |  |  | `d2_GetBMPData.c:33` |
| 10 | Close and flip | automatic | `flipRows && height > 0` | Idle | Row i is swapped with row height - 1 - i for the first height / 2 rows through a temporary row allocated with tag str_gfx_tGetBMPData. | `flipped = 1`<br>`ret = 1` | `fclose` `m_alloc` `memcpy` `m_FreeTracked` | `d2_GetBMPData.c:80` |
| 11 | Close and flip | automatic |  | Idle | No flip requested or the height is not positive: close the file and return 1. | `ret = 1` | `fclose` | `d2_GetBMPData.c:99` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | d2_GetBMPData(path, buffer, flipRows) | The game needs the pixels of an 8 bit BMP picture from disk. |
| `pair` | Read next 2 byte pair | Set count and code first, and dx and dy for escape 2. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fileOk` | input | bool | 1 |  | fopen(path, "rb") returned a file. The path and the mode are narrow strings. |
| `compression` | input | int | 1 | 0 = 0 BI_RGB, 1 = 1 BI_RLE8 | biCompression from the header read at file offset 0x0e. |
| `height` | input | int | 4 |  | biHeight. The decode loop runs while rowIndex < abs(biHeight). |
| `flipRows` | input | bool | 0 |  | Third argument. |
| `count` | input | int | 3 | 0..255 | First byte of the next pair. |
| `code` | input | int | 0 | 0..255 | Second byte of the next pair: the color of a run, or the escape code when count is 0. |
| `dx` | input | int | 0 | 0..255 | First byte of the extra pair read by escape 2. |
| `dy` | input | int | 0 | 0..255 | Second byte of the extra pair read by escape 2. |
| `row` | internal | int | 0 |  | Picture row that is being filled, counted from 0 (rowIndex). |
| `col` | internal | int | 0 |  | Position inside the current row in pixels (rowOffset). |
| `flipped` | output | bool | 0 |  | The rows were swapped top to bottom. |
| `ret` | output | int | 0 |  | Return value: 1 loaded, 0 file not found. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_GetBMPData` | C source | RELOC | GOLDTL `0x004754b0` | [`d2_GetBMPData.c`](../../../../src/Develop/Units/m_alloc/d2_GetBMPData.c) |
| `vfs_LoadBmpBuffer` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00401650` | [`vfs_low.c`](../../../../src/Develop/Units/vfs/vfs_low.c) |

## Notes

- In d2_GetBMPData end of bitmap sets rowIndex to the signed biHeight while the loop compares against abs(biHeight). For a top-down file (negative height) its loop would not end on that escape. vfs_LoadBmpBuffer uses abs(biHeight) there and ends.
- The decoder does not bound col or row against the buffer size.
- The open call at 0x004754be goes to 0x0064e2f9, which pushes share mode 0x40 and calls __fsopen 0x0064e2c8; that calls __openfile 0x00656f4b, which parses the mode a byte at a time (0x00656f64). So the call is fopen with a narrow path and the narrow mode "rb" at 0x006750e8 (bytes 72 62 00). The library listing names 0x0064e2f9 __wfopen because fopen and _wfopen have the same bytes apart from the call target.
- The function has a GOLDTL address only.
- vfs_LoadBmpBuffer is SIZE_MISMATCH. Its decode loop was read in native code (GOLDTL 0x004018b1 to 0x004019d6: pair read 0x004018ba, escape 0 at 0x00401959, escape 1 at 0x0040194a, escape 2 at 0x0040191a, literal run reading code + (code & 1) bytes at 0x004018e2, encoded run at 0x0040195f, loop test 0x004019d4) and matches the transitions except escape 1. The C source shows the same loop at vfs_low.c:409 to vfs_low.c:436.
- The loop does not check the column against the bitmap width or the result of the read call. A damaged file can write outside the row.
- Only biPlanes == 1 with 24 bit uncompressed or 8 bit (uncompressed or RLE8) bitmaps are accepted (vfs_low.c:341 to vfs_low.c:347). Header checks, palette conversion and the vertical flip around the loop were read in C only and are not modeled.
- GOLD 0x004014d0 and GOLDDETL 0x004014d0 hold the same function.
