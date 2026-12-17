# math64.dll copy protection probe

Generated from [`data/app/app-rainier-protection-check.json`](../../data/app/app-rainier-protection-check.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md)

main_RunRainierProtectionCheck loads math64.dll, calls its export _Rainier@0 and checks the returned number with a small fixed calculation. main_VerifyMath64Protection ends the process with exit(-1) when the check fails.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-rainier-protection-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![math64.dll copy protection probe](../../svg/app/app-rainier-protection-check.svg)

```mermaid
stateDiagram-v2
    state "Not checked" as s0
    state "math64.dll loaded" as s1
    state "Value received" as s2
    state "Check passed" as s3
    state "Check failed" as s4
    [*] --> s0
    s0 --> s1: run [dll_found]
    s0 --> s4: run
    s1 --> s2: run [export_found]
    s1 --> s4: run
    s2 --> s3: run [value * 3 + 0x14 - 0x177d == 10]
    s2 --> s4: run
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not checked |  | initial | The check has not run yet in this process. |  |
| math64.dll loaded |  | normal | The protection library is in memory. |  |
| Value received |  | normal | _Rainier@0 returned its number. |  |
| Check passed |  | final | The library is released and the game starts normally. |  |
| Check failed |  | final | The caller ends the program. When the DLL is missing the player first sees a German message box asking to close antivirus programs and start Die Gilde Gold-Edition again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not checked | run | `dll_found` | math64.dll loaded | The library was found next to the game. |  | `LoadLibraryA` | `main_RunRainierProtectionCheck.c:23` |
| 1 | Not checked | run |  | Check failed | The library is missing or blocked; an error box with the title Fehler is shown. | `ret = -1` | `MessageBoxA` | `main_RunRainierProtectionCheck.c:52` |
| 2 | math64.dll loaded | run | `export_found` | Value received | The check function is called. |  |  | `main_RunRainierProtectionCheck.c:35` |
| 3 | math64.dll loaded | run |  | Check failed | The library has no _Rainier@0 export, so it is not the expected file. | `ret = -1` | `FreeLibrary` | `main_RunRainierProtectionCheck.c:28` |
| 4 | Value received | run | `value * 3 + 0x14 - 0x177d == 10` | Check passed | The value matches: three times the value must equal 0x1773, so the expected return is 0x7d1 (2001). | `ret = 0` | `FreeLibrary` | `main_RunRainierProtectionCheck.c:49` |
| 5 | Value received | run |  | Check failed | The value is wrong. The library stays loaded on this path. | `ret = -1` |  | `main_RunRainierProtectionCheck.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | Next step | The next step of the copy protection check runs during program start. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `dll_found` | input | bool | 1 |  | LoadLibraryA("math64.dll") succeeded. |
| `export_found` | input | bool | 1 |  | GetProcAddress("_Rainier@0") succeeded. |
| `value` | input | int | 2000 |  | Number returned by _Rainier@0. |
| `ret` | output | int | 1 |  | Return value: 0 passed, -1 failed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunRainierProtectionCheck` | C source | RELOC | GOLDTL `0x00544a90` | [`main_RunRainierProtectionCheck.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunRainierProtectionCheck.c) |

## Notes

- The function is compiled without optimisation (#pragma optimize off), which is why the arithmetic is kept as written: j ends as 0x3e7 + 10 * 100 + 0xf9e + 0x10 = 0x177d.
- The default of the value input (0x7d0) fails the check; 0x7d1 passes.
- Only GoldTL has this function (0x544a90). Its only caller is main_VerifyMath64Protection (call at 0x00544c30), and that function has no call, jump or data reference in GoldTL (byte scan), so the protection check is probably never run.
