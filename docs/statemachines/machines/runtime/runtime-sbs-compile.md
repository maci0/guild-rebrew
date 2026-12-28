# Sound sample bank compile

Generated from [`data/runtime/runtime-sbs-compile.json`](../../data/runtime/runtime-sbs-compile.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

sbs_Compile turns the loaded sample bank description into one memory block that the sound code plays from. It drops the previous bank, measures all sample files, allocates the block, writes a directory with one entry per single sample and per sample set and loads every sample file into the block. The file sits under Units/m_alloc by address, it is sound code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-sbs-compile)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Sound sample bank compile](../../svg/runtime/runtime-sbs-compile.svg)

```mermaid
stateDiagram-v2
    state "No compile running" as s0
    state "Check the description" as s1
    state "Measure the samples" as s2
    state "Allocate the bank block" as s3
    state "Fill directory and load samples" as s4
    [*] --> s0
    s0 --> s1: compile
    s1 --> s0: [!has_description]
    s1 --> s2
    s2 --> s0: [!sizes_ok]
    s2 --> s3
    s3 --> s0: [!alloc_ok]
    s3 --> s4
    s4 --> s0: [!samples_ok]
    s4 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No compile running |  | initial | The sound code uses whatever bank the last compile left. |  |
| Check the description |  | choice | The previous bank was released. A compile needs a parsed description. |  |
| Measure the samples |  | choice | Single samples and sets are counted and each file size is looked up to size the block. |  |
| Allocate the bank block |  | choice | One block takes the 0x144 byte header, the directory with 0x40 bytes per entry and all sample data. |  |
| Fill directory and load samples |  | choice | Single samples become directory entries of type 1, sets become entries of type 2 with one 12 byte record per member. In file names the text %lang is replaced by the language name. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No compile running | compile |  | Check the description | A compile always starts by dropping the bank in memory. | `bank_ready = 0`<br>`ret = 0` | `sb_UnloadSampleBank` | `0x004248b5` |
| 1 | Check the description | automatic | `!has_description` | No compile running | No description was loaded, so there is nothing to compile. | `ret = -1` |  | `0x004248c4` |
| 2 | Check the description | automatic |  | Measure the samples | The description is walked to count entries and to refresh the sample sizes for the language. |  | `sbs_CountRootSamples` `sbs_CountSets` `sbs_UpdateSampleSizes` | `0x004248e6` |
| 3 | Measure the samples | automatic | `!sizes_ok` | No compile running | A sample file is missing or unreadable. The compile fails before any memory is taken. | `ret = -1` |  | `0x004248f3` |
| 4 | Measure the samples | automatic |  | Allocate the bank block | The total size is known and the block requested. |  | `sbs_GetPhysicalSize` `m_alloc` | `0x004248f4` |
| 5 | Allocate the bank block | automatic | `!alloc_ok` | No compile running | No memory for the bank. The function still returns 0, so the caller cannot tell this from success. | `ret = 0` |  | `0x00424910` |
| 6 | Allocate the bank block | automatic |  | Fill directory and load samples | The header gets the bank name and the entry count, and the memory use counter grows by the block size. |  | `strncpy` | `0x00424901` |
| 7 | Fill directory and load samples | automatic | `!samples_ok` | No compile running | A single sample path has no backslash or extension or a base name of 0x32 bytes or more, a sample has an unknown audio format, or its file cannot be read. The half built bank is released again. | `ret = -1` | `sbs_GetCompiledSampleName` `sbs_GetCompiledSampleType` `sbs_CopyFileDataToSample` `sb_UnloadSampleBank` | `0x00424dad` |
| 8 | Fill directory and load samples | automatic |  | No compile running | All single samples (loop from 0x00424a29) and all sets (loop from 0x00424bdf) are loaded. The game has its sound effects in memory. | `ret = 0`<br>`bank_ready = 1` | `sbs_GetCompiledSampleName` `sbs_GetCompiledSampleType` `sbs_CopyFileDataToSample` `sbs_SamplesInVariationCount` `sbs_CalcSetDataSize` | `0x00424dd0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `compile` | sbs_Compile(language) | The sound setup builds the bank for the given language name. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_description` | input | bool | 1 |  | sbs_BankManager is set: a bank description was parsed before. |
| `sizes_ok` | input | bool | 1 |  | sbs_UpdateSampleSizes could measure every sample file. |
| `alloc_ok` | input | bool | 1 |  | m_alloc returns the block. |
| `samples_ok` | input | bool | 1 |  | Every single sample has a base name that fits the 0x32 byte directory field (sbs_GetCompiledSampleName finds a backslash and a dot), every sample has a known audio format and its file could be read. |
| `ret` | output | int | 0 |  | Return value: 0 or -1. |
| `bank_ready` | output | bool | 0 |  | sb_BankListHead points at a complete bank. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sbs_Compile` | native disassembly | EXACT | GOLDTL `0x004248a0` | [`sb.c`](../../../../src/Develop/Units/sfx/sb.c) |

## Sub-machines

- [Sample bank description and unsaved edit counter](runtime-sbs-bank-edits.md): The sample bank editor functions keep one bank description in sbs_BankManager and count edits in sbs_BankCount. Creating a bank, adding or removing samples and sets and renaming raise the counter, writing the bank as text resets it to 0 and destroying the bank clears both. sbs_GetSBCount reports the counter. Outside the sbs_ functions only sb_ShutdownAudio calls one of them (sbs_DestroySampleBank), and nothing in src/Develop calls sb_ShutdownAudio.

## Notes

- sbs_Compile was SIZE_MISMATCH when this was read. Call order, both early returns, the allocation failure path and the final release on -1 were read from the native code at the addresses cited. The C source shows the same structure at sbs_Compile:24 to sbs_Compile:176.
- Unverified remainder: the offset arithmetic inside the two load loops (0x00424a29 to 0x00424d4b) was read in the C source only.
- The first load loop stops at the first failing sample. The set loop keeps walking sets only while the result is 0 (sbs_Compile:79, sbs_Compile:116).
- Directory entry layout from the C source: +0 data offset, +4 name (0x32 bytes), +0x36 type, +0x38 and +0x3c cleared.
