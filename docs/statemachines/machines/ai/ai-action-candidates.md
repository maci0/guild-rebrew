# Candidate persons for AI actions

Generated from [`data/ai/ai-action-candidates.json`](../../data/ai/ai-action-candidates.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

ai_BuildActionCandidates clears the 32 entry table ai_ActionCandidates and fills it with the people the character has a political reason to deal with. Each entry gets role flags and the relation score gm_CalcEntityFavor. Who is collected depends on whether the character holds an office (Amt, byte +0x166), which office group and level it is, and whether it applies for an office (byte +0x168). Finally the iteration ring used by the target pickers is seeded.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-action-candidates)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 21 | `gm_EntityCandidateCount` |

Reviewed: a second reader compared every transition with the code.

![Candidate persons for AI actions](../../svg/ai/ai-action-candidates.svg)

```mermaid
stateDiagram-v2
    state "Table cleared" as s0
    state "No office∶ low officials" as s1
    state "Office holder∶ own group" as s2
    state "Office holder∶ partner groups" as s3
    state "Level 3 or 6∶ adjacent offices" as s4
    state "Level 4 or 7∶ adjacent offices" as s5
    state "Voters" as s6
    state "Scan all entities" as s7
    state "Difficulty bonus" as s8
    state "Ring seeded" as s9
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: build
    s0 --> s1: step [office == 0]
    s0 --> s2: step
    s2 --> s3: step
    s3 --> s4: step [cls == 3 || cls == 6]
    s3 --> s5: step [cls == 4 || cls == 7]
    s3 --> s6: step [applying != 0]
    s3 --> s7: step [kind == 5]
    s3 --> s8: step
    s4 --> s6: step [applying != 0]
    s4 --> s7: step [kind == 5]
    s4 --> s8: step
    s5 --> s6: step [applying != 0]
    s5 --> s7: step [kind == 5]
    s5 --> s8: step
    s1 --> s6: step [applying != 0]
    s1 --> s7: step [kind == 5]
    s1 --> s8: step
    s6 --> s7: step
    s7 --> s8: step
    s8 --> s9: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Table cleared |  | initial | The table and the count are zeroed (0x180 bytes). |  |
| No office: low officials |  | normal | A character without office collects the holders of office groups 1, 2 and 3 whose role level is below 3. These are the officials an ordinary citizen can influence. Flag 0x40. |  |
| Office holder: own group |  | normal | Colleagues in the character's own office group. Flag 0x10. |  |
| Office holder: partner groups |  | normal | Holders in the related groups derived from the own group: for groups 1..3 the other two of groups 1..3, for group 4 group 5 and for group 5 group 4, otherwise group 0. Flag 1. |  |
| Level 3 or 6: adjacent offices |  | normal | For role level 3 or 6 the holders of the next office level up: groups 4 and 5 for a level 3 office of groups 1..3, group 6 for a level 6 office of groups 4..5. Flag 0x40. |  |
| Level 4 or 7: adjacent offices |  | normal | For role level 4 or 7 the holders of the next office level down, in up to three further groups. Flag 0x80. |  |
| Voters |  | normal | If the character applies for an office, the office holders who vote on it (amt_CollectOfficeCandidates: up to 6 holders of the voting office kind from the role template, each passing amt_IsNextOfficeStep) get flag 2, added to an existing entry or as a new entry. |  |
| Scan all entities |  | normal | All 768 slots are scanned. Player and dynasty characters (kinds 5, 6, 7) get flag 1 when the subject is a dynasty character. Every person whose office byte +0x166 equals the subject's application byte +0x168 gets flag 4: the holder of the wanted office, or, when the subject applies for nothing (0), every person without an office. |  |
| Difficulty bonus |  | normal | Entries that are human players (kind 6 or 7) get (4 - difficulty) * 5 added to their score, so on low difficulty the AI is friendlier towards players. |  |
| Ring seeded |  | normal | The target pickers can now go through the people the character has a political reason to deal with. ai_CandidateRingPtr holds the start entry and the step for walking the table. | [Candidate ring start and step](ai-candidate-ring.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | build |  | Table cleared | A new turn discards the previous candidate list. | `count = 0`<br>`phase_flags = 0` |  | `0x004a354a` |
| 1 | Table cleared | step | `office == 0` | No office: low officials | The character holds no office. | `phase_flags = 0x40`<br>`count = min(32, found)` | `amt_CollectOfficeSlotsByGroup` `amt_GetRoleLevel` `gm_CalcEntityFavor` | `0x004a355f` |
| 2 | Table cleared | step |  | Office holder: own group | The character holds an office; its group and level decide whom it deals with. | `phase_flags = 0x10` | `amt_GetRoleLevel` `amt_GetRoleTemplate` `amt_CollectOfficeSlotsByGroup` | `0x004a3764` |
| 3 | Office holder: own group | step |  | Office holder: partner groups | After the colleagues come the related groups. | `phase_flags = 1` | `amt_CollectOfficeSlotsByGroup` | `0x004a38c9` |
| 4 | Office holder: partner groups | step | `cls == 3 \|\| cls == 6` | Level 3 or 6: adjacent offices | Level 3 and 6 offices also watch the next office level up. | `phase_flags = 0x40` | `amt_CollectOfficeSlotsByGroup` `amt_GetRoleLevel` | `0x004a39f5` |
| 5 | Office holder: partner groups | step | `cls == 4 \|\| cls == 7` | Level 4 or 7: adjacent offices | Level 4 and 7 offices watch the next level down in up to three groups. | `phase_flags = 0x80` | `amt_CollectOfficeSlotsByGroup` `amt_GetRoleLevel` | `0x004a3b9b` |
| 6 | Office holder: partner groups | step | `applying != 0` | Voters | Other levels add no neighbouring offices. | `phase_flags = 2` |  | `0x004a3e01` |
| 7 | Office holder: partner groups | step | `kind == 5` | Scan all entities | No application is pending but a dynasty character still scans everyone. Because +0x168 is 0, the office test then gives flag 4 to every person without an office. | `phase_flags = 1` |  | `0x004a3ed9` |
| 8 | Office holder: partner groups | step |  | Difficulty bonus | The character neither applies for an office nor belongs to a dynasty, so its colleagues and the related groups are all the people it deals with. The scores are adjusted next. | `count = min(32, found)` |  | `0x004a3fdb` |
| 9 | Level 3 or 6: adjacent offices | step | `applying != 0` | Voters | The character also applies for an office. | `phase_flags = 2` | `amt_CollectOfficeCandidates` | `0x004a3e01` |
| 10 | Level 3 or 6: adjacent offices | step | `kind == 5` | Scan all entities | A dynasty character without application scans everyone, and every person without an office gets flag 4. | `phase_flags = 1` |  | `0x004a3ed9` |
| 11 | Level 3 or 6: adjacent offices | step |  | Difficulty bonus | The character neither applies for an office nor belongs to a dynasty. The holders of offices next to its own complete the list, and the scores are adjusted next. | `count = min(32, found)` |  | `0x004a3fdb` |
| 12 | Level 4 or 7: adjacent offices | step | `applying != 0` | Voters | The character also applies for an office. | `phase_flags = 2` | `amt_CollectOfficeCandidates` | `0x004a3e01` |
| 13 | Level 4 or 7: adjacent offices | step | `kind == 5` | Scan all entities | A dynasty character without application scans everyone, and every person without an office gets flag 4. | `phase_flags = 1` |  | `0x004a3ed9` |
| 14 | Level 4 or 7: adjacent offices | step |  | Difficulty bonus | The character neither applies for an office nor belongs to a dynasty. The holders of up to three neighbouring groups complete the list, and the scores are adjusted next. | `count = min(32, found)` |  | `0x004a3fdb` |
| 15 | No office: low officials | step | `applying != 0` | Voters | A citizen who applies for an office adds the voters for that office. | `phase_flags = 2` | `amt_CollectOfficeCandidates` | `0x004a3e01` |
| 16 | No office: low officials | step | `kind == 5` | Scan all entities | A dynasty character without application still scans everyone, and every person without an office gets flag 4. | `phase_flags = 1` |  | `0x004a3ed9` |
| 17 | No office: low officials | step |  | Difficulty bonus | An ordinary citizen without application and dynasty can only try to influence the low officials found so far. The scores are adjusted next. |  |  | `0x004a3fdb` |
| 18 | Voters | step |  | Scan all entities | With an application pending the full scan always runs, to find the current office holder. | `phase_flags = 4` |  | `0x004a3ecf` |
| 19 | Scan all entities | step |  | Difficulty bonus | Rivals from other dynasties, players and the current holder of the wanted office are listed too, so nobody is left to collect. The scores are adjusted next. | `count = min(32, found)` |  | `0x004a3fdb` |
| 20 | Difficulty bonus | step |  | Ring seeded | The count is published and the ring is seeded. |  | `gm_RandomMod` | `0x004a3ff3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `build` | ai_BuildActionCandidates(entity) | Called once per AI turn of a living character. |
| `step` | next block | The function proceeds to its next collection block. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office` | input | int | 0 | 0..40 | Office id of the character (entity +0x166), 0 for none. |
| `group` | input | int | 0 | 0..8 | Office group of that office from amt_GetRoleTemplate (1..3 one branch of government, 4..5 another, else other). |
| `cls` | input | int | 0 | 0..8 | Role level of the office from amt_GetRoleLevel. |
| `applying` | input | int | 0 | 0..40 | Office the character applies for (entity +0x168), 0 for none. |
| `kind` | input | int | 5 | 0..10 | Entity kind byte (+2). 5 is a computer dynasty character. |
| `found` | input | int | 4 | 0..40 | Total number of persons the collectors find. |
| `count` | output | int | 0 | 0..32 | gm_EntityCandidateCount after the pass (capped at 32). |
| `phase_flags` | output | int | 0 | 1 = 0x01 holder in a neighbouring office group, or any dynasty member (kinds 5 to 7) when the searcher is kind 5, 2 = 0x02 voter for the office the searcher applies for, 4 = 0x04 person whose held office equals the one applied for; with no application, every person without an office, 16 = 0x10 holder in the searcher's own office group, 64 = 0x40 next office level up; for a searcher without office, the low officials, 128 = 0x80 next office level down | Flag value the current phase assigns to new entries. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_BuildActionCandidates` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004a3530` | [`ai_BuildActionCandidates.c`](../../../../src/Develop/DieGildeAddOn/game/ai_BuildActionCandidates.c) |

## Sub-machines

- [Candidate ring start and step](ai-candidate-ring.md): After the candidate table is built, ai_CandidateRingPtr gets a start entry and a step so that later pickers visit the candidates in a pseudo random order. With more than 3 candidates the start is random and the step is 1 or a small prime below the count; a step that divides the count is moved up or down by one, which does not guarantee that every entry is visited (count 6 with step 3 becomes 2 or 4).

## Findings

Native code differs from the recovered C source here.

- ai_BuildActionCandidates.c:123 sets the neighbour groups 4 and 5 when cls == grp, where grp is 2 for office group 3; native GOLDTL 0x004a37c1 compares cls with the constant 3, so a level 3 office of group 3 collects groups 4 and 5 in native and group 0 in the C.

## Notes

- Status SIZE_MISMATCH in all editions (GOLD 0x004a3af0, GOLDTL 0x004a3530, GOLDDETL 0x00491f60). The block order, the flag constants (0x40, 0x10, 1, 0x80, 2), the level tests (3, 6, 4, 7) and the callee order were confirmed in the GOLDTL disassembly; src refs are native addresses.
- The group numbers of the partner and neighbour blocks were checked in the GOLDTL disassembly (0x004a378f-0x004a381f); they match ai_BuildActionCandidates.c:112-142 except the level test listed in findings.
- In the voter block the score of a new voter entry is gm_CalcEntityFavor(id of the last record looked up by an earlier block, subject id, 1), not the voter's own id. GOLDTL 0x004a3e9a pushes word [esi], and esi still holds the record from the last gm_LookupEntityRecordById of the preceding block (for example 0x004a3dae); the voter pointer is only stored as the entry's entity at 0x004a3eb4. The C (ai_BuildActionCandidates.c:305) does the same, so this is original behaviour.
- Flag meanings (maintainer's reading of the native code, consistent with the blocks above): 0x10 holder in the own office group; 0x01 holder in the neighbouring groups, or any dynasty member (kinds 5 to 7) when the searcher is kind 5; 0x40 next level up, also used for a searcher without office; 0x80 next level down; 0x02 voter for the office applied for; 0x04 person whose held office equals the one applied for. Their consumers (ai_SelectRankedCandidates and the privilege target pickers) belong to part 2.
- In the no office branch the native loops have no test against 32 entries; three groups of at most 6 holders cannot overflow the table.
