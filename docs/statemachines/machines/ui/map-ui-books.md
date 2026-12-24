# Books and lists

Generated from [`data/ui/map-ui-books.json`](../../data/ui/map-ui-books.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Books and lists: the 5 machines of this part of the game and what activates them. The player opens a book or a list, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-books)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 10 |  |

![Books and lists](../../svg/ui/map-ui-books.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "3D book open and close" as s1
    state "3D book open sequence" as s2
    state "Book style paged panel" as s3
    state "Dependency diagram node state" as s4
    state "Meisterliste form builder" as s5
    [*] --> s0
    s0 --> s1: to-ui-d2-book-lifecycle
    s1 --> s0: done
    s0 --> s2: to-ui-journal-book-open
    s2 --> s0: done
    s0 --> s3: to-ui-d2-paged-panel
    s3 --> s0: done
    s0 --> s4: to-ui-d2-dependency-node-state
    s4 --> s0: done
    s0 --> s5: to-ui-d2-meister-liste-dialog
    s5 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| 3D book open and close |  | normal | GOLD: a book is a 3D model in a room whose pages are UI forms rendered to textures. d2_OpenJournalBook builds the book record and its pages and plays the opening sound. d3_CloseBookPagerDialog restores the room object, frees the pages and plays the closing sound. | [3D book open and close (GOLD body)](ui-d2-book-lifecycle.md) |
| 3D book open sequence |  | normal | Creates the state record for a 3D book whose pages are GUI forms rendered to textures. | [3D book open sequence](ui-journal-book-open.md) |
| Book style paged panel |  | normal | A panel that shows two pages of a book at a time. Pages outside the open pair are hidden, clicks on the two corner elements turn pages, and to save time only one of the two visible pages is rendered to its texture per call, alternating. | [Book style paged panel](ui-d2-paged-panel.md) |
| Dependency diagram node state |  | normal | Display state of one node of the upgrade and item dependency diagram (tech tree). Each refresh recomputes the state from ownership, the two parent nodes and running Handlung (action) records. | [Dependency diagram node state](ui-d2-dependency-node-state.md) |
| Meisterliste form builder |  | normal | Builds the Meisterliste (list of masters) panel: one row with a budget slider (building field +0x39, ai_budget_allowance, the purchase budget) per building of the local player that has a manager other than the player. | [Meisterliste form builder](ui-d2-meister-liste-dialog.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-book-lifecycle |  | 3D book open and close | The player opens a book or a list. |  |  |  |
| 1 | 3D book open and close | done |  | View shown | 3D book open and close has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-journal-book-open |  | 3D book open sequence | The player opens a book or a list. |  |  |  |
| 3 | 3D book open sequence | done |  | View shown | 3D book open sequence has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-paged-panel |  | Book style paged panel | The player opens a book or a list. |  |  |  |
| 5 | Book style paged panel | done |  | View shown | Book style paged panel has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-dependency-node-state |  | Dependency diagram node state | The player opens a book or a list. |  |  |  |
| 7 | Dependency diagram node state | done |  | View shown | Dependency diagram node state has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-meister-liste-dialog |  | Meisterliste form builder | The player opens a book or a list. |  |  |  |
| 9 | Meisterliste form builder | done |  | View shown | Meisterliste form builder has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-book-lifecycle` | 3D book open and close | The player opens a book or a list: 3D book open and close (GOLD body). |
| `to-ui-journal-book-open` | 3D book open sequence | The player opens a book or a list: 3D book open sequence. |
| `to-ui-d2-paged-panel` | Book style paged panel | The player opens a book or a list: Book style paged panel. |
| `to-ui-d2-dependency-node-state` | Dependency diagram node state | The player opens a book or a list: Dependency diagram node state. |
| `to-ui-d2-meister-liste-dialog` | Meisterliste form builder | The player opens a book or a list: Meisterliste form builder. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenJournalBook` | C source | RELOC | GOLD `0x0052f390` | [`d2_OpenJournalBook.c`](../../../../src/Develop/Units/d2.v1/d2_OpenJournalBook.c) |
| `d2_OpenJournalBook` | C source | RELOC | GOLDTL `0x00534c40` | [`d2_OpenJournalBook.c`](../../../../src/Develop/Units/d2.v1/d2_OpenJournalBook.c) |
| `d2_UpdatePagedPanel` | C source | RELOC | GOLDTL `0x005350d0` | [`d2_UpdatePagedPanel.c`](../../../../src/Develop/Units/d2.v1/d2_UpdatePagedPanel.c) |
| `d2_UpdateDependencyDiagram` | native disassembly | RELOC | GOLDTL `0x0050ee80` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `d2_RunMeisterListeDialog` | C source | RELOC | GOLDTL `0x005c89a0` | [`d2_RunMeisterListeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunMeisterListeDialog.c) |

## Sub-machines

- [3D book open and close (GOLD body)](ui-d2-book-lifecycle.md): GOLD: a book is a 3D model in a room whose pages are UI forms rendered to textures. d2_OpenJournalBook builds the book record and its pages and plays the opening sound. d3_CloseBookPagerDialog restores the room object, frees the pages and plays the closing sound.
- [3D book open sequence](ui-journal-book-open.md): Creates the state record for a 3D book whose pages are GUI forms rendered to textures. The function finds the book scene object, optionally swaps it for a model instance, then for each page form creates a renderable form, binds its two textures to the book materials named Buch_Seite_<n>_oben and Buch_Seite_<n>_unten, and renders it. It ends by switching fog off when the W buffer is active and playing the opening sound.
- [Book style paged panel](ui-d2-paged-panel.md): A panel that shows two pages of a book at a time. Pages outside the open pair are hidden, clicks on the two corner elements turn pages, and to save time only one of the two visible pages is rendered to its texture per call, alternating.
- [Dependency diagram node state](ui-d2-dependency-node-state.md): Display state of one node of the upgrade and item dependency diagram (tech tree). Each refresh recomputes the state from ownership, the two parent nodes and running Handlung (action) records. A changed state closes the node's windows and rebuilds them with another frame.
- [Meisterliste form builder](ui-d2-meister-liste-dialog.md): Builds the Meisterliste (list of masters) panel: one row with a budget slider (building field +0x39, ai_budget_allowance, the purchase budget) per building of the local player that has a manager other than the player. It returns the form handle, or destroys the form and returns -1 when no row was built. The frame handling lives in the callers.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
