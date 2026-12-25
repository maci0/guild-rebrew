# Outdoor ambient sound

Generated from [`data/game-rules/ambient-audio.json`](../../data/game-rules/ambient-audio.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

gm_UpdateAmbientAudio runs every frame. In the city view it plays season dependent one shot sounds (birds, dog barks, horses, chickens) on random timers and keeps a cricket loop running, quieter the higher the camera is. Rain, winter and interiors silence the loops.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ambient-audio)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 17 | `gm_AmbientPrimaryVoice, gm_AmbientSecondaryVoice` |

Reviewed: a second reader compared every transition with the code.

![Outdoor ambient sound](../../svg/game-rules/ambient-audio.svg)

```mermaid
stateDiagram-v2
    state "No cricket loop" as s0
    state "Cricket voice" as s1
    state "Base loop only" as s2
    state "Cricket voice and base loop" as s3
    [*] --> s0
    s0 --> s0: frame [!outdoor]
    s1 --> s0: frame [!outdoor || season_changed]
    s3 --> s0: frame [!outdoor || season_changed]
    s1 --> s0: frame [rain ＞ 100 || (season == 3 && !cricket_due)]
    s3 --> s0: frame [rain ＞ 100 || (season == 3 && !cricket_due)]
    s0 --> s3: frame [cricket_due && cricket_luck && season == 1]
    s0 --> s1: frame [cricket_due && cricket_luck]
    s1 --> s3: frame [cricket_due && season == 1]
    s3 --> s1: frame [cricket_due && season != 1]
    s1 --> s1: frame [cricket_due && cricket_luck && voices ≤ 2]
    s1 --> s1: frame
    s3 --> s3: frame
    s0 --> s2: frame [cricket_due && season == 1]
    s2 --> s0: frame [!outdoor || season_changed || rain ＞ 100]
    s2 --> s3: frame [cricket_due && cricket_luck]
    s2 --> s2: frame
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No cricket loop |  | initial | No loop voice plays. One shot sounds may still fire outdoors. |  |
| Cricket voice |  | normal | Grillen_l plays a limited number of loops; its volume follows the camera height. |  |
| Base loop only |  | normal | Summer only: the endless Grillen_l loop runs without a limited playback, because the probability roll failed when the timer fired. |  |
| Cricket voice and base loop |  | normal | Summer only: the endless Grillen_l loop runs as well as the limited playback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No cricket loop | frame | `!outdoor` | No cricket loop | Inside a building or with ambient sound off: all timers are reset so nothing fires right after coming back out. |  |  | `gm_UpdateAmbientAudio.c:357` |
| 1 | Cricket voice | frame | `!outdoor \|\| season_changed` | No cricket loop | The player went indoors or the season changed: the cricket voice stops. | `primary = 0` | `sb_StopVoice` | `gm_UpdateAmbientAudio.c:102` |
| 2 | Cricket voice and base loop | frame | `!outdoor \|\| season_changed` | No cricket loop | The player went indoors or the season changed: both loops stop. | `primary = 0`<br>`secondary = 0` | `sb_StopVoice` | `gm_UpdateAmbientAudio.c:107` |
| 3 | Cricket voice | frame | `rain > 100 \|\| (season == 3 && !cricket_due)` | No cricket loop | Heavy rain or winter silences the crickets. | `primary = 0` | `sb_StopVoice` | `gm_UpdateAmbientAudio.c:152` |
| 4 | Cricket voice and base loop | frame | `rain > 100 \|\| (season == 3 && !cricket_due)` | No cricket loop | Heavy rain or winter silences both loops. | `primary = 0`<br>`secondary = 0` | `sb_StopVoice` | `gm_UpdateAmbientAudio.c:152` |
| 5 | No cricket loop | frame | `cricket_due && cricket_luck && season == 1` | Cricket voice and base loop | The cricket timer fires in season 1: a variation and the base loop start together. | `primary = 1`<br>`secondary = 1` | `sb_PlayVoice` | `gm_UpdateAmbientAudio.c:232` |
| 6 | No cricket loop | frame | `cricket_due && cricket_luck` | Cricket voice | The cricket timer fires and the probability roll passes: Grillen_l starts with a random loop count. | `primary = 1` | `sb_PlayVoice` | `gm_UpdateAmbientAudio.c:218` |
| 7 | Cricket voice | frame | `cricket_due && season == 1` | Cricket voice and base loop | In season 1 the base loop is added on the next timer. | `secondary = 1` | `sb_PlayVoice` | `gm_UpdateAmbientAudio.c:232` |
| 8 | Cricket voice and base loop | frame | `cricket_due && season != 1` | Cricket voice | Outside summer the endless loop is dropped when the timer fires. Not reachable in practice, because a season change already stops both voices; the original code would also write through the cleared pointer here. | `secondary = 0` | `sb_StopVoice` | `gm_UpdateAmbientAudio.c:258` |
| 9 | Cricket voice | frame | `cricket_due && cricket_luck && voices <= 2` | Cricket voice | The timer fires again and the current playback has at most 2 loops left: a new Grillen_l playback starts. The old voice is not stopped; only the pointer is replaced, so it plays out its remaining loops. |  | `sb_PlayVoice` | `gm_UpdateAmbientAudio.c:205` |
| 10 | Cricket voice | frame |  | Cricket voice | Between timers only the volume is adjusted to the camera height. |  | `sb_SetVoiceVolume` | `gm_UpdateAmbientAudio.c:184` |
| 11 | Cricket voice and base loop | frame |  | Cricket voice and base loop | Between timers only the volumes are adjusted to the camera height. |  | `sb_SetVoiceVolume` | `gm_UpdateAmbientAudio.c:184` |
| 12 | No cricket loop | frame | `cricket_due && season == 1` | Base loop only | The cricket timer fires in summer but the probability roll fails: only the endless loop starts. | `secondary = 1` | `sb_PlayVoice` | `gm_UpdateAmbientAudio.c:230` |
| 13 | Base loop only | frame | `!outdoor \|\| season_changed \|\| rain > 100` | No cricket loop | The player went indoors, the season changed or heavy rain began: the endless loop stops. | `secondary = 0` | `sb_StopVoice` | `gm_UpdateAmbientAudio.c:153` |
| 14 | Base loop only | frame | `cricket_due && cricket_luck` | Cricket voice and base loop | The timer fires and the roll passes: a limited playback joins the endless loop. | `primary = 1` | `sb_PlayVoice` `sb_SetVoiceVolume` | `gm_UpdateAmbientAudio.c:218` |
| 15 | Base loop only | frame |  | Base loop only | The endless loop volume follows the camera height. |  | `sb_SetVoiceVolume` | `gm_UpdateAmbientAudio.c:184` |
| 16 | No cricket loop | frame |  | No cricket loop | The player hears no crickets, and it is not yet time for them to start. |  |  | `gm_UpdateAmbientAudio.c:96` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | gm_UpdateAmbientAudio() | Called from main_RunFrameLoop every frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `outdoor` | input | bool | 1 |  | A terrain floor is loaded (d3_CurrentFloor) and ambient sound is enabled. |
| `season` | input | int | 1 | 0..3 | gm_GetSeason. The table at 0x681820 has one 100 byte row per season. Season 1 has the densest cricket settings and is the only one with the second loop; 3 is winter. |
| `season_changed` | input | bool | 0 |  | The season differs from gm_AmbientLastSeason. |
| `rain` | input | int | 0 | 0..1000 | Strength of the rain effect, 0 without rain. |
| `cricket_due` | input | bool | 0 |  | The cricket timer of the season row ran out (base interval plus up to 2000 ticks) and rain is below 100. |
| `cricket_luck` | input | bool | 1 |  | rand01 plus the cricket probability of the season exceeds 1. |
| `voices` | input | int | 0 | 0..8 | Loop count field +0xc of the primary voice (the debug text at 0x68a0d0 calls it loopCount). While it is above 2 no new cricket playback is started. |
| `primary` | output | bool | 0 |  | gm_AmbientPrimaryVoice is set: the cricket sample Grillen_l plays a random number of loops (2 to the season row count + 1). |
| `secondary` | output | bool | 0 |  | gm_AmbientSecondaryVoice is set: Grillen_l plays as an endless loop (loop count 0) at half volume. Summer only. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateAmbientAudio` | C source | RELOC | GOLDTL `0x004c16c0` | [`gm_UpdateAmbientAudio.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAmbientAudio.c) |

## Notes

- One shot sounds, each with its own timer and probability in the season row: Voegel_s (birds, only when rain is below 350; a second Voegel_s plays with a separate 3 in 10 chance whether or not the first played, and the bird timer is not reset while rain is 350 or more), Bellt_s (dog bark), Wiehern_s or Schnauben_s (horse), Gackern_s (chickens). They have no state besides the timer.
- Season rows of the table (GoldTL 0x00681820): bird probability 0.9, 0.7, 0.3, 0.15 and cricket probability 0.45, 0.9, 0.2, 0.0 for seasons 0 to 3. Season = round & 3, with 0 spring, 1 summer, 2 autumn, 3 winter (confirmed by the maintainer).
- The market crowd voice volume is set from the number of characters near the market (20 per character, capped at 127).
- In the branch that drops the base loop the original code clears the pointer first and then writes through it (kept in the source with a comment).
- Height factor: (2000 - camera height - average terrain height) * 0.0005.
- The debug strings name the voices hpLocusts (limited playback) and hpLocustsPerm (endless loop), season 1 GM_SUMMER and the rain value numDropsModifier.
