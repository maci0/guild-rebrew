# Event scripts overview

Generated from [`data/events/events-overview.json`](../../data/events/events-overview.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md)

The script engine that plays scripted scenes such as shop greetings, and the scripts the game starts through it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/events-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 4 | 6 |  |

![Event scripts overview](../../svg/events/events-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No script running" as s0
    state "Event script slot lifecycle" as s1
    state "Shop greeting script start" as s2
    state "Town chronicle reader" as s3
    [*] --> s0
    s0 --> s1: to-script-slot-lifecycle
    s1 --> s0: done
    s0 --> s2: to-shop-intro-script-start
    s2 --> s0: done
    s0 --> s3: to-history-text-reader
    s3 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No script running |  | initial | No script slot is in use. |  |
| Event script slot lifecycle |  | normal | The event script engine runs the .esc scripts that drive cutscenes, shop greetings and scripted building scenes. It owns 128 script slots of 0xc98 bytes. | [Event script slot lifecycle](script-slot-lifecycle.md) |
| Shop greeting script start |  | normal | evt_StartShopIntroScript starts the Einkauf (purchase) script of a shop when a visitor walks in: the scene in which the shopkeeper greets the customer. | [Shop greeting script start](shop-intro-script-start.md) |
| Town chronicle reader |  | normal | Each town has a history text file (historie\text_H_<town>) with dated entries. | [Town chronicle reader](history-text-reader.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No script running | to-script-slot-lifecycle |  | Event script slot lifecycle | The game starts, steps or ends a script. |  |  |  |
| 1 | Event script slot lifecycle | done |  | No script running | Event script slot lifecycle has finished its step and control returns to the caller. |  |  |  |
| 2 | No script running | to-shop-intro-script-start |  | Shop greeting script start | A visitor walks into a shop. |  |  |  |
| 3 | Shop greeting script start | done |  | No script running | Shop greeting script start has finished its step and control returns to the caller. |  |  |  |
| 4 | No script running | to-history-text-reader |  | Town chronicle reader | The date moves on and the game looks for the next entry in the history file of the town. |  |  |  |
| 5 | Town chronicle reader | done |  | No script running | Town chronicle reader has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-script-slot-lifecycle` | Event script slot lifecycle | The game starts, steps or ends a script: Event script slot lifecycle. |
| `to-shop-intro-script-start` | Shop greeting script start | A visitor walks into a shop: Shop greeting script start. |
| `to-history-text-reader` | Town chronicle reader | The date moves on and the game looks for the next entry in the history file of the town: Town chronicle reader. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_AllocScriptEngineBuffers` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00429920` | [`evt_AllocScriptEngineBuffers.c`](../../../../src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c) |
| `evt_StartShopIntroScript` | C source | RELOC | GOLDTL `0x00515c60` | [`evt_StartShopIntroScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_StartShopIntroScript.c) |
| `hst_LoadHistoryText` | C source | RELOC | GOLDTL `0x004b1e60` | [`hst_LoadHistoryText.c`](../../../../src/Develop/DieGildeAddOn/game/hst_LoadHistoryText.c) |

## Sub-machines

- [Event script slot lifecycle](script-slot-lifecycle.md): The event script engine runs the .esc scripts that drive cutscenes, shop greetings and scripted building scenes. It owns 128 script slots of 0xc98 bytes. A slot is free (id -1), loaded, running (flag bit 1 at +0x124), parked on a blocking command (+0xc60 set) or running its exit function (flag bits 1 and 2). ProcessActiveContexts steps every running slot once per call through evt_RunGfxScript.
- [Shop greeting script start](shop-intro-script-start.md): evt_StartShopIntroScript starts the Einkauf (purchase) script of a shop when a visitor walks in: the scene in which the shopkeeper greets the customer. It finds the building owner among the characters present in the scene, builds the script path locations\<name>\Einkauf_<name>.esc from the building or object prototype name, ends a script the owner may still be running and starts the new one with the owner's scene record and the greeting sound callback.
- [Town chronicle reader](history-text-reader.md): Each town has a history text file (historie\text_H_<town>) with dated entries. An entry is three labels: the date, the text shown to the player and a command line with effects on the town. hst_HistoryTextActive says whether the chronicle can still be read; the cursor moves forward through the entries as the years pass.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
