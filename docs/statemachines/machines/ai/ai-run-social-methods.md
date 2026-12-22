# Run: social attacks and office powers (thin wrappers)

Generated from [`data/ai/ai-run-social-methods.json`](../../data/ai/ai-run-social-methods.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Six run routines that only forward to an executor and translate its yes or no into their method id: Drohen (threaten, 0x28), Pamphlete (0x29), Anschwaerzen (denounce, 0x2a), Beleidigen (insult, 0x2b), Erpressen (blackmail, 0x2c) and Use Amt (office power, 0x27). Pamphlete and Anschwaerzen also set a cooldown bit on the character.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-social-methods)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Run: social attacks and office powers (thin wrappers)](../../svg/ai/ai-run-social-methods.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Deed done" as s1
    state "Refused" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run-drohen [exec_ok]
    any_state --> s2: run-drohen
    any_state --> s1: run-pamphlete [exec_ok]
    any_state --> s2: run-pamphlete
    any_state --> s1: run-anschwaerzen [exec_ok]
    any_state --> s2: run-anschwaerzen
    any_state --> s1: run-beleidigen [exec_ok]
    any_state --> s2: run-beleidigen
    any_state --> s1: run-erpressen [exec_ok]
    any_state --> s2: run-erpressen
    any_state --> s1: run-use-amt [exec_ok]
    any_state --> s2: run-use-amt
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Deed done |  | normal | The executor accepted the request; the target will feel the effect. | [Social deed cooldown bits (+0x1e8)](ai-social-cooldown-flags.md) |
| Refused |  | normal | The executor returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run-drohen | `exec_ok` | Deed done | The character threatens (Drohen) the chosen person. | `ret = 0x28`<br>returns `0x28` | `aip_ExecDrohen` | `ai_RunDrohen.c:9` |
| 1 | any state | run-drohen |  | Refused | The game refused the deed (wrong order, missing right, target protected); nothing happens. | `ret = 0`<br>returns `0` | `aip_ExecDrohen` | `ai_RunDrohen.c:9` |
| 2 | any state | run-pamphlete | `exec_ok` | Deed done | The character has pamphlets (Pamphlete) printed against the chosen person. It is then marked with bit 0x100 at +0x1e8 so that it does not repeat the deed at once. | `ret = 0x29`<br>`flags_1e8 \|= 0x100`<br>returns `0x29` | `aip_ExecPamphlet` `cm_RequestChangeBits` | `ai_RunPamphlete.c:12` |
| 3 | any state | run-pamphlete |  | Refused | The game refused the deed (wrong order, missing right, target protected); nothing happens. | `ret = 0`<br>returns `0` | `aip_ExecPamphlet` | `ai_RunPamphlete.c:12` |
| 4 | any state | run-anschwaerzen | `exec_ok` | Deed done | The character denounces (Anschwaerzen) the chosen person to the authorities. It is then marked with bit 0x200 at +0x1e8 so that it does not repeat the deed at once. | `ret = 0x2a`<br>`flags_1e8 \|= 0x200`<br>returns `0x2a` | `aip_ExecAnschwaerzen` `cm_RequestChangeBits` | `ai_RunAnschwaerzen.c:10` |
| 5 | any state | run-anschwaerzen |  | Refused | The game refused the deed (wrong order, missing right, target protected); nothing happens. | `ret = 0`<br>returns `0` | `aip_ExecAnschwaerzen` | `ai_RunAnschwaerzen.c:10` |
| 6 | any state | run-beleidigen | `exec_ok` | Deed done | The character insults (Beleidigen) the chosen person in public, using privilege 8. | `ret = 0x2b`<br>returns `0x2b` | `ai_DispatchPrivilege` | `ai_RunBeleidigen.c:9` |
| 7 | any state | run-beleidigen |  | Refused | The game refused the deed (wrong order, missing right, target protected); nothing happens. | `ret = 0`<br>returns `0` | `ai_DispatchPrivilege` | `ai_RunBeleidigen.c:9` |
| 8 | any state | run-erpressen | `exec_ok` | Deed done | The character blackmails (Erpressen) the chosen person, using privilege 4. | `ret = 0x2c`<br>returns `0x2c` | `ai_DispatchPrivilege` | `ai_RunErpressen.c:9` |
| 9 | any state | run-erpressen |  | Refused | The game refused the deed (wrong order, missing right, target protected); nothing happens. | `ret = 0`<br>returns `0` | `ai_DispatchPrivilege` | `ai_RunErpressen.c:9` |
| 10 | any state | run-use-amt | `exec_ok` | Deed done | The office holder uses a power of its office (Amt). | `ret = 0x27`<br>returns `0x27` | `ai_ExecuteAmtAction` | `ai_RunUseAmt.c:9` |
| 11 | any state | run-use-amt |  | Refused | The game refused the deed (wrong order, missing right, target protected); nothing happens. | `ret = 0`<br>returns `0` | `ai_ExecuteAmtAction` | `ai_RunUseAmt.c:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run-drohen` | ai_RunDrohen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-pamphlete` | ai_RunPamphlete() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-anschwaerzen` | ai_RunAnschwaerzen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-beleidigen` | ai_RunBeleidigen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-erpressen` | ai_RunErpressen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-use-amt` | ai_RunUseAmt() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `exec_ok` | input | bool | 1 |  | The executor (aip_Exec..., ai_DispatchPrivilege or ai_ExecuteAmtAction) returned nonzero. |
| `flags_1e8` | output | int | 0 |  | Cooldown bits set on the character at +0x1e8 by these routines. |
| `ret` | output | int | 0 |  | Executed method id or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunDrohen` | C source | RELOC | GOLDTL `0x0049ca60` | [`ai_RunDrohen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunDrohen.c) |
| `ai_RunPamphlete` | C source | RELOC | GOLDTL `0x0049ccb0` | [`ai_RunPamphlete.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunPamphlete.c) |
| `ai_RunAnschwaerzen` | C source | RELOC | GOLDTL `0x0049ce90` | [`ai_RunAnschwaerzen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunAnschwaerzen.c) |
| `ai_RunBeleidigen` | C source | RELOC | GOLDTL `0x0049d010` | [`ai_RunBeleidigen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBeleidigen.c) |
| `ai_RunErpressen` | C source | RELOC | GOLDTL `0x0049d160` | [`ai_RunErpressen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunErpressen.c) |
| `ai_RunUseAmt` | C source | RELOC | GOLDTL `0x0049c7e0` | [`ai_RunUseAmt.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUseAmt.c) |

## Sub-machines

- [Social deed cooldown bits (+0x1e8)](ai-social-cooldown-flags.md): Three bits of the word at entity +0x1e8 remember that the character recently printed pamphlets (0x100), denounced someone (0x200) or paid a bribe (0x400). The start routines of the same methods read them: a marked character goes on with pamphlets in one of four attempts, and with another denunciation or bribe in one of eight; the bribe test applies only to characters inside a building (+0x170).

## Notes

- Beleidigen and Erpressen go through ai-privilege-dispatch, Use Amt through ai-amt-action-dispatch.
- aip_ExecDrohen, aip_ExecPamphlet and aip_ExecAnschwaerzen are not covered by this machine.
