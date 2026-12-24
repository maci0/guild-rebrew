# Game speed level keys (main_HandleHotkeyAction)

Generated from [`data/app/app-game-speed-hotkeys.json`](../../data/app/app-game-speed-hotkeys.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md) / [Frame loop key dispatch](app-frame-hotkeys.md)

Numpad plus (0x4e) and minus (0x4a) change the game speed. In a local game the level derived from io_OptGameSpeed (steps of 40, levels 0 to 4) moves by one and the settings are applied. A network host only sends the speed command; a network guest gets a status banner.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-game-speed-hotkeys)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![Game speed level keys (main_HandleHotkeyAction)](../../svg/app/app-game-speed-hotkeys.svg)

```mermaid
stateDiagram-v2
    state "Level 0" as s0
    state "Level 1" as s1
    state "Level 2" as s2
    state "Level 3" as s3
    state "Level 4" as s4
    state "any state" as any_state
    [*] --> s2
    any_state --> s0: plus [network && host && speed == 0]
    any_state --> s1: plus [network && host && speed == 40]
    any_state --> s2: plus [network && host && speed == 80]
    any_state --> s3: plus [network && host && speed == 120]
    any_state --> s4: plus [network && host]
    any_state --> s0: minus [network && host && speed == 0]
    any_state --> s1: minus [network && host && speed == 40]
    any_state --> s2: minus [network && host && speed == 80]
    any_state --> s3: minus [network && host && speed == 120]
    any_state --> s4: minus [network && host]
    s0 --> s1: plus [!network]
    s1 --> s2: plus [!network]
    s2 --> s3: plus [!network]
    s3 --> s4: plus [!network]
    s4 --> s4: plus [!network]
    s4 --> s3: minus [!network]
    s3 --> s2: minus [!network]
    s2 --> s1: minus [!network]
    s1 --> s0: minus [!network]
    s0 --> s0: minus [!network]
    any_state --> any_state: plus [network && !host]
    any_state --> any_state: minus [network && !host]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Level 0 | `0` | normal | Slowest game speed (io_OptGameSpeed 0). |  |
| Level 1 | `1` | normal | Slow game speed (io_OptGameSpeed 40). |  |
| Level 2 | `2` | initial | Middle game speed (io_OptGameSpeed 80). |  |
| Level 3 | `3` | normal | Fast game speed (io_OptGameSpeed 120). |  |
| Level 4 | `4` | normal | Fastest game speed (io_OptGameSpeed 160). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | plus | `network && host && speed == 0` | Level 0 | Network host: the speed-up request goes to the server and the local setting is left alone. |  | `cm_RequestIncreaseGameSpeed` | `main_HandleHotkeyAction.c:49` |
| 1 | any state | plus | `network && host && speed == 40` | Level 1 | Network host: the speed-up request goes to the server and the local setting is left alone. |  | `cm_RequestIncreaseGameSpeed` | `main_HandleHotkeyAction.c:49` |
| 2 | any state | plus | `network && host && speed == 80` | Level 2 | Network host: the speed-up request goes to the server and the local setting is left alone. |  | `cm_RequestIncreaseGameSpeed` | `main_HandleHotkeyAction.c:49` |
| 3 | any state | plus | `network && host && speed == 120` | Level 3 | Network host: the speed-up request goes to the server and the local setting is left alone. |  | `cm_RequestIncreaseGameSpeed` | `main_HandleHotkeyAction.c:49` |
| 4 | any state | plus | `network && host` | Level 4 | Network host: the speed-up request goes to the server and the local setting is left alone. |  | `cm_RequestIncreaseGameSpeed` | `main_HandleHotkeyAction.c:49` |
| 5 | any state | minus | `network && host && speed == 0` | Level 0 | Network host: the slow-down request goes to the server and the local setting is left alone. |  | `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:52` |
| 6 | any state | minus | `network && host && speed == 40` | Level 1 | Network host: the slow-down request goes to the server and the local setting is left alone. |  | `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:52` |
| 7 | any state | minus | `network && host && speed == 80` | Level 2 | Network host: the slow-down request goes to the server and the local setting is left alone. |  | `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:52` |
| 8 | any state | minus | `network && host && speed == 120` | Level 3 | Network host: the slow-down request goes to the server and the local setting is left alone. |  | `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:52` |
| 9 | any state | minus | `network && host` | Level 4 | Network host: the slow-down request goes to the server and the local setting is left alone. |  | `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:52` |
| 10 | Level 0 | plus | `!network` | Level 1 | Single player: the game runs one step faster. | `speed = 40` | `cm_RequestIncreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:32` |
| 11 | Level 1 | plus | `!network` | Level 2 | Single player: the game runs one step faster. | `speed = 80` | `cm_RequestIncreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:32` |
| 12 | Level 2 | plus | `!network` | Level 3 | Single player: the game runs one step faster. | `speed = 120` | `cm_RequestIncreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:32` |
| 13 | Level 3 | plus | `!network` | Level 4 | Single player: the game reaches its fastest speed. | `speed = 160` | `cm_RequestIncreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:32` |
| 14 | Level 4 | plus | `!network` | Level 4 | At level 4 only the command is sent. |  | `cm_RequestIncreaseGameSpeed` | `main_HandleHotkeyAction.c:32` |
| 15 | Level 4 | minus | `!network` | Level 3 | Single player: the game runs one step slower. | `speed = 120` | `cm_SendDecreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:40` |
| 16 | Level 3 | minus | `!network` | Level 2 | Single player: the game runs one step slower. | `speed = 80` | `cm_SendDecreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:40` |
| 17 | Level 2 | minus | `!network` | Level 1 | Single player: the game runs one step slower. | `speed = 40` | `cm_SendDecreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:40` |
| 18 | Level 1 | minus | `!network` | Level 0 | Single player: the game reaches its slowest speed. | `speed = 0` | `cm_SendDecreaseGameSpeed` `gm_ApplyGameSettings` | `main_HandleHotkeyAction.c:40` |
| 19 | Level 0 | minus | `!network` | Level 0 | At level 0 only the command is sent. |  | `cm_SendDecreaseGameSpeed` | `main_HandleHotkeyAction.c:40` |
| 20 | any state | plus | `network && !host` | same state | A network guest may not change the speed; a status banner tells the player so and nothing is sent. | `banner = 1` | `d2_ShowStatusBanner` | `main_HandleHotkeyAction.c:55` |
| 21 | any state | minus | `network && !host` | same state | A network guest may not change the speed; a status banner tells the player so and nothing is sent. | `banner = 1` | `d2_ShowStatusBanner` | `main_HandleHotkeyAction.c:55` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `plus` | Key 0x4e | The player presses plus on the numeric keypad (scan code 0x4e) to make game time run faster. |
| `minus` | Key 0x4a | The player presses minus on the numeric keypad (scan code 0x4a) to make game time run slower. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `network` | input | bool | 0 |  | Mode bit 0x04. |
| `host` | input | bool | 0 |  | Mode bit 0x10. |
| `speed` | output | int | 80 |  | io_OptGameSpeed. |
| `banner` | output | bool | 0 |  | Status banner txt_TextEntries[0x86] shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_HandleHotkeyAction` | C source | RELOC | GOLDTL `0x005924d0` | [`main_HandleHotkeyAction.c`](../../../../src/Develop/DieGildeAddOn/game/main_HandleHotkeyAction.c) |

## Notes

- The level is not stored. Each call computes it as io_OptGameSpeed / 40 + 0.5 truncated, so the states mirror io_OptGameSpeed, which the options menu can also change.
- A network guest (bit 0x04 without 0x10) gets d2_ShowStatusBanner(txt_TextEntries[0x86]) for either key and no state change (line 55).
- The file's ADDRESS comment lists GoldDETL 0x578180 only. functions.tsv lists GoldTL 0x5924d0 and Gold 0x589fc0 as RELOC.
- Nothing happens while d2_InsideBuildingActive == 1 or without a key (line 21).
