# GOLD resolution fallback

Generated from [`data/runtime/runtime-gold-resolution-fallback.json`](../../data/runtime/runtime-gold-resolution-fallback.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Game window and display device setup](runtime-display-setup.md)

GOLD edition only. main_InitGraphicsAndUi asks DirectDraw which of the three supported 16 bit resolutions exist (800x600, 1024x768, 1152x864) and keeps the configured one when the display has it. Otherwise it falls back to another supported resolution in a fixed order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-gold-resolution-fallback)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD resolution fallback](../../svg/runtime/runtime-gold-resolution-fallback.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not chosen" as s0
    state "Ask DirectDraw for modes" as s1
    state "Pick a resolution" as s2
    state "Resolution fixed" as s3
    state "No usable mode" as s4
    [*] --> s0
    s0 --> s1: init
    s1 --> s4: [!enum_ok]
    s1 --> s4: [!has800 && !has1024 && !has1152]
    s1 --> s2
    s2 --> s3: [configured == 0 && has800]
    s2 --> s3: [configured == 0 && has1024]
    s2 --> s3: [configured == 0]
    s2 --> s3: [configured == 1 && has1024]
    s2 --> s3: [configured == 2 && has1152]
    s2 --> s3: [(configured == 1 || configured == 2) && has800]
    s2 --> s3: [(configured == 1 || configured == 2) && has1024]
    s2 --> s3: [configured == 1 || configured == 2]
    s2 --> s3
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not chosen |  | initial | No resolution has been picked yet. |  |
| Ask DirectDraw for modes |  | choice | The display modes with 16 bit colour are listed and three flags record which supported sizes exist. | [GOLD DirectDraw display mode probe](runtime-dd-display-mode-enum.md) |
| Pick a resolution |  | choice | The configured index is checked against the three flags. |  |
| Resolution fixed |  | final | When the index changed, screen width and height are read from the size table at 0x0062d7b8. A kept index leaves the configured width and height as they are (jump to 0x00531e0b). |  |
| No usable mode |  | final | The display offers none of the three sizes in 16 bit, or DirectDraw is missing. The function returns 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not chosen | init |  | Ask DirectDraw for modes | Before the window is sized the game checks what the display can do. | `chosen = -1`<br>`ret = 0` | `io_LoadIniSettings` `dd_EnumerateDisplayModes` | `0x00531cb0` |
| 1 | Ask DirectDraw for modes | automatic | `!enum_ok` | No usable mode | DirectDraw could not be created, so no mode list exists. |  |  | `0x00531d7d` |
| 2 | Ask DirectDraw for modes | automatic | `!has800 && !has1024 && !has1152` | No usable mode | None of the three supported sizes is available. |  |  | `0x00531d9d` |
| 3 | Ask DirectDraw for modes | automatic |  | Pick a resolution | At least one supported size exists. |  |  | `0x00531d9d` |
| 4 | Pick a resolution | automatic | `configured == 0 && has800` | Resolution fixed | The player's 800x600 setting is supported and kept. | `chosen = 0`<br>`ret = 1` |  | `0x00531dae` |
| 5 | Pick a resolution | automatic | `configured == 0 && has1024` | Resolution fixed | 800x600 is configured but missing: 1024x768 is used. | `chosen = 1`<br>`ret = 1` |  | `0x00531db4` |
| 6 | Pick a resolution | automatic | `configured == 0` | Resolution fixed | 800x600 is configured and only 1152x864 exists. | `chosen = 2`<br>`ret = 1` |  | `0x00531de4` |
| 7 | Pick a resolution | automatic | `configured == 1 && has1024` | Resolution fixed | The player's 1024x768 setting is supported and kept. | `chosen = 1`<br>`ret = 1` |  | `0x00531dbe` |
| 8 | Pick a resolution | automatic | `configured == 2 && has1152` | Resolution fixed | The player's 1152x864 setting is supported and kept. | `chosen = 2`<br>`ret = 1` |  | `0x00531dcc` |
| 9 | Pick a resolution | automatic | `(configured == 1 \|\| configured == 2) && has800` | Resolution fixed | The configured size is missing: the fallback starts at the smallest size, 800x600. | `chosen = 0`<br>`ret = 1` |  | `0x00531dd8` |
| 10 | Pick a resolution | automatic | `(configured == 1 \|\| configured == 2) && has1024` | Resolution fixed | Fallback second choice, 1024x768. | `chosen = 1`<br>`ret = 1` |  | `0x00531db4` |
| 11 | Pick a resolution | automatic | `configured == 1 \|\| configured == 2` | Resolution fixed | Fallback last choice, 1152x864. | `chosen = 2`<br>`ret = 1` |  | `0x00531de4` |
| 12 | Pick a resolution | automatic |  | Resolution fixed | An index other than 0, 1 or 2 is used as it is, without a check. | `chosen = configured`<br>`ret = 1` |  | `0x00531dc4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | main_InitGraphicsAndUi(mode) | GOLD client start reaches the display setup. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enum_ok` | input | bool | 1 |  | dd_EnumerateDisplayModes could reach DirectDraw. |
| `configured` | input | int | 1 | 0 = 800x600, 1 = 1024x768, 2 = 1152x864 | Resolution index stored at 0x006f2f94, from the player's settings. |
| `has800` | input | bool | 1 |  | dd_HasMode800x600. |
| `has1024` | input | bool | 1 |  | dd_HasMode1024x768. |
| `has1152` | input | bool | 0 |  | dd_HasMode1152x864. |
| `chosen` | output | int | -1 | 0 = 800x600, 1 = 1024x768, 2 = 1152x864, -1 = none | Resolution index the game starts with, -1 when none. |
| `ret` | output | int | 0 |  | 0 when the function gave up at this step. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_InitGraphicsAndUi` | native disassembly | SIZE_MISMATCH | GOLD `0x00531cb0` | [`main_ShutdownClientSubsystems.c`](../../../../src/Develop/DieGildeAddOn/game/main_ShutdownClientSubsystems.c) |

## Sub-machines

- [GOLD DirectDraw display mode probe](runtime-dd-display-mode-enum.md): GOLD edition only. dd_EnumerateDisplayModes clears three flags, makes sure a DirectDraw object exists, and lets DirectDraw call dd_EnumVideoModesCallback once per display mode. The callback sets a flag for each of the sizes 800x600, 1024x768 and 1152x864 that exists as an RGB mode with the requested colour depth.

## Notes

- main_InitGraphicsAndUi is SIZE_MISMATCH. The branch layout above was read from the native GOLD code. The chosen index is stored back at 0x00531de6.
- The rest of main_InitGraphicsAndUi (window sizing, driver start, d2_Open) was compared with the C only at the level of the call order and is not modeled here. The GOLDTL counterpart of that part is runtime-display-setup.
- The function lives in Units/vfs/main_ShutdownClientSubsystems.c because of its address.
