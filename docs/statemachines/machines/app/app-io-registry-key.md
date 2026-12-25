# Registry key handle for display settings

Generated from [`data/app/app-io-registry-key.json`](../../data/app/app-io-registry-key.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

io_OpenRegistryKey(sub, mode) opens Software\Ahead Entertainment\<sub> under HKEY_CURRENT_USER for reading (mode 1) or creates it for writing (mode 2); io_CloseRegistryKey closes the handle. The display setup dialogs use the pair to store the chosen graphics device and mode.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-registry-key)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Registry key handle for display settings](../../svg/app/app-io-registry-key.svg)

```mermaid
stateDiagram-v2
    state "No key open" as s0
    state "Open for reading" as s1
    state "Open for writing" as s2
    [*] --> s0
    s0 --> s1: open [mode == 1 && api_ok]
    s0 --> s2: open [mode == 2 && api_ok]
    s0 --> s0: open
    s1 --> s0: close
    s2 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No key open |  | initial | The caller holds no registry handle. |  |
| Open for reading | `1` | normal | Stored display settings can be read. The key must already exist. |  |
| Open for writing | `2` | normal | The chosen graphics device and mode can be stored. The key is created if it does not exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No key open | open | `mode == 1 && api_ok` | Open for reading | The settings key exists and is opened with KEY_READ. | `ret = 1` | `RegOpenKeyExA` | `io_OpenRegistryKey.c:16` |
| 1 | No key open | open | `mode == 2 && api_ok` | Open for writing | The settings key is opened or created with KEY_WRITE. | `ret = 1` | `RegCreateKeyExA` | `io_OpenRegistryKey.c:19` |
| 2 | No key open | open |  | No key open | The key is missing on a first start, the call failed, or the mode is neither 1 nor 2. The caller gets -1 and falls back to defaults. | `ret = -1` |  | `io_OpenRegistryKey.c:28` |
| 3 | Open for reading | close |  | No key open | The display settings have been read and the registry key is closed. |  | `RegCloseKey` | `io_CloseRegistryKey.c:10` |
| 4 | Open for writing | close |  | No key open | The display settings have been stored and the registry key is closed. |  | `RegCloseKey` | `io_CloseRegistryKey.c:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | io_OpenRegistryKey() | Display configuration code asks for the settings key of the game in the Windows registry. |
| `close` | io_CloseRegistryKey() | The caller has finished reading or writing settings and returns the handle. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 1 = read, 2 = create and write | Second argument. |
| `api_ok` | input | bool | 1 |  | The registry call returned 0. |
| `ret` | output | int | 0 |  | Return value: the key handle (shown as 1) or -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_OpenRegistryKey` | C source | RELOC | GOLDTL `0x004112b0` | [`io_OpenRegistryKey.c`](../../../../src/Develop/DieGildeAddOn/game/io_OpenRegistryKey.c) |
| `io_CloseRegistryKey` | C source | RELOC | GOLDTL `0x00411340` | [`io_CloseRegistryKey.c`](../../../../src/Develop/DieGildeAddOn/game/io_CloseRegistryKey.c) |

## Notes

- io_CloseRegistryKey forwards its argument to the import table slot (0x662010 in GoldTL, 0x615010 in GoldDETL, 0x5eb008 in Gold). The import tables of all three programs name each slot ADVAPI32.dll RegCloseKey.
- io_OpenRegistryKey.c carries only a GoldDETL ADDRESS comment; functions.tsv lists it as RELOC in all three client editions.
- Callers are the d3 and dd display configuration functions (d3_ReadRegistryConfig, d3_WriteRegistrySettings, dd_ShowDeviceSelectionDialog and others), outside this slice.
