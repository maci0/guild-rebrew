# Text placeholder expansion

Generated from [`data/ui/ui-d2-placeholder-markup-dispatch.json`](../../data/ui/ui-d2-placeholder-markup-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Appends a text to the current window and expands its directives first. A directive is a percent sign, dollar sign or opening brace, an optional digit and a letter. Letters either substitute game values, reserve icon slots, clear the window text, or are left for the text drawer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-placeholder-markup-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 13 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Text placeholder expansion](../../svg/ui/ui-d2-placeholder-markup-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not called" as s0
    state "Window and text available?" as s1
    state "Scan for a directive" as s2
    state "Read digit and letter" as s3
    state "Clear the window text (C)" as s4
    state "Replace with a value (w I W u U b B e E N a r D T S s)" as s5
    state "Record an icon slot (t l m i)" as s6
    state "Start a group (G)" as s7
    state "Literal percent sign (%)" as s8
    state "Leave as is (F and all others)" as s9
    state "Does the result fit?" as s10
    state "Text appended" as s11
    state "Nothing appended" as s12
    [*] --> s0
    s0 --> s1: append
    s1 --> s12: [!window_ok || !text_ok]
    s1 --> s2
    s2 --> s3: [remaining ＞ 0]
    s2 --> s10
    s3 --> s4: [letter == 67]
    s4 --> s2: next
    s3 --> s5: [is_subst]
    s5 --> s12: next [overflow]
    s5 --> s2: next
    s3 --> s6: [is_icon]
    s6 --> s2: next
    s3 --> s7: [letter == 71]
    s7 --> s12: next [overflow]
    s7 --> s2: next
    s3 --> s8: [letter == 37]
    s8 --> s2: next
    s3 --> s9
    s9 --> s2: next
    s10 --> s12: [!fits]
    s10 --> s11
    s11 --> [*]
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | No text is being appended. |  |
| Window and text available? |  | choice | The current window must have text storage and the text id must resolve to a string of at most 0x17c0 characters. |  |
| Scan for a directive |  | choice | Characters are copied unchanged until a percent sign, a dollar sign or an opening brace is found. |  |
| Read digit and letter |  | choice | An optional digit 0 to 9 follows the trigger character, then the directive letter decides what happens. |  |
| Clear the window text (C) |  | normal | $C wipes the text and icon list collected so far for the window and removes its child controls. |  |
| Replace with a value (w I W u U b B e E N a r D T S s) |  | normal | Most of these letters insert fixed sample text, not live game data: I the number 9999, i with a digit 999 with thousands dots, S and s the string XXXXXXXXX (or ten spaces after $), N the text Spielername, D the season of a zeroed date, r a random entry of a text family (gm_RandomMod). u U b B e E insert nothing: they remove themselves and set the article case that the next S, s or G uses for its prefix. W copies the text scanned so far into the window text, marks the window field 0x10161b8 with 2 and calls d2_SetForm with the digit arguments. |  |
| Record an icon slot (t l m i) |  | normal | The directive reserves an entry in the window's icon list (value 0x1c70 for t, l and mt, -1 for the i family). More than 0x40 icons are reported as an error text and skipped. |  |
| Start a group (G) |  | normal | G inserts text entry 0x48e + 14 * rec[0]. rec is a local record whose first byte is always 0x0b (0x0051c8b7), so the entry is 0x528, optionally narrowed by the digit through io_SelectDelimitedString and prefixed with the article chosen by an earlier u U b B e E. What entry 0x528 says was not looked up. |  |
| Literal percent sign (%) |  | normal | A doubled percent sign becomes the control character 0x16, which the text drawer shows as a percent sign. |  |
| Leave as is (F and all others) |  | normal | F and unknown letters are stepped over without change. |  |
| Does the result fit? |  | choice | The window text plus the expanded text may not exceed 0x17cf characters. |  |
| Text appended |  | final | The expanded text is added to the window text and a per window field (table at 0x10161b8) is set to 2. The meaning of that field is not established. |  |
| Nothing appended |  | final | The caller gets -1 and the work buffer is not appended. Window changes made by directives before the failure stay: C has already cleared the window text and icons, and W has already copied the text before it into the window. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | append |  | Window and text available? | A caller appends a text, given as a text id below 0x4800 or as a string pointer, to the current window. | `remaining = directives` |  | `0x0051c840` |
| 1 | Window and text available? | automatic | `!window_ok \|\| !text_ok` | Nothing appended | No text storage, a missing text entry or an overlong text: nothing is appended. | `ret = -1` |  | `0x0051c8a0` |
| 2 | Window and text available? | automatic |  | Scan for a directive | The text was copied into the work buffer. |  |  | `0x0051c9be` |
| 3 | Scan for a directive | automatic | `remaining > 0` | Read digit and letter | A trigger character was found. | `remaining--` |  | `0x0051ca00` |
| 4 | Scan for a directive | automatic |  | Does the result fit? | The end of the text was reached. |  |  | `0x0051de83` |
| 5 | Read digit and letter | automatic | `letter == 67` | Clear the window text (C) | The text asks to wipe what the window shows so far. Directive letter C. |  |  | `0x0051ca07` |
| 6 | Clear the window text (C) | next |  | Scan for a directive | Scanning continues behind the directive. |  |  | `0x0051c9af` |
| 7 | Read digit and letter | automatic | `is_subst` | Replace with a value (w I W u U b B e E N a r D T S s) | One of the directive letters w I W u U b B e E N a r D T S s. |  |  | `0x0051ca43` |
| 8 | Replace with a value (w I W u U b B e E N a r D T S s) | next | `overflow` | Nothing appended | An S or s substitution would make the work buffer too long, so the whole call gives up with -1. | `ret = -1` |  | `0x0051cad6` |
| 9 | Replace with a value (w I W u U b B e E N a r D T S s) | next |  | Scan for a directive | Scanning continues behind the directive. |  |  | `0x0051c9af` |
| 10 | Read digit and letter | automatic | `is_icon` | Record an icon slot (t l m i) | One of the directive letters t l m i. |  |  | `0x0051ceb0` |
| 11 | Record an icon slot (t l m i) | next |  | Scan for a directive | Scanning continues behind the directive. |  |  | `0x0051c9af` |
| 12 | Read digit and letter | automatic | `letter == 71` | Start a group (G) | The text contains the group directive, letter G. Its meaning is unknown. |  |  | `0x0051db24` |
| 13 | Start a group (G) | next | `overflow` | Nothing appended | The inserted G text would make the work buffer too long, so the whole call gives up with -1. | `ret = -1` |  | `0x0051dbd6` |
| 14 | Start a group (G) | next |  | Scan for a directive | Scanning continues behind the directive. |  |  | `0x0051c9af` |
| 15 | Read digit and letter | automatic | `letter == 37` | Literal percent sign (%) | The text asks for a real percent sign. Directive letter %. |  |  | `0x0051de36` |
| 16 | Literal percent sign (%) | next |  | Scan for a directive | Scanning continues behind the directive. |  |  | `0x0051c9af` |
| 17 | Read digit and letter | automatic |  | Leave as is (F and all others) | One of the directive letters F and all others. |  |  | `0x0051c9af` |
| 18 | Leave as is (F and all others) | next |  | Scan for a directive | Scanning continues behind the directive. |  |  | `0x0051c9af` |
| 19 | Does the result fit? | automatic | `!fits` | Nothing appended | The window text would become too long. | `ret = -1` |  | `0x0051debd` |
| 20 | Does the result fit? | automatic |  | Text appended | The text fits and is appended. | `ret = 0` |  | `0x0051dec3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `append` | d2_AppendPlaceholderMarkup(id) | Some screen adds a line of text to the window it is filling. |
| `next` | Directive handled | The directive was expanded or skipped and the scan goes on with the rest of the text. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `window_ok` | input | bool | 1 |  | hst_CommandlineErrorFlag is nonzero and the current window has its text flag (+0x10161d0 table) set. |
| `text_ok` | input | bool | 1 |  | The text entry exists and is not longer than 0x17c0. |
| `directives` | input | int | 1 | 0.. | Trigger characters in the text. |
| `letter` | input | int | 73 |  | Character code of the directive letter. |
| `is_subst` | input | bool | 1 |  | The letter is one of w I W u U b B e E N a r D T S s. The model groups them; each has its own case. |
| `is_icon` | input | bool | 0 |  | The letter is one of t l m i. |
| `fits` | input | bool | 1 |  | strlen(window text) + strlen(buffer) is at most 0x17cf. |
| `remaining` | internal | int | 0 |  | Directives not yet handled. |
| `ret` | output | int | 0 |  | Return value: 0 appended, -1 rejected. |
| `overflow` | input | bool | 0 |  | An S, s or G directive would push the work buffer past 0x17cb characters (0x0051cad0, 0x0051ce1f, 0x0051dbd0, 0x0051dda2). The function then returns -1 at once. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AppendPlaceholderMarkup` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0051c840` | [`d2_AppendPlaceholderMarkup.c`](../../../../src/Develop/Units/d2.v1/d2_AppendPlaceholderMarkup.c) |

## Notes

- The C body is SIZE_MISMATCH in GOLDTL (6048 bytes), the only edition with a row for this function. The GOLDTL listing was read for the scanner: trigger test up to 0x0051c9be, dispatch at 0x0051ca00 through the jump table at 0x0051df28 with index bytes at 0x0051df88 for characters 0x25 to 0x77.
- Native case targets: C 0x51ca07, S and s 0x51ca43, F 0x51caa2, t 0x51ceb0, l 0x51ced4, T 0x51cef8, w 0x51cf9f, i 0x51cfe2, I 0x51d39f, m 0x51d491, W 0x51d523, u 0x51d63e, U 0x51d674, b 0x51d6bd, B 0x51d715, e 0x51d76d, E 0x51d777, N 0x51d7ef, a 0x51d890, r 0x51d96d, D 0x51da9f, G 0x51db24, percent 0x51de36, all others 0x51c9af. The set of letters matches the C switch.
- Entry checks read natively: return -1 when the dword 0x1052de0 (C name hst_CommandlineErrorFlag) is 0 (0x0051c8a0), when the current window has no text storage (+0x10161d0, 0x0051c8ee), when a text id below 0x4800 has no entry in txt_TextEntries (0x0051c929) or its text is longer than 0x17c0 (0x0051c947); an empty text skips to the end (0x0051c999). The scanner triggers on '%', '$' and '{' (0x0051c9b6..0x0051c9be) and takes one following digit as argument (0x0051c9c6..0x0051c9dc). The final length test (cmp with 0x17cf at 0x0051debd) was read from the listing. The letter case bodies were compared with the binary by named calls per case: C d2_ClearWindowChildren; s and S io_SelectDelimitedString, io_CopyTrailingDigits and main_GetLanguage for the three gender pairs (native 0x0051cbe4, 0x0051ccaa, 0x0051cd79 pass 4 or 8 to one merged call where the C has two calls); w io_SelectDelimitedString; i ReportClientMessage (more than 0x40 icon slots); W d2_SetForm; r ReportClientMessage and gm_RandomMod; D gm_PackGameTime and gm_GetSeasonFromDate; G io_SelectDelimitedString and main_GetLanguage. Order and arguments agree; the remaining constant differences are stack offsets and inlined memset counts. The buffer arithmetic inside each case was not compared instruction by instruction.
- The grouping of letters into substitution and icon classes is a reading aid of this model. The code handles each letter in its own case.
