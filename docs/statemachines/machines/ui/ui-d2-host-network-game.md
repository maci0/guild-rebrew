# Host a network game

Generated from [`data/ui/ui-d2-host-network-game.json`](../../data/ui/ui-d2-host-network-game.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Main menu path for hosting a network game. The player first picks the number of players, then the city and character. If both dialogs are confirmed the local session record is filled and published, otherwise the menu backdrop is restored.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-host-network-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Host a network game](../../svg/ui/ui-d2-host-network-game.svg)

```mermaid
stateDiagram-v2
    state "Main menu" as s0
    state "Choose player count" as s1
    state "Choose city and character" as s2
    state "Session prepared" as s3
    state "Back to the menu" as s4
    [*] --> s0
    s0 --> s1: host
    s1 --> s2: closed [count_ok]
    s1 --> s4: closed
    s2 --> s3: closed [city_ok]
    s2 --> s4: closed
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Main menu |  | initial | The player is in the main menu and has not asked to host yet. |  |
| Choose player count |  | normal | A small dialog asks how many players take part (2 to 8). | [Player count dialog](ui-d2-choose-player-count.md) |
| Choose city and character |  | normal | The city choice screen runs in its network variant. The menu backdrop is removed first. | [New game: choose city](ui-d2-choose-city-dialog.md) |
| Session prepared |  | final | The session record names the host player, the player count and the server port, and is published with slot state 0x3f. The save path for the network game is set. |  |
| Back to the menu |  | final | The screen is cleared and the menu backdrop picture (resource 0x797) is put back. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Main menu | host |  | Choose player count | The player chose to host a network game. |  | `d2_ChoosePlayerCount` | `d2_StartLocalSessionSetup.c:48` |
| 1 | Choose player count | closed | `count_ok` | Choose city and character | The player count was confirmed. |  | `d2_ClearBackdropResource` `d2_RunChooseCityDialog` | `d2_StartLocalSessionSetup.c:50` |
| 2 | Choose player count | closed |  | Back to the menu | The player count dialog was cancelled. | `ret = 0` | `d2_ClearSurface` `d2_SetBackdropResource` | `d2_StartLocalSessionSetup.c:76` |
| 3 | Choose city and character | closed | `city_ok` | Session prepared | City and character were confirmed. The host address is set to 127.0.0.1, client mode flag 0x10 (hosting) is set and the 3D viewport is restored. | `ret = 1` | `d3_SetViewport` | `d2_StartLocalSessionSetup.c:51` |
| 4 | Choose city and character | closed |  | Back to the menu | The city choice was cancelled. | `ret = 0` | `d2_ClearSurface` `d2_SetBackdropResource` | `d2_StartLocalSessionSetup.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `host` | d2_StartLocalSessionSetup() | The player picked the host entry in the GOLD network menu. |
| `closed` | Dialog returns | The dialog that was on screen has ended with accept or cancel. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count_ok` | input | bool | 1 |  | d2_ChoosePlayerCount returned nonzero. |
| `city_ok` | input | bool | 1 |  | d2_RunChooseCityDialog(1, 1) returned nonzero. |
| `ret` | output | int | 0 | 0 = 0 cancelled, 1 = 1 session prepared | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StartLocalSessionSetup` | C source | RELOC | GOLD `0x00532960` | [`d2_StartLocalSessionSetup.c`](../../../../src/Develop/Units/d2.v1/d2_StartLocalSessionSetup.c) |

## Sub-machines

- [Player count dialog](ui-d2-choose-player-count.md): Modal dialog Menu\CHOOSE_PLAYERCOUNT with a spin control for the number of players in a network game. Accept stores the value in gm_PlayerCount, cancel or a right click leaves it unchanged apart from the minimum of 2.

## Notes

- d2_StartLocalSessionSetup.c holds one body for all four clients: GOLD 0x00532960, GOLDDE 0x005328f0, GOLDTL 0x00539490 and GOLDDETL 0x00520c90. In GOLD and GOLDDE the call of d2_ClearBackdropResource reaches the empty function d2_NoOp.
- Reading client mode flag 0x10 as hosting is inferred from this function only.
