# Location track start

Generated from [`data/audio/music-location-track-start.json`](../../data/audio/music-location-track-start.json). Do not edit.

[Atlas](../../README.md) / [audio](README.md) / [All systems of the game](../app/game-systems.md) / [Sound and music overview](audio-overview.md) / [Background music scheduler](music-scheduler.md)

msx_StartLocationTrack starts the music of the building the player visits. It settles the score of the previously active track group, finds the group for the building category, and either resumes the group's remembered track or draws a new one from msx_LocationTrackTable by category, owner and season.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/music-location-track-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Location track start](../../svg/audio/music-location-track-start.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Settle previous group" as s1
    state "Find group for category" as s2
    state "Search msx_LocationTrackTable" as s3
    state "Remembered track resumed" as s4
    state "New track started" as s5
    state "Nothing started" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: call [building]
    any_state --> s6: call
    s1 --> s2: [!prev]
    s1 --> s2: [prev_outdoor || prev_owned]
    s1 --> s2
    s2 --> s6: [!group]
    s2 --> s4: [has_name]
    s2 --> s3
    s3 --> s6: [!row || !name_ok]
    s3 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No location music start is running. |  |
| Settle previous group |  | choice | The group whose music played until now is retired and its interrupt score is lowered. |  |
| Find group for category |  | choice | The music group that covers the category of the visited building is looked up. |  |
| Search msx_LocationTrackTable |  | choice | The group has no remembered piece, so the location table is searched for a row that fits the building category, its owner and the season. |  |
| Remembered track resumed |  | normal | The group's earlier piece is playing or queued again. msx_StartTrack continues it where it was interrupted. |  |
| New track started |  | normal | A newly drawn piece for this kind of building is playing or queued. |  |
| Nothing started |  | normal | No location music was started. Whatever played before keeps playing, but when this state is reached after the settle step its group has already lost its active flag and its points. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | call | `building` | Settle previous group | The player is in or at a building, so its music is prepared. | `prev_delta = 0`<br>`new_delta = 0`<br>`started = 0` |  | `msx_StartLocationTrack.c:46` |
| 1 | any state | call |  | Nothing started | No building is visited or entered, so there is no location to play music for. | `prev_delta = 0`<br>`new_delta = 0`<br>`started = 0` |  | `msx_StartLocationTrack.c:40` |
| 2 | Settle previous group | automatic | `!prev` | Find group for category | No music group was active before, so there is nothing to retire. |  |  | `msx_StartLocationTrack.c:70` |
| 3 | Settle previous group | automatic | `prev_outdoor \|\| prev_owned` | Find group for category | The group that played before no longer counts as active. active = 0 for the previous group in every case. | `prev_delta = -0x1e` |  | `msx_StartLocationTrack.c:58` |
| 4 | Settle previous group | automatic |  | Find group for category | The previous group was a location group with no link to the player's own buildings. It loses 20 points of interrupt score. | `prev_delta = -0x14` |  | `msx_StartLocationTrack.c:63` |
| 5 | Find group for category | automatic | `!group` | Nothing started | No music group covers this building category, so the building has no music of its own. |  |  | `msx_StartLocationTrack.c:72` |
| 6 | Find group for category | automatic | `has_name` | Remembered track resumed | The piece that was playing on the last visit goes on. active = 1. Logs with the format at s_68a14c ("Resuming location-track ..."). | `new_delta = owned ? 0x1e : 0x14`<br>`started = 1` | `msx_StartTrack` | `msx_StartLocationTrack.c:92` |
| 7 | Find group for category | automatic |  | Search msx_LocationTrackTable | The group has no remembered piece. A new one must be drawn from the table. |  |  | `msx_StartLocationTrack.c:100` |
| 8 | Search msx_LocationTrackTable | automatic | `!row \|\| !name_ok` | Nothing started | No table row fits this building, owner and season, or the drawn name is empty. Nothing is started. |  |  | `msx_StartLocationTrack.c:112` |
| 9 | Search msx_LocationTrackTable | automatic |  | New track started | A new piece is drawn for this kind of building. The variant is names[gm_RandomMod(count)] with up to 6 names per row. The name is copied into the group, active = 1. | `new_delta = owned ? 0x1e : 0x14`<br>`started = 2` | `gm_RandomMod` `msx_StartTrack` | `msx_StartLocationTrack.c:131` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | msx_StartLocationTrack() | The scheduler wants music for the building the player is visiting. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building` | input | bool | 1 |  | d2_VisitedBuilding or d2_InteriorBuilding is set. |
| `prev` | input | bool | 0 |  | msx_FindActiveGroup found an active group. |
| `prev_outdoor` | input | bool | 0 |  | The music before this was the outdoor group (first id 0x2694), so the player comes from outside. |
| `prev_owned` | input | bool | 0 |  | gm_StartFilteredEntitySearch(2, 4, gm_LocalPlayerSlot, 5, id) found an entity for one of the previous group's ids. |
| `group` | input | bool | 1 |  | msx_FindGroupByKey(category) found a group. |
| `has_name` | input | bool | 0 |  | The group holds a remembered track name. |
| `owned` | input | bool | 0 |  | The same entity search succeeds for one of the new group's ids. |
| `row` | input | bool | 1 |  | A table row matches the category, the owner (0 or the selected building's word) and the season (-1 or current). |
| `name_ok` | input | bool | 1 |  | The drawn variant has a file name, so there is a piece to play. |
| `prev_delta` | output | int | 0 |  | Change to the score of the group that played before. The score is the chance (out of 128) that a change of place interrupts the group's piece. |
| `new_delta` | output | int | 0 |  | Change to the score of the group that starts now. The score is the chance (out of 128) that a change of place interrupts the group's piece. |
| `started` | output | int | 0 | 0 = nothing, 1 = resumed, 2 = new track | What the player hears afterwards: 0 nothing new, 1 the remembered piece continues, 2 a new piece. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `msx_StartLocationTrack` | C source | RELOC | GOLDTL `0x004c2100` | [`msx_StartLocationTrack.c`](../../../../src/Develop/DieGildeAddOn/game/msx_StartLocationTrack.c) |

## Notes

- The entity search (2, 4, gm_LocalPlayerSlot, 5, id) asks whether the local player owns a building of the given class (confirmed by the maintainer). The model calls its result owned.
- Both start paths set tp_msx_CurrentTrack and tp_msx_BackgroundTrack to the started track.
