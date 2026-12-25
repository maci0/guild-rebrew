# gm_AllocSpieler creation sequence

Generated from [`data/game-core/gm-alloc-spieler-sequence.json`](../../data/game-core/gm-alloc-spieler-sequence.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md)

Builds a new character in a slot. After the common fields, the path depends on the requested role: a preset citizen, a new dynasty head, a person generated from tables when no parent pair is known, or a child that inherits from mother and father.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-spieler-sequence)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![gm_AllocSpieler creation sequence](../../svg/game-core/gm-alloc-spieler-sequence.svg)

```mermaid
stateDiagram-v2
    state "Find a slot" as s0
    state "Common fields" as s1
    state "Choose creation path" as s2
    state "Preset citizen" as s3
    state "Dynasty head" as s4
    state "Home, gender and parents" as s5
    state "Generate from tables" as s6
    state "Assign family" as s7
    state "Inherit from parents" as s8
    state "Aging and finish" as s9
    state "Slot index returned" as s10
    state "0xffff returned" as s11
    [*] --> s0
    s0 --> s11: step [!has_free && !has_dead]
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: [type == 0x10 && preset_ok]
    s2 --> s4: [type == 0x15 || type == 0x16]
    s2 --> s5: [type == 0x10]
    s2 --> s5
    s3 --> s10: step
    s4 --> s10: step
    s5 --> s6: step [!parents_found]
    s5 --> s8: step
    s6 --> s7: step
    s7 --> s11: [(type == 5 || type == 6 || type == 7) && human_…]
    s7 --> s9: [type == 5 || type == 6 || type == 7]
    s7 --> s9: [type ≥ 0xa]
    s7 --> s9
    s8 --> s9: step
    s9 --> s10: step
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Find a slot |  | initial | The game looks for an empty slot, and failing that for a dead person's slot to recycle. |  |
| Common fields |  | normal | The slot is cleared and gets its id, full health (100), age, occupation and worker role. Roles 3, 0x10 and 0x13 are marked with rank 2 and a flag at +0x1e8. |  |
| Choose creation path |  | choice | The requested role decides how the person is generated. |  |
| Preset citizen | `0x10` | normal | Role 0x10 asks for one of the prepared characters with fixed name, traits and looks. The role becomes 3. |  |
| Dynasty head | `0x15` | normal | Roles 0x15 and 0x16 create the head of a new dynasty through InitNewDynastyEntity (amt_InitRulerEntity on the clients). |  |
| Home, gender and parents |  | normal | A building passed in becomes the home (house category 1) or workplace. Gender is given, random, or forced by the worker role or occupation. Then mother and father are looked up. |  |
| Generate from tables |  | normal | Without a parent pair the 14 abilities are rolled inside the occupation's ranges, the five talents come from the occupation or worker profile, sympathy towards everyone is random and the look class depends on occupation group and chance. |  |
| Assign family |  | choice | The new person gets a family number: a dynasty record for roles 5 to 7, a running number for common people, none for roles from 0xa up. | [Family number counters](gm-family-id-counters.md) |
| Inherit from parents |  | normal | A child takes religion, piety and look class from the dynasty parent (or the higher ranked one), blends the 14 abilities of both, halves and mixes the talents, joins the father's dynasty if he has one, and starts with high sympathy towards both parents. |  |
| Aging and finish |  | normal | A person created older than the adult age loses health reserve for each year above it. Alchemy state is reset and roles 2, 3, 4 and 0x13 get one talent boosted by 42. |  |
| Slot index returned |  | final | The person exists and the caller receives the slot index. |  |
| 0xffff returned |  | final | The caller is told that no person was created. The servers log the reason. After a dynasty overflow the claimed slot is not released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Find a slot | step | `!has_free && !has_dead` | 0xffff returned | All 768 slots hold living people. The log says 'gm_AllocSpieler: array overflow...'. | `ret = 0xffff` |  | `gm_AllocSpieler:53` |
| 1 | Find a slot | step |  | Common fields | A slot is claimed. A recycled dead slot first lowers the population counter. |  |  | `gm_AllocSpieler:62` |
| 2 | Common fields | step |  | Choose creation path | The blank person has an id and the requested role. | `role = type` |  | `gm_AllocSpieler:91` |
| 3 | Choose creation path | automatic | `type == 0x10 && preset_ok` | Preset citizen | A prepared character is available and is copied into the slot. | `role = 3` | `ahm_InitRandomEntity` | `gm_AllocSpieler:146` |
| 4 | Choose creation path | automatic | `type == 0x15 \|\| type == 0x16` | Dynasty head | A dynasty head is requested. |  |  | `gm_AllocSpieler:208` |
| 5 | Choose creation path | automatic | `type == 0x10` | Home, gender and parents | No prepared character is left, so the citizen is generated like anyone else, with role 3. | `role = 3` |  | `gm_AllocSpieler:148` |
| 6 | Choose creation path | automatic |  | Home, gender and parents | An ordinary person is generated. |  |  | `gm_AllocSpieler:217` |
| 7 | Preset citizen | step |  | Slot index returned | The preset citizen gets a running family number. If older than the adult age (12) its health reserve is reduced per year as in the tail, then the slot index returns without the rest of the common tail. | `fam = next_family`<br>`next_family++`<br>`ret = 1` |  | `gm_AllocSpieler:204` |
| 8 | Dynasty head | step |  | Slot index returned | The dynasty setup fills the rest of the record. | `ret = 1` | `InitNewDynastyEntity` | `gm_AllocSpieler:209` |
| 9 | Home, gender and parents | step | `!parents_found` | Generate from tables | Mother or father is unknown, so the person is rolled from the tables. |  | `gm_LookupEntityRecordById` `gm_EntityClassCheck` `gm_IsInRange` | `gm_AllocSpieler:257` |
| 10 | Home, gender and parents | step |  | Inherit from parents | Both parents exist, so this is a birth. |  | `gm_LookupEntityRecordById` | `gm_AllocSpieler:426` |
| 11 | Generate from tables | step |  | Assign family | Traits are rolled. If only the father is known the child is still entered in his list of children. |  | `gm_MapEntityStatRange` `gm_RandomStatModifier` `gm_RandomFloat01` | `gm_AllocSpieler:359` |
| 12 | Assign family | automatic | `(type == 5 \|\| type == 6 \|\| type == 7) && human_families >= 0x10` | 0xffff returned | A seventeenth dynasty is refused with the log 'gm_CurrentHumanFamilyCount overflow'. The function returns 0xffff, but the slot it claimed keeps its index, id and rolled traits, and gm_ActiveCharacterCount stays raised: a half-built person remains in the table. | `ret = 0xffff` |  | `gm_AllocSpieler:367` |
| 13 | Assign family | automatic | `type == 5 \|\| type == 6 \|\| type == 7` | Aging and finish | The person founds a dynasty and gets the next of the 16 dynasty records. Bit 0x8000 marks a dynasty family. | `fam = human_families \| 0x8000`<br>`human_families++` |  | `gm_AllocSpieler:376` |
| 14 | Assign family | automatic | `type >= 0xa` | Aging and finish | Roles from 0xa up belong to no family. | `fam = 0x7fff` |  | `gm_AllocSpieler:380` |
| 15 | Assign family | automatic |  | Aging and finish | A common person gets the next running family number. | `fam = next_family`<br>`next_family++` |  | `gm_AllocSpieler:384` |
| 16 | Inherit from parents | step |  | Aging and finish | The child is entered in each parent's five child entries at the first one that is empty (-1) or names a dead person (role 0xf). If none is, that parent does not list the child. |  | `gm_RandomFloat01` `gm_RandomQuadratic` `gm_LookupEntityRecordById` | `gm_AllocSpieler:510` |
| 17 | Aging and finish | step |  | Slot index returned | The finished person is logged with id and name and handed to the caller. | `ret = 1` | `ahm_ResetEntityState` `gm_RandomMod` | `gm_AllocSpieler:607` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 0 | 0..22 | Requested role byte. |
| `has_free` | input | bool | 1 |  | A slot with id 0xffff exists. |
| `has_dead` | input | bool | 0 |  | A slot with role 0xf exists. |
| `preset_ok` | input | bool | 1 |  | A preset character record is available (ahm_InitRandomEntity on the servers). |
| `parents_found` | input | bool | 0 |  | Both the mother id and the father id resolve to slots. |
| `human_families` | internal | int | 0 | 0..16 | gm_CurrentHumanFamilyCount. |
| `next_family` | internal | int | 0 |  | gm_NextNonHumanFamilyId. |
| `role` | output | int | 0 |  | Role byte stored in the slot. |
| `fam` | output | int | 0 |  | Family word at +0x50. |
| `ret` | output | int | 0 |  | 1 for a slot index, 0xffff for failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocSpieler` | C source | EXACT | SERVER `0x10018850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocClientSpieler` | native disassembly | RELOC | GOLDTL `0x0050a7e0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Family number counters](gm-family-id-counters.md): Two counters hand out family numbers. gm_CurrentHumanFamilyCount numbers the dynasties that own one of the 16 dynasty records (0xac bytes each, reached through gm_GetEntityTableEntry). gm_NextNonHumanFamilyId numbers all other families. gm_KillAllSpieler resets both.

## Notes

- The model's parents_found input stands for 'mother != 0 && father != 0' at gm_AllocSpieler:257.
- gm_AllocSpieler exists only in the servers. The client twin is gm_AllocClientSpieler (GOLDTL 0x0050a7e0, 3872 bytes). Verified from its bytes: the two slot searches (0x0050a7f5, 0x0050a820), the population counter at 0x00773d70, the role 0x10 path through gm_PickUnusedPresetCharacter (0x0050a99f), the role 0x15/0x16 path ending in amt_InitRulerEntity (0x0050b6e9), both parent lookups (0x0050ac9d, 0x0050acb0), the family counters 0x00773d68 and 0x00773d6c with the limit 0x10 (0x0050b4a6), ahm_ResetEntityState (0x0050b674) and the final log string.
- The client range 0x0050acb0 to 0x0050b650 was compared with the server body (SERVER 0x10018850, EXACT) by the order of calls, pushed constants and float constants read from both binaries. The ability, talent and health arithmetic is the same; the client only repeats the final * 0.5 in one branch (0x0050aebd) where the server jumps to a shared multiply (0x10018f5e). Client-only steps, not modelled: the head icon calls (gm_FindHeadIconIndex at 0x0050aa69, ch_AssignHeadIcon at 0x0050b65b), gm_GetEntityTableEntry in the dynasty branch (0x0050b4c2, where the server logs instead), and the name roll: the client copies a random surname (gm_RandomMod(0x95), table 0x014a62d8) to +0x40 and a first name to +0x30, from gm_RandomMod(0xbf) at 0x014a5dbc for gender 0 or gm_RandomMod(0x70) at 0x014a60d0 otherwise, 15 bytes each (0x0050b562 to 0x0050b5ef). The server rolls gm_RandomMod(0x10) twice at that point and discards both (0x10019541, 0x10019572).
- Client-only step not in the server: on the no-parent path, roles 5 and 7 (not 6) get field +0x54 set to the first value of 0x59a..0x5a1 that no slot uses at +0x54; when all eight are taken +0x54 stays 0 (GOLDTL 0x0050b4df..0x0050b507, loop end 0x0050b5c5).
- SERVERDE increments the population counter one statement earlier (gm_AllocSpieler:89) and clamps with a negated compare. The behavior is the same.
