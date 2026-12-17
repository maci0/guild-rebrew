# Special object use dispatcher

Generated from [`data/game-rules/special-object-use.json`](../../data/game-rules/special-object-use.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

Runs one use of a special object (potions, gifts, tools of mischief). gm_UseSpecialObject looks the object id up in gm_SpecialObjectOffers, refuses it when the user already carries one of the entry's blocking flags, calls the entry's effect handler and, when the effect succeeds, sets the entry's flags on the user, starts the reuse timer or consumes the object, records the entry's crime and shows the result text to the player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/special-object-use)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Special object use dispatcher](../../svg/game-rules/special-object-use.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Check request" as s1
    state "Run effect" as s2
    state "Settle use" as s3
    [*] --> s0
    s0 --> s1: use
    s1 --> s0: [!args_ok]
    s1 --> s0: [!known]
    s1 --> s0: [blocked]
    s1 --> s2
    s2 --> s3: [!has_effect || effect_ok]
    s2 --> s0
    s3 --> s0: [reuse_delay != 0]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No use is in progress. |  |
| Check request |  | choice | The arguments, the offer entry and the user's blocking flags are checked. |  |
| Run effect |  | choice | The entry's effect handler runs and may open a target picker for the player. |  |
| Settle use |  | choice | The effect happened: flags, timer or consumption, crime and result text are applied. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | use |  | Check request | Someone tries to use a special object. | `timed = 0`<br>`consumed = 0` |  | `gm_UseSpecialObject.c:55` |
| 1 | Check request | automatic | `!args_ok` | Idle | The call is missing the user, the command or the object record and does nothing. | `ret = -3` |  | `gm_UseSpecialObject.c:56` |
| 2 | Check request | automatic | `!known` | Idle | The object is not a special object with an entry in the offer table. | `ret = -4` | `gm_LookupSpecialObject` | `gm_UseSpecialObject.c:67` |
| 3 | Check request | automatic | `blocked` | Idle | An effect of the same kind is still active on the user, so the object cannot be used again yet. | `ret = -5` |  | `gm_UseSpecialObject.c:70` |
| 4 | Check request | automatic |  | Run effect | The use is allowed. Request field +0xc (show result text) is set to 1, except for object 0x175, where it is 1 only on a roll of 0.66 or more. |  |  | `gm_UseSpecialObject.c:72` |
| 5 | Run effect | automatic | `!has_effect \|\| effect_ok` | Settle use | The effect handler returned nonzero, or the entry has no handler and counts as used (return value 1); gm_UseSpecialObject returns the handler's value. | `ret = 1` |  | `gm_UseSpecialObject.c:73` |
| 6 | Run effect | automatic |  | Idle | The effect handler declined, for example because no target was picked. The object is kept and nothing else changes. | `ret = 0` |  | `gm_UseSpecialObject.c:74` |
| 7 | Settle use | automatic | `reuse_delay != 0` | Idle | A reusable object is kept: its reuse delay, active flag and the current game time are written to the object, the entry's flags go onto the user, a crime is recorded if the entry has one, and the player sees the result text. | `timed = 1` | `d2_DispatchTutorialInput` `cm_RequestChangeBits` `cm_RequestChangeAttribute` `gm_TryRecordCrime` `d2_ShowUseObjDialog` | `gm_UseSpecialObject.c:84` |
| 8 | Settle use | automatic |  | Idle | A single-use object is used up: one unit leaves the user's inventory, the entry's flags go onto the user, a crime is recorded if the entry has one, and the player sees the result text. | `consumed = 1` | `d2_DispatchTutorialInput` `cm_RequestChangeBits` `cm_SendSellObjekt` `gm_TryRecordCrime` `d2_ShowUseObjDialog` | `gm_UseSpecialObject.c:108` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `use` | gm_UseSpecialObject() | A player confirms the use dialog (d2_ConfirmUseObjekt) or an AI routine decides to use an object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `args_ok` | input | bool | 1 |  | The user entity, the command and the command's object record are all present. When one is missing the call returns -1, -2 or -3. |
| `known` | input | bool | 1 |  | gm_LookupSpecialObject found the object id in gm_SpecialObjectOffers (66 entries). |
| `blocked` | input | bool | 0 |  | The user's flag word at +0x1ec already holds one of the entry's flag bits, so an effect that may only be active once is still running. |
| `has_effect` | input | bool | 1 |  | The entry names an effect handler (the gm_Obj* and gm_UseSkillModifier* functions). Entries without one always succeed. |
| `effect_ok` | input | bool | 1 |  | Return value of the effect handler. 0 means the use did not happen, for example the player closed the target picker. |
| `reuse_delay` | input | int | 4320 | 0..100000 | Entry reuse delay in game minutes (4320 is three days). 0 means the object is used up. |
| `timed` | output | bool | 0 |  | Object +0x20 and +0x21 were set with the delay at +0x1c and the game time stamp at +0x2d; timed-object-expiry later counts it down. |
| `consumed` | output | bool | 0 |  | One unit of the object was taken from the user by cm_SendSellObjekt. |
| `ret` | output | int | 0 | 0 = effect declined, 1 = used, -5 = blocked by an active flag, -4 = unknown object id, -3 = missing argument | Return value of gm_UseSpecialObject. -1 to -3 all mean a missing argument; after a successful effect it is the handler's own nonzero return value, modelled as 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UseSpecialObject` | C source | RELOC | GOLDTL `0x005dbf10` | [`gm_UseSpecialObject.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UseSpecialObject.c) |

## Notes

- The effect handlers are listed per object id in gm_SpecialObjectOffers (offer_tables.c). Their coverage rows point to this machine.
- The player's result dialog d2_ShowUseObjDialog opens only when the user is kind 6 and the handler did not set cmd->done; handlers that show their own dialog set it. With field +0xc at 0 (object 0x175 after a failed roll) the dialog still opens, but text 0xfe8 is not formatted into its buffer, so it shows whatever the uninitialised stack buffer holds.
- Flags written by the entry (cm_RequestChangeBits on +0x1ec) are the same bits tested as blocked on the next use.
