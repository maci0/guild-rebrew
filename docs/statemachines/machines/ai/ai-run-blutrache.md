# Run: Blutrache (blood feud)

Generated from [`data/ai/ai-run-blutrache.json`](../../data/ai/ai-run-blutrache.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x44: the character calls a blood feud. It pays with action points and gets bit 8 of flags_1cc, then a relation change of minus (50 + 50 * skill duel score) is sent between the target person and each counted participant, and the group message is shown. Because of the inverted counting only the first participant (order 1 field +0xc) is affected when all lookups succeed; every failed later lookup adds a null entry to the list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-blutrache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Blutrache (blood feud)](../../svg/ai/ai-run-blutrache.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Blood feud declared" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [!args_ok || !target_ok || !first_ok]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Blood feud declared |  | normal | Action points paid, flag set, relations lowered, group message shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!args_ok \|\| !target_ok \|\| !first_ok` | Rejected | The feud has no valid target or participants. | `ret = 0`<br>returns `0` | `gm_LookupEntityRecordById` | `ai_RunBlutrache.c:23` |
| 1 | any state | run |  | Blood feud declared | The character declares the feud. The first participant's relation to the target drops by 50 plus up to 50 depending on the duel of skill 4; any extra counted entry is a null pointer whose first word is read at 0x4ab8cb. | `ret = 0x44`<br>`hit = 1 + failed_lookups`<br>returns `0x44` | `gm_LookupEntityRecordById` `gm_ModifyHealth` `cm_RequestChangeBits` `gm_CalcSkillDuelScore` `cm_RequestCopyEntityData` `he_ShowZigeunerGroupMessage` | `ai_RunBlutrache.c:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBlutrache() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `args_ok` | input | bool | 1 |  | Both order records and the actor are present. |
| `target_ok` | input | bool | 1 |  | The target person exists. |
| `first_ok` | input | bool | 1 |  | The first participant named in the order exists. |
| `failed_lookups` | input | int | 0 | 0..3 | How many of the three later participant lookups (order 1 field +8, order 2 fields +0xc and +8) found no entity. Each failure adds one entry to the participant count; a successful lookup is written into the next slot and overwritten by the following lookup without being counted. |
| `hit` | output | int | 0 |  | Number of relation changes sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBlutrache` | C source | RELOC | GOLDTL `0x004ab7d0` | [`ai_RunBlutrache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBlutrache.c) |

## Notes

- The participant counting is inverted (the count grows when a lookup returns no record, ai_RunBlutrache.c:34 to 48), and native GOLDTL 0x4ab83f to 0x4ab873 agrees. The loop then passes those null entries to gm_CalcSkillDuelScore and reads the slot word at address 0 (0x4ab8cb), so a failed later lookup would fault; when all lookups succeed only participant 0 is processed.
- Addresses: GOLD 0x004ab6b0, GOLDDE 0x004ab6b0, GOLDTL 0x004ab7d0 and GOLDDETL 0x00499b10.
