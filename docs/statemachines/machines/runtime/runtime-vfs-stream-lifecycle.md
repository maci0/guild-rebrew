# Stream handle lifecycle

Generated from [`data/runtime/runtime-vfs-stream-lifecycle.json`](../../data/runtime/runtime-vfs-stream-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md)

A stream is a 0x140 byte record from the stream pool that stands for one open game file or one memory buffer. vfs_Tfopen opens a file by virtual path as a plain file, a gzip file or a zip member. vfs_OpenStream wraps a memory buffer for raw or deflate coded access. CloseVfsStream releases whatever the stream holds.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-stream-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 10 | 29 | `stream[0x13c]` |

Reviewed: a second reader compared every transition with the code.

![Stream handle lifecycle](../../svg/runtime/runtime-vfs-stream-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No stream" as s0
    state "Reading a plain file" as s1
    state "Reading through gzip" as s2
    state "Reading an archive member" as s3
    state "Writing a plain file" as s4
    state "Writing through gzip" as s5
    state "Reading a raw memory buffer" as s6
    state "Inflating a memory buffer" as s7
    state "Writing a raw memory buffer" as s8
    state "Deflating into a memory buffer" as s9
    [*] --> s0
    s0 --> s0: fopen [!args_ok]
    s0 --> s0: fopen [want_read && !found]
    s0 --> s0: fopen [want_read && in_archive && !binary]
    s0 --> s0: fopen [want_read && in_archive && !member_ok]
    s0 --> s3: fopen [want_read && in_archive]
    s0 --> s0: fopen [want_read && !handle_ok]
    s0 --> s2: fopen [want_read && packed]
    s0 --> s1: fopen [want_read]
    s0 --> s0: fopen [(!found || in_archive) && !dirs_ok]
    s0 --> s0: fopen [!handle_ok]
    s0 --> s5: fopen [packed]
    s0 --> s4: fopen
    s0 --> s0: open-memory [!mem_valid]
    s0 --> s0: open-memory [!zlib_ok && ((want_read && ((mem_auto && mem_si…]
    s0 --> s7: open-memory [want_read && ((mem_auto && mem_size ＞ 10 && mem…]
    s0 --> s6: open-memory [want_read]
    s0 --> s0: open-memory [packed && mem_size ＜ 18]
    s0 --> s9: open-memory [packed]
    s0 --> s8: open-memory
    s1 --> s0: close
    s2 --> s0: close
    s3 --> s0: close
    s4 --> s0: close
    s5 --> s0: close
    s6 --> s0: close
    s7 --> s0: close
    s8 --> s0: close
    s9 --> s0: close
    s0 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No stream |  | initial | The caller holds no stream. The mode string of the next open call decides which kind it gets. | [Open mode letters](runtime-vfs-open-mode-flags.md) |
| Reading a plain file | `mode & 0x39 == 0x01` | normal | A file on disk opened with fopen in "rb" or "rt" mode. | [Stream read dispatch](runtime-vfs-read-dispatch.md) |
| Reading through gzip | `mode & 0x39 == 0x09` | normal | A file on disk opened with gzopen. Compressed files are inflated on the fly and plain files pass through unchanged. The 3D loader scans its asset files this way. | [Fast chunk scan in an asset file](runtime-vfs-fast-chunk-scan.md) |
| Reading an archive member | `mode & 0x11 == 0x11` | normal | A member of one of the .BIN archives. The archive stays open for as long as the stream lives. | [Stream seek dispatch](runtime-vfs-seek-dispatch.md) |
| Writing a plain file | `mode & 0x29 == 0x00` | normal | A file on disk opened with fopen in "wb" or "wt" mode. | [Stream write dispatch](runtime-vfs-write-dispatch.md) |
| Writing through gzip | `mode & 0x29 == 0x08` | normal | A file on disk opened with gzopen for writing. Everything written is gzip compressed. |  |
| Reading a raw memory buffer | `mode & 0x29 == 0x21` | normal | Reads copy bytes out of the caller's buffer until it is used up. |  |
| Inflating a memory buffer | `mode & 0x29 == 0x29` | normal | The buffer holds gzip data. Reads run zlib inflate over it, starting after the 10 byte gzip header. |  |
| Writing a raw memory buffer | `mode & 0x29 == 0x20` | normal | Data is collected in memory instead of a file. Writes copy bytes into the caller's buffer until it is full. Closing returns the number of bytes written. |  |
| Deflating into a memory buffer | `mode & 0x29 == 0x28` | normal | Data is collected in memory in compressed form. Writes go into the caller's buffer behind a 10 byte gzip header. Closing appends checksum and length and returns the compressed size. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No stream | fopen | `!args_ok` | No stream | A null or empty path, a null mode string or a null root is refused before the mode is parsed. | `ret = 0`<br>`err = 2` |  | `0x0042ff69` |
| 1 | No stream | fopen | `want_read && !found` | No stream | The path is not in the directory tree. The text "vfs_Tfopen: Could not find ..." is formatted and the caller gets no stream. | `ret = 0`<br>`err = 2` | `vfs_LookupPath` `sprintf` | `0x00430018` |
| 2 | No stream | fopen | `want_read && in_archive && !binary` | No stream | Text mode is not supported for archive members. The message "Unsupported Read-Mode in vfs:Open (textfile inside zip)" is reported. | `ret = 0`<br>`err = 1` | `ReportMessage` | `0x00430031` |
| 3 | No stream | fopen | `want_read && in_archive && !member_ok` | No stream | The archive cannot be opened or the member is not where the tree says. Treated as file not found. | `ret = 0`<br>`err = 2` | `unzOpen` `unzClose` | `0x00430272` |
| 4 | No stream | fopen | `want_read && in_archive` | Reading an archive member | The archive named by the entry is opened, the member is reached by its recorded position (or by walking the archive when no position is recorded) and a stream is created with the zip and first-read bits set. | `open_count++`<br>`ret = 1`<br>`err = 0` | `unzOpen` `unzGoToFilePos` `unzGetCurrentFileInfo` `unzOpenCurrentFile` `m_PoolAlloc` | `0x004301a0` |
| 5 | No stream | fopen | `want_read && !handle_ok` | No stream | The file is listed in the tree but cannot be opened on disk. Treated as file not found. | `ret = 0`<br>`err = 2` |  | `0x00430272` |
| 6 | No stream | fopen | `want_read && packed` | Reading through gzip | Default read mode: the file on disk is opened through the gzip layer. | `open_count++`<br>`ret = 1`<br>`err = 0` | `gzopen` `m_PoolAlloc` | `0x004302f3` |
| 7 | No stream | fopen | `want_read` | Reading a plain file | A file on disk is opened for reading without unpacking. Mode letter N selects the plain C file functions. | `open_count++`<br>`ret = 1`<br>`err = 0` | `fopen` `m_PoolAlloc` | `0x004302fa` |
| 8 | No stream | fopen | `(!found \|\| in_archive) && !dirs_ok` | No stream | A new file needs folders that cannot be created. The caller gets no stream. | `ret = 0`<br>`err = 3` | `vfs_MakeDirs` | `0x00430408` |
| 9 | No stream | fopen | `!handle_ok` | No stream | The file cannot be created on disk, for example because it is write protected. | `ret = 0`<br>`err = 3` |  | `0x004304cf` |
| 10 | No stream | fopen | `packed` | Writing through gzip | A new file is created and everything written to it will be compressed. This is the default Z mode: the tree entry is pointed at the file on disk and the file is created through the gzip layer. vfs_MakeDirs runs unless the name is already a loose file, and vfs_AddFilePath only for a name that is not yet in the tree. | `open_count++`<br>`ret = 1`<br>`err = 0` | `vfs_LookupPath` `vfs_MakeDirs` `vfs_AddFilePath` `gzopen` `m_PoolAlloc` | `0x004304bc` |
| 11 | No stream | fopen |  | Writing a plain file | A new file is created and written without compression. Mode letter N selects the plain C file functions. vfs_MakeDirs runs unless the name is already a loose file, and vfs_AddFilePath only for a name that is not yet in the tree. | `open_count++`<br>`ret = 1`<br>`err = 0` | `vfs_LookupPath` `vfs_MakeDirs` `vfs_AddFilePath` `fopen` `m_PoolAlloc` | `0x004304c3` |
| 12 | No stream | open-memory | `!mem_valid` | No stream | A null buffer or a size of 0 or less is refused before a stream is allocated. | `ret = 0`<br>`err = 4` |  | `vfs_OpenStream:14` |
| 13 | No stream | open-memory | `!zlib_ok && ((want_read && ((mem_auto && mem_size > 10 && mem_gzip) \|\| (!mem_auto && packed))) \|\| (!want_read && packed && mem_size >= 18))` | No stream | zlib cannot be set up, so the fresh stream record is returned to the pool. | `ret = 0`<br>`err = 4` | `m_PoolAlloc` `m_pool_free` | `vfs_OpenStream:112` |
| 14 | No stream | open-memory | `want_read && ((mem_auto && mem_size > 10 && mem_gzip) \|\| (!mem_auto && packed))` | Inflating a memory buffer | The buffer holds gzip data, detected by its magic bytes or demanded with Z. Inflate starts behind the 10 byte header. | `open_count++`<br>`ret = 1`<br>`err = 0` | `m_PoolAlloc` `inflateInit2_` | `vfs_OpenStream:61` |
| 15 | No stream | open-memory | `want_read` | Reading a raw memory buffer | The buffer is read as it is: mode N, a buffer of 10 bytes or less, or no gzip magic. | `open_count++`<br>`ret = 1`<br>`err = 0` | `m_PoolAlloc` | `vfs_OpenStream:56` |
| 16 | No stream | open-memory | `packed && mem_size < 18` | No stream | A compressed write needs room for the 10 byte gzip header and the 8 byte trailer. A smaller buffer is refused. | `ret = 0`<br>`err = 4` | `m_PoolAlloc` `m_pool_free` | `vfs_OpenStream:73` |
| 17 | No stream | open-memory | `packed` | Deflating into a memory buffer | Compressed write into memory: a gzip header is stored at the start of the buffer and deflate is set up for the rest. | `open_count++`<br>`ret = 1`<br>`err = 0` | `m_PoolAlloc` `deflateInit2_` | `vfs_OpenStream:72` |
| 18 | No stream | open-memory |  | Writing a raw memory buffer | Raw write into memory, mode letters W and N. | `open_count++`<br>`ret = 1`<br>`err = 0` | `m_PoolAlloc` | `vfs_OpenStream:99` |
| 19 | Reading a plain file | close |  | No stream | The C file is closed. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `fclose` `m_pool_free` | `CloseVfsStream:55` |
| 20 | Reading through gzip | close |  | No stream | The gzip file is closed. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `gzclose` `m_pool_free` | `CloseVfsStream:52` |
| 21 | Reading an archive member | close |  | No stream | The member and its archive are closed. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `unzCloseCurrentFile` `unzClose` `m_pool_free` | `CloseVfsStream:48` |
| 22 | Writing a plain file | close |  | No stream | The written file is flushed and closed. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `fclose` `m_pool_free` | `CloseVfsStream:55` |
| 23 | Writing through gzip | close |  | No stream | The gzip file is finished and closed. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `gzclose` `m_pool_free` | `CloseVfsStream:52` |
| 24 | Reading a raw memory buffer | close |  | No stream | The caller keeps its buffer. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `m_pool_free` | `CloseVfsStream:59` |
| 25 | Inflating a memory buffer | close |  | No stream | The inflate state is released. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 0` | `inflateEnd` `m_pool_free` | `CloseVfsStream:13` |
| 26 | Writing a raw memory buffer | close |  | No stream | The close call returns how many bytes were written into the buffer. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 1` | `m_pool_free` | `CloseVfsStream:41` |
| 27 | Deflating into a memory buffer | close |  | No stream | Deflate is finished, the checksum and the uncompressed length are appended when 8 bytes are left, and the close call returns the compressed size. The stream record goes back to the stream pool and the open stream counter drops by one. | `open_count--`<br>`ret = 1` | `deflate` `deflateEnd` `m_pool_free` | `CloseVfsStream:16` |
| 28 | No stream | close |  | No stream | Closing a null stream does nothing. | `ret = 0` |  | `CloseVfsStream:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `fopen` | vfs_Tfopen(path, mode, root) | Game code opens a file by its path below the data root. |
| `open-memory` | vfs_OpenStream(buf, size, mode) | Game code wraps a memory buffer as a stream, for example a network packet or a save block. |
| `close` | CloseVfsStream(stream) | Game code is done with the stream. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `args_ok` | input | bool | 1 |  | vfs_Tfopen got a non-null, non-empty path, a mode string and a root directory. |
| `want_read` | input | bool | 1 |  | Mode letter R (default) or W. |
| `binary` | input | bool | 1 |  | Mode letter B (default) or T for text. |
| `packed` | input | bool | 1 |  | Mode letter Z (default) or N. Z selects the gzip functions, which also read plain files. |
| `found` | input | bool | 1 |  | The path resolves to an entry of the directory tree. |
| `in_archive` | input | bool | 0 |  | The entry is a member of an archive (source != 0). |
| `member_ok` | input | bool | 1 |  | The archive opens and the member is located and opened inside it. |
| `handle_ok` | input | bool | 1 |  | fopen or gzopen returns a handle. |
| `dirs_ok` | input | bool | 1 |  | vfs_MakeDirs can create the folders for a new file. |
| `mem_valid` | input | bool | 1 |  | vfs_OpenStream got a buffer pointer and a size above 0. |
| `mem_size` | input | int | 64 | 0.. | Size of the memory buffer in bytes. |
| `mem_auto` | input | bool | 1 |  | Neither N nor Z was given to vfs_OpenStream, so a read stream detects gzip data by its header. |
| `mem_gzip` | input | bool | 0 |  | The buffer starts with the gzip magic bytes 0x1f 0x8b. |
| `zlib_ok` | input | bool | 1 |  | inflateInit2_ or deflateInit2_ succeeds. |
| `open_count` | internal | int | 0 |  | vfs_OpenStreamCount. |
| `ret` | output | int | 0 |  | 1 when the open call returned a stream, 0 for a null result. |
| `err` | output | int | 0 | 0 = no error, 1 = text mode requested for an archive member, 2 = file not found or not openable, 3 = cannot create the file for writing, 4 = bad buffer or zlib setup failed | Why an open failed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_Tfopen` | native disassembly | RELOC | GOLDTL `0x0042ff50` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_OpenStream` | C source | RELOC | GOLDTL `0x00430cb0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `CloseVfsStream` | C source | RELOC | GOLDTL `0x00430580` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_OpenStream` | native disassembly | RELOC | GOLD `0x004311d0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Sub-machines

- [Fast chunk scan in an asset file](runtime-vfs-fast-chunk-scan.md): Asset files are a list of tagged chunks. vfs_OpenFastChunk and vfs_SeekFastChunkOffset open such a file and step from chunk to chunk until they meet the chunk with id 0xfab50005, the precomputed (fast) form of the asset. The first function returns the stream positioned inside that chunk, the second returns the file position of the chunk and closes the file.
- [Open mode letters](runtime-vfs-open-mode-flags.md): vfs_Tfopen reads its mode string one letter at a time, ignoring case and unknown letters. The letters set three options: direction (R or W), binary or text (B or T) and gzip layer on or off (Z or N). Later letters override earlier ones.
- [Stream read dispatch](runtime-vfs-read-dispatch.md): vfs_ReadData checks the stream and the request and then reads through the back end named by the stream mode byte: zlib inflate, memory copy, zip member, gzip file or C file. The return value is the number of bytes or items read, or -1 for a bad call.
- [Stream seek dispatch](runtime-vfs-seek-dispatch.md): vfs_fseek moves the read position. Plain and gzip files use their library seek. A zip member cannot seek, so the function reads and discards bytes to move forward and reopens the member to move backward. Memory streams and write streams are not supported.
- [Stream write dispatch](runtime-vfs-write-dispatch.md): vfs_fwrite checks the stream and the request and then writes through the back end named by the stream mode byte: zlib deflate into memory, memory copy, gzip file or C file.

## Notes

- The transitions of the fopen event cite the native code of vfs_Tfopen, which was compared with the C branch by branch: argument checks 0x0042ff69 to 0x0042ff90, lookup 0x0043000c, stream flag writes 0x004301b5 (zip), 0x0043032e (file), 0x00430346 (read streams) and 0x00430507 (write streams).
- When the lookup still fails after the new name was added, the write branch reports "vfs_Tfopen: Could write to ..." through ReportMessage (0x0043050e). This case has no input in the model.
- The "Could not find" text is formatted but not reported in the client build.
- GOLD: the memory open function is vfs_OpenStream at 0x004311d0. Its letter jump table (0x00431464), pool allocation (0x0043125f) and cleanup (0x004313d0) match vfs_OpenStream.
- Mode byte at stream + 0x13c: mask 1 read, mask 2 binary, mask 4 first read not yet probed, mask 8 compressed, mask 0x10 zip member, mask 0x20 memory.
- On close with ret = 1 the real return value is the byte count at stream + 0x114.
- Zip member open: when unzGoToFilePos succeeds but the member name read back differs from the entry, the native code skips unzOpenCurrentFile and still returns a stream (0x0043017f jumps to 0x0043018c, which tests only the unzGoToFilePos result); reads of that stream then fail.
- A write open marks the directory entry as written before fopen or gzopen runs, so a failed create still leaves the entry changed (see runtime-vfs-file-entry-override).
