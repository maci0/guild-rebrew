# Alchemist action dispatch (command 0x64)

Generated from [`data/commands/cm-sim-special-action-dispatch.json`](../../data/commands/cm-sim-special-action-dispatch.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x64 carries a four character action code at +0x10 and an entity id at +0x14. After the entity and its flag test pass, the code selects one of six alchemist operations on the entity's workplace data.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-sim-special-action-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemist action dispatch (command 0x64)](../../svg/commands/cm-sim-special-action-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Unknown entity, returns -1" as s1
    state "ahm_CheckFlag failed, returns -2" as s2
    state "'aSRc' ahm_SearchAndSet" as s3
    state "'aSmS' ahm_ClampFloatValue" as s4
    state "'FirE' ahm_FireEntityAndCleanup" as s5
    state "'aCsS' ahm_ApplyColorComponent" as s6
    state "'aadR' ahm_AllocateEntitySlot" as s7
    state "'asdR' ahm_SlotClearMatch" as s8
    state "Unknown action, returns -3" as s9
    [*] --> s0
    s0 --> s1: exec [!entity_ok]
    s0 --> s2: exec [!flag_ok]
    s0 --> s3: exec [action == 0x61535263]
    s3 --> s0: return
    s0 --> s4: exec [action == 0x61536d53]
    s4 --> s0: return
    s0 --> s5: exec [action == 0x46697245]
    s5 --> s0: return
    s0 --> s6: exec [action == 0x61437353]
    s6 --> s0: return
    s0 --> s7: exec [action == 0x61616452]
    s7 --> s0: return
    s0 --> s8: exec [action == 0x61736452]
    s8 --> s0: return
    s0 --> s9: exec
    s9 --> s0: return
    s1 --> s0: return
    s2 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No alchemist command is being handled. |  |
| Unknown entity, returns -1 | `-1` | normal | The character named in the command does not exist. The command fails with -1. |  |
| ahm_CheckFlag failed, returns -2 | `-2` | normal | The character is not an alchemist: ahm_CheckFlag needs mask 4 in his flags at +0x1cc, a workplace at +0x16c of building type class 0x1e and an alchemy record at +0x65 of that building. The command fails with -2. |  |
| 'aSRc' ahm_SearchAndSet | `0x61535263` | normal | Sets the research progress of one recipe the alchemist knows. ahm_SearchAndSet looks for the recipe among the six recipe entries of the laboratory and overwrites its value. |  |
| 'aSmS' ahm_ClampFloatValue | `0x61536d53` | normal | Raises or lowers the alchemist's skill. ahm_ClampFloatValue adds a signed amount to the skill factor of the laboratory and keeps it between 0.0 and 1.0. |  |
| 'FirE' ahm_FireEntityAndCleanup | `0x46697245` | normal | Dismisses the alchemist. ahm_FireEntityAndCleanup removes the known recipes, clears the laboratory record and deletes the character with gm_KillSpieler(.., 1). |  |
| 'aCsS' ahm_ApplyColorComponent | `0x61437353` | normal | Sets one of the four essence values of the laboratory. ahm_ApplyColorComponent takes the index 0 to 3 and writes the scaled value as a byte at +8 to +0xb of the laboratory record. |  |
| 'aadR' ahm_AllocateEntitySlot | `0x61616452` | normal | Teaches the alchemist a new recipe. ahm_AllocateEntitySlot writes it into the first free of the six recipe entries and adds the matching object to the building; it fails when all six are taken. |  |
| 'asdR' ahm_SlotClearMatch | `0x61736452` | normal | Removes one recipe from the laboratory. ahm_SlotClearMatch clears the matching recipe entry and takes the matching object out of the building. |  |
| Unknown action, returns -3 | `-3` | normal | The four character code is not one of the six known ones. The command fails with -3. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec | `!entity_ok` | Unknown entity, returns -1 | The target character is unknown. | `ret = -1` | `gm_LookupEntityRecordById` | `cm_ExSimSpecialAction:9` |
| 1 | Idle | exec | `!flag_ok` | ahm_CheckFlag failed, returns -2 | The target character fails the alchemist test. | `ret = -2` | `gm_LookupEntityRecordById` `ahm_CheckFlag` | `cm_ExSimSpecialAction:12` |
| 2 | Idle | exec | `action == 0x61535263` | 'aSRc' ahm_SearchAndSet | A recipe the alchemist knows gets a new research progress. Code 'aSRc' calls ahm_SearchAndSet. | `ret = 0` | `gm_LookupEntityRecordById` `ahm_CheckFlag` `ahm_SearchAndSet` | `cm_ExSimSpecialAction:17` |
| 3 | 'aSRc' ahm_SearchAndSet | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:19` |
| 4 | Idle | exec | `action == 0x61536d53` | 'aSmS' ahm_ClampFloatValue | The alchemist's skill goes up or down by a signed amount and stays between 0.0 and 1.0. Code 'aSmS' calls ahm_ClampFloatValue. | `ret = 0` | `gm_LookupEntityRecordById` `ahm_CheckFlag` `ahm_ClampFloatValue` | `cm_ExSimSpecialAction:20` |
| 5 | 'aSmS' ahm_ClampFloatValue | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:22` |
| 6 | Idle | exec | `action == 0x46697245` | 'FirE' ahm_FireEntityAndCleanup | The alchemist is dismissed: the recipes and the laboratory record are cleared and the character is deleted. Code 'FirE' calls ahm_FireEntityAndCleanup. | `ret = 0` | `gm_LookupEntityRecordById` `ahm_CheckFlag` `ahm_FireEntityAndCleanup` | `cm_ExSimSpecialAction:23` |
| 7 | 'FirE' ahm_FireEntityAndCleanup | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:25` |
| 8 | Idle | exec | `action == 0x61437353` | 'aCsS' ahm_ApplyColorComponent | One of the four essence values of the laboratory is set. Code 'aCsS' calls ahm_ApplyColorComponent. | `ret = 0` | `gm_LookupEntityRecordById` `ahm_CheckFlag` `ahm_ApplyColorComponent` | `cm_ExSimSpecialAction:26` |
| 9 | 'aCsS' ahm_ApplyColorComponent | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:28` |
| 10 | Idle | exec | `action == 0x61616452` | 'aadR' ahm_AllocateEntitySlot | The alchemist learns a new recipe, stored in the first free of six entries. Code 'aadR' calls ahm_AllocateEntitySlot. | `ret = 0` | `gm_LookupEntityRecordById` `ahm_CheckFlag` `ahm_AllocateEntitySlot` | `cm_ExSimSpecialAction:29` |
| 11 | 'aadR' ahm_AllocateEntitySlot | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:31` |
| 12 | Idle | exec | `action == 0x61736452` | 'asdR' ahm_SlotClearMatch | The laboratory loses one recipe. Code 'asdR' calls ahm_SlotClearMatch. | `ret = 0` | `gm_LookupEntityRecordById` `ahm_CheckFlag` `ahm_SlotClearMatch` | `cm_ExSimSpecialAction:32` |
| 13 | 'asdR' ahm_SlotClearMatch | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:34` |
| 14 | Idle | exec |  | Unknown action, returns -3 | The four character code names no known alchemist action, so nothing is done. | `ret = -3` |  | `cm_ExSimSpecialAction:36` |
| 15 | Unknown action, returns -3 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:36` |
| 16 | Unknown entity, returns -1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:9` |
| 17 | ahm_CheckFlag failed, returns -2 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExSimSpecialAction:12` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity_ok` | input | bool | 1 |  | gm_LookupEntityRecordById finds the id. |
| `flag_ok` | input | bool | 1 |  | ahm_CheckFlag(record) != 0. |
| `action` | input | int | 1632850531 |  | Dword at +0x10. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExSimSpecialAction` | C source | EXACT | SERVER `0x10010390` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Codes are shown as the characters of the 32 bit constant from high byte to low byte.
- All callees receive the packet tail at +0x10 and the pointer at +0x65 of the record's building (record + 0x16c). Three also get the building itself.
- Client slot 0x64 is ahm_DispatchCommand (GOLDTL 0x004cdb90), which lives in the game directory and has its own machine, alchemy-command-dispatch. command.c also holds a client build of cm_ExSimSpecialAction that adds a status 2 preset; no client has a row for it.
- The meanings were read from the function bodies in alchemistry_logic.c. The callee names are inherited labels and partly mislead: ahm_ApplyColorComponent sets an essence value and ahm_AllocateEntitySlot adds a recipe.
