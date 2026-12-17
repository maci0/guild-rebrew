# Alchemy command dispatcher

Generated from [`data/crafts/alchemy-command-dispatch.json`](../../data/crafts/alchemy-command-dispatch.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md)

ahm_DispatchCommand executes one alchemy command on the laboratory of the named alchemist. The tag at cfg+0x10 is a four character code that selects one of six handlers. The reply record starts as failed (2) and becomes done (1) when the handler reports a change.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alchemy-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 13 | 17 | `*(unsigned int*)(cfg + 0x10)` |

Reviewed: a second reader compared every transition with the code.

![Alchemy command dispatcher](../../svg/crafts/alchemy-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Find alchemist" as s1
    state "switch (tag)" as s2
    state "-1 Character not found" as s3
    state "-2 Not an alchemist" as s4
    state "-3 Unknown tag" as s5
    state "0 Handled" as s6
    state "ahm_SET_MATCHING_SLOT_VALUE" as s7
    state "ahm_APPLY_COLOR_COMPONENT" as s8
    state "ahm_FIRE" as s9
    state "ahm_ACCUMULATE_CLAMPED_VALUE" as s10
    state "ahm_SLOT_CLEAR_MATCH" as s11
    state "ahm_ALLOCATE_ENTITY_SLOT" as s12
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: command
    s1 --> s3: [!entity]
    s1 --> s4: [!is_alchemist]
    s1 --> s2
    s2 --> s7: [tag == 1]
    s7 --> s6
    s2 --> s8: [tag == 2]
    s8 --> s6
    s2 --> s9: [tag == 3]
    s9 --> s6
    s2 --> s10: [tag == 4]
    s10 --> s6
    s2 --> s11: [tag == 5]
    s11 --> s6
    s2 --> s12: [tag == 6]
    s12 --> s6
    s2 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No alchemy command is being executed. |  |
| Find alchemist |  | choice | The reply is preset to 'failed' (2). The command names a character, who must exist and be an alchemist in a staffed laboratory. |  |
| switch (tag) |  | choice | The four character tag at cfg+0x10 selects the handler. |  |
| -1 Character not found | `-1` | normal | The character id in the command matches nobody. The command is dropped. |  |
| -2 Not an alchemist | `-2` | normal | The character exists but is not an alchemist with a laboratory record. The command is dropped. |  |
| -3 Unknown tag | `-3` | normal | The tag is none of the six alchemy commands. The command is dropped. |  |
| 0 Handled | `0` | normal | A handler ran. The reply byte is 1 when the handler reported a change and stays 2 otherwise. |  |
| ahm_SET_MATCHING_SLOT_VALUE | `0x61535263` | normal | Sets the research progress of one known recipe to a given fraction. Handler: ahm_SetMatchingSlotValue. |  |
| ahm_APPLY_COLOR_COMPONENT | `0x61437353` | normal | Sets one of the four essence values of the laboratory. Handler: ahm_ApplyColorComponent. |  |
| ahm_FIRE | `0x46697245` | normal | Dismisses the alchemist and empties the laboratory record. Handler: ahm_HandleFireCommand. |  |
| ahm_ACCUMULATE_CLAMPED_VALUE | `0x61536d53` | normal | Adds a signed amount to the alchemist's skill factor and keeps it between 0.0 and 1.0. Handler: ahm_AccumulateClampedValue. |  |
| ahm_SLOT_CLEAR_MATCH | `0x61736452` | normal | Removes one recipe from the laboratory. Handler: ahm_SlotClearMatch. |  |
| ahm_ALLOCATE_ENTITY_SLOT | `0x61616452` | normal | Adds a new recipe to the first free recipe slot. Handler: ahm_AllocateEntitySlot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | command |  | Find alchemist | An alchemy command arrives from the command queue (sent by cm_RequestAhmCommand). | `status = 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:20` |
| 1 | Find alchemist | automatic | `!entity` | -1 Character not found | No character has the id given in the command. | `ret = -1` |  | `ahm_DispatchCommand.c:26` |
| 2 | Find alchemist | automatic | `!is_alchemist` | -2 Not an alchemist | The command is refused because there is no alchemy laboratory to act on. ahm_CheckFlag is false: the character is no alchemist or the laboratory has no record. | `ret = -2` |  | `ahm_DispatchCommand.c:29` |
| 3 | Find alchemist | automatic |  | switch (tag) | The alchemist is valid. The command is routed by its tag. |  |  | `ahm_DispatchCommand.c:32` |
| 4 | switch (tag) | automatic | `tag == 1` | ahm_SET_MATCHING_SLOT_VALUE | The tag reads ahm_SET_MATCHING_SLOT_VALUE (0x61535263). |  | `ahm_SetMatchingSlotValue` | `ahm_DispatchCommand.c:33` |
| 5 | ahm_SET_MATCHING_SLOT_VALUE | automatic |  | 0 Handled | The handler returned. A nonzero result is reported to the sender as success (reply byte 1). | `status = handler_ok ? 1 : 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:56` |
| 6 | switch (tag) | automatic | `tag == 2` | ahm_APPLY_COLOR_COMPONENT | The tag reads ahm_APPLY_COLOR_COMPONENT (0x61437353). |  | `ahm_ApplyColorComponent` | `ahm_DispatchCommand.c:36` |
| 7 | ahm_APPLY_COLOR_COMPONENT | automatic |  | 0 Handled | The handler returned. A nonzero result is reported to the sender as success (reply byte 1). | `status = handler_ok ? 1 : 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:56` |
| 8 | switch (tag) | automatic | `tag == 3` | ahm_FIRE | The tag reads ahm_FIRE (0x46697245). |  | `ahm_HandleFireCommand` | `ahm_DispatchCommand.c:39` |
| 9 | ahm_FIRE | automatic |  | 0 Handled | The handler returned. A nonzero result is reported to the sender as success (reply byte 1). | `status = handler_ok ? 1 : 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:56` |
| 10 | switch (tag) | automatic | `tag == 4` | ahm_ACCUMULATE_CLAMPED_VALUE | The tag reads ahm_ACCUMULATE_CLAMPED_VALUE (0x61536d53). |  | `ahm_AccumulateClampedValue` | `ahm_DispatchCommand.c:42` |
| 11 | ahm_ACCUMULATE_CLAMPED_VALUE | automatic |  | 0 Handled | The handler returned. A nonzero result is reported to the sender as success (reply byte 1). | `status = handler_ok ? 1 : 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:56` |
| 12 | switch (tag) | automatic | `tag == 5` | ahm_SLOT_CLEAR_MATCH | The tag reads ahm_SLOT_CLEAR_MATCH (0x61736452). |  | `ahm_SlotClearMatch` | `ahm_DispatchCommand.c:45` |
| 13 | ahm_SLOT_CLEAR_MATCH | automatic |  | 0 Handled | The handler returned. A nonzero result is reported to the sender as success (reply byte 1). | `status = handler_ok ? 1 : 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:56` |
| 14 | switch (tag) | automatic | `tag == 6` | ahm_ALLOCATE_ENTITY_SLOT | The tag reads ahm_ALLOCATE_ENTITY_SLOT (0x61616452). |  | `ahm_AllocateEntitySlot` | `ahm_DispatchCommand.c:48` |
| 15 | ahm_ALLOCATE_ENTITY_SLOT | automatic |  | 0 Handled | The handler returned. A nonzero result is reported to the sender as success (reply byte 1). | `status = handler_ok ? 1 : 2`<br>`ret = 0` |  | `ahm_DispatchCommand.c:56` |
| 16 | switch (tag) | automatic |  | -3 Unknown tag | The four character tag is none of the six alchemy commands, so nothing is done. | `ret = -3` |  | `ahm_DispatchCommand.c:52` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `command` | ahm_DispatchCommand(cfg, out) | An alchemy command from the queue is executed for one laboratory. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity` | input | bool | 1 |  | gm_LookupEntityRecordById found the character. |
| `is_alchemist` | input | bool | 1 |  | ahm_CheckFlag: mask 4 in the character flags at +0x1cc, home building category 0x1e, laboratory record present. |
| `tag` | input | int | 1 | 0 = other, 1 = ahm_SET_MATCHING_SLOT_VALUE 0x61535263, 2 = ahm_APPLY_COLOR_COMPONENT 0x61437353, 3 = ahm_FIRE 0x46697245, 4 = ahm_ACCUMULATE_CLAMPED_VALUE 0x61536d53, 5 = ahm_SLOT_CLEAR_MATCH 0x61736452, 6 = ahm_ALLOCATE_ENTITY_SLOT 0x61616452 | Command tag, numbered here in switch order. |
| `handler_ok` | input | bool | 1 |  | The chosen handler changed something (returned nonzero). |
| `status` | output | int | 0 | 1 = done, 2 = failed | Reply to the sender: whether the alchemy command was carried out. |
| `ret` | output | int | 0 |  | Result for the command queue: 0 handled, -1 to -3 the different reasons for refusing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_DispatchCommand` | C source | RELOC | GOLDTL `0x004cdb90` | [`ahm_DispatchCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_DispatchCommand.c) |
| `ahm_SetMatchingSlotValue` | C source | EXACT | GOLDTL `0x004eeb10` | [`ahm_SetMatchingSlotValue.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_SetMatchingSlotValue.c) |
| `ahm_ApplyColorComponent` | C source | RELOC | GOLDTL `0x004ee790` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_HandleFireCommand` | C source | RELOC | GOLDTL `0x004eec60` | [`ahm_HandleFireCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_HandleFireCommand.c) |
| `ahm_AccumulateClampedValue` | C source | RELOC | GOLDTL `0x004eebb0` | [`ahm_AccumulateClampedValue.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_AccumulateClampedValue.c) |
| `ahm_SlotClearMatch` | C source | RELOC | GOLDTL `0x004ee9c0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_AllocateEntitySlot` | C source | RELOC | GOLDTL `0x004ee8c0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `AHM_COMMAND_TAG` | C source | UNKNOWN |  | [`alchemy_command_tags.h`](../../../../src/Develop/DieGildeAddOn/game/alchemy_command_tags.h) |

## Sub-machines

- [Alchemy essence setter](alchemy-essence-component.md): ahm_ApplyColorComponent stores one of the four essence values of a laboratory. The command carries a component index 0 to 3 and a fraction; the byte written is the fraction times gm_CharacterStatScale.

## Notes

- The tag names are inferred (alchemy_command_tags.h). Read as text the values are 'cRSa', 'SsCa', 'EriF', 'SmSa', 'Rdsa', 'Rdaa'.
- Request side: ahm_RequestSetMatchingSlotValue, ahm_RequestApplyColorComponent, ahm_SendFireCommand, ahm_SendSetFloatValue, ahm_RequestSlotClearMatch and ahm_UnlockSlotRecipe build the command and pass it to cm_RequestAhmCommand. Each returns -1 without sending when ahm_CheckFlag fails, and the recipe requests also when the recipe is unknown or no slot is free.
- The SERVER build has the fire handler as ahm_FireEntityAndCleanup and the set value handler as ahm_SearchAndSet in alchemistry_logic.c.
