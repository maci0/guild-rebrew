# Starting office holders of a new game

Generated from [`data/offices/amt-office-holders-init.json`](../../data/offices/amt-office-holders-init.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Office table lifecycle (reset, populate, save, load)](amt-office-table-lifecycle.md)

Creates the first generation of the town's 30 city office holders when a new game starts. Existing non player characters are reused, the rest are spawned. Each gets money, age and rank by the level of the office, is appointed, and the top holders also get a title. Then couples are married, some get a child, sixteen extra citizens are added and the historical rulers are spawned.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-holders-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Starting office holders of a new game](../../svg/offices/amt-office-holders-init.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Prepare ages and seat order" as s1
    state "Spawn missing holders" as s2
    state "Equip and appoint holders" as s3
    state "Marry holders" as s4
    state "Add extra citizens" as s5
    state "Done" as s6
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: step
    s2 --> s2: step [slot ＜ 30]
    s2 --> s3: step
    s3 --> s3: step [slot ＜ 30]
    s3 --> s4: step
    s4 --> s4: step [pair_available]
    s4 --> s5: step
    s5 --> s5: step [extra ＜ 7]
    s5 --> s6: step
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The office table is reset and has no holders. |  |
| Prepare ages and seat order |  | normal | Thirty ages are prepared in six blocks, one per office group (4, 4, 4, 6, 6, 6 seats), shuffled inside each block and raised by 0 to 2. The seat ids are shuffled in the same blocks, so who gets which seat of a group is random. |  |
| Spawn missing holders |  | normal | For every seat without a reused character a new character is requested and the command queue is run until it exists. |  |
| Equip and appoint holders |  | normal | Each holder gets money and rank fitting the office level, his age, and the office itself. |  |
| Marry holders |  | normal | Unmarried holders are paired off as couples. |  |
| Add extra citizens |  | normal | Sixteen further characters join the town as possible future applicants. |  |
| Done |  | final | The town starts with 30 held offices, three titles and its first rulers requested. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Prepare ages and seat order | The age table is built and the existing non player characters are collected for reuse. | `slot = 0`<br>`extra = 0` | `gm_RandomizeIntArray` `gm_RandomMod` `gm_IsNpcEntityState` | `0x00511c60` |
| 1 | Prepare ages and seat order | step |  | Spawn missing holders | amt_CalcOfficeHolderAges picks the profession (occupation code, byte +0x164) for each character still to be spawned: it walks a table of 15 trade values cyclically from a random start and subtracts half the role level of the seat the character will get. Despite its name it computes no ages. | `slot = reused` | `amt_CalcOfficeHolderAges` | `0x00511e76` |
| 2 | Spawn missing holders | step | `slot < 30` | Spawn missing holders | One holder is spawned at age 16 (0x10). Normally a character of type 3 with the profession picked above and a random gender. Up to three times, for seat index above 12 and with a 1 in 4 chance, a character of type 0x10 with occupation 0 and gender 0 is spawned instead. | `slot++` | `cm_BeginCommandSync` `cm_RequestAllocSpieler` `cm_EndCommandSync` `cm_AreQueuedCommandsDone` `cm_GetCommandResult` | `0x00511eb3` |
| 3 | Spawn missing holders | step |  | Equip and appoint holders | All 30 holders exist. The table of rank and starting money per office level is set up: money 1000, 10000, 10000, 20000, 20000, 40000, 50000, 60000, 80000, 100000 for levels 0 to 9. | `slot = 0` |  | `0x00511f1f` |
| 4 | Equip and appoint holders | step | `slot < 30` | Equip and appoint holders | The holder gets his starting money and rank, his age, and is appointed to the shuffled seat by a status 1 system command that is waited for. Roles 0x18, 0x1a, 0x1b get flag mask 0x80 and roles 0x16, 0x17, 0x19 get mask 0x40. The holder of role 0x1b also gets title 0x25, role 0x1a title 0x24 and role 0x19 title 0x23. | `slot++` | `amt_FindOfficeSlotByKey` `amt_GetRoleTemplate` `cm_RequestMoveCredits` `cm_RequestChangeAttribute` `gm_SetEntityAge` `amt_AssignOfficeHolder` `cm_RequestChangeBits` `amt_FindOfficeSlotByType` | `0x005121a2` |
| 5 | Equip and appoint holders | step |  | Marry holders | All seats are held. The marriage loop starts. |  |  | `0x005122aa` |
| 6 | Marry holders | step | `pair_available` | Marry holders | The first unmarried man and the first unmarried woman aged 23 or more become spouses. If the woman's age minus 18 is above 5 they get a child of that age (character type 8). Their mutual relation is set to 0x60 to 0x7f. |  | `cm_RequestChangeAttribute` `cm_RequestAllocSpieler` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` | `0x00512323` |
| 7 | Marry holders | step |  | Add extra citizens | No further couple can be formed. |  |  | `0x00512498` |
| 8 | Add extra citizens | step | `extra < 7` | Add extra citizens | Two citizens of type 3 are spawned, aged 15 to 18 and 14 to 17, each with random money and with the highest office byte +0x167 preset to a random role 1 to 9. | `extra++` | `cm_RequestAllocSpieler` `gm_GetRangeStatId` `cm_RequestMoveCredits` `cm_RequestChangeAttribute` | `0x005124fe` |
| 9 | Add extra citizens | step |  | Done | The eighth pair is spawned, then the historical rulers are requested and the function returns 1. | `extra = 8`<br>`ret = 1`<br>returns `1` | `cm_RequestAllocSpieler` `amt_SpawnHistoricalOfficeHolders` | `0x0051265c` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | amt_InitOfficeHolders() | Called once from gm_InitStartingEntitiesAndRelations. |
| `step` | Next step | The current step, including its waits for commands, has finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `reused` | input | int | 4 | 0..12 | Existing characters for which gm_IsNpcEntityState is true and whose type is not 5. At most 12 are taken. |
| `slot` | internal | int | 0 | 0..30 | Loop counter over the 30 city office slots. |
| `pair_available` | input | bool | 1 |  | An unmarried man and an unmarried woman aged 23 or more are left among the holders. |
| `extra` | internal | int | 0 | 0..8 | Loop counter of the eight extra citizen pairs. |
| `ret` | output | int | 0 |  | Return value, always 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_InitOfficeHolders` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00511c60` | [`amt_InitOfficeHolders.c`](../../../../src/Develop/DieGildeAddOn/game/amt_InitOfficeHolders.c) |

## Notes

- The C body is SIZE_MISMATCH against GoldTL 0x00511c60 (2577 bytes). The phase order, loop bounds, call sequence, the role tests at 0x005121cb to 0x00512283, the age test at 0x005122cb and the money table at 0x00511f80 to 0x00511fdd were read from the native code and agree with the C body.
- The holder setup at 0x00512028 to 0x00512180 was read instruction by instruction and agrees with amt_InitOfficeHolders.c:165-188: byte 0x84 gets gm_RandomMod(42) + (level / 3 + 1) * 21.0 (21.0 at 0x0066536c), the money is gm_ConvertUnitsToAmount(m - (int)(rand01 * m * -0.5)) for the level amount m (-0.5 at 0x00664158), and for type 3 holders with a 1 in 2 chance dword 0x1ac gets (gm_RandomMod(8) + 1) * (rand01 + 1.0) * money * 0.01 (0.01 at 0x00662910). All five cm_RequestAllocSpieler calls (0x00511eb3, 0x00511ed3, 0x005123b4, 0x005124fe, 0x005125cb) push the arguments in the order of the C body; in the extra citizen pairs the first is created with gender 0 and the second with gender 1.
- The reuse scan stops at 12 characters, so at least 18 holders are always spawned.
- The title appointments for roles 0x19, 0x1a, 0x1b are not waited for.
- The flag bits set here (0x80 for 0x18, 0x1a, 0x1b and 0x40 for 0x16, 0x17, 0x19) do not follow the mapping used by amt_ApplyOfficeAssignment (0xf, 0x15, 0x1b). The title nomination later requires 0x40, 0x80 or 0x100.
