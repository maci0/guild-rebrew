# Sample bank description and unsaved edit counter

Generated from [`data/runtime/runtime-sbs-bank-edits.json`](../../data/runtime/runtime-sbs-bank-edits.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Sound sample bank compile](runtime-sbs-compile.md)

The sample bank editor functions keep one bank description in sbs_BankManager and count edits in sbs_BankCount. Creating a bank, adding or removing samples and sets and renaming raise the counter, writing the bank as text resets it to 0 and destroying the bank clears both. sbs_GetSBCount reports the counter. Outside the sbs_ functions only sb_ShutdownAudio calls one of them (sbs_DestroySB), and nothing in src/Develop calls sb_ShutdownAudio.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-sbs-bank-edits)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 18 | `sbs_BankManager, sbs_BankCount` |

Reviewed: a second reader compared every transition with the code.

![Sample bank description and unsaved edit counter](../../svg/runtime/runtime-sbs-bank-edits.svg)

```mermaid
stateDiagram-v2
    state "No bank" as s0
    state "Bank, saved" as s1
    state "Bank, unsaved edits" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s2: create [alloc_ok]
    s0 --> s0: create [!alloc_ok]
    s1 --> s2: create [alloc_ok]
    s1 --> s0: create
    s2 --> s0: create [!alloc_ok]
    s0 --> s1: load [alloc_ok]
    any_state --> any_state: load
    s2 --> s2: create [alloc_ok]
    s1 --> s2: edit
    s2 --> s2: edit
    s0 --> s0: edit
    s2 --> s1: write [alloc_ok]
    s1 --> s1: write [alloc_ok]
    s2 --> s2: write [!alloc_ok]
    s0 --> s0: write
    s1 --> s0: destroy
    s2 --> s0: destroy
    s0 --> s0: destroy
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No bank |  | initial | sbs_BankManager is 0. Lookups return nothing and edits fail with -1. |  |
| Bank, saved |  | normal | A bank description is in memory and has been written since the last edit (count 0). |  |
| Bank, unsaved edits |  | normal | A bank description is in memory with count edits not yet written to disk. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No bank | create | `alloc_ok` | Bank, unsaved edits | A new root set record is allocated and named. The creation itself counts as an unsaved edit. | `count = 1`<br>`ret = 0` | `sbs_DestroySB` `m_alloc` | `sbs_CreateSB:50` |
| 1 | No bank | create | `!alloc_ok` | No bank | Without memory for the root record (or without a name) no bank exists. | `ret = -1` |  | `sbs_CreateSB:54` |
| 2 | Bank, saved | create | `alloc_ok` | Bank, unsaved edits | Creating a bank first destroys the current one, then starts a new one. | `count = 1`<br>`ret = 0` | `sbs_DestroySB` `m_alloc` | `sbs_CreateSB:5` |
| 3 | Bank, saved | create |  | No bank | The old bank is destroyed first; when the new root record cannot be allocated (or no name is given) the call fails and no bank is left. | `count = 0`<br>`ret = -1` | `sbs_DestroySB` `m_alloc` | `sbs_CreateSB:54` |
| 4 | Bank, unsaved edits | create | `!alloc_ok` | No bank | The old bank and its unsaved edits are destroyed first; when the new root record cannot be allocated (or no name is given) the call fails and no bank is left. | `count = 0`<br>`ret = -1` | `sbs_DestroySB` `m_alloc` | `sbs_CreateSB:54` |
| 5 | No bank | load | `alloc_ok` | Bank, saved | The sample list file is read into a new bank description. Loading never touches the edit counter, so the bank starts without unsaved edits. | `ret = 0` | `fopen` `m_alloc` `sbs_GetFileSize` | `0x00424e2e` |
| 6 | any state | load |  | same state | A bank is already in memory, the file does not open or the root record cannot be allocated: nothing is loaded and the call returns -1. | `ret = -1` |  | `0x00424df9` |
| 7 | Bank, unsaved edits | create | `alloc_ok` | Bank, unsaved edits | Unsaved edits of the old bank are dropped without a warning and the new bank starts at one edit. | `count = 1`<br>`ret = 0` | `sbs_DestroySB` `m_alloc` | `sbs_CreateSB:5` |
| 8 | Bank, saved | edit |  | Bank, unsaved edits | The first edit after a save marks the bank as changed. | `count++`<br>`ret = 0` |  | `sbs_RenameCurrentSet:7` |
| 9 | Bank, unsaved edits | edit |  | Bank, unsaved edits | Each further edit raises the counter. | `count++`<br>`ret = 0` |  | `sbs_RenameNamedSet:9` |
| 10 | No bank | edit |  | No bank | Edits without a bank fail. | `ret = -1` |  | `sbs_RenameCurrentSet:10` |
| 11 | Bank, unsaved edits | write | `alloc_ok` | Bank, saved | The root samples and every variation set are written as text, blanks in names replaced by '~', and the edit counter returns to 0. | `count = 0`<br>`ret = 0` | `fopen` `fprintf` `fclose` | `sbs_WriteSampleBank:40` |
| 12 | Bank, saved | write | `alloc_ok` | Bank, saved | Writing an unchanged bank writes the same file again. | `ret = 0` |  | `sbs_WriteSampleBank:40` |
| 13 | Bank, unsaved edits | write | `!alloc_ok` | Bank, unsaved edits | When the file cannot be opened the counter keeps the unsaved edits. | `ret = -1` |  | `sbs_WriteSampleBank:43` |
| 14 | No bank | write |  | No bank | Without a bank nothing is written. | `ret = -1` |  | `sbs_WriteSampleBank:43` |
| 15 | Bank, saved | destroy |  | No bank | All set and sample records and the root record are freed. | `count = 0`<br>`ret = 0` | `sbs_FreeSampleBank` `sbs_UnloadSoundBanks` `m_FreeTracked` | `sbs_DestroySB:9` |
| 16 | Bank, unsaved edits | destroy |  | No bank | Unsaved edits are discarded with the bank. | `count = 0`<br>`ret = 0` | `sbs_FreeSampleBank` `sbs_UnloadSoundBanks` `m_FreeTracked` | `sbs_DestroySB:10` |
| 17 | No bank | destroy |  | No bank | Destroying without a bank fails. | `ret = -1` |  | `sbs_DestroySB:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | sbs_CreateSB(name) | Start a new, empty bank description with the given root set name. |
| `edit` | add, remove or rename | Any successful edit: sbs_AddSample, sbs_AddSampleToSet, sbs_CreateSet, sbs_RemoveSetSamples, sbs_FreeSampleBank, sbs_UnloadSoundBanks, sbs_RenameCurrentSet or sbs_RenameNamedSet. |
| `write` | sbs_WriteSampleBank(path) | Write the bank description as a text file. |
| `load` | sbs_LoadSampleBanks(path, suffix) | Read a bank description from a sample list text file. |
| `destroy` | sbs_DestroySB() | Free every sample and set record and the root record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | output | int | 0 | 0.. | sbs_BankCount: number of edits since the bank was created or last written. 0 means the description on disk matches memory. |
| `ret` | output | int | 0 |  | Return value of the last call: 0 success, -1 failure. |
| `alloc_ok` | input | bool | 1 |  | m_alloc returns the root set record in sbs_CreateSB, and fopen succeeds in sbs_WriteSampleBank. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sbs_CreateSB` | C source | RELOC | GOLDTL `0x00423d50` | [`sbs_CreateSB.c`](../../../../src/Develop/Units/Msx/sbs_CreateSB.c) |
| `sbs_DestroySB` | C source | RELOC | GOLDTL `0x00425810` | [`sbs_DestroySB.c`](../../../../src/Develop/Units/Msx/sbs_DestroySB.c) |
| `sbs_WriteSampleBank` | C source | RELOC | GOLDTL `0x00425310` | [`sbs_WriteSampleBank.c`](../../../../src/Develop/Units/Msx/sbs_WriteSampleBank.c) |
| `sbs_RenameCurrentSet` | C source | RELOC | GOLDTL `0x00423de0` | [`sbs_set_rename.c`](../../../../src/Develop/Units/Msx/sbs_set_rename.c) |
| `sbs_GetSBCount` | C source | RELOC | GOLDTL `0x00425850` | [`sbs_GetSBCount.c`](../../../../src/Develop/Units/Msx/sbs_GetSBCount.c) |
| `sbs_AddSample` | C source | RELOC | GOLDTL `0x00424420` | [`sbs_AddSample.c`](../../../../src/Develop/Units/Msx/sbs_AddSample.c) |
| `sbs_CreateSet` | C source | RELOC | GOLDTL `0x00423e10` | [`sbs_CreateSet.c`](../../../../src/Develop/Units/Msx/sbs_CreateSet.c) |
| `sbs_LoadSampleBanks` | native disassembly | RELOC | GOLDTL `0x00424de0` | [`sbs_LoadSampleBanks.c`](../../../../src/Develop/Units/Msx/sbs_LoadSampleBanks.c) |
| `sbs_RenameNamedSet` | C source | RELOC | GOLDTL `0x00423f20` | [`sbs_set_rename.c`](../../../../src/Develop/Units/Msx/sbs_set_rename.c) |

## Notes

- sbs_FreeSampleBank and sbs_UnloadSoundBanks raise the counter while sbs_DestroySB frees records, before it sets the counter to 0; the net effect is 0.
- sbs_LoadSampleBanks was read from GOLDTL 0x00424de0: it returns -1 at once when sbs_BankManager is set (0x00424df9), opens the file, allocates the root record and parses it. It never reads or writes sbs_BankCount (0x006b7d6c). Its parse failure paths after the root allocation were not modelled. Nothing in src/Develop calls it.
- The edit event merges the success paths of several edit functions; each of them returns -1 without raising the counter when the named set or sample is missing.
