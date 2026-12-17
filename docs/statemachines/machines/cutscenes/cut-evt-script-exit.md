# Ending waiting gfx scripts

Generated from [`data/cutscenes/cut-evt-script-exit.json`](../../data/cutscenes/cut-evt-script-exit.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Cutscene queue scheduler](cut-cutscene-scheduler.md) / [Playing one cutscene](cut-execute-cutscene.md)

When a cutscene is cleaned up, all gfx scripts (scripted camera moves and actor animations) that are still waiting are told to finish. The view shows one of the 128 script slots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-evt-script-exit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Ending waiting gfx scripts](../../svg/cutscenes/cut-evt-script-exit.svg)

```mermaid
stateDiagram-v2
    state "Script present" as s0
    state "Playing the exit part" as s1
    state "Slot free" as s2
    [*] --> s0
    s0 --> s1: cleanup [active && state == -2 && has_exit]
    s0 --> s2: cleanup [active && state == -2]
    s0 --> s0: cleanup
    s1 --> s2: exit-done
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Script present |  | initial | The script is loaded and holds its place on the stage. |  |
| Playing the exit part |  | normal | The script performs its closing part. |  |
| Slot free |  | final | The script is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Script present | cleanup | `active && state == -2 && has_exit` | Playing the exit part | The scene is over and the script may leave the stage in an orderly way. |  | `evt_RequestScriptExit` | `cut_ExitPendingEvtScripts.c:25` |
| 1 | Script present | cleanup | `active && state == -2` | Slot free | The script has no closing part and is removed at once. |  | `evt_RequestScriptExit` | `evt_RequestScriptExit.c:37` |
| 2 | Script present | cleanup |  | Script present | The script is not waiting, so it is left alone. |  |  | `cut_ExitPendingEvtScripts.c:25` |
| 3 | Playing the exit part | exit-done |  | Slot free | A later evt_RequestScriptExit call for the script (from the script itself through ecmd_ExitScript, or from another stop command) finds mask 2 set and frees it. |  |  | `evt_RequestScriptExit.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `cleanup` | Scene cleanup | The cutscene ends and cleans up its stage. |
| `exit-done` | Exit section finished | The script has played its closing part. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `active` | input | bool | 1 |  | Script flags (+0x124) mask 1, evt_SCRIPT_RUNNING. Only slots with an id other than -1 are examined. |
| `state` | input | int | -2 | 0 = running, -2 = waits until somebody ends it | Wait state of the script. |
| `has_exit` | input | bool | 1 |  | The script has an "exit" definition and its exit was not requested before (flags mask 2 clear). Otherwise evt_RequestScriptExit frees the script at once. The exit section starts running in the same call (evt_RunGfxScript). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_ExitPendingEvtScripts` | C source | RELOC | GOLDTL `0x004e4640` | [`cut_ExitPendingEvtScripts.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ExitPendingEvtScripts.c) |
| `evt_RequestScriptExit` | C source | RELOC | GOLDTL `0x00428720` | [`evt_RequestScriptExit.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RequestScriptExit.c) |
