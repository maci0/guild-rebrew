# Family number counters

Generated from [`data/game-core/gm-family-id-counters.json`](../../data/game-core/gm-family-id-counters.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md) / [gm_AllocSpieler creation sequence](gm-alloc-spieler-sequence.md)

Two counters hand out family numbers. gm_CurrentHumanFamilyCount numbers the dynasties that own one of the 16 dynasty records (0xac bytes each, reached through gm_GetEntityTableEntry). gm_NextNonHumanFamilyId numbers all other families. gm_KillAllSpieler resets both.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-family-id-counters)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 10 | `gm_CurrentHumanFamilyCount, gm_NextNonHumanFamilyId` |

Reviewed: a second reader compared every transition with the code.

![Family number counters](../../svg/game-core/gm-family-id-counters.svg)

```mermaid
stateDiagram-v2
    state "Dynasty records left" as s0
    state "All 16 dynasties taken" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: assign [kind == 0 && human == 0xf]
    s0 --> s0: assign [kind == 0]
    s0 --> s0: assign [kind == 1]
    s0 --> s0: assign
    s1 --> s1: assign [kind == 0]
    s1 --> s1: assign [kind == 1]
    s1 --> s1: assign
    any_state --> s0: reset
    any_state --> s1: load [loaded_human ≥ 0x10]
    any_state --> s0: load
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dynasty records left |  | initial | Fewer than 16 dynasties exist, so a new one can be founded. |  |
| All 16 dynasties taken | `0x10` | normal | Every dynasty record is in use. Further dynasty founders are refused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dynasty records left | assign | `kind == 0 && human == 0xf` | All 16 dynasties taken | The sixteenth and last dynasty is founded. | `fam = human \| 0x8000`<br>`human++` |  | `gm_AllocSpieler:371` |
| 1 | Dynasty records left | assign | `kind == 0` | Dynasty records left | A dynasty is founded. Its low four bits select its dynasty record. | `fam = human \| 0x8000`<br>`human++` |  | `gm_AllocSpieler:371` |
| 2 | Dynasty records left | assign | `kind == 1` | Dynasty records left | A common family gets the next running number. | `fam = other`<br>`other++` |  | `gm_AllocSpieler:379` |
| 3 | Dynasty records left | assign |  | Dynasty records left | The person belongs to no family. | `fam = 0x7fff` |  | `gm_AllocSpieler:375` |
| 4 | All 16 dynasties taken | assign | `kind == 0` | All 16 dynasties taken | The founder is refused and gm_AllocSpieler returns 0xffff. | `fam = 0xffff` |  | `gm_AllocSpieler:362` |
| 5 | All 16 dynasties taken | assign | `kind == 1` | All 16 dynasties taken | Common families are not limited. | `fam = other`<br>`other++` |  | `gm_AllocSpieler:379` |
| 6 | All 16 dynasties taken | assign |  | All 16 dynasties taken | The person belongs to no family. | `fam = 0x7fff` |  | `gm_AllocSpieler:375` |
| 7 | any state | reset |  | Dynasty records left | Both counters restart at 0 and the 16 dynasty records are blanked. | `human = 0`<br>`other = 0` |  | `gm_KillAllSpieler:18` |
| 8 | any state | load | `loaded_human >= 0x10` | All 16 dynasties taken | A loaded game already has all 16 dynasties. | `human = loaded_human` |  | `srv_RecvGame:47` |
| 9 | any state | load |  | Dynasty records left | A loaded game continues numbering where the saved game stopped. The common counter is restored too; the model keeps its value. | `human = loaded_human` |  | `srv_RecvGame:46-47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `assign` | new parentless person | gm_AllocSpieler needs a family number for a person created without a parent pair. |
| `reset` | gm_KillAllSpieler() | The world is opened and all families are forgotten. |
| `load` | game state received | srv_RecvGame or ls_WaitAndLoadNetSave reads both counters from a saved or transmitted game. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 | 0 = role 5, 6 or 7 (dynasty), 1 = role below 0xa (common family), 2 = role 0xa or above (no family) | Which rule applies to the new person. |
| `human` | internal | int | 0 | 0..16 | gm_CurrentHumanFamilyCount. |
| `other` | internal | int | 0 |  | gm_NextNonHumanFamilyId. |
| `loaded_human` | input | int | 0 |  | gm_CurrentHumanFamilyCount as stored in a received or loaded game. |
| `fam` | output | int | 0 |  | Family word written to the slot. 0xffff marks a refusal in the model only: the slot's word is then left at 0 and gm_AllocSpieler returns 0xffff. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocSpieler` | C source | EXACT | SERVER `0x10018850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_KillAllSpieler` | C source | RELOC | GOLDTL `0x00506cd0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_GetEntityTableEntry` | C source | RELOC | GOLDTL `0x00509570` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `srv_RecvGame` | C source | EXACT | SERVER `0x10014260` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- Preset citizens (role 0x10) also draw from the common counter (gm_AllocSpieler:162). Children take the family word of a parent and do not touch the counters (gm_AllocSpieler:537).
