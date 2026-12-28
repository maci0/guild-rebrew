# 3D book open and close (GOLD body)

Generated from [`data/ui/ui-d2-book-lifecycle.json`](../../data/ui/ui-d2-book-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Books and lists](map-ui-books.md)

GOLD: a book is a 3D model in a room whose pages are UI forms rendered to textures. sv_OpenBook builds the book record and its pages and plays the opening sound. sv_CloseBook restores the room object, frees the pages and plays the closing sound.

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
| 0 | No book | open |  | Build the book | The game reserves the book record and looks for the book model by name. |  | `m_alloc` `d3t_FindObject` | `GOLD.sv_OpenBook:11` |
| 1 | Build the book | automatic | `!alloc_ok` | No book | No memory for the book record. The caller gets no book. |  |  | `GOLD.sv_OpenBook:13` |
| 2 | Build the book | automatic | `!model_found` | No book | The room has no model with that name. The record is freed and the caller gets no book. |  | `m_free_debug` | `GOLD.sv_OpenBook:19` |
| 3 | Build the book | automatic | `!pages_ok` | No book | A page form cannot be created. The record is freed and the caller gets no book. |  | `m_free_debug` | `GOLD.sv_OpenBook:48` |
| 4 | Build the book | automatic |  | Book open | Every page form is drawn into the model's upper and lower page textures and the opening sound Aufklappen_s plays. | `result = 1` | `d3_SetObjectVisible` `d3_CreateSceneModelObject` `d3l_CalcObject` `d2_CreateRenderableForm` `d2_CaptureFormPageTextures` `d2_RenderFormToTextures` `d2_SetFormControlsEnabled` `d3d_SetWBufferMode` `sb_PlayByName` | `GOLD.sv_OpenBook:69` |
| 5 | Book open | close |  | No book | The page animation stops, a spawned copy is destroyed and the room's own book is shown again. Page textures and forms are released and the closing sound plays. |  | `d3t_KillAllAnimations` `d3_SetObjectVisible` `d3_DestroyObject` `d2_RestoreFormPageTextures` `d2_DestroyForm` `d2_DestroyElement` `d3d_SetWBufferMode` `m_free_debug` `sb_PlayByName` | `GOLD.sv_CloseBook:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | sv_OpenBook(model, parent, count, forms...) | A room menu opens one of its books, for example the worker roster. |
| `close` | sv_CloseBook(book) | The book dialog ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alloc_ok` | input | bool | 1 |  | m_alloc of the 0x274 byte book record succeeded. |
| `model_found` | input | bool | 1 |  | d3t_FindObject found the book model in the scene. |
| `has_parent` | input | bool | 0 |  | A parent object was passed. The room's book is hidden and a copy is spawned under the parent. |
| `pages_ok` | input | bool | 1 |  | d2_CreateRenderableForm succeeded for every page form. |
| `result` | output | bool | 0 |  | sv_OpenBook returned a book record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sv_OpenBook` | C source | EXACT | GOLD `0x0052f390` | [`hud.c`](../../../../src/Develop/DieGildeAddOn/main/hud.c) |
| `sv_CloseBook` | C source | EXACT | GOLD `0x0052f560` | [`hud.c`](../../../../src/Develop/DieGildeAddOn/main/hud.c) |

## Notes

- This machine follows the body that GOLD and GOLDDE compile: sv_OpenBook (0x0052f390 and 0x0052f360, 452 bytes) and sv_CloseBook (0x0052f560 and 0x0052f530, 208 bytes). GOLDTL and GOLDDETL compile a longer body of both functions; ui-journal-book-open models their sv_OpenBook.
- When the byte at 0x63342d is nonzero the Z buffer is switched off while the book is open and on again in sv_CloseBook (sv_OpenBook:98-101, sv_CloseBook:39-41).
- A failed page leaves the page forms created so far allocated (GOLD.sv_OpenBook:47 frees only the record). With a parent the room's own book was already hidden and a copy spawned (GOLD.sv_OpenBook:21-31); a failed page leaves the room book hidden and the copy in the scene.
