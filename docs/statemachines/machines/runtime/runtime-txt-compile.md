# Game text compile at start

Generated from [`data/runtime/runtime-txt-compile.json`](../../data/runtime/runtime-txt-compile.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

txt_OpenText reads the text definition file of the selected language and follows its #include lines to the text source files. For each included file in turn it parses every text entry and its label, packs that file's strings into its own text bank and writes the bank as <file>.res; after the last file it writes, on request, a C header with the text ids. The engine start calls it once (main_OpenEngine.c:277). A fatal failure ends the function with 0, in most cases after a message box; some text errors only show a box and parsing goes on.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-txt-compile)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 9 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Game text compile at start](../../svg/runtime/runtime-txt-compile.svg)

```mermaid
stateDiagram-v2
    state "Texts not loaded" as s0
    state "Allocate the entry table" as s1
    state "Read the definition file" as s2
    state "Parse the text source files" as s3
    state "Build the text bank" as s4
    state "Write the .res file" as s5
    state "Write the header file" as s6
    state "Texts loaded" as s7
    state "Compile failed" as s8
    [*] --> s0
    s0 --> s1: open
    s1 --> s8: [fail_at == 1]
    s1 --> s2
    s2 --> s8: [fail_at == 2]
    s2 --> s3: [fail_at == 3]
    s2 --> s3
    s3 --> s8: [fail_at == 4]
    s3 --> s8: [fail_at == 5]
    s3 --> s8: [fail_at == 6]
    s3 --> s4
    s4 --> s8: [fail_at == 7]
    s4 --> s5
    s5 --> s8: [fail_at == 8]
    s5 --> s3: [file ＜ includes]
    s5 --> s6
    s6 --> s8: [write_header && fail_at == 9]
    s6 --> s7
    s3 --> s8: [fail_at == 10]
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Texts not loaded |  | initial | No text bank exists yet. Text lookups have nothing to return. |  |
| Allocate the entry table |  | choice | A work table for all text entries (tag "txt_txt_t:TextArray") is requested from the allocator. |  |
| Read the definition file |  | choice | The definition file lists where the output goes (#outputpath), the header name (#headerfile), the text source files (#include) and constants (#define). |  |
| Parse the text source files |  | choice | The current included file is read line by line. Strings in quotes become text entries, names starting with '_' become labels. | [Text source line scanner](runtime-txt-source-tokenizer.md) |
| Build the text bank |  | choice | The strings of the current file are packed into its own memory block (tag "txt_txt:txt_textbuffer"), stored per bank index in the table at 0x149d188, which the game reads its texts from. |  |
| Write the .res file |  | choice | The current file's bank is written next to its source with the extension .res. |  |
| Write the header file |  | choice | Optional developer output: a C header with one "#define " line per label. |  |
| Texts loaded |  | final | The game can show its texts. The label count and the ready flag are stored. |  |
| Compile failed |  | final | A message box told the user what went wrong and the function returned without a usable text bank. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Texts not loaded | open |  | Allocate the entry table | The engine start asks for the texts of the configured language (the string "german" is referenced at 0x0042c124 while the paths are built). | `loaded = 0`<br>`box = 0`<br>`file = 1` |  | `0x0042bfb3` |
| 1 | Allocate the entry table | automatic | `fail_at == 1` | Compile failed | The allocator has no memory for the entry table. | `box = 1` | `MessageBoxA` | `0x0042bfd3` |
| 2 | Allocate the entry table | automatic |  | Read the definition file | The table exists and the definition file is opened. |  |  | `0x0042c0d8` |
| 3 | Read the definition file | automatic | `fail_at == 2` | Compile failed | The definition file is missing, for example after a broken install. | `box = 2` | `MessageBoxA` `m_FreeTracked` | `0x0042c19c` |
| 4 | Read the definition file | automatic | `fail_at == 3` | Parse the text source files | The definition file holds more than 0x60 #define lines. The box is shown after the line was already stored, and the scan goes on (0x0042c479); the run does not end here. | `box = 3` | `MessageBoxA` | `0x0042c473` |
| 5 | Read the definition file | automatic |  | Parse the text source files | The directives #outputpath (0x0042c1fd), #headerfile (0x0042c24e), #include (0x0042c2a3, at most 0x80 files) and #define (0x0042c40d) were collected. |  |  | `0x0042c2a3` |
| 6 | Parse the text source files | automatic | `fail_at == 4` | Compile failed | An included text file cannot be opened. | `box = 4` | `sprintf` `MessageBoxA` `m_FreeTracked` | `0x0042d115` |
| 7 | Parse the text source files | automatic | `fail_at == 5` | Compile failed | A text line ends without ';' (0x0042d177) or a text has too many labels ("Zuviele Label! Zeile:%i", 0x0042d1d7). The box names file and line. Other syntax boxes (plain syntax error, line too long, missing /* or */) are shown with the caption "Error in textfile" and parsing continues with the next line. | `box = 5` | `sprintf` `MessageBoxA` | `0x0042d160` |
| 8 | Parse the text source files | automatic | `fail_at == 6` | Compile failed | More than 0x4800 text entries were found. | `box = 6` | `MessageBoxA` | `0x0042d30f` |
| 9 | Parse the text source files | automatic |  | Build the text bank | All files were parsed without error. |  |  | `0x0042ccfa` |
| 10 | Build the text bank | automatic | `fail_at == 7` | Compile failed | The allocator has no memory for the text bank. | `box = 7` | `MessageBoxA` | `0x0042d355` |
| 11 | Build the text bank | automatic |  | Write the .res file | The strings are copied into the bank. A consistency check can report "txt_OpenText():Zugriffsverletzung!" (access violation) through ReportClientMessage at 0x0042cddc. |  | `m_alloc` | `0x0042cd0a` |
| 12 | Write the .res file | automatic | `fail_at == 8` | Compile failed | The .res file cannot be written, for example in a read only install folder. | `box = 8` | `MessageBoxA` | `0x0042d38d` |
| 13 | Write the .res file | automatic | `file < includes` | Parse the text source files | The file was compiled. The include index is incremented and the next #include file is opened, parsed and gets its own bank and .res file. | `file++` | `sprintf` | `0x0042d064` |
| 14 | Write the .res file | automatic |  | Write the header file | The last file was written and the text "txt_OpenText(): %s compiled!" formatted; the header step follows the include loop. |  | `sprintf` | `0x0042d039` |
| 15 | Write the header file | automatic | `write_header && fail_at == 9` | Compile failed | The header file was asked for and cannot be written. | `box = 9` | `MessageBoxA` | `0x0042d0d6` |
| 16 | Write the header file | automatic |  | Texts loaded | The label count is stored (0x0042d53c) and the ready flag set to 1 (0x0042d548). | `loaded = 1` |  | `0x0042d548` |
| 17 | Parse the text source files | automatic | `fail_at == 10` | Compile failed | A text grows past 0xfff bytes. The message "String too long in file %s in line %i" is only formatted, no box is shown; the text buffer is freed and the function returns 0. |  |  | `0x0042d247` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | txt_OpenText(definitionPath, writeHeader) | The engine start loads the game texts for the configured language. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fail_at` | input | int | 0 | 0 = none, 1 = work buffer allocation, 2 = definition file open, 3 = too many #define lines, 4 = text file open, 5 = syntax error in a text file, 6 = too many text entries, 7 = text bank allocation, 8 = .res file write, 9 = header file write, 10 = string longer than 0xfff bytes | Which step fails in this run. |
| `write_header` | input | bool | 0 |  | Second argument. The engine start passes 0, so no header file is written. |
| `includes` | input | int | 1 | 1..128 | Number of #include files collected from the definition file (at most 0x80). |
| `file` | internal | int | 1 | 1..128 | 1-based number of the include file being compiled. |
| `loaded` | output | bool | 0 |  | The text bank is in memory and the text system is marked ready. |
| `box` | output | int | 0 | 0 = none, 1 = Konnte speicher nicht reservieren! (could not reserve memory), 2 = Could not open Textfiledefinition!, 3 = To many defines!, 4 = Could not open TextFile: '%s' !, 5 = Syntax error in file %s in line %i (and variants), 6 = Zuviele Textenums! (too many text enums), 7 = Memory could not be allocated!, 8 = Could not write ResourceFile!, 9 = Could not write HeaderFile! | Message box shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `txt_OpenText` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0042bf20` | [`txt_OpenText.c`](../../../../src/Develop/Units/vfs/txt_OpenText.c) |
| `txt_CompileTextResources` | native disassembly | SIZE_MISMATCH | GOLD `0x0042cbc0` | [`txt_CompileTextResources.c`](../../../../src/Develop/Units/vfs/txt_CompileTextResources.c) |

## Sub-machines

- [Text source line scanner](runtime-txt-source-tokenizer.md): Inside txt_OpenText each line of a text source file is scanned character by character through a jump table. The scanner keeps a comment depth and a flag that says a quoted text was started and still needs its closing ';'. Labels start with '_', text variants with '(' and random text lists with '{'.

## Notes

- txt_OpenText is SIZE_MISMATCH (8.9 KB of native code). Verified in the native code: the order of the steps, every message string with its address, the directive compares, the 0x80 include limit (0x0042c2fa), the 0x4800 entry limit (0x0042cc9b) and the success tail.
- Unverified remainder: the label nesting and indent bookkeeping in the '_' handler (0x0042c615 to 0x0042c81c), the arithmetic that packs strings into the bank (0x0042cd0a to 0x0042cecb), the byte layout of each .res file and of the header lines (0x0042cecb to 0x0042d0d5), and whether the header step is skipped by the write_header argument alone or by further conditions.
- The message boxes use MessageBoxA with style 0x30 and the caption "Error", "Error in textfile", "txt_OpenText" or "txt_openText". All eleven failure exits return 0 (xor eax, eax before each ret, the last at 0x0042d3b7) and the success tail returns 1 (0x0042d541). The three "String too long" exits (0x0042d247, 0x0042d293, 0x0042d2df) show no box. C (lines 242, 264, 356, 362, 374, 379) and native code agree that the define limit and several syntax boxes do not end the run.
- The output directory strings are "%s\resources\textbin_%s\" and "\project\DieGilde\gfx\textbin\" (0x0042c130, 0x0042c15a).
- GOLD txt_CompileTextResources (0x0042cbc0, SIZE_MISMATCH) and GOLDDETL txt_OpenText (0x00425eb0) were compared instruction by instruction with the GOLDTL function: same sequence with relocated addresses. GOLD only adds one rep stosd that zeroes the 0x4800 dword table at 0x0114fe60 (0x0042ccdf) right before the same table is filled with 0xff.
- The parse, bank and .res steps run once per #include file: after each .res write the include index is incremented and compared with the include count, and control jumps back to open the next text file while it is lower (0x0042d052..0x0042d064, target 0x0042c33e). Each file gets its own m_alloc'd bank (0x0042cd0a..0x0042cd32, stored per bank index at 0x149d188) and its own <file>.res (name built at 0x0042ced5).
