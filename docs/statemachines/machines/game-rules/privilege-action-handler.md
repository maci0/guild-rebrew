# Office privilege handler with per round use flag

Generated from [`data/game-rules/privilege-action-handler.json`](../../data/game-rules/privilege-action-handler.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md)

Flow of eight Privileg (privilege) handlers that start an office action: the two law proposals, Unterschlagung (embezzlement), change seats (named Gegenspionage, counter espionage, in the sources), Wunder (miracle), office support and two Verhoer (interrogation) variants. Modes 1 and 3 act for the office holder, modes 2 and 4 act through the proxy stored at request + 0x21c, a person the actor is blackmailing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/privilege-action-handler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 7 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![Office privilege handler with per round use flag](../../svg/game-rules/privilege-action-handler.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Which mode?" as s1
    state "Own office∶ requirement and use flags" as s2
    state "Proxy∶ permission and requirement" as s3
    state "Action dialog, result merged" as s4
    state "Action runs, fixed answer" as s5
    state "Returned" as s6
    [*] --> s0
    s0 --> s1: call
    s6 --> s1: call
    s1 --> s2: [mode == 3 || mode == 1]
    s1 --> s3: [mode == 4 || mode == 2]
    s1 --> s6
    s2 --> s6: [!holds]
    s2 --> s6: [blocked]
    s2 --> s6: [used]
    s2 --> s5: [mode == 3 && fixed]
    s2 --> s4: [mode == 3]
    s2 --> s6
    s3 --> s6: [!proxy]
    s3 --> s6: [!target_holds]
    s3 --> s5: [mode == 4 && fixed]
    s3 --> s4: [mode == 4]
    s3 --> s6
    s4 --> s6: [mode == 3]
    s4 --> s6
    s5 --> s6: [mode == 3]
    s5 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The privilege is not being queried. |  |
| Which mode? |  | choice | Separates acting on the own office from acting through the proxy. |  |
| Own office: requirement and use flags |  | choice | Checks that the person holds the office, has not spent the general privilege use and has not used this privilege this round. |  |
| Proxy: permission and requirement |  | choice | Checks that the person may act through the proxy and that the proxy holds the office. |  |
| Action dialog, result merged |  | normal | The action dialog runs (law proposal, embezzlement, office support or interrogation) and its result bits are merged into the answer. |  |
| Action runs, fixed answer |  | normal | The miracle or change seats action runs; the answer does not depend on its result. The child machine details gm_HandleWunder. | [Wunder (miracle) action](wunder-action.md) |
| Returned |  | normal | The result code went back to the privilege list or the AI planner. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Which mode? | The privilege list or an AI planner asks about this office privilege. | `label = 0` |  | `gm_HandleUnterschlagungPrivilege.c:12` |
| 1 | Returned | call |  | Which mode? | The privilege is asked about again. | `label = 0` |  | `gm_HandleUnterschlagungPrivilege.c:12` |
| 2 | Which mode? | automatic | `mode == 3 \|\| mode == 1` | Own office: requirement and use flags | The person asks for the own office; the local player gets the privilege name for the list. | `label = is_player` | `io_FormatTextBuffer` `gm_FormatLawName` | `gm_HandleUnterschlagungPrivilege.c:18` |
| 3 | Which mode? | automatic | `mode == 4 \|\| mode == 2` | Proxy: permission and requirement | The person asks to use the office of the proxy. |  |  | `gm_HandleUnterschlagungPrivilege.c:36` |
| 4 | Which mode? | automatic |  | Returned | Unknown request modes are answered with not available. | `ret = 1`<br>returns `1` |  | `gm_HandleUnterschlagungPrivilege.c:54` |
| 5 | Own office: requirement and use flags | automatic | `!holds` | Returned | The person does not hold the office that grants the privilege. | `ret = 1`<br>returns `1` | `gm_FindLawByKindAndSub` | `gm_HandleUnterschlagungPrivilege.c:22` |
| 6 | Own office: requirement and use flags | automatic | `blocked` | Returned | The person is being blackmailed and cannot use the privilege; code 9 tells the list. | `ret = 9`<br>returns `9` |  | `gm_HandleUnterschlagungPrivilege.c:26` |
| 7 | Own office: requirement and use flags | automatic | `used` | Returned | This privilege was already used this round and is hidden until the round update clears the flag. | `ret = 1`<br>returns `1` |  | `gm_HandleUnterschlagungPrivilege.c:28` |
| 8 | Own office: requirement and use flags | automatic | `mode == 3 && fixed` | Action runs, fixed answer | The player or AI triggers the miracle or change seats action. |  | `gm_HandleWunder` `d2_RunGegenspionageDialog` | `gm_HandleWunderPrivilege.c:25` |
| 9 | Own office: requirement and use flags | automatic | `mode == 3` | Action dialog, result merged | The player or AI triggers the action; its dialog opens. |  | `d2_ShowGesetzDialog` `d2_RunUnterschlagungDialog` `amt_HandleOfficeSupport` `d2_OpenVerhoerDialog` `gm_HandleVerhoerMode2` | `gm_HandleUnterschlagungPrivilege.c:32` |
| 10 | Own office: requirement and use flags | automatic |  | Returned | A list query: the privilege is available. | `ret = 2`<br>returns `2` |  | `gm_HandleUnterschlagungPrivilege.c:34` |
| 11 | Proxy: permission and requirement | automatic | `!proxy` | Returned | The person is blackmailing nobody, or no proxy is given. | `ret = 1`<br>returns `1` |  | `gm_HandleUnterschlagungPrivilege.c:37` |
| 12 | Proxy: permission and requirement | automatic | `!target_holds` | Returned | The proxy does not hold the office, or the proxy already used the privilege this round. | `ret = 1`<br>returns `1` | `gm_FindLawByKindAndSub` | `gm_HandleUnterschlagungPrivilege.c:40` |
| 13 | Proxy: permission and requirement | automatic | `mode == 4 && fixed` | Action runs, fixed answer | The action is triggered in the name of the proxy office. |  | `gm_HandleWunder` `d2_RunGegenspionageDialog` | `gm_HandleWunderPrivilege.c:37` |
| 14 | Proxy: permission and requirement | automatic | `mode == 4` | Action dialog, result merged | The action dialog opens in the name of the proxy office. |  | `d2_ShowGesetzDialog` `d2_RunUnterschlagungDialog` `amt_HandleOfficeSupport` | `gm_HandleUnterschlagungPrivilege.c:47` |
| 15 | Proxy: permission and requirement | automatic |  | Returned | A list query: the privilege is available through the proxy (code 10), and the local player gets its name. | `label = is_player`<br>`ret = 10`<br>returns `10` | `io_FormatTextBuffer` `gm_FormatLawName` | `gm_HandleUnterschlagungPrivilege.c:52` |
| 16 | Action dialog, result merged | automatic | `mode == 3` | Returned | The dialog closed; its result bits are added to available (2). | `ret = run_ret \| 2` |  | `gm_HandleUnterschlagungPrivilege.c:34` |
| 17 | Action dialog, result merged | automatic |  | Returned | The dialog closed; its result bits are added to available through proxy (10). | `ret = run_ret \| 10` |  | `gm_HandleUnterschlagungPrivilege.c:52` |
| 18 | Action runs, fixed answer | automatic | `mode == 3` | Returned | The action ran for the own office; the answer is always available (2). | `ret = 2`<br>returns `2` |  | `gm_HandleWunderPrivilege.c:27` |
| 19 | Action runs, fixed answer | automatic |  | Returned | The action ran through the proxy; the answer is always 10. | `ret = 10`<br>returns `10` |  | `gm_HandleWunderPrivilege.c:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | handler(entity, request) | gm_CheckPrivilege calls the table entry for a privilege list entry or a click on it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 3 | 1 = query label, 2 = query through proxy, 3 = run, 4 = run through proxy | request[0]: list or run, for oneself or through the proxy. |
| `holds` | input | bool | 1 |  | The person holds the office class or flag that grants this privilege. |
| `blocked` | input | bool | 0 |  | Flag 0x200 of entity +0x1c8: the person is being blackmailed (action 0x45, HE_ERPRESSUNG). |
| `used` | input | bool | 0 |  | The once per round flag of this particular privilege is set on the acting office holder. |
| `proxy` | input | bool | 0 |  | Flag 0x100 of entity +0x1c8 is set and request + 0x21c names the proxy, the person the actor is blackmailing. |
| `target_holds` | input | bool | 1 |  | The proxy holds the required office and has not used the privilege this round. |
| `is_player` | input | bool | 1 |  | Entity state byte +2 equals 6: the local player, who gets labels. |
| `fixed` | input | bool | 0 |  | The handler ignores the action result (gm_HandleWunderPrivilege, gm_HandleSeniorGegenspionagePrivilege). |
| `run_ret` | input | int | 0 | 0..255 | Result bits of the action or dialog function. |
| `label` | output | bool | 0 |  | The privilege name was written to request + 0x14 for the list. |
| `ret` | output | int | 0 | 1 = not available, 2 = available, 9 = blocked, 10 = available through proxy | Handler result code. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandlePrimaryLawPrivilege` | C source | RELOC | GOLDTL `0x004f8140` | [`gm_HandlePrimaryLawPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrimaryLawPrivilege.c) |
| `gm_HandleSecondaryLawPrivilege` | C source | RELOC | GOLDTL `0x004f82f0` | [`gm_HandleSecondaryLawPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleSecondaryLawPrivilege.c) |
| `gm_HandleUnterschlagungPrivilege` | C source | RELOC | GOLDTL `0x004f8f30` | [`gm_HandleUnterschlagungPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleUnterschlagungPrivilege.c) |
| `gm_HandleSeniorGegenspionagePrivilege` | C source | RELOC | GOLDTL `0x004f91f0` | [`gm_HandleSeniorGegenspionagePrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleSeniorGegenspionagePrivilege.c) |
| `gm_HandleWunderPrivilege` | C source | RELOC | GOLDTL `0x004f9ad0` | [`gm_HandleWunderPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleWunderPrivilege.c) |
| `gm_HandleOfficeSupportPrivilege` | C source | RELOC | GOLDTL `0x004f9e50` | [`gm_HandleOfficeSupportPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleOfficeSupportPrivilege.c) |
| `gm_HandleVerhoerPrivilege` | C source | RELOC | GOLDTL `0x004fa230` | [`gm_HandleVerhoerPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleVerhoerPrivilege.c) |
| `gm_HandleVerhoerMode2Privilege` | C source | RELOC | GOLDTL `0x004fa3b0` | [`gm_HandleVerhoerMode2Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleVerhoerMode2Privilege.c) |

## Sub-machines

- [Wunder (miracle) action](wunder-action.md): gm_HandleWunder lets a church office holder work a Wunder (miracle): it costs 4 action points (entity value +0x194) and applies one of six random miracle effects. AI persons do it at once, the local player confirms in a dialog.

## Notes

- Transitions cite gm_HandleUnterschlagungPrivilege.c (merged result) and gm_HandleWunderPrivilege.c (fixed answer) as representative bodies.
- Per handler: 19 gm_HandlePrimaryLawPrivilege needs office class +0x166 nonzero and gm_FindLawByKindAndSub(entity, 1); use flag 0x80000 of +0x1c8; stores the law id in request[1], sets request + 0x214 to 1 and runs d2_ShowGesetzDialog (Gesetz: law). 20 gm_HandleSecondaryLawPrivilege is the same with law kind 2, use flag 0x100000 and request + 0x214 set to 2. 33 gm_HandleUnterschlagungPrivilege needs +0x166 equal to 0x0e; use flag 0x400000 of +0x1c8; runs d2_RunUnterschlagungDialog. 36 gm_HandleSeniorGegenspionagePrivilege needs +0x166 in 0x0f, 0x15, 0x1b; no use flag; runs d2_RunGegenspionageDialog; fixed answers 2 and 10. 45 gm_HandleWunderPrivilege needs +0x166 equal to 0x1a; no use flag; runs gm_HandleWunder; fixed answers. 49 gm_HandleOfficeSupportPrivilege needs flag 0x800 of +0x1cc; use flag 0x80000 of +0x1cc; runs amt_HandleOfficeSupport.
- 53 gm_HandleVerhoerPrivilege and 55 gm_HandleVerhoerMode2Privilege accept only modes 1 and 3. They return 1 when flag 0x100 of +0x1c8 is set, need flag 0x200 (53) or 0x400 (55) of +0x1cc, use flag 0x40000 of +0x1c8, and run d2_OpenVerhoerDialog (53) or gm_HandleVerhoerMode2 (55).
- The order of the label write and the requirement test differs: the two law handlers, gm_HandleOfficeSupportPrivilege and both Verhoer handlers write the label after the requirement test, gm_HandleUnterschlagungPrivilege, gm_HandleSeniorGegenspionagePrivilege and gm_HandleWunderPrivilege before it, so for the local player those three also fill the label when they return 1 for a missing office. The law handlers write the law name with gm_FormatLawName. The machine writes the label on entry to the own office branch.
- The use flags 0x80000, 0x100000 and 0x400000 of +0x1c8 and 0x80000 of +0x1cc are cleared for every entity by gm_RunRoundUpdate (see round-entity-flag-reset). They are set on the privilege holder when the privilege is used: 0x80000 (law kind 1) or 0x100000 (law kind 2) by d2_ShowGesetzDialog after a law change (d2_ShowGesetzDialog.c:79-105 and :178; GoldTL 0x005d658c, 0x005d659f, 0x005d6638, 0x005d68e6), 0x400000 by d2_RunUnterschlagungDialog (d2_RunUnterschlagungDialog.c:84 and :98; GoldTL 0x005d6d27, 0x005d6ddb), and 0x80000 of +0x1cc by amt_ApplyOfficeSupportEffect.c:47 (GoldTL 0x005dab30, RELOC).
- The generic flow of the other office privilege handlers is documented in privilege-request; the meaning of flag 0x200 and of the proxy is taken from there.
