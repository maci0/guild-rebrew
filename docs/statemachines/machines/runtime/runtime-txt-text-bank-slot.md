# Text bank slot

Generated from [`data/runtime/runtime-txt-text-bank-slot.json`](../../data/runtime/runtime-txt-text-bank-slot.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

txt_TextBanks holds 128 slots of 0x74 bytes, one per compiled text file (.res): the bank name, the first and last text id at +0x60 and +0x64 and the string buffer at +0x68. Loading a bank fills its text ids in txt_TextRecords, txt_EntryVariantKinds and txt_TextEntries. History banks are released at engine start and reloaded on demand by name; all banks are freed at shutdown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-txt-text-bank-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 9 | `txt_TextBanks[i].name[0], txt_TextBanks[i].buffer (+0x68)` |

Reviewed: a second reader compared every transition with the code.

![Text bank slot](../../svg/runtime/runtime-txt-text-bank-slot.svg)

```mermaid
stateDiagram-v2
    state "Free (name empty)" as s0
    state "Loaded" as s1
    state "Released (name kept)" as s2
    [*] --> s0
    s0 --> s1: load [free_slot && file_ok]
    s0 --> s0: load [free_slot && !file_ok]
    s1 --> s2: release
    s2 --> s2: release
    s2 --> s1: reload [file_ok]
    s2 --> s2: reload [!file_ok]
    s1 --> s1: reload [file_ok]
    s1 --> s0: release-all
    s2 --> s2: release-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free (name empty) |  | initial | The slot is unused and can be taken by the next load. |  |
| Loaded |  | normal | Name, id range and string buffer are set, and txt_TextEntries points into the buffer for the bank's ids. |  |
| Released (name kept) |  | normal | The buffer is freed and +0x68 is 0, but the name and id range remain, so the slot is still found by name and cannot be taken by a new load. The txt_TextEntries pointers of the bank still point into the freed buffer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free (name empty) | load | `free_slot && file_ok` | Loaded | The name is copied in, the header (count, first id, last id), the offset table, the 0x50 byte records, the variant kinds and the string block are read, and txt_TextEntries is pointed into the new buffer. txt_EntryCount becomes last id + 1 when the last id exceeds txt_EntryCount + 1. |  | `sprintf` `vfs_Tfopen` `vfs_fseek` `vfs_ReadData` `m_alloc` `CloseVfsStream` `m_FreeTracked` | `txt_loadTextFile:49` |
| 1 | Free (name empty) | load | `free_slot && !file_ok` | Free (name empty) | The file cannot be opened: "Could not open textfile:<path>" is reported and 0 is returned before the name is stored. |  | `vfs_Tfopen` `ReportMessage` | `txt_loadTextFile:40` |
| 2 | Loaded | release |  | Released (name kept) | The string buffer is freed and the pointer cleared; the rest of the slot is left as is. |  | `txt_FindTextBank` `m_FreeTracked` | `txt_ReleaseTextBank:10` |
| 3 | Released (name kept) | release |  | Released (name kept) | Releasing a bank that is already released passes the null buffer to m_FreeTracked again and changes nothing. |  | `txt_FindTextBank` `m_FreeTracked` | `txt_ReleaseTextBank:8` |
| 4 | Released (name kept) | reload | `file_ok` | Loaded | The bank is read again from textbin_german\<name>.res, whatever the configured language, and txt_TextEntries is pointed into a new buffer. |  | `txt_FindTextBank` `sprintf` `vfs_Tfopen` `vfs_fseek` `vfs_ReadData` `m_alloc` `CloseVfsStream` `m_FreeTracked` | `txt_ReloadTextFile:15` |
| 5 | Released (name kept) | reload | `!file_ok` | Released (name kept) | The german .res file cannot be opened. The call returns 0 without a message and the bank stays without its buffer; hst_LoadHistoryText then sets hst_HistoryTextActive to 0 (hst_LoadHistoryText:18). |  | `txt_FindTextBank` `sprintf` `vfs_Tfopen` | `txt_ReloadTextFile:17` |
| 6 | Loaded | reload | `file_ok` | Loaded | A reload of a bank that still has its buffer allocates a new buffer without freeing the old one. |  | `txt_FindTextBank` `sprintf` `vfs_Tfopen` `vfs_fseek` `vfs_ReadData` `m_alloc` `CloseVfsStream` `m_FreeTracked` | `txt_ReloadTextFile:33` |
| 7 | Loaded | release-all |  | Free (name empty) | The buffer is freed and the whole 0x74 byte slot is cleared. |  | `m_FreeTracked` `memset` | `txt_ReleaseTextBanks:6` |
| 8 | Released (name kept) | release-all |  | Released (name kept) | Slots without a buffer are skipped, so a released bank keeps its name after the final cleanup. |  |  | `txt_ReleaseTextBanks:6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | txt_loadTextFile(name) | Load a bank into the first free slot; called for each #include line of the text definition file by txt_LoadTextFileDefinition (GOLD: txt_LoadTextPointerTable from txt_LoadTextDefinitionList). |
| `release` | txt_ReleaseTextBank(name) | Free the string buffer of a bank found by name; txt_ResetHistoryTextBanks calls it for every history bank. |
| `reload` | txt_ReloadTextFile(name) | Read a bank again by name into its existing slot, used by the history text reader. |
| `release-all` | txt_ReleaseTextBanks() | Shutdown of the game modules (main_ShutdownGameModules). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `file_ok` | input | bool | 1 |  | vfs_Tfopen opened textbin_<language>\<name>.res under vfs_RootDir. |
| `free_slot` | input | bool | 1 |  | This is the first slot whose name starts with 0; the loader always takes the first one. |
| `is_history` | input | bool | 0 |  | The bank name starts with the 9 character prefix str_historie_prefix (compared without case). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `txt_loadTextFile` | C source | RELOC | GOLDTL `0x0042d880` | [`txt_loadTextFile.c`](../../../../src/Develop/Units/vfs/txt_loadTextFile.c) |
| `txt_LoadTextPointerTable` | C source | RELOC | GOLD `0x0042e530` | [`txt_LoadTextPointerTable.c`](../../../../src/Develop/Units/vfs/txt_LoadTextPointerTable.c) |
| `txt_ReloadTextFile` | C source | RELOC | GOLDTL `0x0042d6b0` | [`vfs_text.c`](../../../../src/Develop/Units/vfs/vfs_text.c) |
| `txt_ReleaseTextBank` | C source | RELOC | GOLDDETL `0x00427610` | [`txt_ReleaseTextBank.c`](../../../../src/Develop/Units/vfs/txt_ReleaseTextBank.c) |
| `txt_ReleaseTextBanks` | C source | RELOC | GOLDTL `0x0042d5f0` | [`txt_ReleaseTextBanks.c`](../../../../src/Develop/Units/vfs/txt_ReleaseTextBanks.c) |
| `txt_ResetHistoryTextBanks` | C source | RELOC | GOLDTL `0x004b2070` | [`txt_ResetHistoryTextBanks.c`](../../../../src/Develop/DieGildeAddOn/game/txt_ResetHistoryTextBanks.c) |
| `txt_LoadTextFileDefinition` | C source | RELOC | GOLDTL `0x0042bd20` | [`txt_LoadTextFileDefinition.c`](../../../../src/Develop/Units/vfs/txt_LoadTextFileDefinition.c) |

## Notes

- txt_FindTextBank (txt_FindTextBank:1) matches names without case and skips empty names, so a free slot is never found by name; release and reload of an unknown name do nothing (reload returns 0).
- txt_ResetHistoryTextBanks also re-enables the 4 hst_HistoryGroups and clears their 4 entries each (entity -1, context 0xffff); main_OpenEngine calls it after loading the text definition file (main_OpenEngine:20).
- txt_LoadTextFileDefinition collects at most 0x80 #include names and stops at the first bank that fails to load, returning 0.
- txt_ReloadTextFile always uses the "german" folder (native string confirmed at GOLDTL 0x0042d6ef); txt_loadTextFile uses main_IniLanguage. The GOLD loader txt_LoadTextPointerTable also uses "german".
- txt_TextEntries (txt_text_entries.c) is the shared id to string pointer table that the slots fill.
