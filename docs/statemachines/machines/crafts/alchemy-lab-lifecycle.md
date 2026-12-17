# Alchemist laboratory lifecycle

Generated from [`data/crafts/alchemy-lab-lifecycle.json`](../../data/crafts/alchemy-lab-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md)

An alchemist laboratory (building category 0x1e) owns a 0x3c byte record at building+0x65: the id of its alchemist, a skill factor, four essence bytes and six recipe slots. The record is filled when an alchemist is hired and wiped when the alchemist is fired. All alchemy functions first test ahm_CheckFlag, which is true only for a character with flag bit 4 whose home building is such a laboratory with a record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alchemy-lab-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 2 | 8 | `building+0x65 (ALCHEMY info record), first dword = alchemist entity id` |

Reviewed: a second reader compared every transition with the code.

![Alchemist laboratory lifecycle](../../svg/crafts/alchemy-lab-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No alchemist" as s0
    state "Alchemist at work" as s1
    [*] --> s0
    s0 --> s0: hire [!lab_ok || !slot_free]
    s0 --> s1: hire
    s1 --> s1: hire [lab_ok && slot_free]
    s1 --> s1: hire
    s1 --> s1: command
    s0 --> s0: command
    s1 --> s0: fire
    s0 --> s1: load
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No alchemist |  | initial | The laboratory has no alchemist. Its record is missing or all zero, so every alchemy request is refused. |  |
| Alchemist at work |  | normal | An alchemist lives in the laboratory. Recipes can be learned, researched and dropped, and essences set. | [Alchemy command dispatcher](alchemy-command-dispatch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No alchemist | hire | `!lab_ok \|\| !slot_free` | No alchemist | The hire fails: the building is not a laboratory or no character entry is free. Nothing changes and the caller gets 0xffff. | `ret = 0xffff` |  | `alchemistry_logic.c:331` |
| 1 | No alchemist | hire |  | Alchemist at work | A new alchemist character is created and moves into the laboratory. The record is cleared, takes the four essence values from the command and gets the alchemist's first recipe in slot 0. See alchemy-alloc-alchemist. | `alchemist = 1`<br>`recipes = 1`<br>`ret = 1` | `gm_ResolveEntityById` `gm_RandomMod` `gm_RandomQuadratic` `gm_ff_Objekt` `init_SpawnBuildingCharacter` `ch_AssignHeadIcon` `m_alloc` `gm_RemoveObjectByType` `gm_AddObjekt` `gm_ObjectsAvailble` | `alchemistry_logic.c:568` |
| 2 | Alchemist at work | hire | `lab_ok && slot_free` | Alchemist at work | Hiring into a staffed laboratory overwrites the record with the new alchemist and removes every recipe product from the building before adding the new first recipe. The code does not dismiss the old character here. | `recipes = 1`<br>`ret = 1` |  | `alchemistry_logic.c:560` |
| 3 | Alchemist at work | hire |  | Alchemist at work | The hire fails and the current alchemist stays. | `ret = 0xffff` |  | `alchemistry_logic.c:331` |
| 4 | Alchemist at work | command |  | Alchemist at work | A recipe or essence command is routed to its handler. The reply byte tells the sender whether it took effect. An unknown command tag returns -3 and leaves the reply byte at 2. | `ret = 0` |  | `ahm_DispatchCommand.c:32` |
| 5 | No alchemist | command |  | No alchemist | Commands for a character that is not an alchemist in a staffed laboratory are refused with -2 (or -1 when the character does not exist). | `ret = -2` |  | `ahm_DispatchCommand.c:29` |
| 6 | Alchemist at work | fire |  | No alchemist | The alchemist is dismissed. Every known recipe is removed from the laboratory's product list, the whole record is zeroed and the character is removed from the game. | `alchemist = 0`<br>`recipes = 0`<br>`ret = 1` | `gm_RemoveObjectByType` `gm_KillSpieler` | `ahm_HandleFireCommand.c:18` |
| 7 | No alchemist | load |  | Alchemist at work | Loading a saved game reads the 0x3c byte record field by field and attaches it to the building. A read error leaves the building without a record. | `alchemist = 1` | `ls_ReadVfsDataChecked` `m_alloc` | `alchemistry_logic.c:967` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `hire` | cmdt_ALLOC_ALCHEMIST (0x63) -> ahm_ExAllocAlchemist | The player picks one of the offered alchemists for the laboratory. |
| `command` | ahm_DispatchCommand (recipe or essence command) | Any alchemy command other than firing. See alchemy-command-dispatch. |
| `fire` | ahm_FIRE -> ahm_HandleFireCommand | The player dismisses the alchemist of the laboratory. |
| `load` | ahm_AllocAhmInfo (savegame) | A saved game brings the laboratory record back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lab_ok` | input | bool | 1 |  | The target building exists and its prototype category is 0x1e (alchemist laboratory). |
| `slot_free` | input | bool | 1 |  | The character table (0x300 entries) has an unused entry or a dead one (kind 0xf) to reuse. |
| `recipes` | output | int | 0 | 0..6 | How many of the six recipe places of the laboratory are in use. |
| `alchemist` | output | bool | 0 |  | The laboratory has a living alchemist working in it. |
| `ret` | output | int | 0 |  | Last result: a hire returns the new character index (the simulator shows 1) or 0xffff on failure; firing returns 1; a command returns 0, -1 (no such character), -2 (not a staffed alchemist) or -3 (unknown command tag). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_ExAllocAlchemist` | C source | NEAR_MATCHING | SERVER `0x1000bdf0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_HandleFireCommand` | C source | RELOC | GOLDTL `0x004eec60` | [`ahm_HandleFireCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_HandleFireCommand.c) |
| `ahm_CheckFlag` | C source | RELOC | GOLDTL `0x004ec850` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_DispatchCommand` | C source | RELOC | GOLDTL `0x004cdb90` | [`ahm_DispatchCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_DispatchCommand.c) |
| `ahm_AllocAhmInfo` | C source | RELOC | GOLDTL `0x004eee40` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_DispatchAlchemistCommand` | C source | RELOC | GOLDTL `0x004ee220` | [`ahm_DispatchAlchemistCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_DispatchAlchemistCommand.c) |

## Sub-machines

- [Alchemist candidate draw](alchemy-candidate-deal.md): The game offers three alchemist candidates at a time in ahm_DrawSlots. They are dealt from a shuffled list of player prototypes at the start of a player turn. When the list is used up it is reshuffled with a new seed. The seed is saved so a loaded game rebuilds the same order.
- [Alchemy command dispatcher](alchemy-command-dispatch.md): ahm_DispatchCommand executes one alchemy command on the laboratory of the named alchemist. The tag at cfg+0x10 is a four character code that selects one of six handlers. The reply record starts as failed (2) and becomes done (1) when the handler reports a change.
- [Alchemy recipe slot](alchemy-recipe-slot.md): One of the six recipe slots of a laboratory record (8 bytes at +0xc + i*8: recipe object id and a float). The float is the research progress of the recipe from 0.0 to 1.0. A slot is filled when a recipe is learned and emptied when it is dropped or the alchemist is fired.
- [Hire alchemist command (ahm_ExAllocAlchemist)](alchemy-alloc-alchemist.md): ahm_ExAllocAlchemist executes the hire command for an alchemist. It checks the target laboratory, takes a character table entry, fills in a new character, resets the laboratory record and gives the laboratory the alchemist's first recipe. The result is the new character's index, or 0xffff on failure.

## Notes

- ahm_ExAllocAlchemist is EXACT in the SERVER build (0x1000bdf0) and NEAR_MATCHING in GOLDTL (0x004ee290) and GOLDDETL (0x004da6d0). The model follows the shared C body verified by the SERVER match. The client only blocks under #if !defined(REBREW_SERVER) were checked against client disassembly and match the C body: GOLDTL copies the name from the table at 0x14b5908 indexed by command field +0x18 to +0x30 and the second string from 0x14b596c indexed by +0x1c to +0x40 (0x004ee454..0x004ee480), then queries the building's object list for object 0x24b (A_Obj.dat Alchimistenkammer, "Alchemist's Chamber"), passes its id or -1 to init_SpawnBuildingCharacter and calls ch_AssignHeadIcon (0x004ee551..0x004ee58a). GOLDDETL 0x004da6d0 has the same blocks with tables 0x145a868 and 0x145a8cc (0x004da897, 0x004da8b1, 0x004da995..0x004da9ca).
- The simulator sets recipes to 1 after a load because the saved slot contents are not modelled.
- ahm_HandleFireCommand returns 0 and changes nothing when the alchemist character named in the record no longer exists.
