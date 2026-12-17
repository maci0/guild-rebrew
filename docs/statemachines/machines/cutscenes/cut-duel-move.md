# Action of one duellist

Generated from [`data/cutscenes/cut-duel-move.json`](../../data/cutscenes/cut-duel-move.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Duel (Duell)](cut-duel.md)

Plays the action one duellist chose for the round. A taunt that works spoils the aim of the opponent, a dodge that works softens the next hit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-duel-move)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 15 | `d[0x94]` |

Reviewed: a second reader compared every transition with the code.

![Action of one duellist](../../svg/cutscenes/cut-duel-move.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting" as s0
    state "What did he choose?" as s1
    state "Aiming" as s2
    state "Taunting" as s3
    state "Dodging" as s4
    state "Hit or miss" as s5
    state "Pause" as s6
    state "Action finished" as s7
    [*] --> s0
    s0 --> s7: play [over]
    s0 --> s1: play
    s1 --> s2: [choice == 4]
    s1 --> s4: [choice == 3 && success]
    s1 --> s4: [choice == 3]
    s1 --> s3: [choice == 2 && success]
    s1 --> s3: [choice == 2]
    s1 --> s6
    s2 --> s5: shot
    s5 --> s6: [downs]
    s5 --> s6: [success]
    s5 --> s6
    s3 --> s6: end
    s4 --> s6: end
    s6 --> s7: end
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | The duellist waits for his turn. |  |
| What did he choose? |  | choice | The choice decides. |  |
| Aiming | `4` | normal | He raises the pistol. |  |
| Taunting | `2` | normal | He makes fun of his opponent. |  |
| Dodging | `3` | normal | He keeps moving to be a bad target. |  |
| Hit or miss |  | choice | The bullet flies. |  |
| Pause |  | normal | Both look at the result. |  |
| Action finished |  | final | The other duellist may follow. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | play | `over` | Action finished | The duel is already over, so nothing happens. |  |  | `cut_PlayDuelIntroMove.c:43` |
| 1 | Waiting | play |  | What did he choose? | The duellist acts. |  | `gm_FindPlayerById` | `cut_PlayDuelIntroMove.c:47` |
| 2 | What did he choose? | automatic | `choice == 4` | Aiming | He wants to end it. |  | `ch_CreateQueuedAction` | `cut_PlayDuelIntroMove.c:55` |
| 3 | What did he choose? | automatic | `choice == 3 && success` | Dodging | He avoids the next bullet. | `dodged = 1` | `gm_GetEntitySkill` | `cut_PlayDuelIntroMove.c:71` |
| 4 | What did he choose? | automatic | `choice == 3` | Dodging | He moves clumsily and gains nothing. |  |  | `cut_PlayDuelIntroMove.c:78` |
| 5 | What did he choose? | automatic | `choice == 2 && success` | Taunting | The insult hits home and the opponent trembles with rage. | `taunted = 1` | `gm_GetEntitySkill` | `cut_PlayDuelIntroMove.c:108` |
| 6 | What did he choose? | automatic | `choice == 2` | Taunting | The opponent only laughs. |  |  | `cut_PlayDuelIntroMove.c:115` |
| 7 | What did he choose? | automatic |  | Pause | He made no choice and stands still. |  |  | `cut_PlayDuelIntroMove.c:126` |
| 8 | Aiming | shot |  | Hit or miss | He pulls the trigger. |  | `cut_ResolveDuelShot` | `cut_ResolveDuelShot.c:56` |
| 9 | Hit or miss | automatic | `downs` | Pause | The opponent was already below a fifth of his health, so he sinks to the ground and the duel is decided, after a hit or a miss alike. A hit is only added to the doctor's counter; its damage is not taken from his health. | `damage = success ? (opp_dodges ? 5 + roll / 2 : 15 + roll) : 0`<br>`finished = 1` | `gm_CheckDuelKnockout` | `cut_ResolveDuelShot.c:117` |
| 10 | Hit or miss | automatic | `success` | Pause | The opponent is wounded and staggers. | `damage = opp_dodges ? 5 + roll / 2 : 15 + roll` | `gm_ApplyEntityHealthDelta` | `cut_ResolveDuelShot.c:104` |
| 11 | Hit or miss | automatic |  | Pause | The bullet misses. |  | `ch_QueuePlayAnimation` | `cut_ResolveDuelShot.c:109` |
| 12 | Taunting | end |  | Pause | The words have been said. |  |  | `cut_PlayDuelIntroMove.c:126` |
| 13 | Dodging | end |  | Pause | He stands still again. |  |  | `cut_PlayDuelIntroMove.c:126` |
| 14 | Pause | end |  | Action finished | Four ticks later the next action may begin. |  |  | `cut_PlayDuelIntroMove.c:126` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `play` | Action begins | It is the turn of this duellist. |
| `shot` | Shot fired | The pistol goes off. |
| `end` | Action over | The short pause after the action has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `choice` | input | int | 4 | 2 = taunt, 3 = dodge, 4 = shoot | Action chosen for this round. |
| `over` | input | bool | 0 |  | The duel has already been decided. |
| `success` | input | bool | 1 |  | The skill check went well: skill 2 for dodging, skill 4 against skill 4 for taunting, skill 3 for shooting. |
| `opp_dodges` | input | bool | 0 |  | The opponent dodged successfully in this round. |
| `roll` | input | int | 10 | 0..29 | Random part of the damage. |
| `downs` | input | bool | 0 |  | gm_CheckDuelKnockout finds the opponent's health ratio below 0.2. It runs after the hit roll but before this shot's damage is applied, and also after a miss. |
| `taunted` | output | bool | 0 |  | The opponent is irritated and aims worse (two thirds of his chance). |
| `dodged` | output | bool | 0 |  | The duellist is harder to hit seriously. |
| `damage` | output | int | 0 | 0..100 | Share of the full health the shot takes, in percent. |
| `finished` | output | bool | 0 |  | The duel is decided. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_PlayDuelIntroMove` | C source | RELOC | GOLDTL `0x004e0210` | [`cut_PlayDuelIntroMove.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PlayDuelIntroMove.c) |
| `cut_ResolveDuelShot` | C source | RELOC | GOLDTL `0x004dff50` | [`cut_ResolveDuelShot.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ResolveDuelShot.c) |

## Notes

- The chance to hit is 80 percent of skill 3. Special object 0x16f multiplies it by 1.5 and a taunt by 0.66. Special object 0x2b5 cuts the damage by a quarter (cut_ResolveDuelShot.c:49 to 67).
- A dodge reduces the random damage to 5 to 19 instead of 15 to 44; the model halves the roll to show this.
