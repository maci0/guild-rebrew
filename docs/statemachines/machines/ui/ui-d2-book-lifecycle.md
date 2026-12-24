# 3D book open and close (GOLD body)

Generated from [`data/ui/ui-d2-book-lifecycle.json`](../../data/ui/ui-d2-book-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Books and lists](map-ui-books.md)

GOLD: a book is a 3D model in a room whose pages are UI forms rendered to textures. d2_OpenJournalBook builds the book record and its pages and plays the opening sound. d3_CloseBookPagerDialog restores the room object, frees the pages and plays the closing sound.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-book-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![3D book open and close (GOLD body)](../../svg/ui/ui-d2-book-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No book" as s0
    state "Build the book" as s1
    state "Book open" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s0: [!alloc_ok]
    s1 --> s0: [!model_found]
    s1 --> s0: [!pages_ok]
    s1 --> s2
    s2 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No book |  | initial | No book record exists. The book model lies closed in the room. |  |
| Build the book |  | choice | The record, the 3D object and one renderable form per page are created. |  |
| Book open |  | normal | The player sees the open book with the first pages. Pages after the third start hidden. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No book | open |  | Build the book | The game reserves the book record and looks for the book model by name. |  | `m_alloc` `d3_FindSceneObjectByName` | `GOLD.d2_OpenJournalBook:11` |
| 1 | Build the book | automatic | `!alloc_ok` | No book | No memory for the book record. The caller gets no book. |  |  | `GOLD.d2_OpenJournalBook:13` |
| 2 | Build the book | automatic | `!model_found` | No book | The room has no model with that name. The record is freed and the caller gets no book. |  | `m_FreeTracked` | `GOLD.d2_OpenJournalBook:19` |
| 3 | Build the book | automatic | `!pages_ok` | No book | A page form cannot be created. The record is freed and the caller gets no book. |  | `m_FreeTracked` | `GOLD.d2_OpenJournalBook:48` |
| 4 | Build the book | automatic |  | Book open | Every page form is drawn into the upper and lower page textures of the model and the opening sound Aufklappen_s plays. | `result = 1` | `d3_SetObjectVisible` `d3_CreateSceneModelObject` `d3_UpdateObjectLighting` `d2_CreateRenderableForm` `d2_CaptureFormPageTextures` `d2_RenderFormToTextures` `d2_SetGroupVisibility` `d3_SetZEnable` `sb_PlayVoice` | `GOLD.d2_OpenJournalBook:69` |
| 5 | Book open | close |  | No book | The page animation stops, a spawned copy is destroyed and the room's own book is shown again. Page textures and forms are released and the closing sound plays. |  | `d3_RemoveObjectAnim` `d3_SetObjectVisible` `d3_DestroyObject` `d2_RestoreFormPageTextures` `d2_DestroyForm` `d2_DestroyElement` `d3_SetZEnable` `m_FreeTracked` `sb_PlayVoice` | `GOLD.d3_CloseBookPagerDialog:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_OpenJournalBook(model, parent, count, forms...) | A room menu opens one of its books, for example the worker roster. |
| `close` | d3_CloseBookPagerDialog(book) | The book dialog ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alloc_ok` | input | bool | 1 |  | m_alloc of the 0x274 byte book record succeeded. |
| `model_found` | input | bool | 1 |  | d3_FindSceneObjectByName found the book model in the scene. |
| `has_parent` | input | bool | 0 |  | A parent object was passed. The room's book is hidden and a copy is spawned under the parent. |
| `pages_ok` | input | bool | 1 |  | d2_CreateRenderableForm succeeded for every page form. |
| `result` | output | bool | 0 |  | d2_OpenJournalBook returned a book record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenJournalBook` | C source | RELOC | GOLD `0x0052f390` | [`d2_OpenJournalBook.c`](../../../../src/Develop/Units/d2.v1/d2_OpenJournalBook.c) |
| `d3_CloseBookPagerDialog` | C source | RELOC | GOLD `0x0052f560` | [`d3_CloseBookPagerDialog.c`](../../../../src/Develop/Units/d3/d3_CloseBookPagerDialog.c) |

## Notes

- This machine follows the body that GOLD and GOLDDE compile: d2_OpenJournalBook (0x0052f390 and 0x0052f360, 452 bytes) and d3_CloseBookPagerDialog (0x0052f560 and 0x0052f530, 208 bytes). GOLDTL and GOLDDETL compile a longer body of both functions; ui-journal-book-open models their d2_OpenJournalBook.
- When the byte at 0x63342d is nonzero the Z buffer is switched off while the book is open and on again in d3_CloseBookPagerDialog (d2_OpenJournalBook:89-92, d3_CloseBookPagerDialog:35-37).
- A failed page leaves the page forms created so far allocated (GOLD.d2_OpenJournalBook:47 frees only the record). With a parent the room's own book was already hidden and a copy spawned (GOLD.d2_OpenJournalBook:21-31); a failed page leaves the room book hidden and the copy in the scene.
