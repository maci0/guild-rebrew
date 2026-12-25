# Historical rulers of slots 0x26 and 0x27

Generated from [`data/offices/amt-historical-ruler-lifecycle.json`](../../data/offices/amt-historical-ruler-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

The two ruler slots (roles 0x26 and 0x27) are filled from a list of historical persons. When a slot is empty and the start year of the next entry is reached a ruler character is created. He is removed and killed when the end year of the current entry is reached. A ruler who dies earlier frees the slot at once.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-historical-ruler-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 4 | 8 | `holder of the slots with role 0x26 and 0x27, RULER_ENTITY.state` |

Reviewed: a second reader compared every transition with the code.

![Historical rulers of slots 0x26 and 0x27](../../svg/offices/amt-historical-ruler-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Slot empty" as s0
    state "Ruler character requested" as s1
    state "Ruler in office" as s2
    state "Removal sent" as s3
    [*] --> s0
    s0 --> s1: spawn-check [next_entry_known && start_reached]
    s0 --> s0: spawn-check
    s1 --> s2: character-created
    s2 --> s3: retire-check [end_reached]
    s2 --> s2: retire-check
    s2 --> s0: ruler-killed
    s3 --> s0: ruler-killed
    s3 --> s0: command-applied
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot empty |  | initial | Slot holder is -1. |  |
| Ruler character requested |  | normal | The game waits for the character that will play the next historical ruler. cm_RequestAllocSpieler asks for character type 0x15 (slot 0x26) or 0x16 (slot 0x27), the historical entry id, and an age of 25 to 32. |  |
| Ruler in office | `3` | normal | The record state byte is 3 and the slot holder is the ruler. |  |
| Removal sent |  | normal | The ruler's reign ended. His removal from the slot and his death are requested. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot empty | spawn-check | `next_entry_known && start_reached` | Ruler character requested | The time of the next historical ruler has come, so his character is created. |  | `gm_LookupHistoricalEntry` `cm_RequestAllocSpieler` | `amt_SpawnHistoricalOfficeHolders:19` |
| 1 | Slot empty | spawn-check |  | Slot empty | The slot is held, the list is exhausted or the next ruler's start year is still ahead. |  |  | `amt_SpawnHistoricalOfficeHolders:16` |
| 2 | Ruler character requested | character-created |  | Ruler in office | The historical ruler takes office under his real name and title, and the first character of type 6 (the local player) is told. Mode 0x15 sets bit 0x1000 and writes the handle into the slot with role 0x26, any other mode sets 0x2000 and uses role 0x27. Name and title come from the historical entry. Message 0x42b3 or 0x42b5 is sent to that one character only, when the year counter is above 0. The historical entry pointer is advanced. | `bit = kind == 0x26 ? 0x1000 : 0x2000`<br>`entity_state = 3` | `amt_SetType26OfficeHolder` `amt_SetOfficeType0x27Handle` `gm_AddObjekt` `gm_LookupHistoricalEntry` `he_PostEntityMessage` `gm_AdvanceRulerHistoricalEntry` `gm_AdvanceHistoricalEntry` | `amt_InitRulerEntity:91` |
| 3 | Ruler in office | retire-check | `end_reached` | Removal sent | Status 1 system command without a character, then the ruler is killed. Players get message 0x42b2 (slot 0x26) or 0x42b4 (slot 0x27). |  | `amt_SendOfficeCommand` `cm_RequestKillSpieler` `he_PostEntityMessage` | `amt_RetireExpiredRulers:25` |
| 4 | Ruler in office | retire-check |  | Ruler in office | The current ruler's end year is still ahead, so he stays in office. |  |  | `amt_RetireExpiredRulers:22` |
| 5 | Ruler in office | ruler-killed |  | Slot empty | A ruler who dies before his end year loses the slot at once: amt_ClearEntityOffices sets its holder to -1 (status 3, or 4 after hour 11). The next spawn check creates the following historical ruler once that entry's start year is reached. |  | `amt_ClearEntityOffices` | `gm_KillSpieler:23` |
| 6 | Removal sent | ruler-killed |  | Slot empty | The requested kill of the retired ruler clears his slot as well. |  | `amt_ClearEntityOffices` | `gm_KillSpieler:23` |
| 7 | Removal sent | command-applied |  | Slot empty | The ruler slot is empty again and the next historical ruler can be spawned. |  |  | `amt_ApplyOfficeAssignment:156` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `spawn-check` | amt_SpawnHistoricalOfficeHolders() | Step 1 of he_RunSpecialOffices and the end of amt_InitOfficeHolders. |
| `character-created` | amt_InitRulerEntity() | Called while the new character record is filled (gm_AllocClientSpieler). |
| `retire-check` | amt_RetireExpiredRulers() | Step 0 of he_RunSpecialOffices. |
| `ruler-killed` | gm_KillSpieler(ruler) | The ruler character dies or is removed for any reason (also through the retire step's own kill request). gm_KillSpieler calls gm_CleanupPlayerActions, which calls amt_ClearEntityOffices. |
| `command-applied` | Slot emptied by the office command | The office command sent by the retire step has emptied the ruler slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 38 | 38..39 | Which ruler slot is followed. |
| `next_entry_known` | input | bool | 1 |  | gm_NextHistoricalRulerId (0x26) or gm_NextHistoricalOfficeId (0x27) is not -1 and the entry exists. |
| `start_reached` | input | bool | 1 |  | Entry dword +4 is at most year counter + 0x578 (1400). |
| `end_reached` | input | bool | 0 |  | Current entry dword +8 is at most year counter + 0x578. |
| `bit` | output | int | 0 |  | Bit set in the character flags at +0x1cc. |
| `entity_state` | output | int | 0 |  | State byte (+2) of the ruler record after initialisation. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_SpawnHistoricalOfficeHolders` | C source | RELOC | GOLDTL `0x004ad1c0` | [`amt_SpawnHistoricalOfficeHolders.c`](../../../../src/Develop/DieGildeAddOn/game/amt_SpawnHistoricalOfficeHolders.c) |
| `amt_InitRulerEntity` | C source | RELOC | GOLDTL `0x004adcd0` | [`amt_InitRulerEntity.c`](../../../../src/Develop/DieGildeAddOn/game/amt_InitRulerEntity.c) |
| `amt_RetireExpiredRulers` | C source | RELOC | GOLDTL `0x004acf60` | [`amt_RetireExpiredRulers.c`](../../../../src/Develop/DieGildeAddOn/game/amt_RetireExpiredRulers.c) |
| `amt_SetType26OfficeHolder` | C source | RELOC | GOLDTL `0x004e8700` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SetOfficeType0x27Handle` | C source | RELOC | GOLDTL `0x004e8730` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `gm_KillSpieler` | C source | RELOC | GOLDTL `0x00506ab0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `amt_ApplyOfficeAssignment` | C source | RELOC | GOLDTL `0x004e8360` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- amt_SetType26OfficeHolder and amt_SetOfficeType0x27Handle write the slot holder directly, scanning slots 41 down to 1. They do not change the slot status, which stays at its reset value 0 until a command touches the slot.
- amt_InitRulerEntity also fills the whole 768 by 768 relation matrix with random values from -32 to 31 and zeroes the relation delta matrix every time a ruler is created (amt_InitRulerEntity:21).
- It gives the ruler 16000000 units of the town's currency object, fixed stats and five random bytes of 210 to 251.
- The retire step compares gm_CurrentHistoricalRulerId and gm_CurrentHistoricalOfficeId entries. Both steps need both ruler slots to exist and return early otherwise.
- The office command in the retire step passes the first byte of the slot copy as slot id.
