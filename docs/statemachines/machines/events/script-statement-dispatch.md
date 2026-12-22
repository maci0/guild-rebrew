# Script statement interpreter

Generated from [`data/events/script-statement-dispatch.json`](../../data/events/script-statement-dispatch.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md)

evt_ExecuteStatements is the interpreter loop. It reads tokens from the script text and acts on the token kind until a statement ends with a semicolon, a block closes, the text ends or the script stops running. One call normally executes one statement.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-statement-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 22 | `token kind returned by evt_ReadToken` |

Reviewed: a second reader compared every transition with the code.

![Script statement interpreter](../../svg/events/script-statement-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Read next token" as s0
    state "Keyword" as s1
    state "Engine command" as s2
    state "Variable statement" as s3
    state "Script function call" as s4
    state "Variable declaration" as s5
    state "Child script prefix" as s6
    state "Closing brace" as s7
    state "Statement done" as s8
    [*] --> s0
    s0 --> s7: token [tok == 1 && delim == 9]
    s7 --> s8: [blocks ＞ 0 && loop_block]
    s7 --> s8: [blocks ＞ 0]
    s7 --> s8: [popped]
    s7 --> s8
    s0 --> s8: token [tok == 1 && delim == 10]
    s0 --> s0: token [tok == 1]
    s0 --> s1: token [tok == 10]
    s1 --> s0: [kw ≥ 1 && kw ≤ 8]
    s1 --> s8
    s0 --> s2: token [tok == 4]
    s2 --> s0
    s0 --> s3: token [tok == 2]
    s3 --> s0
    s0 --> s4: token [tok == 3]
    s4 --> s0
    s0 --> s5: token [tok == 8]
    s5 --> s0
    s0 --> s6: token [tok == 11]
    s6 --> s0
    s0 --> s8: token [tok == 12]
    s0 --> s8: token
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Read next token |  | initial | The interpreter is between tokens of a statement. |  |
| Keyword | `10` | normal | A control keyword such as while, if or return, or one of the step mode directives. | [Script keyword dispatch](script-keyword-dispatch.md) |
| Engine command | `4` | normal | A call to a registered engine command, for example PlayAnimation or Sleep. | [Script engine command call](script-command-call.md) |
| Variable statement | `2` | normal | A statement that starts with a variable name: assignment, increment or decrement. | [Script variable statement](script-variable-assignment.md) |
| Script function call | `3` | normal | A call to a function defined in the script. | [Script call frame stack](script-call-frame-stack.md) |
| Variable declaration | `8` | normal | A type name starts a declaration of a local variable. |  |
| Child script prefix | `11` | normal | A child script name used as a prefix, so the next name is looked up in that script. |  |
| Closing brace | `9` | normal | A closing brace ends a loop body, a block or the current function. |  |
| Statement done |  | final | The call returns to evt_RunGfxScript. In multi step mode it is called again at once. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Read next token | token | `tok == 1 && delim == 9` | Closing brace | The script reached a closing brace, so a block, loop or function ends here. |  |  | `evt_ExecuteStatements.c:58` |
| 1 | Closing brace | automatic | `blocks > 0 && loop_block` | Statement done | The brace closes a while body. The read position jumps back to the while keyword so the condition is tested again. | `blocks = blocks - 1` |  | `evt_ExecuteStatements.c:64` |
| 2 | Closing brace | automatic | `blocks > 0` | Statement done | The brace closes a plain block such as an if body; execution continues after it. | `blocks = blocks - 1` |  | `evt_ExecuteStatements.c:61` |
| 3 | Closing brace | automatic | `popped` | Statement done | The brace closes a script function and control returns to the calling function. |  | `evt_PopCallFrame` | `evt_ExecuteStatements.c:68` |
| 4 | Closing brace | automatic |  | Statement done | The brace closes main or the exit function. No caller remains, so the script is asked to end. |  | `evt_PopCallFrame` `evt_RequestScriptExit` | `evt_ExecuteStatements.c:69` |
| 5 | Read next token | token | `tok == 1 && delim == 10` | Statement done | A semicolon ends the statement. If at least two block entries are open and the innermost one has a body without braces (while or if), that entry is popped; for a while entry the position jumps back to the while keyword. With a single open entry nothing is popped. |  |  | `evt_ExecuteStatements.c:131` |
| 6 | Read next token | token | `tok == 1` | Read next token | Any other delimiter is skipped. It also clears the child script prefix. |  |  | `evt_ExecuteStatements.c:56` |
| 7 | Read next token | token | `tok == 10` | Keyword | A keyword selects one of the control handlers. |  |  | `evt_ExecuteStatements.c:76` |
| 8 | Keyword | automatic | `kw >= 1 && kw <= 8` | Read next token | The keyword handler ran; reading continues. |  |  | `evt_ExecuteStatements.c:77` |
| 9 | Keyword | automatic |  | Statement done | A keyword id outside 1 to 8 is logged as not supported and ends the script. evt_ReadToken only produces ids 1 to 8, so script text does not reach this branch. |  | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_ExecuteStatements.c:102` |
| 10 | Read next token | token | `tok == 4` | Engine command | The token names an engine command; its arguments are evaluated and it is called. |  | `evt_ExecuteCommand` | `evt_ExecuteStatements.c:109` |
| 11 | Engine command | automatic |  | Read next token | The command returned. Whether the script now waits is decided by the wait field, checked by the caller. |  |  | `evt_ExecuteStatements.c:109` |
| 12 | Read next token | token | `tok == 2` | Variable statement | The token is a known variable, so an assignment follows. |  | `evt_ParseVariableAssignment` | `evt_ExecuteStatements.c:112` |
| 13 | Variable statement | automatic |  | Read next token | The variable was updated; reading continues with the semicolon. |  |  | `evt_ExecuteStatements.c:112` |
| 14 | Read next token | token | `tok == 3` | Script function call | The token is a function defined in the script. Its arguments are evaluated and a call frame is opened. |  | `evt_EnterFunction` | `evt_ExecuteStatements.c:115` |
| 15 | Script function call | automatic |  | Read next token | Reading continues at the first token of the called function. |  |  | `evt_ExecuteStatements.c:115` |
| 16 | Read next token | token | `tok == 8` | Variable declaration | A type name declares a local variable. evt_ParseSymbolDeclaration was not read. |  | `evt_ParseSymbolDeclaration` | `evt_ExecuteStatements.c:118` |
| 17 | Variable declaration | automatic |  | Read next token | The variable exists now; reading continues. |  |  | `evt_ExecuteStatements.c:118` |
| 18 | Read next token | token | `tok == 11` | Child script prefix | A child script name is remembered as scope and the character after it (the dot) is skipped. |  |  | `evt_ExecuteStatements.c:121` |
| 19 | Child script prefix | automatic |  | Read next token | The next token is resolved inside the child script. |  |  | `evt_ExecuteStatements.c:122` |
| 20 | Read next token | token | `tok == 12` | Statement done | End of the script text. The running flag is cleared. |  |  | `evt_ExecuteStatements.c:143` |
| 21 | Read next token | token |  | Statement done | Plain text that is no variable, command, function or keyword. The script log gets Unknown symbol with the word and the script is asked to end. |  | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_ExecuteStatements.c:125` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `token` | evt_ReadToken | The next token of the script text is read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tok` | input | int | 12 | 0 = text, 1 = delimiter, 2 = symbol, 3 = definition, 4 = command, 5 = integer, 6 = float, 7 = string, 8 = script type, 10 = keyword, 11 = child script, 12 = end | Kind of the token just read (evt_ReadToken). |
| `delim` | input | int | 0 | 0..29 | Delimiter id when tok is a delimiter: 9 is the closing brace, 10 the semicolon. |
| `kw` | input | int | 1 | 0..9 | Keyword id when tok is a keyword (1 to 8). |
| `blocks` | internal | int | 0 | 0..8 | Open loop or block entries in the current call frame (count at +8 of the frame). |
| `loop_block` | input | bool | 0 |  | The block that just closed belongs to a while loop with a saved start position. |
| `popped` | input | bool | 1 |  | evt_PopCallFrame returned 1: a calling function remains. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_ExecuteStatements` | C source | RELOC | GOLDTL `0x004291c0` | [`evt_ExecuteStatements.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ExecuteStatements.c) |

## Sub-machines

- [Script call frame stack](script-call-frame-stack.md): A script has 16 call frames of 0xb0 bytes at +0x128. evt_EnterFunction opens the first free frame for a script function and binds the arguments to new local variables; evt_PopCallFrame closes the top frame at the function's closing brace or at return. The first frame belongs to main (or to exit) and takes its arguments from the start line instead of from expressions.
- [Script engine command call](script-command-call.md): evt_ExecuteCommand calls a registered engine command from a script. It evaluates one expression per declared parameter, converts each by type, checks the closing parenthesis and calls the C function with pointers to the values. A command that wants to wait stores itself in the script's wait field; the script then repeats the call through evt_InvokeExternalCommand on later steps until the command stops asking.
- [Script expression evaluator](script-expression-eval.md): evt_EvaluateExpression computes the value of one script expression: a command argument, an if or while condition, an array index or the right side of an assignment. It reads operands and operators left to right with no operator precedence, keeps a running integer value and a pending operator, and recurses for parentheses and for the right side of a comparison.
- [Script keyword dispatch](script-keyword-dispatch.md): The keyword switch of evt_ExecuteStatements. A keyword token carries the index of the word in the engine's keyword table: 0 do, 1 while, 2 if, 3 return, 4 else, 5 #include, 6 #singlestep, 7 #normalstep, 8 #multistep. Ids 1 to 8 have handlers. evt_ReadToken only produces ids 1 to 8: its keyword loop starts at the while slot (GOLDTL 0x0042681c, mov edi 0x14cb3b0), so do is never read as a keyword.
- [Script variable statement](script-variable-assignment.md): evt_ParseVariableAssignment handles a statement that starts with a variable name. An optional index in square brackets selects an array element, then the delimiter decides: = assigns an expression, ++ adds one, -- subtracts one.

## Notes

- After every handler the loop continues only while the running flag is set. The model returns to fetch unconditionally; a handler that stops the script ends the loop in the real code.
- After an unknown symbol evt_RequestScriptExit (GOLDTL 0x00428720, RELOC) either enters the exit function, adds the exit bit to the running bit at +0x124 and runs it at once through evt_RunGfxScript in multi step mode (+0xc84 = 2), or, without an exit function or on a second request, frees the slot, which clears +0x124 and ends the loop. In the first case the running bit stays set, so the loop of evt_ExecuteStatements (evt_ExecuteStatements.c:124-128 and the loop test at line 130) goes on reading at the text position the nested run left. The model shows that case as yield.
- Token kinds come from script_token_kinds.h. Integer, float and string tokens (5, 6, 7) at statement level fall into the unknown symbol branch.
- Delimiter ids are positions in the 5 byte delimiter table filled by evt_AllocScriptEngineBuffers: 8 is the opening brace, 9 the closing brace, 10 the semicolon.
