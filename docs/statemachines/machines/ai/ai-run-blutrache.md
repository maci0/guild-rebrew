# Run: Blutrache (blood feud)

Generated from [`data/ai/ai-run-blutrache.json`](../../data/ai/ai-run-blutrache.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x44: the character calls a blood feud against a family. It pays with action points, gets bit 8 of flags_1cc, and every listed member of the target family loses favor towards the target person according to a skill duel. The affected group is shown a message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-blutrache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Not yet reviewed by a second reader.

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
| 0 | any state | run | `!args_ok \|\| !target_ok \|\| !first_ok` | Rejected | The feud has no valid target or participants. | `ret = 0`<br>returns `0` |  | `ai_RunBlutrache.c:22` |
| 1 | any state | run |  | Blood feud declared | The character declares the feud; each participant's standing drops by 50 plus up to 50 depending on the duel of skill 4. | `ret = 0x44`<br>`hit = members`<br>returns `0x44` | `gm_ModifyHealth` `cm_RequestChangeBits` `gm_CalcSkillDuelScore` `cm_RequestCopyEntityData` `he_ShowZigeunerGroupMessage` | `ai_RunBlutrache.c:48` |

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
| `members` | input | int | 2 | 1..4 | Number of participants gathered (1..4). |
| `hit` | output | int | 0 |  | Number of relation changes sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBlutrache` | C source | RELOC | GOLDTL `0x004ab7d0` | [`ai_RunBlutrache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBlutrache.c) |

## Notes

- The participant counting in the C looks inverted (the count grows when a lookup returns no record, ai_RunBlutrache.c:35 to 47). The function is RELOC matched in the TL clients, so this is what the game does.
- No GOLD address in the source header; functions.tsv lists GOLD 0x004ab6b0.
