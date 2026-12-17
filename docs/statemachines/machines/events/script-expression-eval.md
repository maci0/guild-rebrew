# Script expression evaluator

Generated from [`data/events/script-expression-eval.json`](../../data/events/script-expression-eval.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md) / [Script statement interpreter](script-statement-dispatch.md)

evt_EvaluateExpression computes the value of one script expression: a command argument, an if or while condition, an array index or the right side of an assignment. It reads operands and operators left to right with no operator precedence, keeps a running integer value and a pending operator, and recurses for parentheses and for the right side of a comparison.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-expression-eval)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 23 | `locals level (last delimiter) and op (pending operator)` |

Reviewed: a second reader compared every transition with the code.

![Script expression evaluator](../../svg/events/script-expression-eval.svg)

```mermaid
stateDiagram-v2
    state "Reading" as s0
    state "Comparison result" as s1
    state "Closed by bracket" as s2
    state "Expression end" as s3
    state "Script error" as s4
    [*] --> s0
    s0 --> s4: token [tok == 0]
    s0 --> s4: token [tok == 2 && !index_ok]
    s0 --> s2: token [tok == 1 && (delim == 13 || delim == 28)]
    s0 --> s1: token [tok == 1 && delim == 17]
    s0 --> s1: token [tok == 1 && delim == 19]
    s0 --> s1: token [tok == 1 && delim == 1]
    s0 --> s1: token [tok == 1 && delim == 7]
    s0 --> s1: token [tok == 1 && delim == 16]
    s0 --> s1: token [tok == 1 && delim == 18]
    s0 --> s1: token [tok == 1 && delim == 23]
    s0 --> s1: token [tok == 1 && delim == 22]
    s0 --> s3: token [tok == 1 && (delim == 10 || delim == 11)]
    s0 --> s3: token [tok == 12]
    s0 --> s0: token [tok == 1 && delim != 12]
    s0 --> s0: token [tok == 11]
    s0 --> s0: token [op == 2]
    s0 --> s0: token [op == 4]
    s0 --> s0: token [op == 6]
    s0 --> s0: token [op == 21]
    s0 --> s0: token [op == 24]
    s0 --> s0: token [op == 25]
    s0 --> s0: token [op == 20 && n != 0]
    s0 --> s0: token
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Reading |  | initial | The evaluator is inside an expression, holding a running value and the operator that will combine it with the next operand. |  |
| Comparison result |  | final | A comparison or logic operator ended the expression: the result is the left value compared with the value of everything to the right. |  |
| Closed by bracket |  | final | A closing parenthesis or square bracket ends this (sub)expression and the running value is returned. |  |
| Expression end |  | final | A semicolon, a comma, the end of the text or the given end position stops the evaluation and the running value is returned. |  |
| Script error |  | final | The expression cannot be evaluated. The error is logged, the script is asked to end and the result is 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reading | token | `tok == 0` | Script error | A word that is neither variable, command nor literal. The log gets Unknown symbol with the word. | returns `0` | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_EvaluateExpression.c:191` |
| 1 | Reading | token | `tok == 2 && !index_ok` | Script error | A variable was indexed outside its size. The log gets Array index out of bounce (spelling as in the game) with the variable name. | returns `0` | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_EvaluateExpression.c:131` |
| 2 | Reading | token | `tok == 1 && (delim == 13 \|\| delim == 28)` | Closed by bracket | The closing parenthesis of a command call or sub expression, or the closing bracket of an index. | returns `value` |  | `evt_EvaluateExpression.c:212` |
| 3 | Reading | token | `tok == 1 && delim == 17` | Comparison result | The operator < compares the value so far with the rest of the expression and yields 1 or 0. | returns `value < rhs` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:214` |
| 4 | Reading | token | `tok == 1 && delim == 19` | Comparison result | The operator > compares the value so far with the rest of the expression and yields 1 or 0. | returns `value > rhs` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:216` |
| 5 | Reading | token | `tok == 1 && delim == 1` | Comparison result | The operator == compares the value so far with the rest of the expression and yields 1 or 0. | returns `value == rhs` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:218` |
| 6 | Reading | token | `tok == 1 && delim == 7` | Comparison result | The operator != compares the value so far with the rest of the expression and yields 1 or 0. | returns `value != rhs` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:220` |
| 7 | Reading | token | `tok == 1 && delim == 16` | Comparison result | The operator <= compares the value so far with the rest of the expression and yields 1 or 0. | returns `value <= rhs` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:222` |
| 8 | Reading | token | `tok == 1 && delim == 18` | Comparison result | The operator >= compares the value so far with the rest of the expression and yields 1 or 0. | returns `value >= rhs` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:224` |
| 9 | Reading | token | `tok == 1 && delim == 23` | Comparison result | The operator && combines the value so far with the rest of the expression bit by bit, so it only acts as a logic operator on 0 and 1 values. | returns `rhs & value` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:226` |
| 10 | Reading | token | `tok == 1 && delim == 22` | Comparison result | The operator \|\| combines the value so far with the rest of the expression bit by bit, so it only acts as a logic operator on 0 and 1 values. | returns `rhs \| value` | `evt_EvaluateExpression` | `evt_EvaluateExpression.c:228` |
| 11 | Reading | token | `tok == 1 && (delim == 10 \|\| delim == 11)` | Expression end | A comma ends one argument, a semicolon ends the statement. After a semicolon the evaluator also pops a brace-less while entry and jumps back to the loop head, like the statement loop does. | returns `value` |  | `evt_EvaluateExpression.c:87` |
| 12 | Reading | token | `tok == 12` | Expression end | The script text ended in the middle of an expression. | returns `value` |  | `evt_EvaluateExpression.c:255` |
| 13 | Reading | token | `tok == 1 && delim != 12` | Reading | An arithmetic operator or another delimiter is remembered as the pending operator. It also clears the child script prefix. | `op = delim` |  | `evt_EvaluateExpression.c:254` |
| 14 | Reading | token | `tok == 11` | Reading | A child script name sets the scope for the next variable and skips the dot. It also drops the pending operator: the running value is overwritten with the previous operand and the next operand replaces it, so a + child.x yields only child.x. | `op = 2` |  | `evt_EvaluateExpression.c:201` |
| 15 | Reading | token | `op == 2` | Reading | Plain value: the operand becomes the running value. This is the state at the start and after an assignment sign. The operand is an integer literal, a variable element (int or signed byte), a string (its address), the result of a command call or a part in parentheses, which a recursive call evaluates. | `value = n`<br>`op = 0` |  | `evt_EvaluateExpression.c:232` |
| 16 | Reading | token | `op == 4` | Reading | Addition. The operand is an integer literal, a variable element (int or signed byte), a string (its address), the result of a command call or a part in parentheses, which a recursive call evaluates. | `value = value + n`<br>`op = 0` |  | `evt_EvaluateExpression.c:235` |
| 17 | Reading | token | `op == 6` | Reading | Subtraction. The operand is an integer literal, a variable element (int or signed byte), a string (its address), the result of a command call or a part in parentheses, which a recursive call evaluates. | `value = value - n`<br>`op = 0` |  | `evt_EvaluateExpression.c:238` |
| 18 | Reading | token | `op == 21` | Reading | Multiplication. The operand is an integer literal, a variable element (int or signed byte), a string (its address), the result of a command call or a part in parentheses, which a recursive call evaluates. | `value = value * n`<br>`op = 0` |  | `evt_EvaluateExpression.c:244` |
| 19 | Reading | token | `op == 24` | Reading | Bitwise or with a single bar. The operand is an integer literal, a variable element (int or signed byte), a string (its address), the result of a command call or a part in parentheses, which a recursive call evaluates. | `value = value \| n`<br>`op = 0` |  | `evt_EvaluateExpression.c:247` |
| 20 | Reading | token | `op == 25` | Reading | Bitwise and with a single ampersand. The operand is an integer literal, a variable element (int or signed byte), a string (its address), the result of a command call or a part in parentheses, which a recursive call evaluates. | `value = value & n`<br>`op = 0` |  | `evt_EvaluateExpression.c:250` |
| 21 | Reading | token | `op == 20 && n != 0` | Reading | Integer division of the running value by the operand. | `value = value / n`<br>`op = 0` |  | `evt_EvaluateExpression.c:242` |
| 22 | Reading | token |  | Reading | An operand with no usable pending operator leaves the value unchanged. | `op = 0` |  | `evt_EvaluateExpression.c:231` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `token` | evt_ReadToken | The next token of the expression is read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tok` | input | int | 5 | 0 = text, 1 = delimiter, 2 = symbol, 4 = command, 5 = integer, 6 = float, 7 = string, 11 = child script, 12 = end | Kind of the word or sign just read from the script text. |
| `delim` | input | int | 0 | 1 = ==, 2 = =, 4 = +, 6 = -, 7 = !=, 10 = ;, 11 = ,, 12 = (, 13 = ), 16 = <=, 17 = <, 18 = >=, 19 = >, 20 = /, 21 = *, 22 = \|\|, 23 = &&, 24 = \|, 25 = &, 27 = [, 28 = ] | Which operator or punctuation mark was read, as index in the delimiter table. |
| `n` | input | int | 0 | -1000..1000 | Value of the operand just read: a literal, a variable element, a command result or a parenthesised part. |
| `rhs` | input | int | 0 | -1000..1000 | Value of the rest of the expression, computed by a recursive call. |
| `index_ok` | input | bool | 1 |  | An array index after a variable lies inside the variable's element count. |
| `op` | internal | int | 2 | 0..29 | Pending operator: the delimiter id read before the current operand. |
| `value` | output | int | 0 | -1000000..1000000 | Result of the expression as far as it has been read. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_EvaluateExpression` | C source | RELOC | GOLDTL `0x00428800` | [`evt_EvaluateExpression.c`](../../../../src/Develop/DieGildeAddOn/game/evt_EvaluateExpression.c) |
| `evt_EvaluateScriptExpression` | C source | RELOC | GOLD `0x00429f30` | [`evt_EvaluateScriptExpression.c`](../../../../src/Develop/DieGildeAddOn/game/evt_EvaluateScriptExpression.c) |
| `evt_AllocScriptEngineBuffers` | native disassembly | NEAR_MATCHING | GOLDTL `0x00429920` | [`evt_AllocScriptEngineBuffers.c`](../../../../src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c) |

## Notes

- Evaluation is strictly left to right: 2 + 3 * 4 gives 20.
- The loop also ends, returning the running value, when the script's running flag (mask evt_SCRIPT_RUNNING of +0x124) is cleared, for example by an error inside a command called from the expression (evt_EvaluateExpression.c:81).
- The division branch has no zero check in the code; n == 0 with a pending slash divides by zero natively. The model leaves that case to the last transition instead.
- Float literals (token kind 6) are read but not evaluated, and float, void and unknown typed variables keep the previous operand value.
- Before each token the evaluator searches ahead (evt_FindLogicalOp) for && or || up to the next parenthesis, brace or semicolon and first evaluates the part before it by recursion. In a < b && c < d both comparisons are therefore made before they are combined.
- String operands are copied to the shared buffer evt_StringResult; the integer value is the buffer or element address.
- An opening parenthesis (delimiter 12) is treated as an operand: the recursive result is combined by the pending operator at once (case 0xc of the first switch).
- Delimiter ids are the positions in the 5 byte delimiter table filled by evt_AllocScriptEngineBuffers (order taken from the slot constants in the C file).
- GOLD compiles the same routine as evt_EvaluateScriptExpression (0x00429f30), marked SIZE_MISMATCH. Its native code is instruction for instruction equal to GOLDTL evt_EvaluateExpression (0x00428800, RELOC) once addresses are masked: the same 22 calls in the same order (the self calls, and the formatter 0x005de7a2 in place of 0x0064d41a); only the 8 trailing padding bytes differ.
