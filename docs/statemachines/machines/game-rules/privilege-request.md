# Privileg request protocol

Generated from [`data/game-rules/privilege-request.json`](../../data/game-rules/privilege-request.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md)

Shared flow of a Privileg handler. The request mode selects a query or an execution, on the entity's own office or through the office of a person it is blackmailing. The handler returns 1 (not available), 2 (available), 9 (blocked, because the entity itself is being blackmailed) or 10 (available by proxy, the blackmailed person).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/privilege-request)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 8 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Privileg request protocol](../../svg/game-rules/privilege-request.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Read mode" as s1
    state "Own office path" as s2
    state "Proxy path" as s3
    state "1 Not available" as s4
    state "2 Available" as s5
    state "9 Blocked by blackmail" as s6
    state "10 Available by proxy" as s7
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: request
    s1 --> s2: [mode == 3 || mode == 1]
    s1 --> s3: [mode == 4 || mode == 2]
    s1 --> s4
    s2 --> s4: [!eligible]
    s2 --> s6: [used]
    s2 --> s5: [mode == 3]
    s2 --> s5
    s3 --> s4: [!proxy_flag || !proxy_present]
    s3 --> s4: [!proxy_eligible]
    s3 --> s7: [mode == 4]
    s3 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The handler has not been asked yet. |  |
| Read mode |  | choice | Looks at whether the caller wants to query or use the privilege, in the person's own right or through a person it is blackmailing. |  |
| Own office path |  | choice | The person asks in their own right. The handler tests the person's own Amt (office). |  |
| Proxy path |  | choice | The person asks to use an office privilege of the person it is blackmailing. The handler tests that person. |  |
| 1 Not available | `1` | normal | The person does not hold this privilege. The menu does not offer it. |  |
| 2 Available | `2` | normal | The person holds the privilege. In execute mode its action has just run. |  |
| 9 Blocked by blackmail | `9` | normal | The person holds the privilege but is being blackmailed, so it cannot use it itself. |  |
| 10 Available by proxy | `10` | normal | The privilege is available because the blackmailed person holds the office. In execute mode its action has just run. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | request |  | Read mode | A new query or use request arrives for this privilege. | `tooltip = 0`<br>`executed = 0` |  | `gm_HandleAbbittePrivilege.c:13` |
| 1 | Read mode | automatic | `mode == 3 \|\| mode == 1` | Own office path | Query or use in the person's own right. The local player gets the menu tooltip text before any check. | `tooltip = is_local` |  | `gm_HandleAbbittePrivilege.c:14` |
| 2 | Read mode | automatic | `mode == 4 \|\| mode == 2` | Proxy path | Query or use through the office of the blackmailed person. |  |  | `gm_HandleAbbittePrivilege.c:29` |
| 3 | Read mode | automatic |  | 1 Not available | An unknown mode is answered as not available. | `ret = 1` |  | `gm_HandleAbbittePrivilege.c:45` |
| 4 | Own office path | automatic | `!eligible` | 1 Not available | The person does not hold the office this privilege belongs to. | `ret = 1` |  | `gm_HandleAbbittePrivilege.c:18` |
| 5 | Own office path | automatic | `used` | 9 Blocked by blackmail | The person holds the office but is being blackmailed (mask 0x200), so the privilege is reported as blocked (9). | `ret = 9` |  | `gm_HandleAbbittePrivilege.c:21` |
| 6 | Own office path | automatic | `mode == 3` | 2 Available | The person uses the privilege: its action runs now (here Abbitte, "Beg forgiveness") and the handler returns 2. The action's own result (gm_HandleAbbitte returns 1, 0 on cancel or 0x60 on a rejected AI request) is discarded, so 2 is returned even when nothing was done. | `executed = 1`<br>`ret = 2` | `gm_HandleAbbitte` | `gm_HandleAbbittePrivilege.c:24` |
| 7 | Own office path | automatic |  | 2 Available | Query only: the privilege is available and the menu can offer it. | `ret = 2` |  | `gm_HandleAbbittePrivilege.c:27` |
| 8 | Proxy path | automatic | `!proxy_flag \|\| !proxy_present` | 1 Not available | The person is blackmailing nobody, or no victim was passed along. | `ret = 1` |  | `gm_HandleAbbittePrivilege.c:30` |
| 9 | Proxy path | automatic | `!proxy_eligible` | 1 Not available | The blackmailed person does not hold the required office. | `ret = 1` |  | `gm_HandleAbbittePrivilege.c:33` |
| 10 | Proxy path | automatic | `mode == 4` | 10 Available by proxy | The person uses the privilege of its victim: the action runs for the person and the handler reports success by proxy. As in the own path, the action's result is discarded. | `executed = 1`<br>`ret = 10` | `gm_HandleAbbitte` | `gm_HandleAbbittePrivilege.c:36` |
| 11 | Proxy path | automatic |  | 10 Available by proxy | Query only: the menu can offer the privilege as one available through the blackmailed person, with its tooltip. | `tooltip = is_local`<br>`ret = 10` |  | `gm_HandleAbbittePrivilege.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | handler(entity, request) | One call through gm_CheckPrivilege. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 1 = query own, 2 = query by proxy, 3 = execute own, 4 = execute by proxy | First dword of the request. |
| `is_local` | input | bool | 1 |  | Entity kind byte +2 equals 6 (local player). |
| `eligible` | input | bool | 1 |  | The handler's own test on the entity passes, for example office byte +0x166 equals the required Amt (office). |
| `used` | input | bool | 0 |  | Mask 0x200 of flags +0x1c8: the entity is being blackmailed (set by action 0x45, HE_ERPRESSUNG). |
| `proxy_flag` | input | bool | 0 |  | Mask 0x100 of flags +0x1c8: the entity is blackmailing somebody (action 0x45, HE_ERPRESSUNG) and may use the victim's office. |
| `proxy_present` | input | bool | 0 |  | Request field +0x21c holds the proxy entity, the blackmailed person found through field +0xb0 of action 0x45. |
| `proxy_eligible` | input | bool | 0 |  | The same test passes on the proxy entity. |
| `tooltip` | output | bool | 0 |  | Tooltip text was written to request +0x14. |
| `executed` | output | bool | 0 |  | The privilege action function was called. |
| `ret` | output | int | 0 |  | Result code. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleAbbittePrivilege` | C source | RELOC | GOLDTL `0x004f98e0` | [`gm_HandleAbbittePrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleAbbittePrivilege.c) |
| `gm_HandleAbsetzenPrivilege` | C source | RELOC | GOLDTL `0x004f8020` | [`gm_HandleAbsetzenPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleAbsetzenPrivilege.c) |
| `gm_HandleBaumeisterPrivilege` | C source | RELOC | GOLDTL `0x004f9050` | [`gm_HandleBaumeisterPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBaumeisterPrivilege.c) |
| `gm_HandleBecircenPrivilege` | C source | RELOC | GOLDTL `0x004f8aa0` | [`gm_HandleBecircenPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBecircenPrivilege.c) |
| `gm_HandleBuergermeisterPrivilege` | C source | RELOC | GOLDTL `0x004f9120` | [`gm_HandleBuergermeisterPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBuergermeisterPrivilege.c) |
| `gm_HandleChooseProfessionCommand` | C source | RELOC | GOLDTL `0x004f73e0` | [`gm_HandleChooseProfessionCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleChooseProfessionCommand.c) |
| `gm_HandleDrainTargetApPrivilege` | C source | RELOC | GOLDTL `0x004f94e0` | [`gm_HandleDrainTargetApPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleDrainTargetApPrivilege.c) |
| `gm_HandleDuelChallengeCommand` | C source | RELOC | GOLDTL `0x004f7740` | [`gm_HandleDuelChallengeCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleDuelChallengeCommand.c) |
| `gm_HandleFriedenStiftenPrivilege` | C source | RELOC | GOLDTL `0x004f97f0` | [`gm_HandleFriedenStiftenPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleFriedenStiftenPrivilege.c) |
| `gm_HandleGegenspionagePrivilege` | C source | RELOC | GOLDTL `0x004f8bb0` | [`gm_HandleGegenspionagePrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleGegenspionagePrivilege.c) |
| `gm_HandleHighRolePrivilege` | C source | RELOC | GOLDTL `0x004fa2e0` | [`gm_HandleHighRolePrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleHighRolePrivilege.c) |
| `gm_HandleImperialRankPrivilege` | C source | RELOC | GOLDTL `0x004f88d0` | [`gm_HandleImperialRankPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleImperialRankPrivilege.c) |
| `gm_HandleIntimidationPrivilege` | C source | RELOC | GOLDTL `0x004f76d0` | [`gm_HandleIntimidationPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleIntimidationPrivilege.c) |
| `gm_HandleKerkermeisterPrivilege` | C source | RELOC | GOLDTL `0x004f8cc0` | [`gm_HandleKerkermeisterPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleKerkermeisterPrivilege.c) |
| `gm_HandleKerkermeisterSecondaryPrivilege` | C source | RELOC | GOLDTL `0x004f8d90` | [`gm_HandleKerkermeisterSecondaryPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleKerkermeisterSecondaryPrivilege.c) |
| `gm_HandleLoanCapRank6Privilege` | C source | RELOC | GOLDTL `0x004f7cd0` | [`gm_HandleLoanCapRank6Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleLoanCapRank6Privilege.c) |
| `gm_DispatchBekehrenAction` | C source | RELOC | GOLDTL `0x004f96f0` | [`gm_DispatchBekehrenAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchBekehrenAction.c) |
| `gm_DispatchCourtTrialAction` | C source | RELOC | GOLDTL `0x004f99d0` | [`gm_DispatchCourtTrialAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchCourtTrialAction.c) |
| `gm_DispatchVerhoerAction` | C source | RELOC | GOLDTL `0x004f9f70` | [`gm_DispatchVerhoerAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchVerhoerAction.c) |
| `gm_HandleCourtshipCommand` | native disassembly | RELOC | GOLDTL `0x004f7210` | [`gm_HandleCourtshipCommand.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleCourtshipCommand.c) |

## Sub-machines

- [Abbitte action](abbitte-action.md): Abbitte (apology) clears recorded Straftaten (crimes) against the actor for a chosen number of points. NPCs apply it at once from the request. The local player picks 1 to 9 on a slider in a modal dialog.
- [Becircen action](becircen-action.md): Becircen (charm) raises a target's favor toward the actor for 1 to 5 points. NPCs apply it from the request. The player opens a target picker whose callback d2_ShowBecircenDialog finishes the action.
- [Bekehren action](bekehren-action.md): Bekehren (convert) costs 6 points and 6 percent of the actor's wealth and switches the faith byte of other characters to the actor's faith when the actor's skill beats a random roll plus theirs.
- [Frieden stiften action](frieden-stiften-action.md): Frieden stiften (make peace) costs 3 points and raises the favor between two chosen persons by a random 15 to 54 in each direction.
- [Gegenspionage action](gegenspionage-action.md): Gegenspionage (counter espionage) costs 4 points and ends every spying action (type 0x18) aimed at the actor by setting its due time to now. Each exposed spy gets an action record of type 0x18.
- [Interrogate someone privilege (drain target points)](drain-target-ap-action.md): An office privilege that costs the actor 2 points and takes 3 points from a chosen person. Mask 0x8000 of flags +0x1c8 marks it as used and blocks a second use.

## Notes

- Line references use gm_HandleAbbittePrivilege.c (table slot 43, office 0x18 Grand Inquisitor, tooltip 0x1de9 "Beg forgiveness", action gm_HandleAbbitte). The handlers below share this flow with other tests, texts and actions.
- Slot 28 gm_HandleBecircenPrivilege: office 0x16 Privy Councillor, 0x19 Court Councillor or 0x12 Deacon, tooltip 0x1dad "Bewitch", action gm_HandleBecircen.
- Slot 29 gm_HandleGegenspionagePrivilege: office 0x13 Prefect, 0x14 Inquisitor, 0x18 Grand Inquisitor or 0x1a Archbishop, tooltip 0x1db6 "Counter-espionage", action gm_HandleGegenspionage.
- Slot 39 gm_HandleDrainTargetApPrivilege: office 0x17 Colonel, 0x13 Prefect, 0x14 Inquisitor or 0x0d Judge, tooltip 0x1dd6 "Interrogate someone" (key _PA_UNIQUE_VERHOER), action gm_HandleDrainTargetAP.
- Slot 41 gm_DispatchBekehrenAction: office 0x15 Bishop or 0x1a Archbishop, tooltip 0x1de0 "Convert the people", action gm_HandleBekehren.
- Slot 42 gm_HandleFriedenStiftenPrivilege: office 0x1b Sovereign, tooltip 0x1de3 "Make peace between 2 people", action gm_HandleFriedenStiften.
- Slot 44 gm_DispatchCourtTrialAction: office 0x12 Deacon or 0x16 Privy Councillor, tooltip 0x1dec "Summon the inquisition", action d2_RunBeweiseSichtenAltDialog.
- Slot 18 gm_HandleAbsetzenPrivilege: any office (+0x166 != 0), tooltip 0x1d98 "Demand a removal", action d2_ShowAbsetzenDialog. Mask 0x200000 of +0x1c8 on the entity or proxy returns 1. The action result is ORed into the code (r | 2, r | 10). The office test comes before the tooltip.
- Slot 50 gm_DispatchVerhoerAction: needs mask 0x800 of +0x1cc and not mask 0x40000, tooltip 0x1e0d "Supreme office management" (key _PA_AMTSRAUSWURF, removal from office), action gm_HandleVerhoer. The action result is ORed into the code (res | 2, res | 0xa).
- Own office only (modes 1 and 3, no used or proxy checks, every other mode returns 1): slot 34 gm_HandleBaumeisterPrivilege (office 0x0a Building Master), slot 35 gm_HandleBuergermeisterPrivilege (office 0x0f Mayor), slot 30 and 31 Kerkermeister (office 0x11 Dungeon Master), slot 26 gm_HandleImperialRankPrivilege (+0x169 in 0x1e..0x21, the masters of the Perfumers', Smiths', Stone Masons' and Joiners' guilds), slot 15 gm_HandleLoanCapRank6Privilege (title byte +0x0d >= 6), slot 54 gm_HandleHighRolePrivilege (mask 0x200 of +0x1cc). In mode 3 they show d2_ShowPrivilegMessage to the local player and return 2.
- Slot 7 gm_HandleIntimidationPrivilege (title +0x0d >= 3) runs gm_RunIntimidationAction in mode 3. Slot 8 gm_HandleDuelChallengeCommand (title >= 3 and mask 0x400 of +0x1c8 clear) runs gm_RunDuelChallengeAction. Slot 6 gm_HandleChooseProfessionCommand (kind 6 or 5) returns d2_RunProfessionSelectDialog() | 2 in mode 3 for the local player.
- Slot 0 gm_HandleCourtshipCommand was SIZE_MISMATCH at the time in C and was read from GoldTL 0x004f7210: modes 1 and 3 only. If spouse id +0x5c is set, the spouse record must exist and either have byte +8 equal to 0 or kind 0x0f, otherwise 1. Mode 3 returns d2_RunCourtshipDialog() | 2. Mode 1 writes tooltip 0x1ce2 with the courted person if an action of type 0x41 belongs to the local player, else tooltip 0x1ce1 "Court a spouse" (0x1ce2 reads "You are wooing" and the name), and returns 2.
- The office numbers are values of the Amt byte +0x166 (second office class +0x169). Their names are read at run time through amt_OfficeNames, a view into the loaded text table at txt_TextEntries byte offset 0x94c, so office n is text 0x253 + n; the names above were read from the game's text data (key _AEMTER_MAENNLICH). The handler names gm_HandleDrainTargetApPrivilege (slot 39) and gm_DispatchVerhoerAction (slot 50) do not match their tooltips: slot 39 is the interrogation (Verhoer) and slot 50 the removal from office.
