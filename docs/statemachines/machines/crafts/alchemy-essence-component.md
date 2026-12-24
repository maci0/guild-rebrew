# Alchemy essence setter

Generated from [`data/crafts/alchemy-essence-component.json`](../../data/crafts/alchemy-essence-component.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md) / [Alchemy command dispatcher](alchemy-command-dispatch.md)

ahm_ApplyColorComponent stores one of the four essence values of a laboratory. The command carries a component index 0 to 3 and a fraction; the byte written is the fraction times gm_CharacterStatScale.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alchemy-essence-component)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemy essence setter](../../svg/crafts/alchemy-essence-component.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "switch (component)" as s1
    state "Essence stored" as s2
    state "Unknown component" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: apply
    s1 --> s2: [component == 0]
    s1 --> s2: [component == 1]
    s1 --> s2: [component == 2]
    s1 --> s2: [component == 3]
    s1 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No essence command is being applied. |  |
| switch (component) |  | choice | The component index selects which of the four essence bytes is replaced. |  |
| Essence stored |  | normal | One essence byte of the laboratory was replaced. Essence 0 shortens research, essence 1 scales the recipe bonus and essence 2 limits the number of recipes and speeds research, and essence 3 caps what the Domizil skill dialog adds per purchase. All four add to the workshop output score. |  |
| Unknown component |  | normal | The index is not 0 to 3. Nothing is written and the command is reported as failed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | apply |  | switch (component) | An essence command reaches its handler. | `written = -1`<br>`ret = 0` |  | `ahm_ApplyColorComponent:4` |
| 1 | switch (component) | automatic | `component == 0` | Essence stored | Essence 0 is set. ahm_CalcResearchDuration uses it to shorten research by up to half. | `written = 8`<br>`ret = 1` |  | `ahm_ApplyColorComponent:7` |
| 2 | switch (component) | automatic | `component == 1` | Essence stored | Essence 1 is set. ahm_CalcRecipeProductivityBonus multiplies it with the recipe progress. | `written = 9`<br>`ret = 1` |  | `ahm_ApplyColorComponent:11` |
| 3 | switch (component) | automatic | `component == 2` | Essence stored | Essence 2 is set. It decides how many of the six recipe slots may be used. | `written = 10`<br>`ret = 1` |  | `ahm_ApplyColorComponent:15` |
| 4 | switch (component) | automatic | `component == 3` | Essence stored | Essence 3 is set. d2_RunDomizilSkillDialog multiplies it into the value bought (paid share times essence 3 times 0.75), and ahm_CalcWorkshopOutputScore adds its square. | `written = 11`<br>`ret = 1` |  | `ahm_ApplyColorComponent:19` |
| 5 | switch (component) | automatic |  | Unknown component | An index outside 0 to 3 is ignored. | `ret = 0` |  | `ahm_ApplyColorComponent:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `apply` | ahm_ApplyColorComponent(cmd, record) | The dispatcher hands over an ahm_APPLY_COLOR_COMPONENT command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `component` | input | int | 0 | 0..4 | Which of the four essences of the laboratory is set (0 to 3, command field +8). |
| `written` | output | int | -1 | 8 = essence 0, 9 = essence 1, 10 = essence 2, 11 = essence 3 | Record offset of the byte written, -1 for none. |
| `ret` | output | bool | 0 |  | Whether the laboratory was changed: 1 an essence value was stored, 0 nothing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_ApplyColorComponent` | C source | RELOC | GOLDTL `0x004ee790` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_RequestApplyColorComponent` | C source | RELOC | GOLDTL `0x004ee6d0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |

## Notes

- ahm_RequestApplyColorComponent returns -1 without sending when ahm_CheckFlag fails for the object; otherwise it clamps the fraction to 0.0..1.0 and sends the command.
- Readers divide the byte by 252 (ahm_GetEssenceValue at 0x004ec8a0, 1/252 = 0.003968254).
- The code calls these values colour components; the load and score code calls them essences.
