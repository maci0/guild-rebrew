# New game: city choice entry points

Generated from [`data/ui/ui-d2-new-game-city-entry.json`](../../data/ui/ui-d2-new-game-city-entry.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

The two main menu entries that lead into the city choice. The local session entry first asks for the number of players and then publishes a session on 127.0.0.1. The single player entry sets one player and goes straight to the city choice. Backing out repaints the menu backdrop.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-new-game-city-entry)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![New game: city choice entry points](../../svg/ui/ui-d2-new-game-city-entry.svg)

```mermaid
stateDiagram-v2
    state "Main menu" as s0
    state "Player count dialog" as s1
    state "City choice (local session)" as s2
    state "City choice (single player)" as s3
    state "Game setup continues" as s4
    [*] --> s0
    s0 --> s1: start-local-session
    s1 --> s2: count-chosen
    s1 --> s0: back
    s2 --> s4: city-chosen
    s2 --> s0: back
    s0 --> s3: start-single-player
    s3 --> s4: city-chosen
    s3 --> s0: back
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Main menu |  | initial | The menu backdrop (resource 0x797) is shown. |  |
| Player count dialog |  | normal | The player chooses the number of players, 2 to 8, in Menu\CHOOSE_PLAYERCOUNT; the value is stored in gm_PlayerCount on accept. |  |
| City choice (local session) |  | normal | The city map list is open for a local session. | [New game: choose city](ui-d2-choose-city-dialog.md) |
| City choice (single player) |  | normal | The city map list is open for a single player game. gm_ClientModeFlags is 0 and the player count is 1. | [New game: choose city](ui-d2-choose-city-dialog.md) |
| Game setup continues |  | final | A city is chosen. The caller goes on with the next setup step. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Main menu | start-local-session |  | Player count dialog | The player count dialog opens. |  | `d2_ChoosePlayerCount` | `d2_StartLocalSessionSetup.c:48` |
| 1 | Player count dialog | count-chosen |  | City choice (local session) | The menu backdrop is released and the city choice opens. |  | `d2_ClearBackdropResource` `d2_RunChooseCityDialog` | `d2_StartLocalSessionSetup.c:49` |
| 2 | Player count dialog | back |  | Main menu | The screen is cleared and the menu backdrop is shown again. | `ret = 0` | `d2_ClearSurface` `d2_SetBackdropResource` | `d2_StartLocalSessionSetup.c:76` |
| 3 | City choice (local session) | city-chosen |  | Game setup continues | The network save path is built from the city and player name, the host is set to 127.0.0.1, mask 0x10 of gm_ClientModeFlags is set, the session record is published with slot state 0x3f and the 3D viewport is set. | `ret = 1` | `d3_SetViewport` | `d2_StartLocalSessionSetup.c:51` |
| 4 | City choice (local session) | back |  | Main menu | The screen is cleared and the menu backdrop is shown again. | `ret = 0` | `d2_ClearSurface` `d2_SetBackdropResource` | `d2_StartLocalSessionSetup.c:76` |
| 5 | Main menu | start-single-player |  | City choice (single player) | Client mode flags are cleared, the mouse overlay is removed and the player count is set to 1. |  | `d2_SetOverlayAnimation` `d2_RunChooseCityDialog` | `d2_StartSinglePlayerChooseCity.c:17` |
| 6 | City choice (single player) | city-chosen |  | Game setup continues | The city dialog's nonzero result is passed on to the caller unchanged (the model uses 1). | `ret = 1` |  | `d2_StartSinglePlayerChooseCity.c:25` |
| 7 | City choice (single player) | back |  | Main menu | The screen is cleared and the menu backdrop is shown again. | `ret = 0` | `d2_ClearSurface` `d2_SetBackdropResource` | `d2_StartSinglePlayerChooseCity.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start-local-session` | d2_StartLocalSessionSetup() | The player picks the local multiplayer entry. |
| `start-single-player` | d2_StartSinglePlayerChooseCity() | The player picks the single player entry. |
| `count-chosen` | player count accepted | d2_ChoosePlayerCount returned nonzero. |
| `city-chosen` | city accepted | d2_RunChooseCityDialog returned nonzero. |
| `back` | dialog cancelled | The open dialog returned 0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 |  | Return value: nonzero when a city was chosen and the game setup continues. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StartLocalSessionSetup` | C source | RELOC | GOLDTL `0x00539490` | [`d2_StartLocalSessionSetup.c`](../../../../src/Develop/Units/d2.v1/d2_StartLocalSessionSetup.c) |
| `d2_StartSinglePlayerChooseCity` | C source | RELOC | GOLDTL `0x0053f460` | [`d2_StartSinglePlayerChooseCity.c`](../../../../src/Develop/Units/d2.v1/d2_StartSinglePlayerChooseCity.c) |

## Notes

- d2_StartLocalSessionSetup: GOLD 0x00532960, GOLDDE 0x005328f0, GOLDTL 0x00539490 and GOLDDETL 0x00520c90.
- d2_ChoosePlayerCount (GOLDTL 0x00539380, RELOC in all editions) loads form Menu\CHOOSE_PLAYERCOUNT, sets a value control to the range 2..8 starting at the stored gm_PlayerCount (raised to 2 when lower), and runs its own loop with flags 0x24087. Button action 1 or a right click cancels and returns 0; the accept action (2, in GOLD 0) stores the control value in gm_PlayerCount and returns 1.
