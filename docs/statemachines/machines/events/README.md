# events: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

21 machines, 143 states, 300 transitions. 23 of 23 functions ruled on.

## Hierarchy

- [Event scripts overview](events-overview.md) (dispatcher, level 1, 4 states)
  - [Event script slot lifecycle](script-slot-lifecycle.md) (lifecycle, level 2, 5 states)
    - [Script start line](script-run-line.md) (dispatcher, level 3, 6 states)
    - [Script statement interpreter](script-statement-dispatch.md) (dispatcher, level 3, 9 states)
      - [Script call frame stack](script-call-frame-stack.md) (fsm, level 3, 3 states)
      - [Script engine command call](script-command-call.md) (sequence, level 3, 4 states)
      - [Script expression evaluator](script-expression-eval.md) (fsm, level 3, 5 states)
      - [Script keyword dispatch](script-keyword-dispatch.md) (dispatcher, level 4, 10 states)
      - [Script variable statement](script-variable-assignment.md) (dispatcher, level 4, 5 states)
    - [Script step mode](script-step-mode.md) (fsm, level 3, 3 states)
  - [Town chronicle reader](history-text-reader.md) (fsm, level 2, 4 states)
    - [Chronicle command line](history-command-dispatch.md) (dispatcher, level 3, 30 states)
      - [Chronicle demand change](history-demand-command.md) (dispatcher, level 4, 4 states)
      - [Chronicle execution](history-execution-command.md) (sequence, level 4, 4 states)
      - [Chronicle gain or loss of a person](history-signed-person-command.md) (sequence, level 4, 4 states)
      - [Chronicle law change](history-law-command.md) (dispatcher, level 4, 3 states)
    - [Chronicle text placeholder](history-context-dispatch.md) (dispatcher, level 3, 19 states)
      - [One of the five richest](history-top-five-pick.md) (fsm, level 4, 4 states)
      - [Random office holder or cleric](history-random-person.md) (fsm, level 4, 5 states)
    - [Chronicle date label](history-date-parse.md) (sequence, level 4, 5 states)
  - [Shop greeting script start](shop-intro-script-start.md) (sequence, level 3, 7 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Chronicle command line](history-command-dispatch.md) | dispatcher | 3 | 30 | 60 | native | The third label of a chronicle entry is a command line with space separated words. hst_ParseCommandline_2nd_Pass looks each word up in a table of 27 command names and calls the handler, which changes the town: fires, sieges, taxes, laws, punishments. Commands may name a person slot of the group that the entry text filled before. |
| [Chronicle date label](history-date-parse.md) | sequence | 4 | 5 | 10 | source | hst_ParseDate reads a ten character date label DD.MM.YYYY from the history file. The year is returned relative to 1400. A day or month of 00 means it is not known, and the displayed date becomes shorter. |
| [Chronicle demand change](history-demand-command.md) | dispatcher | 4 | 4 | 13 | source | The command NACHFRAGE-PLUS_WAFFEN_20 raises or lowers the demand for one class of goods in the active town. Every traded object of that class gets a new price, the given percentage above or below its base price. |
| [Chronicle execution](history-execution-command.md) | sequence | 4 | 4 | 4 | source | The command STRAFE_HINRICHTUNG sentences the person in the slot to death. The handler chooses the method, gathers the two judges, an official and all players as participants, and queues the execution for 10:00 on the next day. |
| [Chronicle gain or loss of a person](history-signed-person-command.md) | sequence | 4 | 4 | 4 | source | The commands VERMOEGEN (here: the cash a person holds) and ANSEHEN_BEI_AMTSTRAEGERN (reputation with office holders) give something to the person in the named slot or take it away. Both read -PLUS_<n> or -MINUS_<n>. |
| [Chronicle law change](history-law-command.md) | dispatcher | 4 | 3 | 4 | source | The commands GESETZ and GESETZ_REL change one of two town laws: RECHTSPRECHUNG_HAERTE (severity of justice, law 0) or AEMTEREINKOMMEN (income of offices, law 0xf). GESETZ sets a value; GESETZ_REL was meant to add to or subtract from the current one. |
| [Chronicle text placeholder](history-context-dispatch.md) | dispatcher | 3 | 19 | 49 | native | Chronicle texts contain placeholders such as _NEW0_BUERGERMEISTER. hst_ParseContext picks a fitting person, building or amount from the running game and writes its name into the text. A group remembers up to eight picks so that later placeholders and the command line mean the same person. |
| [Event script slot lifecycle](script-slot-lifecycle.md) | lifecycle | 2 | 5 | 18 | native | The event script engine runs the .esc scripts that drive cutscenes, shop greetings and scripted building scenes. It owns 128 script slots of 0xc98 bytes. A slot is free (id -1), loaded, running (flag bit 1 at +0x124), parked on a blocking command (+0xc60 set) or running its exit function (flag bits 1 and 2). evt_ExecuteScripts steps every running slot once per call through evt_ExecuteScript. The client executor saves and restores the current script pointer through the 32-entry script_stack. |
| [Event scripts overview](events-overview.md) | dispatcher | 1 | 4 | 6 | native | The script engine that plays scripted scenes such as shop greetings, and the scripts the game starts through it. |
| [One of the five richest](history-top-five-pick.md) | fsm | 4 | 4 | 8 | source | Two handlers look for a wealthy person. They go through all 768 people, keep a sorted list of the five largest fortunes and then draw one of the five at random. |
| [Random office holder or cleric](history-random-person.md) | fsm | 4 | 5 | 12 | source | Five placeholder handlers pick a random person with a certain office or profession. They start at a random place in the list of 768 people and walk once around it. A digit in the placeholder says whether players, computer characters or both may be picked. |
| [Script call frame stack](script-call-frame-stack.md) | fsm | 3 | 3 | 11 | source | A script has 16 call frames of 0xb0 bytes at +0x128. evt_EnterFunction opens the first free frame for a script function and binds the arguments to new local variables; evt_ExitFunction closes the top frame at the function's closing brace or at return. The first frame belongs to main (or to exit) and takes its arguments from the start line instead of from expressions. |
| [Script engine command call](script-command-call.md) | sequence | 3 | 4 | 7 | source | evt_ExecuteCommand calls a registered engine command from a script. It evaluates one expression per declared parameter, converts each by type, checks the closing parenthesis and calls the C function with pointers to the values. A command that wants to wait stores itself in the script's wait field; the script then repeats the call through evt_ReenterCommand on later steps until the command stops asking. |
| [Script expression evaluator](script-expression-eval.md) | fsm | 3 | 5 | 23 | native | evt_ParseExpression computes the value of one script expression: a command argument, an if or while condition, an array index or the right side of an assignment. It reads operands and operators left to right with no operator precedence, keeps a running integer value and a pending operator, and recurses for parentheses and for the right side of a comparison. |
| [Script keyword dispatch](script-keyword-dispatch.md) | dispatcher | 4 | 10 | 9 | native | The keyword switch of evt_ParseLine. A keyword token carries the index of the word in the engine's keyword table: 0 do, 1 while, 2 if, 3 return, 4 else, 5 #include, 6 #singlestep, 7 #normalstep, 8 #multistep. Ids 1 to 8 have handlers. evt_GetToken only produces ids 1 to 8: its keyword loop starts at the while slot (GOLDTL 0x0042681c, mov edi 0x14cb3b0), so do is never read as a keyword. |
| [Script start line](script-run-line.md) | dispatcher | 3 | 6 | 5 | native | evt_ParseCommandline starts a loaded script from a text line of arguments. The line is split on spaces into at most the tokens it finds; tokens whose first character is a digit become integers through atoi, all others (also a leading minus sign) stay text. With no argument the script starts through evt_RunScript, with one to seven through evt_RunScriptWithCommandline, which checks the count against the parameters of main. |
| [Script statement interpreter](script-statement-dispatch.md) | dispatcher | 3 | 9 | 22 | source | evt_ParseLine is the interpreter loop. It reads tokens from the script text and acts on the token kind until a statement ends with a semicolon, a block closes, the text ends or the script stops running. One call normally executes one statement. |
| [Script step mode](script-step-mode.md) | fsm | 3 | 3 | 5 | source | Each script has a step mode at +0xc84 that sets its pace. Normal (0) runs one statement per engine step. Single step (1) also makes action commands wait until the action has finished. Multi step (2) runs statements back to back inside one engine step. Scripts switch mode with the directives #singlestep, #normalstep and #multistep. |
| [Script variable statement](script-variable-assignment.md) | dispatcher | 4 | 5 | 5 | source | evt_ProcessSymbol handles a statement that starts with a variable name. An optional index in square brackets selects an array element, then the delimiter decides: = assigns an expression, ++ adds one, -- subtracts one. |
| [Shop greeting script start](shop-intro-script-start.md) | sequence | 3 | 7 | 10 | source | init_StartPurchaseScript starts the Einkauf (purchase) script of a shop when a visitor walks in: the scene in which the shopkeeper greets the customer. It finds the building owner among the characters present in the scene, builds the script path locations\<name>\Einkauf_<name>.esc from the building or object prototype name, ends a script the owner may still be running and starts the new one with the owner's scene record and the greeting sound callback. |
| [Town chronicle reader](history-text-reader.md) | fsm | 2 | 4 | 15 | native | Each town has a history text file (historie\text_H_<town>) with dated entries. An entry is three labels: the date, the text shown to the player and a command line with effects on the town. hst_HistoryTextActive says whether the chronicle can still be read; the cursor moves forward through the entries as the years pass. |
