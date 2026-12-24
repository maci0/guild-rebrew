# Guild master privileges (three tiers)

Generated from [`data/offices/amt-zunft-privileges.json`](../../data/offices/amt-zunft-privileges.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

A guild master (council offices 0x1e to 0x21) has three privileges of rising strength. Each has an eligibility check that the menus and the AI call first, and an execution function that marks the privilege as used. This machine routes a request to the tier and shows the check result.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-privileges)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 9 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Guild master privileges (three tiers)](../../svg/offices/amt-zunft-privileges.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Tier 1 check" as s1
    state "Tier 2 check" as s2
    state "Tier 3 check" as s3
    state "Denied" as s4
    state "Tier 1∶ price manipulation" as s5
    state "Tier 2∶ unrest" as s6
    state "Tier 3∶ office intrigue" as s7
    state "Privilege marked as used" as s8
    [*] --> s0
    s0 --> s1: request-tier1
    s1 --> s4: [office ＜ 0x1e || office ＞ 0x21]
    s1 --> s4: [used & 0x4000000]
    s1 --> s4: [points ＜ 3]
    s1 --> s5
    s0 --> s2: request-tier2
    s2 --> s4: [office ＜ 0x1e || office ＞ 0x21]
    s2 --> s4: [house_level ＜ 2]
    s2 --> s4: [used & 0x8000000]
    s2 --> s4: [points ＜ 5]
    s2 --> s6
    s0 --> s3: request-tier3
    s3 --> s4: [office ＜ 0x1e || office ＞ 0x21]
    s3 --> s4: [house_level ＜ 3]
    s3 --> s4: [used & 0x10000000]
    s3 --> s4: [points ＜ 8]
    s3 --> s7
    s4 --> s0: finished
    s5 --> s0: finished [!executed]
    s6 --> s0: finished [!executed]
    s7 --> s0: finished [!executed]
    s5 --> s8: finished
    s6 --> s8: finished
    s7 --> s8: finished
    s8 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No guild privilege is being requested. |  |
| Tier 1 check |  | choice | Tier 1 needs a guild master office, an unused tier 1 mark and 3 points. |  |
| Tier 2 check |  | choice | Tier 2 also needs a guild house of level 2, an unused tier 2 mark and 5 points. |  |
| Tier 3 check |  | choice | Tier 3 needs a guild house of level 3, an unused tier 3 mark and 8 points. |  |
| Denied |  | normal | The menu shows the privilege as unavailable. The result code tells why. |  |
| Tier 1: price manipulation |  | normal | Preismanipulation: the guild master pushes the market price of his guild's goods up or down. | [Guild price manipulation](amt-zunft-preismanipulation.md) |
| Tier 2: unrest |  | normal | Aufruhr: the guild master pays to stir up the workers of a rival's business. | [Guild unrest (Aufruhr)](amt-zunft-aufruhr.md) |
| Tier 3: office intrigue |  | normal | The guild master attacks or courts the holders of a city office group. The effect depends on his guild. | [Guild office intrigue (tier 3)](amt-zunft-office-action.md) |
| Privilege marked as used |  | normal | The used mark of the tier blocks the same privilege until the mark is cleared. | [Used marks of the guild privileges](amt-zunft-privilege-used-flags.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request-tier1 |  | Tier 1 check | A guild master wants to manipulate prices. |  |  | `gm_CheckZunftPreismanipulation:6` |
| 1 | Tier 1 check | automatic | `office < 0x1e \|\| office > 0x21` | Denied | The character is not a guild master, so the privilege does not exist for him. | `check = 0`<br>returns `0` |  | `gm_CheckZunftPreismanipulation:7` |
| 2 | Tier 1 check | automatic | `used & 0x4000000` | Denied | Price manipulation was already used and is still marked. | `check = -1`<br>returns `-1` |  | `gm_CheckZunftPreismanipulation:10` |
| 3 | Tier 1 check | automatic | `points < 3` | Denied | The character has fewer than 3 points left. | `check = -2`<br>returns `-2` |  | `gm_CheckZunftPreismanipulation:14` |
| 4 | Tier 1 check | automatic |  | Tier 1: price manipulation | Price manipulation is allowed and its dialog or AI action may run. | `check = 1`<br>returns `1` |  | `gm_CheckZunftPreismanipulation:17` |
| 5 | Idle | request-tier2 |  | Tier 2 check | A guild master wants to use the level 2 privilege. |  |  | `amt_CanUpgradeBuildingTier2:6` |
| 6 | Tier 2 check | automatic | `office < 0x1e \|\| office > 0x21` | Denied | The character is not a guild master. | `check = 0`<br>returns `0` |  | `amt_CanUpgradeBuildingTier2:7` |
| 7 | Tier 2 check | automatic | `house_level < 2` | Denied | The guild house is missing, still under construction (mask 1 of +0x5a) or below level 2. Guild house category by office: 0x1e 0x17, 0x1f 0x18, 0x20 0x19, 0x21 0x1a. | `check = 0`<br>returns `0` |  | `amt_CanUpgradeBuildingTier2:29` |
| 8 | Tier 2 check | automatic | `used & 0x8000000` | Denied | The level 2 privilege was already used and is still marked. | `check = -1`<br>returns `-1` |  | `amt_CanUpgradeBuildingTier2:32` |
| 9 | Tier 2 check | automatic | `points < 5` | Denied | The character has fewer than 5 points left. | `check = -2`<br>returns `-2` |  | `amt_CanUpgradeBuildingTier2:35` |
| 10 | Tier 2 check | automatic |  | Tier 2: unrest | The level 2 privilege is allowed. | `check = 1`<br>returns `1` |  | `amt_CanUpgradeBuildingTier2:35` |
| 11 | Idle | request-tier3 |  | Tier 3 check | A guild master wants to use the level 3 privilege. |  |  | `amt_CheckHighOfficeEligibility:6` |
| 12 | Tier 3 check | automatic | `office < 0x1e \|\| office > 0x21` | Denied | The character is not a guild master. | `check = 0`<br>returns `0` |  | `amt_CheckHighOfficeEligibility:7` |
| 13 | Tier 3 check | automatic | `house_level < 3` | Denied | The guild house is missing, still under construction (mask 1 of +0x5a) or below level 3. | `check = 0`<br>returns `0` |  | `amt_CheckHighOfficeEligibility:29` |
| 14 | Tier 3 check | automatic | `used & 0x10000000` | Denied | The level 3 privilege was already used and is still marked. | `check = -1`<br>returns `-1` |  | `amt_CheckHighOfficeEligibility:32` |
| 15 | Tier 3 check | automatic | `points < 8` | Denied | The character has fewer than 8 points left. | `check = -2`<br>returns `-2` |  | `amt_CheckHighOfficeEligibility:35` |
| 16 | Tier 3 check | automatic |  | Tier 3: office intrigue | The level 3 privilege is allowed. | `check = 1`<br>returns `1` |  | `amt_CheckHighOfficeEligibility:35` |
| 17 | Denied | finished |  | Idle | The menu returns without running the privilege. |  |  | `gm_CheckZunftPreismanipulation:7` |
| 18 | Tier 1: price manipulation | finished | `!executed` | Idle | The dialog was closed or gm_ExecZunftPreismanipulation refused the request (no building, recipe or market slot), so nothing is marked. |  |  | `gm_ExecZunftPreismanipulation:26` |
| 19 | Tier 2: unrest | finished | `!executed` | Idle | The dialog was closed or gm_ExecZunftAufruhr refused the target (no building, own or ownerless building), so nothing is marked. |  |  | `gm_ExecZunftAufruhr:10` |
| 20 | Tier 3: office intrigue | finished | `!executed` | Idle | The dialog was closed or amt_HandleOfficeAction refused the target, so nothing is marked. |  |  | `amt_HandleOfficeAction:22` |
| 21 | Tier 1: price manipulation | finished |  | Privilege marked as used | Price manipulation ran and set its used mark. |  |  | `gm_ExecZunftPreismanipulation:111` |
| 22 | Tier 2: unrest | finished |  | Privilege marked as used | The unrest ran and set its used mark. |  |  | `gm_ExecZunftAufruhr:51` |
| 23 | Tier 3: office intrigue | finished |  | Privilege marked as used | The office intrigue ran and set its used mark. |  |  | `amt_HandleOfficeAction:43` |
| 24 | Privilege marked as used | automatic |  | Idle | Control returns to the caller. The mark stays on the character. |  |  | `gm_ExecZunftPreismanipulation:111` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request-tier1` | gm_CheckZunftPreismanipulation() | The price manipulation menu or the AI asks whether tier 1 is available. |
| `request-tier2` | amt_CanUpgradeBuildingTier2() | The level 2 guild menu or the AI asks whether tier 2 is available. |
| `request-tier3` | amt_CheckHighOfficeEligibility() | The guild menu, the high office privilege dialog or the AI asks whether tier 3 is available. |
| `finished` | Privilege executed or dialog closed | The privilege ran, or the request was denied and the menu went back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office` | input | int | 30 | 0..34 | Council office byte +0x169 of the acting character. |
| `used` | input | int | 0 |  | Used bits in the dword at +0x1c8: 0x4000000 tier 1, 0x8000000 tier 2, 0x10000000 tier 3. |
| `points` | input | int | 8 | 0..20 | Action points of the character, dword at +0x194. The office swap spends from the same field. |
| `house_level` | input | int | 3 | 0..3 | Level of the guild house prototype of the guild. 0 when no usable guild house exists. |
| `executed` | input | bool | 1 |  | The execution function accepted the request and set the used mark. 0 when it returned on a validation failure (bad request, missing building or market slot, invalid target), which leaves the mark clear and costs no points. |
| `check` | output | int | 0 |  | Check result: 1 allowed, 0 not a guild master or guild house too small, -1 already used, -2 not enough points. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_CheckZunftPreismanipulation` | C source | EXACT | GOLDTL `0x004eb220` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_CanUpgradeBuildingTier2` | C source | RELOC | GOLDTL `0x004eb260` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_CheckHighOfficeEligibility` | C source | RELOC | GOLDTL `0x004eb320` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Sub-machines

- [Guild office intrigue (tier 3)](amt-zunft-office-action.md): Execution of the tier 3 guild privilege. One random roll decides success (above 0.3). The effect depends on which guild master office the actor holds: 0x1e has a city office holder dismissed, 0x20 wins the favour of a whole office group, 0x1f and 0x21 set the holders of a group against each other. The attempt costs 8 action points and marks the privilege used whether it works or not.
- [Guild price manipulation](amt-zunft-preismanipulation.md): Execution of the tier 1 guild privilege (Preismanipulation). The best building of the chosen guild's trade is found, one or two of its products are picked at random, and their market price in the active town is scaled up or down by an amount that grows with the actor's skill. All players are told.
- [Guild unrest (Aufruhr)](amt-zunft-aufruhr.md): Execution of the tier 2 guild privilege. The guild master pays a sum to incite the workers of another owner's building. Each worker's relation to the owner drops, the money is split among the workers, and the owner and all players are told.
- [Used marks of the guild privileges](amt-zunft-privilege-used-flags.md): Three bits in the character dword at +0x1c8 record that a guild privilege was used. Each execution function sets its bit through a change bits command and the matching check refuses while the bit is set.

## Notes

- The source has server-only bodies amt_CanUpgradeBuildingTier1, Tier2 and Tier3 with the same tests (in aemter.c); the client names are gm_CheckZunftPreismanipulation, amt_CanUpgradeBuildingTier2 and amt_CheckHighOfficeEligibility. Tier 1 and tier 3 carry no address and are absent from both server binaries: the test dword [reg+0x1c8], 0x4000000 encoding (f7 81 c8 01 00 00 00 00 00 04, GoldTL 0x004eb232) does not occur there, and the displacement 0x169 occurs only in amt_ApplyOfficeAssignment, amt_ClearEntityOffices, amt_ReleaseEntityOffices and ls_LoadEntities (SERVER 0x1000b58a to 0x10013681). No transition here cites them.
- Which execution function follows which check is taken from the used bit each one sets: gm_ExecZunftPreismanipulation sets 0x4000000, gm_ExecZunftAufruhr sets 0x8000000, amt_HandleOfficeAction sets 0x10000000. The checks themselves do not start the execution. The dialogs and AI methods of the ui and ai slices do.
- The three checks only compare the action points at +0x194. The execution functions take them off with gm_ModifyHealth: 3 for price manipulation, 5 for the unrest and 8 for the office intrigue (gm_ExecZunftPreismanipulation:112, gm_ExecZunftAufruhr:50, amt_HandleOfficeAction:42).
- Callers: d2_RunZunftPreismanipMenu, d2_RunZunftPreismanipulationDialog, ai_StartZunftPreismanipulation (tier 1). d2_StartZunftLevel2Action, d2_RunZunftLevel2Menu, ai_StartZunftAufruhr (tier 2). d2_RunZunftMenu, d2_RunHighOfficePrivilegeDialog, ai_StartZunftLevel3 (tier 3).
