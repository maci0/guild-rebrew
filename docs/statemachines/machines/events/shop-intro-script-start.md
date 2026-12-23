# Shop greeting script start

Generated from [`data/events/shop-intro-script-start.json`](../../data/events/shop-intro-script-start.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md)

evt_StartShopIntroScript starts the Einkauf (purchase) script of a shop when a visitor walks in: the scene in which the shopkeeper greets the customer. It finds the building owner among the characters present in the scene, builds the script path locations\<name>\Einkauf_<name>.esc from the building or object prototype name, ends a script the owner may still be running and starts the new one with the owner's scene record and the greeting sound callback.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/shop-intro-script-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Shop greeting script start](../../svg/events/shop-intro-script-start.svg)

```mermaid
stateDiagram-v2
    state "No greeting requested" as s0
    state "Check owner and visitor" as s1
    state "Find the script file" as s2
    state "Load the script" as s3
    state "No greeting" as s4
    state "Script did not load" as s5
    state "Greeting script running" as s6
    [*] --> s0
    s0 --> s1: visit
    s1 --> s4: [!owner_present]
    s1 --> s4: [!owner_ready]
    s1 --> s4: [!visitor_match]
    s1 --> s2
    s2 --> s4: [!file_exists]
    s2 --> s3
    s3 --> s5: [!load_ok]
    s3 --> s6: [old_script]
    s3 --> s6
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No greeting requested |  | initial | Nobody has entered the shop. |  |
| Check owner and visitor |  | choice | The owner must be present in the scene, be in a usable state and, if a visitor is given, be assigned to that visitor. |  |
| Find the script file |  | choice | The path of the Einkauf script is built and looked up. |  |
| Load the script |  | choice | The script file is loaded into a slot. |  |
| No greeting |  | final | No script is started and evt_ShopIntroScriptId is not changed. |  |
| Script did not load |  | final | The file exists but could not be loaded. evt_ShopIntroScriptId is set to -1. |  |
| Greeting script running |  | final | The Einkauf script runs. Its id is stored in the owner's scene record and in evt_ShopIntroScriptId. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No greeting requested | visit |  | Check owner and visitor | The owner of the visited building is looked up. |  | `gm_FindBuildingOwner` | `evt_StartShopIntroScript.c:36` |
| 1 | Check owner and visitor | automatic | `!owner_present` | No greeting | The shopkeeper is not in the scene, so nobody can greet. |  |  | `evt_StartShopIntroScript.c:50` |
| 2 | Check owner and visitor | automatic | `!owner_ready` | No greeting | The owner's character state byte is 0 or 1. What these two values stand for is not visible here. |  |  | `evt_StartShopIntroScript.c:54` |
| 3 | Check owner and visitor | automatic | `!visitor_match` | No greeting | The owner is busy with a different visitor. |  |  | `evt_StartShopIntroScript.c:57` |
| 4 | Check owner and visitor | automatic |  | Find the script file | The script name comes from the building prototype when the first argument is a building, otherwise from the visitor's object prototype. |  | `gm_CheckEntityType` | `evt_StartShopIntroScript.c:72` |
| 5 | Find the script file | automatic | `!file_exists` | No greeting | This shop type has no greeting script. |  | `vfs_LookupPath` | `evt_StartShopIntroScript.c:90` |
| 6 | Find the script file | automatic |  | Load the script | The script file is there and gets loaded. |  | `evt_LoadScript` | `evt_StartShopIntroScript.c:94` |
| 7 | Load the script | automatic | `!load_ok` | Script did not load | Loading failed, so the greeting id is marked empty. | `shop_script = 0` |  | `evt_StartShopIntroScript.c:114` |
| 8 | Load the script | automatic | `old_script` | Greeting script running | The owner was still playing another script. That one is ended first, then the greeting starts. | `shop_script = 1` | `evt_FindScriptById` `evt_RequestScriptExit` `evt_CallScriptFunction` | `evt_StartShopIntroScript.c:100` |
| 9 | Load the script | automatic |  | Greeting script running | The greeting starts with two arguments: the owner's scene record and the function d3snd_PlayShopFavorGreeting. | `shop_script = 1` | `evt_CallScriptFunction` | `evt_StartShopIntroScript.c:103` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | evt_StartShopIntroScript(building, visitor) | A customer enters a shop and the shopkeeper should greet him. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_present` | input | bool | 1 |  | The building owner is one of the 32 characters in ch_ContextCharacters. |
| `owner_ready` | input | bool | 1 |  | The owner's character byte at +8 is greater than 1. |
| `visitor_match` | input | bool | 1 |  | No visitor was given, or the owner's scene record (+0x184) field +0x30 equals the visitor's entity id. |
| `file_exists` | input | bool | 1 |  | The script path exists in the virtual file system. |
| `load_ok` | input | bool | 1 |  | The greeting script could be loaded into a script slot. |
| `old_script` | input | bool | 0 |  | The owner's scene record names a script id (+0x28 != -1) that is still loaded. |
| `shop_script` | output | bool | 0 |  | evt_ShopIntroScriptId holds a script id (1) or -1 (0). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_StartShopIntroScript` | C source | RELOC | GOLDTL `0x00515c60` | [`evt_StartShopIntroScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_StartShopIntroScript.c) |

## Notes

- The path format string is %slocations\%s\Einkauf_%s.esc, read from the binary. The name passed twice is the prototype address plus 1, the name field of the prototype record.
- The script's field +0xc94 is set to the owner's scene record; evt_RequestScriptExit later resets that record's script id (+0x28) to -1.
- The result of evt_CallScriptFunction is not checked. If the script fails to parse, has no main or main does not take two parameters, the script id is still written to the owner's scene record and evt_ShopIntroScriptId (lines 111-113); on a parameter count mismatch the script has already been asked to exit, which frees it when it has no exit function.
- In the non building branch a null object prototype pointer falls back to a zero local; that path formats from address 1 and looks like dead code.
