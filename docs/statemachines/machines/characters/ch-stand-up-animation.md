# Stand up animation (kind 48)

Generated from [`data/characters/ch-stand-up-animation.json`](../../data/characters/ch-stand-up-animation.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 48 (0x30). It waits until the character has no clip and no morph, plays the stand up clip named in the entry and clears the sitting flag when the clip ended. ch_CancelActionQueue queues it with sitzend/aufstehen for a sitting character.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-stand-up-animation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Stand up animation (kind 48)](../../svg/characters/ch-stand-up-animation.svg)

```mermaid
stateDiagram-v2
    state "Waiting for free animation slots" as s0
    state "Stand up clip running" as s1
    state "Entry removed" as s2
    [*] --> s0
    s0 --> s0: tick [busy]
    s0 --> s2: tick [!sitting]
    s0 --> s2: tick [!attach_ok]
    s0 --> s1: tick
    s1 --> s2: tick [finish_ret == -1]
    s1 --> s1: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for free animation slots | `zustand 0` | initial | The call counter is set to -1 so the next call sees 0 again. |  |
| Stand up clip running |  | normal | The character plays its stand up clip. | [Finish animation helper](ch-finish-animation.md) |
| Entry removed |  | final | The character stands, or never sat, and the action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for free animation slots | tick | `busy` | Waiting for free animation slots | The character still plays or blends another animation, so standing up has to wait. |  |  | `ch_RunStandUpAnimation.c:17` |
| 1 | Waiting for free animation slots | tick | `!sitting` | Entry removed | The character does not sit, so there is nothing to do. | `claimed = 1` | `ch_RemoveQueueEntry` | `ch_RunStandUpAnimation.c:23` |
| 2 | Waiting for free animation slots | tick | `!attach_ok` | Entry removed | The stand up clip could not be attached, so the action is dropped. | `claimed = 1` | `ch_AttachAni` `ch_RemoveQueueEntry` | `ch_RunStandUpAnimation.c:29` |
| 3 | Waiting for free animation slots | tick |  | Stand up clip running | The character begins to stand up, because the stand up clip could be attached. | `claimed = 1` | `ch_AttachAni` | `ch_RunStandUpAnimation.c:26` |
| 4 | Stand up clip running | tick | `finish_ret == -1` | Entry removed | The character has stood up and no longer counts as sitting. ch_ClearSitting also removes the seat clip held in +0x74. | `sitting = 0` | `ch_FinishAnimation` `ch_ClearSitting` `ch_RemoveQueueEntry` | `ch_RunStandUpAnimation.c:37` |
| 5 | Stand up clip running | tick |  | Stand up clip running | The stand up clip is still playing. |  | `ch_FinishAnimation` | `ch_RunStandUpAnimation.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_RunStandUpAnimation() | The per frame run of this action while it is the head of the character's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | bool | 0 |  | Current clip (+0x70) or morph (+0x7c) exists. |
| `sitting` | internal | bool | 1 |  | Character flag 0x10. |
| `attach_ok` | input | bool | 1 |  | ch_AttachAni returned a clip. |
| `finish_ret` | input | int | 0 | 0 = running, -1 = finished | Return value of ch_FinishAnimation. |
| `claimed` | internal | bool | 0 |  | Mask 1 of the entry's feature byte (merkmale). Once set, a running clip or morph no longer makes the handler wait. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_RunStandUpAnimation` | C source | RELOC | GOLDTL `0x004065c0` | [`ch_RunStandUpAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_RunStandUpAnimation.c) |
| `ch_QueueStandUpAnimation` | C source | RELOC | GOLDTL `0x00406670` | [`ch_QueueStandUpAnimation.c`](../../../../src/Develop/DieGildeAddOn/game/ch_QueueStandUpAnimation.c) |
| `ch_ClearSitting` | C source | RELOC | GOLDTL `0x00406560` | [`ch_ClearSitting.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ClearSitting.c) |

## Notes

- ch_QueueStandUpAnimation returns 0 without queueing when the character is not sitting.
