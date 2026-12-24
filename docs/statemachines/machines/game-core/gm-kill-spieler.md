# gm_KillSpieler steps

Generated from [`data/game-core/gm-kill-spieler.json`](../../data/game-core/gm-kill-spieler.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md)

What happens when a character dies or is deleted. The first part marks the death and cleans up what the person held. The removeMode argument then decides whether the record stays for the family tree or is erased together with every reference to it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-kill-spieler)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![gm_KillSpieler steps](../../svg/game-core/gm-kill-spieler.svg)

```mermaid
stateDiagram-v2
    state "Mark as dead" as s0
    state "Drop crime records" as s1
    state "Drop belongings" as s2
    state "Leave scene, home and work" as s3
    state "Keep or erase" as s4
    state "Forget in all families" as s5
    state "Erase the slot" as s6
    state "Dead, data kept" as s7
    state "Slot free" as s8
    [*] --> s0
    s0 --> s1: step [!was_dead && is_client]
    s0 --> s2: step
    s1 --> s2: step
    s2 --> s3: step [is_client]
    s2 --> s4: step [!is_client]
    s3 --> s4: step
    s4 --> s7: [mode == 0]
    s4 --> s5
    s5 --> s6: step
    s6 --> s8: step
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Mark as dead |  | initial | A living person gets health 0, the current year as year of death and role 0xf. Offices are cleared on the servers, pending actions on the clients. |  |
| Drop crime records |  | normal | Client only. Crime records (Straftat) about the dead person are deleted with their evidence. If the local player's dynasty held evidence, the player is told that the case has lapsed. |  |
| Drop belongings |  | normal | Everything the person carried is discarded. |  |
| Leave scene, home and work |  | normal | Client only. The 3D figure is destroyed, the home loses one resident and the links to home and workplace are cut. |  |
| Keep or erase |  | choice | The caller decides whether the dead person stays in the records. |  |
| Forget in all families |  | normal | The population counter drops and every slot that names this person as parent, spouse or child gets -1 instead. |  |
| Erase the slot |  | normal | The 0x21c bytes are zeroed, the id becomes 0xffff and the eight relation ids become -1. |  |
| Dead, data kept |  | final | The person is dead and remains readable for family trees. |  |
| Slot free |  | final | No trace of the person is left. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Mark as dead | step | `!was_dead && is_client` | Drop crime records | A living person dies on a client. |  | `gm_CleanupPlayerActions` | `gm_KillSpieler:20` |
| 1 | Mark as dead | step |  | Drop belongings | On a server the death is recorded and offices are cleared. An already dead person skips this part. |  | `gm_InitEntityIfValid` | `SERVER.gm_KillSpieler:12` |
| 2 | Drop crime records | step |  | Drop belongings | Cases against the dead are closed. |  | `he_NotifyStraftatExpired` | `gm_KillSpieler:38` |
| 3 | Drop belongings | step | `is_client` | Leave scene, home and work | The inventory is gone. The client continues with the visible world. |  | `gm_FreeObjectListRecursive` | `gm_KillSpieler:63` |
| 4 | Drop belongings | step | `!is_client` | Keep or erase | The dead person's belongings are gone. On the server nothing visible has to be removed. |  | `gm_FreeObjectListRecursive` | `SERVER.gm_KillSpieler:18` |
| 5 | Leave scene, home and work | step |  | Keep or erase | The figure disappears from the town and the house has room for someone else. |  | `ch_DestroyCharacter` | `gm_KillSpieler:64` |
| 6 | Keep or erase | automatic | `mode == 0` | Dead, data kept | The dead person stays on record for the family tree. |  |  | `gm_KillSpieler:108` |
| 7 | Keep or erase | automatic |  | Forget in all families | The person is to be erased, together with every reference to him or her. |  |  | `gm_KillSpieler:76` |
| 8 | Forget in all families | step |  | Erase the slot | Relatives no longer point at the person. |  |  | `gm_KillSpieler:80` |
| 9 | Erase the slot | step |  | Slot free | The slot can hold a new person. | `erased = 1` |  | `gm_KillSpieler:93` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `was_dead` | input | bool | 0 |  | The role byte is already 0xf. |
| `is_client` | input | bool | 1 |  | Client build (GOLDTL, GOLDDETL). |
| `mode` | input | int | 0 | 0..2 | removeMode: 0 keeps the record, 1 and 2 erase it. |
| `erased` | output | bool | 0 |  | The slot was wiped and its id set to 0xffff. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_KillSpieler` | C source | RELOC | GOLDTL `0x00506ab0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_KillSpieler` | C source | RELOC | SERVER `0x10017fb0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Server body: SERVER.gm_KillSpieler:1-59. Client body: gm_KillSpieler:1-109. Rows: GOLDDE 0x00503c60, GOLDTL 0x00506ab0, GOLDDETL 0x004f1e30, SERVER 0x10017fb0 and SERVERDE 0x100166c0. GOLD has the client body at 0x00503c60 (540 bytes); its row there carries no name.
- The 'permanently' and 'holding data' messages are formatted into a local buffer and never output.
