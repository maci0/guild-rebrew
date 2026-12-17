# Script keyword dispatch

Generated from [`data/events/script-keyword-dispatch.json`](../../data/events/script-keyword-dispatch.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md) / [Script statement interpreter](script-statement-dispatch.md)

The keyword switch of evt_ExecuteStatements. A keyword token carries the index of the word in the engine's keyword table: 0 do, 1 while, 2 if, 3 return, 4 else, 5 #include, 6 #singlestep, 7 #normalstep, 8 #multistep. Ids 1 to 8 have handlers. evt_ReadToken only produces ids 1 to 8: its keyword loop starts at the while slot (GOLDTL 0x0042681c, mov edi 0x14cb3b0), so do is never read as a keyword.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-keyword-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 10 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Script keyword dispatch](../../svg/events/script-keyword-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Keyword token" as s0
    state "While loop" as s1
    state "If" as s2
    state "Return" as s3
    state "Else" as s4
    state "include" as s5
    state "singlestep" as s6
    state "normalstep" as s7
    state "multistep" as s8
    state "Unsupported keyword" as s9
    [*] --> s0
    s0 --> s1: [kw == 1]
    s0 --> s2: [kw == 2]
    s0 --> s3: [kw == 3]
    s0 --> s4: [kw == 4]
    s0 --> s5: [kw == 5]
    s0 --> s6: [kw == 6]
    s0 --> s7: [kw == 7]
    s0 --> s8: [kw == 8]
    s0 --> s9
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Keyword token |  | initial, choice | A keyword was read at statement level and the child script prefix was cleared. |  |
| While loop | `1` | final | A while loop head. The condition in parentheses is evaluated. If it is false the body is skipped; if true a loop entry with the position of the while keyword is pushed (at most 8 nested loops, else Too many looplevel is logged). |  |
| If | `2` | final | An if statement. evt_ParseIfHead requires '(' after the keyword, evaluates the condition and pushes a block level of kind 2 with the keyword position and the result (at most 8 levels, else Too many looplevel... is logged). If the condition is false it skips the block after an opening brace, or everything up to the next semicolon for a single statement. |  |
| Return | `3` | final | Return from a script function. The expression after the keyword is evaluated and stored in evt_ReturnValue, and the call frame is popped. Returning from main ends the script. |  |
| Else | `4` | final | An else branch. evt_TrySkipIfFalseBlock reads the condition word of block slot count + 1 of the current frame (frame + count * 16 + 0x44, block slots start at +0x30), one slot above the entry the closed if wrote at slot count. If that word is nonzero the else body is skipped: a following if keyword skips a whole brace block, otherwise everything up to the next semicolon. The if's own condition is not read. |  |
| #include | `5` | final | The #include directive pulls another script file in. evt_IncludeScript was not read. |  |
| #singlestep | `6` | final | The #singlestep directive. From now on commands such as PlayAnimation make the script wait until the action is finished. |  |
| #normalstep | `7` | final | The #normalstep directive. Commands start their action and the script continues with one statement per step. |  |
| #multistep | `8` | final | The #multistep directive. The script runs statement after statement inside a single step until it changes mode or stops; a command that sets the wait field does not end the step (evt_RunGfxScript.c:43-46). |  |
| Unsupported keyword |  | final | The keyword has no handler. The log gets Keyword is not surported (spelling as in the game) and the script is asked to end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Keyword token | automatic | `kw == 1` | While loop | A while loop head selects evt_ParseWhile. |  | `evt_ParseWhile` | `evt_ExecuteStatements.c:79` |
| 1 | Keyword token | automatic | `kw == 2` | If | An if statement selects evt_ParseIfHead. |  | `evt_ParseIfHead` | `evt_ExecuteStatements.c:82` |
| 2 | Keyword token | automatic | `kw == 3` | Return | The script function is finished and hands its result to the caller. The keyword return selects evt_ReturnFromFunction. |  | `evt_ReturnFromFunction` | `evt_ExecuteStatements.c:100` |
| 3 | Keyword token | automatic | `kw == 4` | Else | An else branch selects evt_TrySkipIfFalseBlock. |  | `evt_TrySkipIfFalseBlock` | `evt_ExecuteStatements.c:85` |
| 4 | Keyword token | automatic | `kw == 5` | #include | The #include directive pulls another script file in selects evt_IncludeScript. |  | `evt_IncludeScript` | `evt_ExecuteStatements.c:88` |
| 5 | Keyword token | automatic | `kw == 6` | #singlestep | The #singlestep directive selects evt_SetScriptFlowState1. |  | `evt_SetScriptFlowState1` | `evt_ExecuteStatements.c:91` |
| 6 | Keyword token | automatic | `kw == 7` | #normalstep | The #normalstep directive selects evt_ClearScriptFlowState. |  | `evt_ClearScriptFlowState` | `evt_ExecuteStatements.c:97` |
| 7 | Keyword token | automatic | `kw == 8` | #multistep | The #multistep directive selects evt_SetScriptFlowState2. |  | `evt_SetScriptFlowState2` | `evt_ExecuteStatements.c:94` |
| 8 | Keyword token | automatic |  | Unsupported keyword | Any keyword id outside 1 to 8 ends the script with an error. evt_ReadToken never produces such an id, so this branch is not reached from script text. |  | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_ExecuteStatements.c:102` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kw` | input | int | 1 | 0 = do, 1 = while, 2 = if, 3 = return, 4 = else, 5 = #include, 6 = #singlestep, 7 = #normalstep, 8 = #multistep | Keyword id from the token: the index of the word in the 16 byte keyword table. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_ExecuteStatements` | C source | RELOC | GOLDTL `0x004291c0` | [`evt_ExecuteStatements.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ExecuteStatements.c) |
| `evt_AllocScriptEngineBuffers` | native disassembly | NEAR_MATCHING | GOLDTL `0x00429920` | [`evt_AllocScriptEngineBuffers.c`](../../../../src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c) |
| `evt_ParseWhile` | C source | RELOC | GOLDTL `0x00427070` | [`evt_ParseWhile.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ParseWhile.c) |
| `evt_TrySkipIfFalseBlock` | C source | RELOC | GOLDTL `0x004275a0` | [`evt_TrySkipIfFalseBlock.c`](../../../../src/Develop/DieGildeAddOn/game/evt_TrySkipIfFalseBlock.c) |
| `evt_ReturnFromFunction` | C source | RELOC | GOLDTL `0x00427530` | [`evt_ReturnFromFunction.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ReturnFromFunction.c) |

## Notes

- The keyword order comes from the table slots written by evt_AllocScriptEngineBuffers: do at the table base, then while, if, return, else, #include, #singlestep, #normalstep, #multistep at 0x10 byte steps (GOLDTL 0x014cb3a0 onward). The function is SIZE_MISMATCH in C; its native body is a straight copy sequence without branches after the slot loop, and the last part (0x00429b82 to 0x00429cd3) was read in full.
- Else condition slot: evt_TrySkipIfFalseBlock.c reads x + count * 16 + 0x44 (GOLDTL 0x004275b6, mov esi [edx + eax + 0x44] with edx = count << 4); evt_ParseIfHead writes its entry at loop[count] = x + 0x30 + count * 16 before raising count, and the closing brace or semicolon lowers count again. Which construct last wrote slot count + 1 decides the else; a fresh frame has it 0 only if the frame memory was cleared, which was not traced.
- The keyword spellings were read from the binary (0x006796e8 to 0x00679735).
- evt_ParseIfHead (evt_ReadToken.c:228, GOLDTL 0x00427280, RELOC) logs Syntax error: '(' missing! and returns without a level when no '(' follows. Otherwise it evaluates the condition with evt_EvaluateExpression, writes a level entry with active 2, the keyword position and the condition, and marks it skip 0 when an opening brace (delimiter 8) follows and skip 1 when not. A ninth level logs Too many looplevel... and is dropped. A false condition skips the brace block with evt_SkipBlock, returns at once when another delimiter follows, and otherwise seeks the next semicolon, logging Syntax error: ';' missing! if there is none. It always returns 0.
