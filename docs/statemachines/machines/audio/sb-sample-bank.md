# Sound effect sample bank

Generated from [`data/audio/sb-sample-bank.json`](../../data/audio/sb-sample-bank.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md)

One sample bank (.sbf file) in the list at sb_BankListHead. sb_LoadSampleBank reads the bank header and its sample slots once and counts further loads of the same path as references; sb_ReleaseSampleBank drops one reference and frees the bank with the last one. The sound data of each sample is read on demand by sb_LoadEntry and evicted oldest first by sb_EnsureSampleMemory when sb_MaxSampleMemory would be exceeded.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/sb-sample-bank)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 12 | `bank->reference_count` |

Reviewed: a second reader compared every transition with the code.

![Sound effect sample bank](../../svg/audio/sb-sample-bank.svg)

```mermaid
stateDiagram-v2
    state "Not loaded" as s0
    state "Loaded" as s1
    [*] --> s0
    s0 --> s0: load [!driver_open]
    s0 --> s0: load [driver_open && !file_ok]
    s0 --> s1: load [driver_open && file_ok]
    s1 --> s1: load [driver_open]
    s0 --> s0: release [driver_open]
    s1 --> s1: release [!driver_open]
    s1 --> s1: release [refs ＞ 1]
    s1 --> s0: release [refs ≤ 1]
    s1 --> s0: release-all [driver_open]
    s1 --> s1: load-entry [driver_open && loaded ＜ sample_count]
    s1 --> s1: evict [loaded ＞ 0 && !oldest_in_use]
    s1 --> s1: evict [loaded == 0 || oldest_in_use]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not loaded |  | initial | No record for this bank path is in the bank list. Lookups by name or path find nothing. |  |
| Loaded |  | normal | The bank record with all sample names, types and file offsets is in the list and counts toward MemUsed. Sound data of single samples comes and goes independently. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not loaded | load | `!driver_open` | Not loaded | Without a sound effect driver the caller gets the shared null bank and nothing is read. |  |  | `sb_LoadSampleBank.c:23` |
| 1 | Not loaded | load | `driver_open && !file_ok` | Not loaded | The file is missing or short, or the record cannot be allocated. The caller gets 0; a missing file only formats an error text that is never shown. |  | `fopen` `m_alloc` `m_FreeTracked` | `sb_LoadSampleBank.c:30` |
| 2 | Not loaded | load | `driver_open && file_ok` | Loaded | The bank is appended to the end of the list with one reference. With preload every sample's sound data is read at once. | `refs = 1`<br>`loaded = preload ? sample_count : 0` | `fopen` `m_alloc` `sb_GetLastBank` `sb_LoadEntry` | `sb_LoadSampleBank.c:55` |
| 3 | Loaded | load | `driver_open` | Loaded | A bank whose stored path contains the requested name is already loaded; it gains a reference and the file is not read again. | `refs++` | `sb_FindBankByPath` | `sb_LoadSampleBank.c:75` |
| 4 | Not loaded | release | `driver_open` | Not loaded | The handle is not in the list; nothing happens. | `ret = 0` |  | `sb_FindVoiceBySample.c:168` |
| 5 | Loaded | release | `!driver_open` | Loaded | Without a sound effect driver release does nothing and reports 1. | `ret = 1` |  | `sb_FindVoiceBySample.c:150` |
| 6 | Loaded | release | `refs > 1` | Loaded | Another user still holds the bank, so only the reference count drops. | `refs--`<br>`ret = 0` |  | `sb_FindVoiceBySample.c:170` |
| 7 | Loaded | release | `refs <= 1` | Not loaded | The last user lets go: the bank leaves the list, every voice attached to one of its loaded samples, playing or not, is ended with sb_StopVoice(voice, 0) and detached, all loaded sound data and the record are freed and MemUsed drops. | `refs = 0`<br>`loaded = 0`<br>`ret = 0` | `sb_FindVoiceBySample` `sb_StopVoice` `m_FreeTracked` | `sb_FindVoiceBySample.c:174` |
| 8 | Loaded | release-all | `driver_open` | Not loaded | At shutdown each bank is freed whatever its reference count, after stopping its voices and freeing its sound data; the list head is cleared. | `refs = 0`<br>`loaded = 0` | `sb_FindVoiceBySample` `sb_StopVoice` `m_FreeTracked` | `sb_FindVoiceBySample.c:238` |
| 9 | Loaded | load-entry | `driver_open && loaded < sample_count` | Loaded | The sample's sound data (one sound, or a group of variations) is read from the bank file; its last play tick is set to the current game time. | `loaded++`<br>`ret = 0` | `fopen` `sb_EnsureSampleMemory` `m_alloc` | `sb_LoadEntry.c:173` |
| 10 | Loaded | evict | `loaded > 0 && !oldest_in_use` | Loaded | The loaded sample played longest ago is freed and MemUsed drops; this repeats until the request fits. | `loaded--`<br>`ret = 0` | `sb_FindOldestUnusedSample` `m_FreeTracked` | `sb_EnsureSampleMemory.c:28` |
| 11 | Loaded | evict | `loaded == 0 \|\| oldest_in_use` | Loaded | The oldest loaded sample is still attached to a voice, or nothing is loaded, so no memory is freed and the request fails. | `ret = -1` | `sb_FindOldestUnusedSample` | `sb_EnsureSampleMemory.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | sb_LoadSampleBank(name, preload) | Game code needs the sounds of a bank: a building's worker comments and greetings, a cutscene, the combat scene. |
| `release` | sb_ReleaseSampleBank(bank) | Game code no longer needs a bank it loaded, for example when a cutscene or combat scene is cleaned up. |
| `release-all` | snd_ReleaseAllSampleBanks() | The sound system shuts down (d3snd_Shutdown) and every bank goes regardless of its references. |
| `load-entry` | sb_LoadEntry(bank, sample) | A voice is about to play a sample whose sound data is not in memory yet. |
| `evict` | sb_EnsureSampleMemory(bytes) | Loading sound data would exceed sb_MaxSampleMemory, so the least recently played loaded sample is dropped. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `driver_open` | input | bool | 1 |  | The sound effect wave driver sb_WaveDriver is open. Without it every bank function returns a dummy result and changes nothing. |
| `file_ok` | input | bool | 1 |  | The bank file under sb_SampleBasePath opens, its header and all sample slots are read and the bank record is allocated. |
| `preload` | input | bool | 0 |  | Second argument of sb_LoadSampleBank: read the sound data of every sample right after the bank is created. |
| `sample_count` | input | int | 8 | 0.. | Number of sample slots in the bank file header. |
| `oldest_in_use` | input | bool | 0 |  | A pool voice still points at the loaded sample with the lowest last_play_tick of all banks. |
| `refs` | internal | int | 0 | 0.. | bank->reference_count: how many loads of this bank path have not been released yet. |
| `loaded` | internal | int | 0 | 0.. | Sample slots of the bank whose sound data is in memory (loaded_payload set). |
| `ret` | output | int | 0 | 0 = done or bank not found, 1 = no wave driver (release only), -1 = failure | Result of the last release, entry load or memory request. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sb_LoadSampleBank` | C source | RELOC | GOLDTL `0x00422dc0` | [`sb_LoadSampleBank.c`](../../../../src/Develop/Units/m_alloc/sb_LoadSampleBank.c) |
| `sb_LoadSampleBankFromFile` | C source | RELOC | GOLD `0x00426950` | [`sb_LoadSampleBankFromFile.c`](../../../../src/Develop/Units/Msx/sb_LoadSampleBankFromFile.c) |
| `sb_ReleaseSampleBank` | C source | RELOC | GOLDTL `0x004230e0` | [`sb_FindVoiceBySample.c`](../../../../src/Develop/Units/Msx/sb_FindVoiceBySample.c) |
| `snd_ReleaseAllSampleBanks` | C source | RELOC | GOLDTL `0x004232f0` | [`sb_FindVoiceBySample.c`](../../../../src/Develop/Units/Msx/sb_FindVoiceBySample.c) |
| `sb_FindOldestUnusedSample` | C source | RELOC | GOLDTL `0x004227c0` | [`sb_FindVoiceBySample.c`](../../../../src/Develop/Units/Msx/sb_FindVoiceBySample.c) |
| `sb_EnsureSampleMemory` | C source | RELOC | GOLDTL `0x00422910` | [`sb_EnsureSampleMemory.c`](../../../../src/Develop/Units/Msx/sb_EnsureSampleMemory.c) |
| `sb_LoadEntry` | C source | RELOC | GOLDTL `0x00422ad0` | [`sb_LoadEntry.c`](../../../../src/Develop/Units/m_alloc/sb_LoadEntry.c) |

## Notes

- The model follows one bank. sb_FindOldestUnusedSample picks the loaded sample with the lowest last_play_tick across all banks, so an eviction may hit another bank than the one being loaded.
- sb_FindOldestUnusedSample tests (voice->playback_flags | 0x10) != 0 (sb_FindVoiceBySample.c:97), which is always true: as soon as any voice points at the chosen sample the search gives up and returns 0, and the following voice->sample = 0 (line 101) is never reached. It does not try the next oldest sample. The C is RELOC in all three editions, so the native code does the same.
- sb_LoadEntry allocates the sound data even when sb_EnsureSampleMemory fails (sb_LoadEntry.c:181 for single samples, line 229 for variation groups), so MemUsed can exceed sb_MaxSampleMemory. For a variation group the -1 from sb_EnsureSampleMemory becomes the return value although the data was loaded (line 229), so sb_StartVoice fails and that first play is silent; the next start finds the data in memory.
- sb_FindBankByPath matches with strstr on the stored full path, so a short name that is part of another loaded bank's path returns that bank and raises its count.
- sb_ReleaseSampleBank returns -1 when MemUsed is 0 or the handle is 0; with a loaded bank MemUsed includes its record, so this only catches null handles.
- GOLD keeps the loader as sb_LoadSampleBankFromFile (0x00426950) with the same body; GOLDDETL has sb_LoadSampleBank at 0x0041fc40.
