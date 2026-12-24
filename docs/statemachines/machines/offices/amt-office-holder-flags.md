# Office bytes and title bits of a character

Generated from [`data/offices/amt-office-holder-flags.json`](../../data/offices/amt-office-holder-flags.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Office related fields of one character record: held city office, highest office reached, applied office, council office, and title bits. They are written by office commands, releases, the daily synchronisation and privileges, and read by salary, favour and election code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-holder-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 2 (Feature) | 3 | 18 | `entity bytes +0x166, +0x167, +0x168, +0x169 and bits of the dword at +0x1cc` |

Reviewed: a second reader compared every transition with the code.

![Office bytes and title bits of a character](../../svg/offices/amt-office-holder-flags.svg)

```mermaid
stateDiagram-v2
    state "Evaluate" as s0
    state "No office" as s1
    state "Holds an office or title" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s2: [f166 != 0 || f169 != 0 || (bits & 0xe00) != 0]
    s0 --> s1
    any_state --> s0: application-accepted [f168 == 0]
    any_state --> s0: appointed [role ≤ 0x1b]
    any_state --> s0: appointed [role ≤ 0x22]
    any_state --> s0: appointed
    any_state --> s0: superseded [f166 == role]
    any_state --> s0: superseded [f169 == role]
    any_state --> s0: superseded
    any_state --> s0: swapped
    any_state --> s0: released-all
    any_state --> s0: released-application
    any_state --> s0: daily-sync [holder_dead && f166 != 0]
    any_state --> s0: daily-sync
    any_state --> s0: nominated
    any_state --> s0: nominations-cleared
    any_state --> s0: ruler-created
    any_state --> s0: support-used
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Evaluate |  | initial, choice | Recomputes whether the character counts as an office holder and which title he carries. Entry: `title = (bits & 0x1000) ? 0x26 : ((bits & 0x2000) ? 0x27 : ((bits & 0x800) ? 0x25 : ((bits & 0x400) ? 0x24 : ((bits & 0x200) ? 0x23 : 0))))`. |  |
| No office |  | normal | No city office, no council office and none of the bits 0xe00. amt_ProcessPrivilegeIncome reports no salary. |  |
| Holds an office or title |  | normal | Salary is the sum of three parts: city office, council office and title, each base pay units << 5 times the multiplier of law 0xf. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Evaluate | automatic | `f166 != 0 \|\| f169 != 0 \|\| (bits & 0xe00) != 0` | Holds an office or title | The character holds a city office, a council seat or a title and draws an office salary. |  |  | `amt_ProcessPrivilegeIncome:15` |
| 1 | Evaluate | automatic |  | No office | The character holds nothing and gets no office salary. |  |  | `amt_ProcessPrivilegeIncome:15` |
| 2 | any state | application-accepted | `f168 == 0` | Evaluate | Only a character with no pending application passes the check. | `f168 = role` |  | `0x004e8125` |
| 3 | any state | appointed | `role <= 0x1b` | Evaluate | Appointment to a city office: the character holds it, his best office is updated and a matching application ends. | `f167 = rank_not_lower ? role : f167`<br>`f166 = role`<br>`f168 = f168 == role ? 0 : f168`<br>`bits \|= role == 0xf ? 0x40 : (role == 0x15 ? 0x80 : (role == 0x1b ? 0x100 : 0))` |  | `amt_ApplyOfficeAssignment:80` |
| 4 | any state | appointed | `role <= 0x22` | Evaluate | Appointment to a council seat, stored apart from the city office so both can be held together. | `f169 = role` |  | `amt_ApplyOfficeAssignment:128` |
| 5 | any state | appointed |  | Evaluate | A title is granted. A character carries at most one of the three titles. | `bits = (bits & ~0xe00) \| (role == 0x23 ? 0x200 : (role == 0x24 ? 0x400 : (role == 0x25 ? 0x800 : 0)))` |  | `amt_ApplyOfficeAssignment:131` |
| 6 | any state | superseded | `f166 == role` | Evaluate | The character loses his city office because the seat went to somebody else. | `f166 = 0` |  | `amt_ApplyOfficeAssignment:41` |
| 7 | any state | superseded | `f169 == role` | Evaluate | The character loses his council seat because it went to somebody else. | `f169 = 0` |  | `amt_ApplyOfficeAssignment:44` |
| 8 | any state | superseded |  | Evaluate | The character loses his title because the title slot was emptied or given away. | `bits &= ~(role == 0x23 ? 0x200 : (role == 0x24 ? 0x400 : (role == 0x25 ? 0x800 : 0)))` |  | `amt_ApplyOfficeAssignment:47` |
| 9 | any state | swapped |  | Evaluate | Each of the two holders takes the role of the other slot. +0x167 is not updated. | `f166 = role` |  | `amt_SwapOfficeOccupants:47` |
| 10 | any state | released-all |  | Evaluate | The title bits in +0x1cc are not touched. | `f166 = 0`<br>`f169 = 0`<br>`f168 = 0` |  | `amt_ClearEntityOffices:36` |
| 11 | any state | released-application |  | Evaluate | A blocked character stops being an applicant but keeps office and council seat. | `f168 = 0` |  | `amt_ReleaseEntityOffices:21` |
| 12 | any state | daily-sync | `holder_dead && f166 != 0` | Evaluate | A dead character still listed as holder of a city seat loses his city office byte through an attribute change, after the seat is vacated if it was not already status 3. His application byte is cleared by the second loop as for everyone. | `f166 = 0`<br>`f168 = 0` |  | `0x004ea3ab` |
| 13 | any state | daily-sync |  | Evaluate | Sent as an attribute change for every character with a nonzero byte. | `f168 = 0` |  | `0x004ea404` |
| 14 | any state | nominated |  | Evaluate | The character is marked as nominee for the title of this year. | `bits \|= role == 0x23 ? 0x4000 : (role == 0x24 ? 0x8000 : 0x10000)` |  | `amt_NominateSpecialOfficeCandidates:67` |
| 15 | any state | nominations-cleared |  | Evaluate | The nomination bit of one title is cleared on all characters when the title is assigned, or by amt_AssignSpecialOffices when no ruler exists. | `bits &= ~(role == 0x23 ? 0x4000 : (role == 0x24 ? 0x8000 : 0x10000))` |  | `amt_ApplyOfficeAssignment:150` |
| 16 | any state | ruler-created |  | Evaluate | The new ruler is marked as holder of ruler office 0x26 or 0x27. | `bits \|= role == 0x26 ? 0x1000 : 0x2000` |  | `amt_InitRulerEntity:10` |
| 17 | any state | support-used |  | Evaluate | The office support privilege is marked as used so it cannot be used again. | `bits \|= 0x80000` |  | `amt_ApplyOfficeSupportEffect:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `application-accepted` | Application accepted | The character's application for a city office was counted on a seat. |
| `appointed` | Office command names this character | Routes on the role as in amt_ApplyOfficeAssignment. |
| `superseded` | Another character gets the slot with role | The office the character held is given to somebody else or emptied. |
| `swapped` | amt_SwapOfficeOccupants() | Two holders of the same group and rank exchange their seats. |
| `released-all` | amt_ClearEntityOffices() or release with flag | The character dies, is removed or changes identity and loses every office. |
| `released-application` | amt_ReleaseEntityOffices(flag 0) | The character is blocked but keeps his offices. Only his application is withdrawn. |
| `daily-sync` | amt_SyncAllOfficeSlots() | The daily clean-up after the council session withdraws all pending applications. |
| `nominated` | Nominated for a title | The character is put on the short list for a title. |
| `nominations-cleared` | Nomination bits cleared | The short list for a title is dissolved after the award or when no ruler exists. |
| `ruler-created` | amt_InitRulerEntity() | The character is created as one of the two historical rulers. |
| `support-used` | Office support privilege used | The character used the office support privilege. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `role` | input | int | 1 | 1..39 | Office role used by the next event. |
| `rank_not_lower` | input | bool | 1 |  | Rank of the new role is not lower than the rank of the held office. |
| `holder_dead` | input | bool | 0 |  | For the daily synchronisation: the character holds a city seat in the slot table but his record has byte +8 zero (dead). |
| `f166` | internal | int | 0 |  | +0x166 held city office (1 to 0x1b), 0 none. |
| `f167` | internal | int | 0 |  | +0x167 highest city office reached. |
| `f168` | internal | int | 0 |  | +0x168 city office applied for, 0 none. |
| `f169` | internal | int | 0 |  | +0x169 council office (0x1c to 0x22), 0 none. |
| `bits` | internal | int | 0 |  | Office bits of the flags dword at +0x1cc. |
| `title` | output | int | 0 |  | Title role decoded from the bits, in the priority used by the salary and favour code. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ApplyOfficeAssignment` | C source | RELOC | GOLDTL `0x004e8360` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ClearEntityOffices` | C source | RELOC | GOLDTL `0x004e8940` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ReleaseEntityOffices` | C source | RELOC | GOLDTL `0x004e89e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SwapOfficeOccupants` | C source | RELOC | GOLDTL `0x004e8810` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ValidateOfficeApplication` | native disassembly | RELOC | GOLDTL `0x004e7ff0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SyncAllOfficeSlots` | native disassembly | RELOC | GOLDTL `0x004ea350` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ProcessPrivilegeIncome` | C source | RELOC | GOLDTL `0x004fcda0` | [`amt_ProcessPrivilegeIncome.c`](../../../../src/Develop/DieGildeAddOn/game/amt_ProcessPrivilegeIncome.c) |
| `amt_InitRulerEntity` | C source | RELOC | GOLDTL `0x004adcd0` | [`amt_InitRulerEntity.c`](../../../../src/Develop/DieGildeAddOn/game/amt_InitRulerEntity.c) |
| `amt_NominateSpecialOfficeCandidates` | C source | RELOC | GOLDTL `0x004ad2e0` | [`amt_NominateSpecialOfficeCandidates.c`](../../../../src/Develop/DieGildeAddOn/game/amt_NominateSpecialOfficeCandidates.c) |
| `amt_ApplyOfficeSupportEffect` | C source | RELOC | GOLDTL `0x005dab30` | [`amt_ApplyOfficeSupportEffect.c`](../../../../src/Develop/DieGildeAddOn/game/amt_ApplyOfficeSupportEffect.c) |
| `amt_CalcOfficeFavor` | C source | RELOC | GOLD `0x004e5e50` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- Bit map of +0x1cc as used in this slice: 0x40, 0x80, 0x100 top city office of groups 4, 5, 6 (roles 0xf, 0x15, 0x1b). 0x200, 0x400, 0x800 titles 0x23, 0x24, 0x25. 0x1000, 0x2000 rulers 0x26, 0x27. 0x4000, 0x8000, 0x10000 nominated for title 0x23, 0x24, 0x25. 0x80000 office support privilege used.
- amt_InitOfficeHolders sets 0x80 for roles 0x18, 0x1a, 0x1b and 0x40 for roles 0x16, 0x17, 0x19 at game start (GoldTL 0x005121cb). This differs from the role to bit mapping in amt_ApplyOfficeAssignment.
- amt_InitOfficeHolders also writes +0x167 by attribute change for the extra characters it spawns at game start (amt_InitOfficeHolders:313,338): a random role 1 to 9 for each of the 16 extra citizens. Not modelled.
- Bits 0x40, 0x80 and 0x100 are never cleared in this slice. A character keeps them after losing the office.
- No code in this slice clears 0x80000. ai_CheckAction031Predicate reads it.
- amt_ProcessPrivilegeIncome decodes the title with priority 0x1000, 0x2000, 0x800, 0x400, 0x200. amt_CalcOfficeFavor uses the same order.
- amt_ProcessPrivilegeIncome computes a salary only for a character with an entity index, type below 0xa and health above 0 besides the office test (amt_ProcessPrivilegeIncome:34-39). It pays only when its pay argument is nonzero, a guild hall exists and gm_QueryEntities finds an object 0x115 there. Characters of type 3 also get (random(level + 2) + level) * 6400 and gain action points equal to the level (cm_RequestModifyHealth); level is the role level of the title template fetched last (out->c), not of the city or council office.
