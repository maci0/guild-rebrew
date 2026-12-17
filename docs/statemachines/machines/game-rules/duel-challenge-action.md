# Insult action (Beleidigung, may lead to a duel)

Generated from [`data/game-rules/duel-challenge-action.json`](../../data/game-rules/duel-challenge-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

gm_RunDuelChallengeAction insults a person, which may lead to a duel. AI persons send the insult (action 0x47, HE_BELEIDIGUNG) at once, human players pick an opponent and continue in d2_ShowDuelChallengeDialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/duel-challenge-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

![Insult action (Beleidigung, may lead to a duel)](../../svg/game-rules/duel-challenge-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "AI or human?" as s1
    state "Opponent picker open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: run
    s3 --> s1: run
    s1 --> s3: [kind != 6 && kind != 7 && !target_found]
    s1 --> s3: [kind != 6 && kind != 7]
    s1 --> s2
    s2 --> s3: picker-closed [picked_flag]
    s2 --> s3: picker-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No challenge is being issued. |  |
| AI or human? |  | choice | AI persons challenge directly; human players choose an opponent on screen. |  |
| Opponent picker open |  | normal | The player picks an opponent (title text 0x1d66); the picker then runs d2_ShowDuelChallengeDialog for the choice. |  |
| Returned |  | normal | The action ended; the code tells the caller whether a challenge went out. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | AI or human? | A person decides to insult someone, which may lead to a duel. |  |  | `gm_RunDuelChallengeAction.c:38` |
| 1 | Returned | run |  | AI or human? | The privilege of insult (Beleidigung) is invoked again. |  |  | `gm_RunDuelChallengeAction.c:38` |
| 2 | AI or human? | automatic | `kind != 6 && kind != 7 && !target_found` | Returned | The AI opponent no longer exists; 0x60 reports a bad target. | `ret = 0x60`<br>returns `0x60` |  | `gm_RunDuelChallengeAction.c:52` |
| 3 | AI or human? | automatic | `kind != 6 && kind != 7` | Returned | The AI challenger sends the challenge with two random insult texts (0x1d6d + rand(9), 0x1d76 + rand(9)) and pays 2 points. | `ret = 0x10`<br>returns `0x10` | `cm_SendCopyEntityData` `cm_RequestModifyHealth` | `gm_RunDuelChallengeAction.c:74` |
| 4 | AI or human? | automatic |  | Opponent picker open | A human challenger is shown the opponent picker. |  | `d2_OpenTargetPicker` | `gm_RunDuelChallengeAction.c:83` |
| 5 | Opponent picker open | picker-closed | `picked_flag` | Returned | A challenge was issued in the dialog; 0x81 marks the privilege as used. | `ret = 0x81`<br>returns `0x81` |  | `gm_RunDuelChallengeAction.c:85` |
| 6 | Opponent picker open | picker-closed |  | Returned | The player left without challenging anyone; the privilege stays available. | `ret = 2`<br>returns `2` |  | `gm_RunDuelChallengeAction.c:87` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | gm_RunDuelChallengeAction(actor, request) | The privilege of insult (Beleidigung) is activated. |
| `picker-closed` | d2_OpenTargetPicker returns | The player finished or left the opponent picker and its challenge dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 6 | 6 = local player, 7 = other human player | Entity state byte +2: who controls the challenger. |
| `target_found` | input | bool | 1 |  | AI: the opponent named at request + 0x214 exists. |
| `picked_flag` | input | bool | 0 |  | Player: the picker returned a person whose +0x1c8 has flag 0x400, which the challenge dialog sets when a challenge was issued. |
| `ret` | output | int | 0 | 2 = no challenge, 16 = 0x10 AI sent, 96 = 0x60 target missing, 129 = 0x81 challenge placed | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunDuelChallengeAction` | C source | RELOC | GOLDTL `0x005d6030` | [`gm_RunDuelChallengeAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunDuelChallengeAction.c) |

## Notes

- NEAR_MATCHING in GOLD and GOLDDETL, RELOC in GoldTL; the GoldTL body is the evidence.
- That flag 0x400 of +0x1c8 is set by the challenge dialog is inferred from this test; the dialog was not read.
