# Outdoor track selection by season

Generated from [`data/audio/music-outdoor-track-select.json`](../../data/audio/music-outdoor-track-select.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Background music scheduler](music-scheduler.md)

msx_SelectOutdoorTrack starts the outdoor music. It resumes the remembered outdoor track when the outdoor group (id 0x2694) still has a name. Otherwise it draws a track for the current season and repeats the draw while the result equals the last outdoor track.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-outdoor-track-select)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 11 | 27 |  |

Reviewed: a second reader compared every transition with the code.

![Outdoor track selection by season](../../svg/audio/music-outdoor-track-select.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Find outdoor group" as s1
    state "No outdoor group" as s2
    state "switch (season)" as s3
    state "0 GM_SPRING" as s4
    state "1 GM_SUMMER" as s5
    state "2 GM_AUTUMN" as s6
    state "3 GM_WINTER" as s7
    state "Compare with last outdoor track" as s8
    state "Draw again" as s9
    state "Track started" as s10
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: call
    s1 --> s2: [!group]
    s1 --> s10: [has_name]
    s1 --> s3
    s3 --> s4: [season == 0]
    s4 --> s8: [special ＜ 4]
    s4 --> s8: [roll == 0]
    s4 --> s8: [roll == 1]
    s4 --> s8
    s3 --> s5: [season == 1]
    s5 --> s8: [special ＜ 3]
    s5 --> s8: [roll == 0]
    s5 --> s8: [roll == 1]
    s5 --> s8
    s3 --> s6: [season == 2]
    s6 --> s8: [special ＜ 3]
    s6 --> s8: [roll == 0]
    s6 --> s8: [roll == 1]
    s6 --> s8
    s3 --> s7: [season == 3]
    s7 --> s8: [special ＜ 4]
    s7 --> s8: [roll == 0]
    s7 --> s8: [roll == 1]
    s7 --> s8
    s8 --> s9: [same_as_last]
    s8 --> s10
    s9 --> s3: reroll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No outdoor music selection is running. |  |
| Find outdoor group |  | choice | The currently active music group has been retired. The outdoor group (id 0x2694) is looked up. |  |
| No outdoor group |  | normal | The group table has no outdoor entry, so no outdoor music can start. |  |
| switch (season) |  | choice | No outdoor piece is remembered, so a new one is drawn for the current season. |  |
| 0 GM_SPRING | `0` | choice | It is spring. One of the four spring pieces is drawn. |  |
| 1 GM_SUMMER | `1` | choice | It is summer. One of the four summer pieces is drawn. |  |
| 2 GM_AUTUMN | `2` | choice | It is autumn. One of the four autumn pieces is drawn. |  |
| 3 GM_WINTER | `3` | choice | It is winter. One of the four winter pieces is drawn. |  |
| Compare with last outdoor track |  | choice | A piece was drawn. It must differ from the outdoor piece that played last, so the same music does not repeat back to back. |  |
| Draw again |  | normal | The do/while loop repeats with new random values. |  |
| Track started |  | normal | The outdoor piece is playing or queued as the current background music. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | call |  | Find outdoor group | The active group, if any, loses 0x1e score and its active flag first. | `track = 0`<br>`started = 0` |  | `msx_SelectOutdoorTrack.c:28` |
| 1 | Find outdoor group | automatic | `!group` | No outdoor group | No outdoor group exists in the table. The function gives up without starting music. |  |  | `msx_SelectOutdoorTrack.c:35` |
| 2 | Find outdoor group | automatic | `has_name` | Track started | The outdoor piece starts. The outdoor group becomes active and its score rises by 30, so the next change of place is more likely to interrupt it. | `track = 15`<br>`started = 1` | `msx_StartTrack` | `msx_SelectOutdoorTrack.c:39` |
| 3 | Find outdoor group | automatic |  | switch (season) | No remembered piece: go on to the seasonal draw. |  |  | `msx_SelectOutdoorTrack.c:47` |
| 4 | switch (season) | automatic | `season == 0` | 0 GM_SPRING | The calendar season is spring. |  |  | `msx_SelectOutdoorTrack.c:48` |
| 5 | 0 GM_SPRING | automatic | `special < 4` | Compare with last outdoor track | The first roll picked the season's featured piece, the herbal piece KraeuterUndPhiolen (chance 4 in 11). | `track = 1` |  | `msx_SelectOutdoorTrack.c:50` |
| 6 | 0 GM_SPRING | automatic | `roll == 0` | Compare with last outdoor track | The second roll came up 0 (30 in 117): Burgfraeulein is chosen. | `track = 2` |  | `msx_SelectOutdoorTrack.c:54` |
| 7 | 0 GM_SPRING | automatic | `roll == 1` | Compare with last outdoor track | The second roll came up 1 (29 in 117): ImFruehling is chosen. | `track = 3` |  | `msx_SelectOutdoorTrack.c:57` |
| 8 | 0 GM_SPRING | automatic |  | Compare with last outdoor track | The second roll came up 2 or 3 (58 in 117): Crescendo is chosen. | `track = 4` |  | `msx_SelectOutdoorTrack.c:60` |
| 9 | switch (season) | automatic | `season == 1` | 1 GM_SUMMER | The calendar season is summer. |  |  | `msx_SelectOutdoorTrack.c:65` |
| 10 | 1 GM_SUMMER | automatic | `special < 3` | Compare with last outdoor track | The first roll picked the season's featured piece, Heldenglanz (chance 3 in 11). | `track = 5` |  | `msx_SelectOutdoorTrack.c:67` |
| 11 | 1 GM_SUMMER | automatic | `roll == 0` | Compare with last outdoor track | The second roll came up 0 (30 in 117): Burgfraeulein is chosen. | `track = 2` |  | `msx_SelectOutdoorTrack.c:71` |
| 12 | 1 GM_SUMMER | automatic | `roll == 1` | Compare with last outdoor track | The second roll came up 1 (29 in 117): ZurSommerzeit is chosen. | `track = 6` |  | `msx_SelectOutdoorTrack.c:74` |
| 13 | 1 GM_SUMMER | automatic |  | Compare with last outdoor track | The second roll came up 2 or 3 (58 in 117): MitFlinkemStich is chosen. | `track = 7` |  | `msx_SelectOutdoorTrack.c:77` |
| 14 | switch (season) | automatic | `season == 2` | 2 GM_AUTUMN | The calendar season is autumn. |  |  | `msx_SelectOutdoorTrack.c:82` |
| 15 | 2 GM_AUTUMN | automatic | `special < 3` | Compare with last outdoor track | The first roll picked the season's featured piece, DerStolzenTraum (chance 3 in 11). | `track = 8` |  | `msx_SelectOutdoorTrack.c:84` |
| 16 | 2 GM_AUTUMN | automatic | `roll == 0` | Compare with last outdoor track | The second roll came up 0 (30 in 117): AufDenStrassen is chosen. | `track = 9` |  | `msx_SelectOutdoorTrack.c:88` |
| 17 | 2 GM_AUTUMN | automatic | `roll == 1` | Compare with last outdoor track | The second roll came up 1 (29 in 117): ImHerbst is chosen. | `track = 10` |  | `msx_SelectOutdoorTrack.c:91` |
| 18 | 2 GM_AUTUMN | automatic |  | Compare with last outdoor track | The second roll came up 2 or 3 (58 in 117): BurgUndFeste is chosen. | `track = 11` |  | `msx_SelectOutdoorTrack.c:94` |
| 19 | switch (season) | automatic | `season == 3` | 3 GM_WINTER | The calendar season is winter. |  |  | `msx_SelectOutdoorTrack.c:99` |
| 20 | 3 GM_WINTER | automatic | `special < 4` | Compare with last outdoor track | The first roll picked the season's featured piece, SchmerzlichErinnerung (chance 4 in 11). | `track = 12` |  | `msx_SelectOutdoorTrack.c:101` |
| 21 | 3 GM_WINTER | automatic | `roll == 0` | Compare with last outdoor track | The second roll came up 0 (30 in 117): AufDenStrassen is chosen. | `track = 9` |  | `msx_SelectOutdoorTrack.c:105` |
| 22 | 3 GM_WINTER | automatic | `roll == 1` | Compare with last outdoor track | The second roll came up 1 (29 in 117): InkalterNovembernacht is chosen. | `track = 13` |  | `msx_SelectOutdoorTrack.c:108` |
| 23 | 3 GM_WINTER | automatic |  | Compare with last outdoor track | The second roll came up 2 or 3 (58 in 117): ImmerKalt is chosen. | `track = 14` |  | `msx_SelectOutdoorTrack.c:111` |
| 24 | Compare with last outdoor track | automatic | `same_as_last` | Draw again | The draw produced the same piece that played last, so it is thrown away and drawn again. |  |  | `msx_SelectOutdoorTrack.c:122` |
| 25 | Compare with last outdoor track | automatic |  | Track started | The drawn seasonal piece starts as the new outdoor music. The name was written into the outdoor group's name field, so a later call resumes it until the season changes or the piece ends within 20 s of its length. score += 0x1e, msx_LastOutdoorTrackName cleared, active = 1. | `started = 1` | `msx_StartTrack` | `msx_SelectOutdoorTrack.c:126` |
| 26 | Draw again | reroll |  | switch (season) | A fresh pair of random numbers is drawn for the season. |  |  | `msx_SelectOutdoorTrack.c:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | msx_SelectOutdoorTrack() | The scheduler wants outdoor music because the player is not inside a building. |
| `reroll` | next loop pass | New random values for the repeated draw. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `group` | input | bool | 1 |  | msx_FindGroupByKey(0x2694) found the outdoor group. |
| `has_name` | input | bool | 0 |  | The outdoor group remembers a piece that was interrupted and can be resumed. |
| `season` | input | int | 0 | 0 = GM_SPRING, 1 = GM_SUMMER, 2 = GM_AUTUMN, 3 = GM_WINTER | Season of the current game date; each season has its own pieces. |
| `special` | input | int | 5 | 0..10 | gm_RandomMod(0xb): selects the season's special track when below the limit. |
| `roll` | input | int | 0 | 0..3 | gm_RandomMod(0x75) % 4, drawn before the featured-piece roll: 0 has 30 of 117 chances, 1, 2 and 3 have 29 each. Picks one of the pieces of the season. |
| `same_as_last` | input | bool | 0 |  | msx_LastOutdoorTrackName is not empty and equals the drawn name. |
| `track` | output | int | 0 | 0 = none, 1 = CD2\KraeuterUndPhiolen.mp3, 2 = cd1\Burgfraeulein.mp3, 3 = cd1\ImFruehling.mp3, 4 = CD3\Crescendo.mp3, 5 = CD3\Heldenglanz.mp3, 6 = cd1\ZurSommerzeit.mp3, 7 = CD3\MitFlinkemStich.mp3, 8 = CD3\DerStolzenTraum.mp3, 9 = cd1\AufDenStrassen.mp3, 10 = cd1\ImHerbst.mp3, 11 = CD3\BurgUndFeste.mp3, 12 = CD3\SchmerzlichErinnerung.mp3, 13 = cd1\InkalterNovembernacht.mp3, 14 = cd1\ImmerKalt.mp3, 15 = remembered track | Music file that is started for the outdoor view. |
| `started` | output | bool | 0 |  | msx_StartTrack was called and tp_msx_CurrentTrack and tp_msx_BackgroundTrack were set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_SelectOutdoorTrack` | C source | RELOC | GOLDTL `0x004c2430` | [`msx_SelectOutdoorTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_SelectOutdoorTrack.c) |

## Notes

- A season value outside 0 to 3 leaves the name unchanged (default case). The simulator limits season to 0..3.
- The special track limit is 4 of 11 in spring and winter and 3 of 11 in summer and autumn.
- The GOLD (0x004c1bd0) and GOLDDETL (0x004aff50) twins are RELOC from the same C file and their instruction sequences equal GOLDTL apart from relocated addresses.
