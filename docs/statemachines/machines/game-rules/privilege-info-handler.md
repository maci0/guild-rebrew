# Information only privilege handler

Generated from [`data/game-rules/privilege-info-handler.json`](../../data/game-rules/privilege-info-handler.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md)

Shared behavior of 19 Privileg (privilege) handlers that grant a passive right and no action. They answer mode 1 with a menu label and mode 3 with a description box, and return whether the person holds the privilege.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/privilege-info-handler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Information only privilege handler](../../svg/game-rules/privilege-info-handler.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Mode 1 or 3?" as s1
    state "Requirement test" as s2
    state "Label or description" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: call
    s4 --> s1: call
    s1 --> s4: [mode != 3 && mode != 1]
    s1 --> s2
    s2 --> s4: [qual == 2]
    s2 --> s4: [qual == 0]
    s2 --> s3
    s3 --> s4: [mode == 3 && is_player]
    s3 --> s4: [mode == 1 && is_player]
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The privilege is not being queried. |  |
| Mode 1 or 3? |  | choice | Passive privileges only support listing (1) and showing their description (3); proxy modes are refused. |  |
| Requirement test |  | choice | Checks whether the person has the title rank, office or flag that grants this privilege. |  |
| Label or description |  | choice | The person holds the privilege; the local player gets a list label or a description box. |  |
| Returned |  | normal | The result code went back to the privilege list or the AI planner. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Mode 1 or 3? | The privilege list or an AI planner asks about this privilege. | `shown = 0` |  | `gm_HandleRank8Privilege.c:7` |
| 1 | Returned | call |  | Mode 1 or 3? | The privilege is asked about again. | `shown = 0` |  | `gm_HandleRank8Privilege.c:7` |
| 2 | Mode 1 or 3? | automatic | `mode != 3 && mode != 1` | Returned | A passive privilege cannot be used through a proxy, so modes 2 and 4 report not available. | `ret = 1`<br>returns `1` |  | `gm_HandleRank8Privilege.c:11` |
| 3 | Mode 1 or 3? | automatic |  | Requirement test | The caller wants to know whether the person holds the privilege (mode 1) or to see its description (mode 3), so the title rank, office or flag is checked. |  |  | `gm_HandleRank8Privilege.c:14` |
| 4 | Requirement test | automatic | `qual == 2` | Returned | The person has risen past the exact rank this privilege belongs to; code 4 tells the list it is superseded. Only gm_HandleResidence3Privilege, gm_HandleSkill3Rank4Privilege, gm_HandleRank8Privilege and gm_HandleRankBelow3Privilege do this. | `ret = 4`<br>returns `4` |  | `gm_HandleRank8Privilege.c:15` |
| 5 | Requirement test | automatic | `qual == 0` | Returned | The person lacks the rank or office, so the privilege is not available. | `ret = 1`<br>returns `1` |  | `gm_HandleRank8Privilege.c:17` |
| 6 | Requirement test | automatic |  | Label or description | The person has the title rank, office or flag that grants this privilege. |  |  | `gm_HandleRank8Privilege.c:20` |
| 7 | Label or description | automatic | `mode == 3 && is_player` | Returned | The player clicked the privilege: a message box explains what the title or office grants. The office income handler first computes the income list with amt_ProcessPrivilegeIncome. | `shown = 2`<br>`ret = 2`<br>returns `2` | `amt_ProcessPrivilegeIncome` `io_FormatTextBuffer` `d2_ShowPrivilegMessage` | `gm_HandleRank8Privilege.c:3` |
| 8 | Label or description | automatic | `mode == 1 && is_player` | Returned | The privilege list is being built: the name of the privilege is written into the request for display. | `shown = 1`<br>`ret = 2`<br>returns `2` | `io_FormatTextBuffer` | `gm_HandleRank8Privilege.c:26` |
| 9 | Label or description | automatic |  | Returned | For AI persons the privilege is reported as held without any text. | `ret = 2`<br>returns `2` |  | `gm_HandleRank8Privilege.c:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | handler(entity, request) | gm_CheckPrivilege calls the table entry for a privilege list entry or a click on it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 3 | 1 = query label, 2 = query for proxy, 3 = show description, 4 = run for proxy | request[0]: what the caller wants from the privilege. |
| `qual` | input | int | 1 | 0 = requirement not met, 1 = met, 2 = outgrown (only exact rank handlers) | Outcome of the handler specific requirement test (title rank, office class or flag). |
| `is_player` | input | bool | 1 |  | Entity state byte +2 equals 6: the person is the local player, who gets texts. |
| `shown` | output | int | 0 | 0 = nothing, 1 = label written to request + 0x14, 2 = description box shown | What the player saw. |
| `ret` | output | int | 0 | 1 = not available, 2 = held, 4 = outgrown | Handler result code. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleResidence3Privilege` | C source | RELOC | GOLDTL `0x004f77b0` | [`gm_HandleResidence3Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleResidence3Privilege.c) |
| `gm_HandleSkill3Rank4Privilege` | C source | RELOC | GOLDTL `0x004f7890` | [`gm_HandleSkill3Rank4Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleSkill3Rank4Privilege.c) |
| `gm_HandleRank5DomizilPrivilege` | C source | RELOC | GOLDTL `0x004f7a50` | [`gm_HandleRank5DomizilPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleRank5DomizilPrivilege.c) |
| `gm_HandleSkill3Rank5Privilege` | C source | RELOC | GOLDTL `0x004f7b20` | [`gm_HandleSkill3Rank5Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleSkill3Rank5Privilege.c) |
| `gm_HandleOfficeIncomePrivilege` | C source | RELOC | GOLDTL `0x004f7e70` | [`gm_HandleOfficeIncomePrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleOfficeIncomePrivilege.c) |
| `gm_HandleOffice0x0bPrivilege` | C source | RELOC | GOLDTL `0x004f84a0` | [`gm_HandleOffice0x0bPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleOffice0x0bPrivilege.c) |
| `gm_HandleTrialImmunityPrivilege` | C source | RELOC | GOLDTL `0x004f8570` | [`gm_HandleTrialImmunityPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleTrialImmunityPrivilege.c) |
| `gm_HandlePrivilegeSlot23` | C source | RELOC | GOLDTL `0x004f8660` | [`gm_HandlePrivilegeSlot23.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilegeSlot23.c) |
| `gm_HandlePrivilege24` | C source | RELOC | GOLDTL `0x004f8730` | [`gm_HandlePrivilege24.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilege24.c) |
| `gm_HandlePrivilege25` | C source | RELOC | GOLDTL `0x004f8800` | [`gm_HandlePrivilege25.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilege25.c) |
| `gm_HandleOfficeAppealPrivilege` | C source | RELOC | GOLDTL `0x004f89b0` | [`gm_HandleOfficeAppealPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleOfficeAppealPrivilege.c) |
| `gm_HandlePrivilegeSlot32` | C source | RELOC | GOLDTL `0x004f8e60` | [`gm_HandlePrivilegeSlot32.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilegeSlot32.c) |
| `gm_HandleSpionageDurationPrivilege` | C source | RELOC | GOLDTL `0x004f93f0` | [`gm_HandleSpionageDurationPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleSpionageDurationPrivilege.c) |
| `gm_HandleRank8Privilege` | C source | RELOC | GOLDTL `0x004f9ca0` | [`gm_HandleRank8Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleRank8Privilege.c) |
| `gm_HandleRank9Privilege` | C source | RELOC | GOLDTL `0x004f9d80` | [`gm_HandleRank9Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleRank9Privilege.c) |
| `gm_HandlePrivilege51` | C source | RELOC | GOLDTL `0x004fa090` | [`gm_HandlePrivilege51.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilege51.c) |
| `gm_HandlePrivilege52` | C source | RELOC | GOLDTL `0x004fa160` | [`gm_HandlePrivilege52.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilege52.c) |
| `gm_HandlePrivilegeSlot56` | C source | RELOC | GOLDTL `0x004fa460` | [`gm_HandlePrivilegeSlot56.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePrivilegeSlot56.c) |
| `gm_HandleRankBelow3Privilege` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004f7310` | [`gm_HandleRankBelow3Privilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleRankBelow3Privilege.c) |

## Notes

- Transitions cite gm_HandleRank8Privilege.c as the representative body. The other handlers differ only in the requirement and text ids listed below.
- Requirement per table index (entity byte +0xd is the title rank, +0x166 the primary office class, +0x169 a second office class, +0x1cc a flag word), with the list label read from the game's text data: 1 rank below 3, "Permitted residence: House" (text 0x1d34, label 0x1d33); 9 rank equals 4, "Permitted residence: Villa" (0x1d85, 0x1d84); 10 rank equals 4, "A bodyguard" (0x1d87, 0x1d86); 12 rank at least 5, "Permitted residence: Palace" (0x1d8b, 0x1d8a); 13 rank at least 5, "Two bodyguards" (0x1d8d, 0x1d8c); 17 any of +0x166, +0x169 or flags 0xe00 of +0x1cc, "Office income" (income list 0x1d96, 0x1d97 through amt_ProcessPrivilegeIncome); 21 +0x166 equals 0x0b Lease Master, "Share of the rents", 10% of lease auction proceeds (0x1da0, 0x1d9f); 22 +0x166 in 0x0d Judge, 0x0f Mayor, 0x15 Bishop, 0x1b Archbishop, "Immunity" from accusation (0x1da2, 0x1da1); 23 +0x169 equals 0x1c Prince of Thieves, "Low-cost training: Stealth" at 70% of the APs (0x1da4, 0x1da3); 24 +0x169 equals 0x1d Chief Robber, "Low-cost training: Combat" (0x1da6, 0x1da5); 25 +0x169 equals 0x22 Town Preacher, "Low-cost training: Rhetoric" (0x1da8, 0x1da7); 27 +0x166 in 0x14 Inquisitor, 0x18 Grand Inquisitor, 0x19 Court Councillor, "Cheap malice", half the money cost of backroom actions (0x1dac, 0x1dab); 32 +0x166 in 0x0a Building Master, 0x0e Treasurer, "Reduced building costs", 15% less (0x1dc0, 0x1dbf); 38 +0x166 in 0x13 Prefect, 0x17 Colonel, "Spymaster", espionage lasts twice as long (0x1dd5, 0x1dd4); 47 rank equals 8, "Faster restoration", renovations 40% shorter (0x1e04, 0x1e03); 48 rank at least 9, "Faster restoration", 60% shorter (0x1e06, 0x1e05); 51 flag 0x800 of +0x1cc, "More successful bribery" (0x1e12, 0x1e11); 52 flag 0x800 of +0x1cc, "Master at deception", three extra Stealth stars (0x1e14, 0x1e13); 56 flag 0x400 of +0x1cc, "Master of rhetoric", up to three extra stars (0x1e22, 0x1e21).
- The handler names come from the reconstruction. The 19 bodies only test rank, office or flag and show the text ids listed above. What each passive privilege grants is taken from its description text in the game's text data; the code that applies each benefit lives in the readers of the rank, office and flag fields elsewhere and was not traced here. Office numbers are named from the office name texts 0x253 + office (amt_OfficeNames).
- gm_HandleRankBelow3Privilege is SIZE_MISMATCH in every edition. Its flow was read from GoldTL 0x004f7310: mode not 1 or 3 returns 1, rank 3 or more returns 4, otherwise 2 with the same label and description steps.
- The dispatcher and its 58 entry table are documented in privilege-dispatch.
