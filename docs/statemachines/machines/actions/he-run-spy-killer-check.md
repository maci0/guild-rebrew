# Assassin spy hunt check

Generated from [`data/actions/he-run-spy-killer-check.json`](../../data/actions/he-run-spy-killer-check.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Assassin action (kind 0x99)](action-assassin.md)

Helper of the assassin action state 7 (he_RunAssassinAction.c:275). Each call counts one attempt in f_c4 of the assassin action, up to 0x14. Within 1850 units of the spy the two skill sums are compared and a win cancels the Spionage action; farther away the assassin is redirected to the spy's current target building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-spy-killer-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 | `((HE_ACTION_RECORD*) action)->f_c4.u32` |

Reviewed: a second reader compared every transition with the code.

![Assassin spy hunt check](../../svg/actions/he-run-spy-killer-check.svg)

```mermaid
stateDiagram-v2
    state "Hunting" as s0
    state "Spy caught" as s1
    state "Attempts used up" as s2
    [*] --> s0
    s0 --> s0: check [!spy_action]
    s0 --> s2: check [attempts ≥ 20]
    s0 --> s0: check [!spy_visible]
    s0 --> s1: check [near && assassin_wins]
    s0 --> s0: check [near]
    s0 --> s0: check
    s1 --> [*]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Hunting |  | initial | attempts < 0x14. |  |
| Spy caught |  | final | The assassin has caught the spy and the spying is over. cm_SendSetHE(-1) was sent for the Spionage (spying) action and the two houses got messages 0x4028 and 0x4029. |  |
| Attempts used up |  | final | attempts == 0x14. Every further call returns -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Hunting | check | `!spy_action` | Hunting | No spy is working against the hunted house, so the assassin has nobody to chase. | `ret = -1` |  | `he_RunSpyKillerCheck.c:45` |
| 1 | Hunting | check | `attempts >= 20` | Attempts used up | The assassin has checked 0x14 times without catching the spy and gives up. | `ret = -1` |  | `he_RunSpyKillerCheck.c:46` |
| 2 | Hunting | check | `!spy_visible` | Hunting | The spy is not present in the 3D scene right now; the attempt is used up without effect. | `attempts++`<br>`ret = -1` |  | `he_RunSpyKillerCheck.c:49` |
| 3 | Hunting | check | `near && assassin_wins` | Spy caught | The assassin is next to the spy and wins the skill comparison: the spy's job is cancelled and both houses are told (texts 0x4028 and 0x4029). | `attempts++`<br>`ret = 1` | `gm_GetEntitySkill` `cm_SendSetHE` `he_PostEntityMessage` | `he_RunSpyKillerCheck.c:69` |
| 4 | Hunting | check | `near` | Hunting | Lost the comparison: nothing happens. | `attempts++`<br>`ret = -1` | `gm_GetEntitySkill` | `he_RunSpyKillerCheck.c:68` |
| 5 | Hunting | check |  | Hunting | Too far: if the spy's target (Spionage f_b4) differs from the assassin's f_ac, the assassin is sent there. | `attempts++`<br>`ret = 0` | `cm_SendCancelCharacterActions` `ch_StartMovement` | `he_RunSpyKillerCheck.c:78` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | he_RunSpyKillerCheck() | One call from assassin state 7. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `spy_action` | input | bool | 1 |  | A Spionage action (kind 0x18) was found for the hunted house. |
| `spy_visible` | input | bool | 1 |  | The spy record (f_d8 of the Spionage action) resolves and has a character instance at +0x184. |
| `near` | input | bool | 0 |  | Distance between assassin and spy is below 1850.0. |
| `assassin_wins` | input | bool | 0 |  | skill 2 of the hunter (Spionage f_c4) + (assassin f_c0 + 1) * 0.5 exceeds skill 2 of the spy's house + (Spionage f_e8 + 1) * 0.5. |
| `attempts` | internal | int | 0 | 0..20 | f_c4 of the assassin action. |
| `ret` | output | int | -1 | 0 = still chasing, 1 = spy caught, -1 = nothing done | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSpyKillerCheck` | C source | RELOC | GOLDTL `0x00577e70` | [`he_RunSpyKillerCheck.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSpyKillerCheck.c) |

## Notes

- The caller treats 0 as keep hunting (state 7 again) and both 1 and -1 as go to assassin state 6.
- The caller passes f_c4 of the assassin action as the house filter of he_StartHandlungSearch and this function increments the same field as its attempt counter (he_RunAssassinAction.c:274, he_RunSpyKillerCheck.c:47).
- After a catch the caller leaves state 7, so the final state stands for the end of the hunt, not for a stored value.
