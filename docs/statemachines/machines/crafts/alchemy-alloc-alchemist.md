# Hire alchemist command (ahm_ExAllocAlchemist)

Generated from [`data/crafts/alchemy-alloc-alchemist.json`](../../data/crafts/alchemy-alloc-alchemist.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md)

ahm_ExAllocAlchemist executes the hire command for an alchemist. It checks the target laboratory, takes a character table entry, fills in a new character, resets the laboratory record and gives the laboratory the alchemist's first recipe. The result is the new character's index, or 0xffff on failure.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alchemy-alloc-alchemist)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Hire alchemist command (ahm_ExAllocAlchemist)](../../svg/crafts/alchemy-alloc-alchemist.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Check laboratory" as s1
    state "Find character entry" as s2
    state "Create character" as s3
    state "Reset laboratory record" as s4
    state "Alchemist hired" as s5
    state "0xffff Hire failed" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: exec
    s1 --> s6: [!building]
    s1 --> s6: [!is_lab]
    s1 --> s2
    s2 --> s3: [free_entry]
    s2 --> s3: [dead_entry]
    s2 --> s6
    s3 --> s4: [has_record]
    s3 --> s4
    s4 --> s5: [store]
    s4 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No hire command is being executed. |  |
| Check laboratory |  | choice | The command names the building the alchemist is hired for. |  |
| Find character entry |  | choice | The game holds at most 0x300 characters. A never used entry is preferred, otherwise the entry of a dead character is recycled. |  |
| Create character |  | choice | The entry is wiped and filled: next object id, kind from the command, the five skill bytes at +0x80 drawn from 84 to 147 each, random float fields at +0x10 and +0x14 whose game meaning is not established, and random sympathy values from -32 to 31 toward and from all 0x300 characters. On the client the first and last name are copied from the two name tables and the 3D figure is placed in the building. |  |
| Reset laboratory record |  | choice | The laboratory record is created if needed and cleared, then takes the alchemist's id, a skill factor derived from the fourth essence byte, the four essence bytes and the first recipe id. |  |
| Alchemist hired |  | normal | The laboratory's product list was emptied and now holds only the first recipe's product. The available goods of the town are recomputed and the character gets mask 4 in his flags at +0x1cc, which ahm_CheckFlag tests to accept later alchemy commands. |  |
| 0xffff Hire failed | `0xffff` | normal | No alchemist was created. The SERVER build logs the reason (cant find target geb, wrong type of target geb, array overflow). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | exec |  | Check laboratory | A hire command reaches the server or the client's command executor. | `reused = 0`<br>`record_alloc = 0`<br>`ok = 0` |  | `alchemistry_logic.c:321` |
| 1 | Check laboratory | automatic | `!building` | 0xffff Hire failed | The building id in the command matches nothing, for example because the building was destroyed meanwhile. |  |  | `alchemistry_logic.c:327` |
| 2 | Check laboratory | automatic | `!is_lab` | 0xffff Hire failed | The building is not an alchemist laboratory. |  |  | `alchemistry_logic.c:340` |
| 3 | Check laboratory | automatic |  | Find character entry | The laboratory is valid. A character entry is searched. |  |  | `alchemistry_logic.c:349` |
| 4 | Find character entry | automatic | `free_entry` | Create character | An unused character entry is taken. |  |  | `alchemistry_logic.c:378` |
| 5 | Find character entry | automatic | `dead_entry` | Create character | All entries were used once, so the entry of a dead character is recycled. The live character count is corrected first. | `reused = 1` |  | `alchemistry_logic.c:375` |
| 6 | Find character entry | automatic |  | 0xffff Hire failed | All 0x300 character entries hold living characters. The hire is refused. |  |  | `alchemistry_logic.c:365` |
| 7 | Create character | automatic | `has_record` | Reset laboratory record | The laboratory already had a record from an earlier alchemist. It is cleared and reused. |  | `gm_RandomMod` `gm_RandomQuadratic` | `alchemistry_logic.c:560` |
| 8 | Create character | automatic |  | Reset laboratory record | The laboratory never had an alchemist. A record is allocated for it. | `record_alloc = 1` | `m_alloc` `gm_RandomMod` `gm_RandomQuadratic` | `alchemistry_logic.c:556` |
| 9 | Reset laboratory record | automatic | `store` | Alchemist hired | Every product the laboratory offered before is removed and the product of the new alchemist's first recipe is added. | `ok = 1` | `gm_RemoveObjectByType` `gm_AddObjekt` `gm_ObjectsAvailble` | `alchemistry_logic.c:598` |
| 10 | Reset laboratory record | automatic |  | Alchemist hired | The building has no product store, so only the record is set up. | `ok = 1` | `gm_ObjectsAvailble` | `alchemistry_logic.c:604` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | ahm_ExAllocAlchemist(cmd) | The command queue executes cmdt_ALLOC_ALCHEMIST (0x63). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building` | input | bool | 1 |  | gm_ResolveEntityById found the building named in the command. |
| `is_lab` | input | bool | 1 |  | The building is an alchemy laboratory (prototype category 0x1e). |
| `free_entry` | input | bool | 1 |  | A character table entry with id 0xffff exists. |
| `dead_entry` | input | bool | 0 |  | An entry of kind 0xf (dead character) exists. |
| `has_record` | input | bool | 0 |  | building+0x65 already points to a record. |
| `store` | input | bool | 1 |  | The building's object list query (2, 6, 0, 0xff) returned its product store. |
| `reused` | output | bool | 0 |  | The new alchemist took over the list entry of a dead character. |
| `record_alloc` | output | bool | 0 |  | The laboratory had no record yet and received a new one of 0x3c bytes. |
| `ok` | output | bool | 0 |  | The hiring succeeded and the laboratory has its alchemist. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_ExAllocAlchemist` | C source | NEAR_MATCHING | SERVER `0x1000bdf0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |

## Notes

- Evidence is the C body that matches the SERVER build byte for byte (0x1000bdf0, EXACT). GOLDTL 0x004ee290 and GOLDDETL 0x004da6d0 are NEAR_MATCHING and SERVERDE 0x1000b0d0 is RELOC. The client only blocks under #if !defined(REBREW_SERVER) were checked against client disassembly and match the C body: GOLDTL copies the name from the table at 0x14b5908 indexed by command field +0x18 to +0x30 and the second string from 0x14b596c indexed by +0x1c to +0x40 (0x004ee454..0x004ee480), then queries the building's object list for object 0x24b (A_Obj.dat Alchimistenkammer, "Alchemist's Chamber"), passes its id or -1 to init_SpawnBuildingCharacter and calls ch_AssignHeadIcon (0x004ee551..0x004ee58a). GOLDDETL 0x004da6d0 has the same blocks with tables 0x145a868 and 0x145a8cc (0x004da897, 0x004da8b1, 0x004da995..0x004da9ca).
- The SERVERDE build returns 0xffff for a wrong building type without the log call.
- The skill factor is ((essence3 / 252) + 1) * 0.5.
