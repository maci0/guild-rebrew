# 3D book open sequence

Generated from [`data/ui/ui-journal-book-open.json`](../../data/ui/ui-journal-book-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Books and lists](map-ui-books.md)

Creates the state record for a 3D book whose pages are GUI forms rendered to textures. The function finds the book scene object, optionally swaps it for a model instance, then for each page form creates a renderable form, binds its two textures to the book materials named Buch_Seite_<n>_oben and Buch_Seite_<n>_unten, and renders it. It ends by switching fog off when the W buffer is active and playing the opening sound.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-journal-book-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 12 | `journalBook (0x274 byte record), page loop index` |

Reviewed: a second reader compared every transition with the code.

![3D book open sequence](../../svg/ui/ui-journal-book-open.svg)

```mermaid
stateDiagram-v2
    state "No book record" as s0
    state "Find scene object" as s1
    state "Page loop test" as s2
    state "Create page form" as s3
    state "Fog and sound" as s4
    state "Book record ready" as s5
    [*] --> s0
    s0 --> s0: open [!allocOk]
    s0 --> s1: open
    s5 --> s1: open [allocOk]
    s1 --> s0: [!objectFound]
    s1 --> s2: [createInstance]
    s1 --> s2
    s2 --> s3: [page ＜ pageCount]
    s2 --> s4
    s3 --> s0: [!formOk]
    s3 --> s2
    s4 --> s5: [wBuffer]
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No book record |  | initial | No book record exists for this call. |  |
| Find scene object |  | choice | Result test of d3_FindSceneObjectByName. |  |
| Page loop test |  | choice | Loop test: more page forms to create. |  |
| Create page form |  | choice | Result test of d2_CreateRenderableForm for the current page. |  |
| Fog and sound |  | choice | Tail after the page loop: fog switch and opening sound. |  |
| Book record ready |  | normal | Record: +0x00 object, +0x04 original object or 0, +0x228.. page form handles, +0x268 and +0x26c = -1, byte +0x270 = 0, byte +0x271 = pageCount, byte +0x272 saved W buffer flag. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No book record | open | `!allocOk` | No book record | Allocation failed: return null. | `ret = 0` |  | `d2_OpenJournalBook.c:129` |
| 1 | No book record | open |  | Find scene object | Allocate the 0x274 byte record and look up the scene object by name. | `page = 0`<br>`hiddenPages = 0`<br>`fogDisabled = 0`<br>`ret = 0` | `m_alloc` `d3_FindSceneObjectByName` | `d2_OpenJournalBook.c:132` |
| 2 | Book record ready | open | `allocOk` | Find scene object | Each call builds an independent record. Nothing here checks for an existing book. | `page = 0`<br>`hiddenPages = 0`<br>`fogDisabled = 0`<br>`ret = 0` | `m_alloc` `d3_FindSceneObjectByName` | `d2_OpenJournalBook.c:132` |
| 3 | Find scene object | automatic | `!objectFound` | No book record | Object missing: free the record and return null. |  | `m_FreeTracked` | `d2_OpenJournalBook.c:134` |
| 4 | Find scene object | automatic | `createInstance` | Page loop test | Hide the scene object, keep it in +0x04, and create a model object from its model (+0x1fc), position (+0x4c) and rotation (+0x84). Bit 0x08 of the object's byte +0x215 is cleared. |  | `d3_SetObjectVisible` `d3_CreateSceneModelObject` | `d2_OpenJournalBook.c:138` |
| 5 | Find scene object | automatic |  | Page loop test | The book already standing in the scene is used for the pages, without a copy. +0x04 = 0 and bit 0x08 of byte +0x215 is cleared. |  |  | `d2_OpenJournalBook.c:145` |
| 6 | Page loop test | automatic | `page < pageCount` | Create page form | Create the renderable form for the next page name and store its handle at +0x228 + page * 4. |  | `d2_CreateRenderableForm` | `d2_OpenJournalBook.c:158` |
| 7 | Page loop test | automatic |  | Fog and sound | All pages of the book are ready, so the opening is finished with fog and sound. |  |  | `d2_OpenJournalBook.c:204` |
| 8 | Create page form | automatic | `!formOk` | No book record | Form creation failed: free the record and return null. Forms created for earlier pages are not destroyed here, and with createInstance the original scene object stays hidden and the new model object stays in the scene. |  | `m_FreeTracked` | `d2_OpenJournalBook.c:161` |
| 9 | Create page form | automatic |  | Page loop test | Texture names use page number index + 1. Each material of the book model whose name equals the top or bottom name has its texture (+0x50) saved into the form record (+0x110 or +0x114, stride 700) and replaced by the form's render texture. The form is rendered. Forms with loop index above 2 are hidden. | `hiddenPages += page > 2`<br>`page++` | `sprintf` `d2_CaptureFormPageTextures` `strcmpi` `d2_RenderFormToTextures` `d2_SetGroupVisibility` | `d2_OpenJournalBook.c:165` |
| 10 | Fog and sound | automatic | `wBuffer` | Book record ready | W buffer active: remember the flag in byte +0x272, switch fog off, then play the opening sound. | `fogDisabled = 1`<br>`ret = 1` | `d3_SetFogEnabled` `sb_PlayVoice` | `d2_OpenJournalBook.c:205` |
| 11 | Fog and sound | automatic |  | Book record ready | Plays the sample named by str_Aufklappen_s (Aufklappen: opening) from d3snd_BookSampleBank with pan 0x3f and volume 0x7f. | `ret = 1` | `sb_PlayVoice` | `d2_OpenJournalBook.c:209` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_OpenJournalBook(objectName, createInstance, pageCount, forms...) | A screen opens a 3D book, such as a journal, and passes one form per page. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `allocOk` | input | bool | 1 |  | m_alloc(0x274, str_f3_sv_OpenBook_b) returned a block. |
| `objectFound` | input | bool | 1 |  | d3_FindSceneObjectByName(name, 1) returned an object. |
| `createInstance` | input | bool | 0 |  | Second argument is nonzero: hide the scene object and create a model object from it. |
| `pageCount` | input | int | 4 | 0..16 | Third argument, a char. One form name follows per page as a variadic argument. |
| `formOk` | input | bool | 1 |  | d2_CreateRenderableForm returned a nonzero handle for the current page. |
| `wBuffer` | input | bool | 0 |  | Low byte of d3_WBufferEnabled is nonzero. |
| `page` | internal | int | 0 |  | Loop index, 0 based. |
| `hiddenPages` | output | int | 0 |  | Pages whose form group was hidden after rendering (loop index above 2). |
| `fogDisabled` | output | bool | 0 |  | d3_SetFogEnabled(0) was called and the old W buffer flag was stored in byte +0x272. |
| `ret` | output | bool | 0 |  | 1 when the record is returned, 0 for null. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenJournalBook` | C source | RELOC | GOLDTL `0x00534c40` | [`d2_OpenJournalBook.c`](../../../../src/Develop/Units/d2.v1/d2_OpenJournalBook.c) |

## Notes

- The page turn state is initialized here and used by RELOC functions: byte +0x270 is the first shown page and +0x271 the page count. d2_TurnBookPages (0x00535270) moves +0x270 by 2 forward or back, refuses to pass the last pair or go below 0 and refuses while a turn animation runs, and swaps the page textures. +0x268 and +0x26c are element ids of the forward and back hotspots that d2_UpdatePagedPanel (0x005350d0) tests against d2_CurrentElementId on a left click; this function sets both to -1 and no other writer was found in the sources. Button actions 0x767 and 0x768 turn pages through d2_HandleBookPageButton (0x00534c20). d3_CloseBookPagerDialog (0x00534f30) closes the book: it removes the animation, restores the original scene object and resets the page forms.
- The form table base is 0x10382e4 in GOLDTL and 0xfdd744 in GOLDDETL (0x0051d530). GOLD and GOLDDE compile another body of this function (0x0052f390 and 0x0052f360), modelled in ui-d2-book-lifecycle.
