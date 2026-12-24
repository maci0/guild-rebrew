# Spieler (character) slot lifecycle

Generated from [`data/game-core/gm-spieler-slot-lifecycle.json`](../../data/game-core/gm-spieler-slot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md)

Life of one of the 0x300 character slots of 0x21c bytes. Spieler here means every person in the game, not only human players. The id word at +0 is 0xffff while the slot is free. The state byte at +2 is the character's role and becomes 0xf when the character is dead but its data is kept for family trees.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-spieler-slot-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 14 | `slot id word (+0) and role byte (+2)` |

Reviewed: a second reader compared every transition with the code.

![Spieler (character) slot lifecycle](../../svg/game-core/gm-spieler-slot-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Being created" as s1
    state "Alive" as s2
    state "Handing over identity" as s3
    state "Dead, data kept" as s4
    [*] --> s0
    s0 --> s1: alloc
    s4 --> s1: alloc
    s1 --> s2: [family_overflow]
    s1 --> s2
    s2 --> s4: kill [mode == 0]
    s2 --> s0: kill [mode != 0]
    s4 --> s0: kill [mode != 0]
    s4 --> s4: kill
    s0 --> s0: kill
    s2 --> s3: swap-identity
    s3 --> s4
    s2 --> s0: kill-all
    s4 --> s0: kill-all
    s0 --> s0: kill-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0xffff` | initial | Nobody uses the slot. Its id word is 0xffff and its eight relation ids are -1. |  |
| Being created |  | choice | The slot was claimed and the new person's traits, family and looks are being rolled. | [gm_AllocSpieler creation sequence](gm-alloc-spieler-sequence.md) |
| Alive |  | normal | A living person with a role in +2: dynasty member, worker, citizen and so on. | [Character home building link](gm-spieler-residence-link.md) |
| Handing over identity | `9` | choice | The old dynasty head's data sits in the heir's former slot with role 9 for the moment of the swap. | [Heir takes over (gm_ChangePlayerIdentityImpl)](gm-change-player-identity.md) |
| Dead, data kept | `0xf` | normal | The person is dead. Name, parents and children stay readable so family trees and inheritance still work. The slot can be reused when no free slot is left. | [gm_KillSpieler steps](gm-kill-spieler.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | alloc |  | Being created | The first slot with id 0xffff is taken for the new person. | `count++`<br>`alive = 100` |  | `gm_AllocSpieler:38` |
| 1 | Dead, data kept | alloc |  | Being created | No free slot is left, so the first dead person's slot is recycled. The population counter is lowered and raised again. | `alive = 100` |  | `gm_AllocSpieler:44` |
| 2 | Being created | automatic | `family_overflow` | Alive | A seventeenth human dynasty cannot be registered. The caller gets 0xffff although the slot stays filled, a leak in the original code. | `ret = 0xffff` |  | `gm_AllocSpieler:374` |
| 3 | Being created | automatic |  | Alive | The person is complete and the caller gets the slot index. | `ret = 1` |  | `gm_AllocSpieler:622` |
| 4 | Alive | kill | `mode == 0` | Dead, data kept | The person dies. Offices are cleared, the year of death is stored, belongings are dropped, and the record stays for the family tree. | `alive = 0` | `gm_InitEntityIfValid` `gm_FreeObjectListRecursive` | `SERVER.gm_KillSpieler:12` |
| 5 | Alive | kill | `mode != 0` | Free | The person is deleted outright. Every other slot forgets it as parent, spouse or child. | `alive = 0`<br>`count--` | `gm_FreeObjectListRecursive` | `SERVER.gm_KillSpieler:19` |
| 6 | Dead, data kept | kill | `mode != 0` | Free | A dead person's record is finally erased. | `count--` |  | `SERVER.gm_KillSpieler:19` |
| 7 | Dead, data kept | kill |  | Dead, data kept | Killing a dead person again with mode 0 only drops belongings once more. |  |  | `SERVER.gm_KillSpieler:18` |
| 8 | Free | kill |  | Free | Killing an empty slot leaves it free by its id 0xffff. Its role byte is not 0xf, so the death step runs and sets it to 0xf; with mode 1 or 2 the slot is then wiped again, with mode 0 it keeps role 0xf. The population counter is not touched because the id is already 0xffff. |  |  | `SERVER.gm_KillSpieler:20` |
| 9 | Alive | swap-identity |  | Handing over identity | This slot belongs to the heir. The dying head's record is moved in here with role 9. |  |  | `gm_ChangePlayerIdentityImpl:88` |
| 10 | Handing over identity | automatic |  | Dead, data kept | The old head, now in the heir's former slot, is killed with its data kept. | `alive = 0` | `gm_KillSpieler` | `gm_ChangePlayerIdentityImpl:151` |
| 11 | Alive | kill-all |  | Free | Opening a world removes everybody and resets the dynasty counters. | `alive = 0`<br>`count = 0` |  | `gm_KillAllSpieler:7` |
| 12 | Dead, data kept | kill-all |  | Free | Opening a world removes the dead as well. | `count = 0` |  | `gm_KillAllSpieler:7` |
| 13 | Free | kill-all |  | Free | Empty slots are rewritten as empty and the population counter is zeroed. | `count = 0` |  | `gm_KillAllSpieler:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | gm_AllocSpieler(...) | A person enters the world: at game setup, by birth, or as a hired or generated citizen. |
| `kill` | gm_KillSpieler(slot, mode) | A person dies or is deleted. |
| `kill-all` | gm_KillAllSpieler() | The whole population is wiped when a world is opened. |
| `swap-identity` | gm_ChangePlayerIdentityImpl(from, to) | A dynasty head is replaced by the heir, who takes over the head's slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0 = keep the data (dead, held), 1 = remove permanently, 2 = remove silently (used by gm_KillAllSpieler) | removeMode argument of gm_KillSpieler. |
| `family_overflow` | input | bool | 0 |  | A new human dynasty is needed but all 16 dynasty records are taken. |
| `alive` | output | int | 0 |  | Health byte at +8: 100 for a new character, 0 once dead. |
| `count` | output | int | 0 |  | This slot's share of gm_ActiveCharacterCount. |
| `ret` | output | int | 0 |  | Slot index returned by the allocator (shown as 1), or 0xffff on failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocSpieler` | C source | EXACT | SERVER `0x10018850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocClientSpieler` | native disassembly | RELOC | GOLDTL `0x0050a7e0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_KillSpieler` | C source | RELOC | GOLDTL `0x00506ab0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_KillSpieler` | C source | RELOC | SERVER `0x10017fb0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_KillAllSpieler` | C source | RELOC | GOLDTL `0x00506cd0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_ChangePlayerIdentityImpl` | C source | EXACT | SERVER `0x10018530` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Character home building link](gm-spieler-residence-link.md): Slot field +0x170 points at the building a character lives in. For citizens it is a house (prototype category 1) whose byte +0x65 counts residents. For a dynasty it is its best residence (category 2), kept by gm_AssignBuildingOwner.
- [Citizen creation by flags](sim-create-citizen.md): Creates a citizen for the simulation. Bit 0 of the flags asks for a child of two random existing citizens, otherwise a parentless person is generated. Bit 1 overrides occupation and worker role of the child. Bit 2, on the clients, also places the new figure in a building.
- [Citizen reserved for hiring flag](gm-spieler-reserved-flag.md): Bit 0x2000 of the slot flags at +0x1c8 marks a free citizen that has been picked as a candidate worker, so a second search does not offer the same person. The employ command clears it.
- [gm_AllocSpieler creation sequence](gm-alloc-spieler-sequence.md): Builds a new character in a slot. After the common fields, the path depends on the requested role: a preset citizen, a new dynasty head, a person generated from tables when no parent pair is known, or a child that inherits from mother and father.
- [gm_KillSpieler steps](gm-kill-spieler.md): What happens when a character dies or is deleted. The first part marks the death and cleans up what the person held. The removeMode argument then decides whether the record stays for the family tree or is erased together with every reference to it.
- [Heir takes over (gm_ChangePlayerIdentityImpl)](gm-change-player-identity.md): Swaps two characters so that the heir continues in the slot, id and role of the old dynasty head. The old head's data moves to the heir's former slot with the heir's id, gets role 9 and is killed with its data kept.

## Notes

- Role byte values seen in this file: 5, 6 and 7 are dynasty members that own a dynasty record (6 is the role the client treats as the local player for production settings, 7 is paired with it in ownership tests), 9 is the temporary role during the identity swap, 0xf is dead, 0x10, 0x15 and 0x16 are creation requests that are rewritten during allocation. Names for the remaining values are not visible here.
- gm_KillSpieler mode 1 differs from mode 2 only by a formatted log line that is never printed in the shipped code. Mode 0 keeps the record.
- The clients allocate through gm_AllocClientSpieler. Its GOLDTL bytes show the same slot search, reuse of role 0xf slots and counter handling (0x0050a7f5..0x0050a89c).
