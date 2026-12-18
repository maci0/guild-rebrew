# Chronicle command line

Generated from [`data/events/history-command-dispatch.json`](../../data/events/history-command-dispatch.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md)

The third label of a chronicle entry is a command line with space separated words. hst_ParseCommandline_2nd_Pass looks each word up in a table of 27 command names and calls the handler, which changes the town: fires, sieges, taxes, laws, punishments. Commands may name a person slot of the group that the entry text filled before.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 30 | 60 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle command line](../../svg/events/history-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No command line" as s0
    state "Reading words" as s1
    state "Find the command" as s2
    state "FEST" as s3
    state "BELAGERUNG_START" as s4
    state "AUFSTAND" as s5
    state "BRAND" as s6
    state "WIRBELSTURM" as s7
    state "STADTKASSE" as s8
    state "VERMOEGEN_STEUER" as s9
    state "VERMOEGEN" as s10
    state "ANSEHEN_BEI_AMTSTRAEGERN" as s11
    state "KILL_PLAYER" as s12
    state "STRAFE_HINRICHTUNG" as s13
    state "STRAFE_KERKER" as s14
    state "AMTSTRAEGER_INVENTAR_PLUS" as s15
    state "GESETZ" as s16
    state "GESETZ_REL" as s17
    state "GLAUBENSWECHSEL" as s18
    state "AUFRUHR" as s19
    state "GILDENSITZE_BRACH" as s20
    state "NACHFRAGE" as s21
    state "SOELDNER_PLUENDERN" as s22
    state "SOELDNER_MARODIEREN" as s23
    state "FERNHANDEL_RAUBRITTER" as s24
    state "SPENDE_ANSEHEN" as s25
    state "BETEILIGUNG" as s26
    state "KOMMENTARE" as s27
    state "PEST" as s28
    state "INVENTAR_PLUS" as s29
    [*] --> s0
    s0 --> s0: parse [!label_ok]
    s0 --> s0: parse [group_given && !group_ok]
    s0 --> s1: parse
    s1 --> s2: word
    s1 --> s0: end
    s2 --> s3: [cmd == 0]
    s2 --> s4: [cmd == 1]
    s2 --> s5: [cmd == 2]
    s2 --> s6: [cmd == 3]
    s2 --> s7: [cmd == 4]
    s2 --> s8: [cmd == 5]
    s2 --> s9: [cmd == 6]
    s2 --> s10: [cmd == 7]
    s2 --> s11: [cmd == 8]
    s2 --> s12: [cmd == 9]
    s2 --> s13: [cmd == 10]
    s2 --> s14: [cmd == 11]
    s2 --> s15: [cmd == 12]
    s2 --> s16: [cmd == 13]
    s2 --> s17: [cmd == 14]
    s2 --> s18: [cmd == 15]
    s2 --> s19: [cmd == 16]
    s2 --> s20: [cmd == 17]
    s2 --> s21: [cmd == 18]
    s2 --> s22: [cmd == 19]
    s2 --> s23: [cmd == 20]
    s2 --> s24: [cmd == 21]
    s2 --> s25: [cmd == 22]
    s2 --> s26: [cmd == 23]
    s2 --> s27: [cmd == 24]
    s2 --> s28: [cmd == 25]
    s2 --> s29: [cmd == 26]
    s2 --> s1
    s3 --> s1
    s4 --> s1
    s5 --> s1
    s6 --> s1
    s7 --> s1
    s8 --> s1
    s9 --> s1
    s10 --> s1
    s11 --> s1
    s12 --> s1
    s13 --> s1
    s14 --> s1
    s15 --> s1
    s16 --> s1
    s17 --> s1
    s18 --> s1
    s19 --> s1
    s20 --> s1
    s21 --> s1
    s22 --> s1
    s23 --> s1
    s24 --> s1
    s25 --> s1
    s26 --> s1
    s27 --> s1
    s28 --> s1
    s29 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No command line |  | initial | No chronicle entry is being executed. |  |
| Reading words |  | normal | The line is read word by word. A word may start with <n>_USE to name one of the eight person slots; slot 8 stands for no slot. |  |
| Find the command |  | choice | The word is compared with the 27 command names in table order. |  |
| FEST | `0` | normal | A town festival (Stadtfest) is scheduled for 12:00 if the number after the dash is positive. |  |
| BELAGERUNG_START | `1` | normal | A siege (Belagerung) begins. One event of kind 0x7f is sent for every player person at 8:00. |  |
| AUFSTAND | `2` | normal | An uprising (Aufstand) in the town: event kind 0x7d with variant 1 at 8:00. |  |
| BRAND | `3` | normal | A great fire (HE_EVT_GROSS_BRAND) breaks out at 7:00. |  |
| WIRBELSTURM | `4` | normal | A tornado (Wirbelsturm) strikes the town at 16:00. |  |
| STADTKASSE | `5` | normal | The town treasury (Stadtkasse) gains or loses a percentage of its money. |  |
| VERMOEGEN_STEUER | `6` | normal | A wealth tax: every active person pays the given percentage of his fortune into the town treasury. |  |
| VERMOEGEN | `7` | normal | The person of the slot gains or loses a percentage of his cash. | [Chronicle gain or loss of a person](history-signed-person-command.md) |
| ANSEHEN_BEI_AMTSTRAEGERN | `8` | normal | The reputation (Ansehen) of the slot's person with all office holders rises or falls by twice the given number. | [Chronicle gain or loss of a person](history-signed-person-command.md) |
| KILL_PLAYER | `9` | normal | The person of the slot dies: his health is reduced to below zero. |  |
| STRAFE_HINRICHTUNG | `10` | normal | The person of the slot is sentenced to death and a public execution is scheduled. | [Chronicle execution](history-execution-command.md) |
| STRAFE_KERKER | `11` | normal | The person of the slot is sent to the dungeon (Kerker). The given number is written to his attribute 0x1b1; its unit was not established. |  |
| AMTSTRAEGER_INVENTAR_PLUS | `12` | normal | Every office holder receives one piece of the named object. |  |
| GESETZ | `13` | normal | A law (Gesetz) is set to a fixed value. | [Chronicle law change](history-law-command.md) |
| GESETZ_REL | `14` | normal | A law is meant to be raised or lowered relative to its current value. | [Chronicle law change](history-law-command.md) |
| GLAUBENSWECHSEL | `15` | normal | A share of the Catholic or Protestant population changes its faith, in batches of at most eight people. |  |
| AUFRUHR | `16` | normal | Unrest (Aufruhr) in the town: event kind 0x7d with variant 0 at 8:00. |  |
| GILDENSITZE_BRACH | `17` | normal | The guild seats lie idle: office commands go out for the occupied guild master offices 0x1e to 0x21 and event kind 0x80 is sent for the town. |  |
| NACHFRAGE | `18` | normal | Demand (Nachfrage) for weapons, books or finished goods changes, and market prices follow. | [Chronicle demand change](history-demand-command.md) |
| SOELDNER_PLUENDERN | `19` | normal | Mercenaries loot the town: every living person gets the event HE_EVT_SOELDNER_PLUENDERN between 10:00 and 13:00. |  |
| SOELDNER_MARODIEREN | `20` | normal | Mercenaries maraud: every living person gets the event HE_EVT_SOELDNER_MARODIEREN between 13:00 and 16:00. |  |
| FERNHANDEL_RAUBRITTER | `21` | normal | Meant to let robber barons (Raubritter) threaten long distance trade in one compass direction (N, S, O, W) or all (A). The handler reads the count with atoi on the direction letter itself (hst_CmdFernhandelRaubritter.c, GOLDTL 0x004b1961 pushes s + 1), which gives 0, so the event 0x51 is never sent and the command has no effect. |  |
| SPENDE_ANSEHEN | `22` | normal | Up to eight players are asked at 12:00 for a donation (Spende) that affects their reputation. |  |
| BETEILIGUNG | `23` | normal | Up to eight players get a message at 10:00 that offers them a share (Beteiligung) in an undertaking. |  |
| KOMMENTARE | `24` | normal | Commentary for the entry's date is looked up, and if there is some the event HE_EVT_KOMMENTARE is sent. |  |
| PEST | `25` | normal | The plague (Pest) reaches the town at 11:00 with a strength of 1 to 10. |  |
| INVENTAR_PLUS | `26` | normal | The person of the slot receives one piece of the named object. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No command line | parse | `!label_ok` | No command line | Command lines are switched off, or the label is missing or too long, so the entry has no effects. | returns `0` |  | `hst_ParseCommandline_1st_Pass.c:232` |
| 1 | No command line | parse | `group_given && !group_ok` | No command line | The line refers to a person group that does not exist or was never filled, so none of its commands run. | returns `0` |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 2 | No command line | parse |  | Reading words | The group is found (or none is needed) and the commands are read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 3 | Reading words | word |  | Find the command | A complete word is looked up in the command table. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 4 | Reading words | end |  | No command line | All effects of the chronicle entry have been started. | returns `1` |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 5 | Find the command | automatic | `cmd == 0` | FEST | The word FEST calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleFest` | `hst_HandleFest.c:14` |
| 6 | Find the command | automatic | `cmd == 1` | BELAGERUNG_START | The word BELAGERUNG_START calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleBelagerungStart` | `hst_HandleBelagerungStart.c:13` |
| 7 | Find the command | automatic | `cmd == 2` | AUFSTAND | The word AUFSTAND calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleAufstand` | `hst_HandleAufstand.c:13` |
| 8 | Find the command | automatic | `cmd == 3` | BRAND | The word BRAND calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_CmdBrand` | `hst_CmdBrand.c:13` |
| 9 | Find the command | automatic | `cmd == 4` | WIRBELSTURM | The word WIRBELSTURM calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleWirbelsturm` | `hst_HandleWirbelsturm.c:13` |
| 10 | Find the command | automatic | `cmd == 5` | STADTKASSE | The word STADTKASSE calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_CmdStadtkasse` | `hst_CmdStadtkasse.c:15` |
| 11 | Find the command | automatic | `cmd == 6` | VERMOEGEN_STEUER | The word VERMOEGEN_STEUER calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleVermoegenSteuer` | `hst_HandleVermoegenSteuer.c:13` |
| 12 | Find the command | automatic | `cmd == 7` | VERMOEGEN | The word VERMOEGEN calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleVermoegen` | `hst_HandleVermoegen.c:14` |
| 13 | Find the command | automatic | `cmd == 8` | ANSEHEN_BEI_AMTSTRAEGERN | The word ANSEHEN_BEI_AMTSTRAEGERN calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleAnsehenBeiAmtstraegern` | `hst_HandleAnsehenBeiAmtstraegern.c:16` |
| 14 | Find the command | automatic | `cmd == 9` | KILL_PLAYER | The word KILL_PLAYER calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleKillPlayer` | `hst_HandleKillPlayer.c:11` |
| 15 | Find the command | automatic | `cmd == 10` | STRAFE_HINRICHTUNG | The word STRAFE_HINRICHTUNG calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleStrafeHinrichtung` | `hst_person_token_handlers.c:1022` |
| 16 | Find the command | automatic | `cmd == 11` | STRAFE_KERKER | The word STRAFE_KERKER calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleStrafeKerker` | `hst_HandleStrafeKerker.c:15` |
| 17 | Find the command | automatic | `cmd == 12` | AMTSTRAEGER_INVENTAR_PLUS | The word AMTSTRAEGER_INVENTAR_PLUS calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_CmdAmtstraegerInventarPlus` | `hst_CmdAmtstraegerInventarPlus.c:14` |
| 18 | Find the command | automatic | `cmd == 13` | GESETZ | The word GESETZ calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleGesetz` | `hst_HandleGesetz.c:25` |
| 19 | Find the command | automatic | `cmd == 14` | GESETZ_REL | The word GESETZ_REL calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleGesetzRel` | `hst_HandleGesetzRel.c:27` |
| 20 | Find the command | automatic | `cmd == 15` | GLAUBENSWECHSEL | The word GLAUBENSWECHSEL calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `cm_ParseChurchDebugArgument` | `cm_ParseChurchDebugArgument.c:27` |
| 21 | Find the command | automatic | `cmd == 16` | AUFRUHR | The word AUFRUHR calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleAufruhr` | `hst_HandleAufruhr.c:13` |
| 22 | Find the command | automatic | `cmd == 17` | GILDENSITZE_BRACH | The word GILDENSITZE_BRACH calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_HandleGildensitzeBrach` | `hst_HandleGildensitzeBrach.c:25` |
| 23 | Find the command | automatic | `cmd == 18` | NACHFRAGE | The word NACHFRAGE calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_AdjustMarketCategoryPrices` | `hst_AdjustMarketCategoryPrices.c:37` |
| 24 | Find the command | automatic | `cmd == 19` | SOELDNER_PLUENDERN | The word SOELDNER_PLUENDERN calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `he_ScheduleSellObjektForPersons` | `he_ScheduleSellObjektForPersons.c:25` |
| 25 | Find the command | automatic | `cmd == 20` | SOELDNER_MARODIEREN | The word SOELDNER_MARODIEREN calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_CmdSoeldnerMarodieren` | `hst_CmdSoeldnerMarodieren.c:18` |
| 26 | Find the command | automatic | `cmd == 21` | FERNHANDEL_RAUBRITTER | The word FERNHANDEL_RAUBRITTER calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_CmdFernhandelRaubritter` | `hst_CmdFernhandelRaubritter.c:14` |
| 27 | Find the command | automatic | `cmd == 22` | SPENDE_ANSEHEN | The word SPENDE_ANSEHEN calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_SendPlayerRoundNotice` | `hst_SendPlayerRoundNotice.c:22` |
| 28 | Find the command | automatic | `cmd == 23` | BETEILIGUNG | The word BETEILIGUNG calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `gm_SendPlayerMorningEvents` | `gm_SendPlayerMorningEvents.c:22` |
| 29 | Find the command | automatic | `cmd == 24` | KOMMENTARE | The word KOMMENTARE calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_TriggerDueEvent` | `hst_TriggerDueEvent.c:29` |
| 30 | Find the command | automatic | `cmd == 25` | PEST | The word PEST calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `gm_ParsePlagueCommand` | `gm_ParsePlagueCommand.c:11` |
| 31 | Find the command | automatic | `cmd == 26` | INVENTAR_PLUS | The word INVENTAR_PLUS calls its handler. The text after the name is passed on as its argument. | `executed = executed + 1` | `hst_CmdInventarPlus` | `hst_CmdInventarPlus.c:13` |
| 32 | Find the command | automatic |  | Reading words | An unknown word is skipped without an error. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 33 | FEST | automatic |  | Reading words | The handler for FEST has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 34 | BELAGERUNG_START | automatic |  | Reading words | The handler for BELAGERUNG_START has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 35 | AUFSTAND | automatic |  | Reading words | The handler for AUFSTAND has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 36 | BRAND | automatic |  | Reading words | The handler for BRAND has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 37 | WIRBELSTURM | automatic |  | Reading words | The handler for WIRBELSTURM has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 38 | STADTKASSE | automatic |  | Reading words | The handler for STADTKASSE has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 39 | VERMOEGEN_STEUER | automatic |  | Reading words | The handler for VERMOEGEN_STEUER has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 40 | VERMOEGEN | automatic |  | Reading words | The handler for VERMOEGEN has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 41 | ANSEHEN_BEI_AMTSTRAEGERN | automatic |  | Reading words | The handler for ANSEHEN_BEI_AMTSTRAEGERN has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 42 | KILL_PLAYER | automatic |  | Reading words | The handler for KILL_PLAYER has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 43 | STRAFE_HINRICHTUNG | automatic |  | Reading words | The handler for STRAFE_HINRICHTUNG has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 44 | STRAFE_KERKER | automatic |  | Reading words | The handler for STRAFE_KERKER has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 45 | AMTSTRAEGER_INVENTAR_PLUS | automatic |  | Reading words | The handler for AMTSTRAEGER_INVENTAR_PLUS has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 46 | GESETZ | automatic |  | Reading words | The handler for GESETZ has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 47 | GESETZ_REL | automatic |  | Reading words | The handler for GESETZ_REL has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 48 | GLAUBENSWECHSEL | automatic |  | Reading words | The handler for GLAUBENSWECHSEL has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 49 | AUFRUHR | automatic |  | Reading words | The handler for AUFRUHR has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 50 | GILDENSITZE_BRACH | automatic |  | Reading words | The handler for GILDENSITZE_BRACH has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 51 | NACHFRAGE | automatic |  | Reading words | The handler for NACHFRAGE has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 52 | SOELDNER_PLUENDERN | automatic |  | Reading words | The handler for SOELDNER_PLUENDERN has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 53 | SOELDNER_MARODIEREN | automatic |  | Reading words | The handler for SOELDNER_MARODIEREN has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 54 | FERNHANDEL_RAUBRITTER | automatic |  | Reading words | The handler for FERNHANDEL_RAUBRITTER has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 55 | SPENDE_ANSEHEN | automatic |  | Reading words | The handler for SPENDE_ANSEHEN has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 56 | BETEILIGUNG | automatic |  | Reading words | The handler for BETEILIGUNG has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 57 | KOMMENTARE | automatic |  | Reading words | The handler for KOMMENTARE has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 58 | PEST | automatic |  | Reading words | The handler for PEST has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |
| 59 | INVENTAR_PLUS | automatic |  | Reading words | The handler for INVENTAR_PLUS has returned. Its result is ignored and the next word is read. |  |  | `hst_ParseCommandline_1st_Pass.c:244` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `parse` | hst_ParseCommandline_2nd_Pass(label) | The chronicle entry has been built and its command line is executed. |
| `word` | word complete | A space or the end of the line completes a command word. |
| `end` | end of line | The command line has been read completely. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 0 | 0 = FEST, 1 = BELAGERUNG_START, 2 = AUFSTAND, 3 = BRAND, 4 = WIRBELSTURM, 5 = STADTKASSE, 6 = VERMOEGEN_STEUER, 7 = VERMOEGEN, 8 = ANSEHEN_BEI_AMTSTRAEGERN, 9 = KILL_PLAYER, 10 = STRAFE_HINRICHTUNG, 11 = STRAFE_KERKER, 12 = AMTSTRAEGER_INVENTAR_PLUS, 13 = GESETZ, 14 = GESETZ_REL, 15 = GLAUBENSWECHSEL, 16 = AUFRUHR, 17 = GILDENSITZE_BRACH, 18 = NACHFRAGE, 19 = SOELDNER_PLUENDERN, 20 = SOELDNER_MARODIEREN, 21 = FERNHANDEL_RAUBRITTER, 22 = SPENDE_ANSEHEN, 23 = BETEILIGUNG, 24 = KOMMENTARE, 25 = PEST, 26 = INVENTAR_PLUS, 27 = unknown word | Index of the command word in hst_CommandNames. |
| `label_ok` | input | bool | 1 |  | hst_CommandlineErrorFlag is not 0, the command label exists and it is at most 0x17c0 characters long. |
| `group_given` | input | bool | 1 |  | The line starts with a _SET or _USE group tag. |
| `group_ok` | input | bool | 1 |  | The group number is 0 to 3 and the group is in use. |
| `executed` | output | int | 0 | 0.. | Commands handed to a handler on this line. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_ParseCommandline_2nd_Pass` | C source | RELOC | GOLDTL `0x004b2670` | [`hst_ParseCommandline_1st_Pass.c`](../../../../src/Develop/DieGildeAddOn/game/hst_ParseCommandline_1st_Pass.c) |
| `hst_ParseCommandline_1st_Pass` | C source | RELOC | GOLDTL `0x004b24c0` | [`hst_ParseCommandline_1st_Pass.c`](../../../../src/Develop/DieGildeAddOn/game/hst_ParseCommandline_1st_Pass.c) |
| `hst_HandleFest` | C source | RELOC | GOLDTL `0x004aff10` | [`hst_HandleFest.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleFest.c) |
| `hst_HandleBelagerungStart` | C source | RELOC | GOLDTL `0x004affc0` | [`hst_HandleBelagerungStart.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleBelagerungStart.c) |
| `hst_HandleAufstand` | C source | RELOC | GOLDTL `0x004b0070` | [`hst_HandleAufstand.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleAufstand.c) |
| `hst_CmdBrand` | C source | RELOC | GOLDTL `0x004b0100` | [`hst_CmdBrand.c`](../../../../src/Develop/DieGildeAddOn/game/hst_CmdBrand.c) |
| `hst_HandleWirbelsturm` | C source | RELOC | GOLDTL `0x004b0190` | [`hst_HandleWirbelsturm.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleWirbelsturm.c) |
| `hst_CmdStadtkasse` | C source | RELOC | GOLDTL `0x004b0220` | [`hst_CmdStadtkasse.c`](../../../../src/Develop/DieGildeAddOn/game/hst_CmdStadtkasse.c) |
| `hst_HandleVermoegenSteuer` | C source | RELOC | GOLDTL `0x004b03e0` | [`hst_HandleVermoegenSteuer.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleVermoegenSteuer.c) |
| `hst_HandleVermoegen` | C source | RELOC | GOLDTL `0x004b04a0` | [`hst_HandleVermoegen.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleVermoegen.c) |
| `hst_HandleAnsehenBeiAmtstraegern` | C source | RELOC | GOLDTL `0x004b05e0` | [`hst_HandleAnsehenBeiAmtstraegern.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleAnsehenBeiAmtstraegern.c) |
| `hst_HandleKillPlayer` | C source | RELOC | GOLDTL `0x004b0720` | [`hst_HandleKillPlayer.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleKillPlayer.c) |
| `hst_HandleStrafeHinrichtung` | C source | RELOC | GOLDTL `0x004b0780` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |
| `hst_HandleStrafeKerker` | C source | RELOC | GOLDTL `0x004b0a20` | [`hst_HandleStrafeKerker.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleStrafeKerker.c) |
| `hst_CmdAmtstraegerInventarPlus` | C source | RELOC | GOLDTL `0x004b0a90` | [`hst_CmdAmtstraegerInventarPlus.c`](../../../../src/Develop/DieGildeAddOn/game/hst_CmdAmtstraegerInventarPlus.c) |
| `hst_HandleGesetz` | C source | RELOC | GOLDTL `0x004b0b30` | [`hst_HandleGesetz.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleGesetz.c) |
| `hst_HandleGesetzRel` | C source | RELOC | GOLDTL `0x004b0c90` | [`hst_HandleGesetzRel.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleGesetzRel.c) |
| `cm_ParseChurchDebugArgument` | C source | RELOC | GOLDTL `0x004b0e80` | [`cm_ParseChurchDebugArgument.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ParseChurchDebugArgument.c) |
| `hst_HandleAufruhr` | C source | RELOC | GOLDTL `0x004b1110` | [`hst_HandleAufruhr.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleAufruhr.c) |
| `hst_HandleGildensitzeBrach` | C source | RELOC | GOLDTL `0x004b11a0` | [`hst_HandleGildensitzeBrach.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleGildensitzeBrach.c) |
| `hst_AdjustMarketCategoryPrices` | C source | RELOC | GOLDTL `0x004b1320` | [`hst_AdjustMarketCategoryPrices.c`](../../../../src/Develop/DieGildeAddOn/game/hst_AdjustMarketCategoryPrices.c) |
| `he_ScheduleSellObjektForPersons` | C source | RELOC | GOLDTL `0x004b1740` | [`he_ScheduleSellObjektForPersons.c`](../../../../src/Develop/DieGildeAddOn/game/he_ScheduleSellObjektForPersons.c) |
| `hst_CmdSoeldnerMarodieren` | C source | RELOC | GOLDTL `0x004b1820` | [`hst_CmdSoeldnerMarodieren.c`](../../../../src/Develop/DieGildeAddOn/game/hst_CmdSoeldnerMarodieren.c) |
| `hst_CmdFernhandelRaubritter` | C source | RELOC | GOLDTL `0x004b1900` | [`hst_CmdFernhandelRaubritter.c`](../../../../src/Develop/DieGildeAddOn/game/hst_CmdFernhandelRaubritter.c) |
| `hst_SendPlayerRoundNotice` | C source | RELOC | GOLDTL `0x004b19c0` | [`hst_SendPlayerRoundNotice.c`](../../../../src/Develop/DieGildeAddOn/game/hst_SendPlayerRoundNotice.c) |
| `gm_SendPlayerMorningEvents` | C source | RELOC | GOLDTL `0x004b1a90` | [`gm_SendPlayerMorningEvents.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SendPlayerMorningEvents.c) |
| `hst_TriggerDueEvent` | C source | RELOC | GOLDTL `0x004b1b60` | [`hst_TriggerDueEvent.c`](../../../../src/Develop/DieGildeAddOn/game/hst_TriggerDueEvent.c) |
| `gm_ParsePlagueCommand` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004b1d10` | [`gm_ParsePlagueCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ParsePlagueCommand.c) |
| `hst_CmdInventarPlus` | C source | RELOC | GOLDTL `0x004b1dd0` | [`hst_CmdInventarPlus.c`](../../../../src/Develop/DieGildeAddOn/game/hst_CmdInventarPlus.c) |

## Sub-machines

- [Chronicle demand change](history-demand-command.md): The command NACHFRAGE-PLUS_WAFFEN_20 raises or lowers the demand for one class of goods in the active town. Every traded object of that class gets a new price, the given percentage above or below its base price.
- [Chronicle execution](history-execution-command.md): The command STRAFE_HINRICHTUNG sentences the person in the slot to death. The handler chooses the method, gathers the two judges, an official and all players as participants, and queues the execution for 10:00 on the next day.
- [Chronicle gain or loss of a person](history-signed-person-command.md): The commands VERMOEGEN (here: the cash a person holds) and ANSEHEN_BEI_AMTSTRAEGERN (reputation with office holders) give something to the person in the named slot or take it away. Both read -PLUS_<n> or -MINUS_<n>.
- [Chronicle law change](history-law-command.md): The commands GESETZ and GESETZ_REL change one of two town laws: RECHTSPRECHUNG_HAERTE (severity of justice, law 0) or AEMTEREINKOMMEN (income of offices, law 0xf). GESETZ sets a value; GESETZ_REL was meant to add to or subtract from the current one.

## Notes

- The handler table (GOLDTL 0x00680798, 27 pointers) was read from the binary and matched to function names.
- Names are compared by prefix in table order. VERMOEGEN_STEUER stands before VERMOEGEN, so it is found. GESETZ stands before GESETZ_REL, so the word GESETZ_REL-... matches GESETZ first, whose handler rejects it because the next character is not a dash. STRAFE_KERKER and AMTSTRAEGER_INVENTAR_PLUS are not affected.
- The event kinds 0x7d, 0x7f, 0x80 and 0x81 have no entry in the 115 entry name table he_ActionNames. he_RegisterEventHandlers.c:272-287 (GOLDTL 0x0055b3e0, RELOC) registers them as kind 125 he_InitOfficeAudit/he_RunOfficeAudit (machine action-office-audit, the variant byte +0x36 is the audit kind), kind 127 he_AllocAction0x7f/he_RunAction0x7f (action-0x7f-offer), kind 128 he_StartCountdownAction/he_RunCountdownAction (action-countdown) and kind 129 he_StartSideChange/he_RunSideChange (he-run-side-change). cm_ExCreateEvent (0x004c9160) passes the request to he_CreateEventFromRequest (0x00545fe0), which indexes these tables with byte +4.
- hst_HandleStadtkasse is not this command: it fills the STADTKASSE placeholder in texts (see history-context-dispatch).
- This machine has 30 states because the table has 27 handlers.
- A word without the _USE tag at characters 1 to 4 is compared from its third character on (start = buf + 2) and gets slot 8; a tagged word is compared from its ninth character (hst_ParseCommandline_1st_Pass.c:244-244).
