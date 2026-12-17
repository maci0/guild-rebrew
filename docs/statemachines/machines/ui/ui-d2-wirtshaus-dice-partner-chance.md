# Wirtshaus dice partner chance

Generated from [`data/ui/ui-d2-wirtshaus-dice-partner-chance.json`](../../data/ui/ui-d2-wirtshaus-dice-partner-chance.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md) / [Wirtshaus (tavern) contact menu](ui-d2-wirtshaus-contact-menu.md)

When the player opens the dice table in the Wirtshaus (tavern), d2_ShowWirtshausDialog decides whether a guest offers a game of 17. The chance is a float at +0x5c of the player's dynasty record (gm_GetEntityTableEntry, 16 records of 0xac bytes at 0x0085a0a0). Every visit after 11:00 lowers it to x * 0.66 - 0.1 after an offer or x * 0.66 - 0.02 without one. Nothing in the client or server code raises it, and a new dynasty record starts at 0.0, so the offer test never passes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wirtshaus-dice-partner-chance)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 11 | `*(float*)(gm_GetEntityTableEntry(player) + 0x5c)` |

Not yet reviewed by a second reader.

![Wirtshaus dice partner chance](../../svg/ui/ui-d2-wirtshaus-dice-partner-chance.svg)

```mermaid
stateDiagram-v2
    state "Dialog opened" as s0
    state "Guest offers a game" as s1
    state "Dice table empty" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: open [roll ＜ chance && hour ＞ 11 && wealth ≥ 10000]
    s0 --> s2: open [hour ＞ 11]
    s0 --> s2: open
    s1 --> s1: open [roll ＜ chance && hour ＞ 11 && wealth ≥ 10000]
    s1 --> s2: open [hour ＞ 11]
    s1 --> s2: open
    s2 --> s1: open [roll ＜ chance && hour ＞ 11 && wealth ≥ 10000]
    s2 --> s2: open [hour ＞ 11]
    s2 --> s2: open
    any_state --> s0: new-game
    any_state --> any_state: load
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog opened |  | initial | The dice dialog shows its title (0x1874) and draws one random number to see whether a guest is at the table. |  |
| Guest offers a game |  | normal | A guest greets the player and offers a game of 17; the player can ask for the rules, play or decline. The chance is cut so that the next guest is less likely. |  |
| Dice table empty |  | normal | The dialog says the dice table is empty and the player can only leave. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog opened | open | `roll < chance && hour > 11 && wealth >= 10000` | Guest offers a game | The random draw is below the chance, it is after 11:00 and the player has at least 10000: a guest offers a game. The chance becomes x * 0.66 - 0.1. | `offered = 1`<br>`chance = chance * 66 / 100 - 100` |  | `0x005a14ef` |
| 1 | Dialog opened | open | `hour > 11` | Dice table empty | No guest after 11:00: the table is empty and the chance still drops to x * 0.66 - 0.02. | `offered = 0`<br>`chance = chance * 66 / 100 - 20` |  | `0x005a15a6` |
| 2 | Dialog opened | open |  | Dice table empty | Before noon the table is always empty and the chance is left alone. | `offered = 0` |  | `0x005a1597` |
| 3 | Guest offers a game | open | `roll < chance && hour > 11 && wealth >= 10000` | Guest offers a game | A later visit with another successful draw. | `offered = 1`<br>`chance = chance * 66 / 100 - 100` |  | `0x005a14ef` |
| 4 | Guest offers a game | open | `hour > 11` | Dice table empty | A later visit after 11:00 without a guest. | `offered = 0`<br>`chance = chance * 66 / 100 - 20` |  | `0x005a15a6` |
| 5 | Guest offers a game | open |  | Dice table empty | A later visit before noon. | `offered = 0` |  | `0x005a1597` |
| 6 | Dice table empty | open | `roll < chance && hour > 11 && wealth >= 10000` | Guest offers a game | A later visit with a successful draw. With the chance at 0 or below this never happens. | `offered = 1`<br>`chance = chance * 66 / 100 - 100` |  | `0x005a14ef` |
| 7 | Dice table empty | open | `hour > 11` | Dice table empty | Another empty visit after 11:00 lowers the chance further; it tends to -0.0588. | `chance = chance * 66 / 100 - 20` |  | `0x005a15a6` |
| 8 | Dice table empty | open |  | Dice table empty | Another visit before noon. |  |  | `0x005a1597` |
| 9 | any state | new-game |  | Dialog opened | A new game clears the dynasty records, so the chance of every dynasty starts at 0. | `chance = 0`<br>`offered = 0` |  | `spiel.c:4160` |
| 10 | any state | load |  | same state | The saved chance replaces the current one (savegame version 0x10014 or later; older savegames keep the cleared value). |  |  | `loadsave.c:1919` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ShowWirtshausDialog() | The player clicks contact_WUERFELSPIEL in the tavern and the dice dialog opens. |
| `new-game` | gm_KillAllSpieler | All characters and dynasty records are cleared before a game is set up. |
| `load` | ls_LoadDynamicEntities | A savegame of version 0x10014 or later is loaded; the float is read back with the record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `chance` | internal | int | 0 |  | The float at dynasty record +0x5c times 1000 (0.001 steps). It is the probability that a guest sits at the dice table. gm_KillAllSpieler clears every record to 0 and gm_AllocClientSpieler only sets +0x00 and +0x88 of a new record, so a new dynasty starts at 0. |
| `roll` | input | int | 500 | 0..999 | gm_RandomFloat01() times 1000, drawn once when the dialog opens. |
| `hour` | input | int | 12 | 0..23 | Game clock hour (word at 0x007f4c04). The offer and both decays need an hour above 11. |
| `wealth` | input | int | 20000 |  | gm_CalcPersonWealth of the local player converted with gm_AmountToUnits for the active town. The offer needs at least 10000. |
| `offered` | output | bool | 0 |  | 1 when the guest greets the player (text 0x1876) and the three answers rules (0x1877), play (0x1878) and rather not (0x1879) are listed; 0 when the dialog says the dice table is empty (0x1875). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowWirtshausDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005a1430` |  |
| `gm_KillAllSpieler` | C source | RELOC | GOLDTL `0x00506cd0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocClientSpieler` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0050a7e0` |  |
| `ls_LoadDynamicEntities` | C source | RELOC | GOLDTL `0x00522ac0` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- Readers and writers were searched in all GOLDTL functions: the 56 callers of gm_GetEntityTableEntry (0x00509570) were scanned for any float access at +0x5c, every float store to [reg + 0x5c] in the program was listed, and the absolute addresses 0x0085a0fc + n * 0xac (n = 0..15) were scanned. Only d2_ShowWirtshausDialog reads or writes the value; gm_KillAllSpieler clears it with the whole record, ls_SaveDynamicEntities (0x0051f170) writes it and ls_LoadDynamicEntities reads it. The 4 server.dll callers of its gm_GetEntityTableEntry (0x100184e0) do not touch +0x5c, and GOLD (0x0059830f) and GOLDDETL (0x0058636f) have the same four accesses only in d2_ShowWirtshausDialog.
- Consequence of the code as read: with the chance starting at 0.0 and only ever decreasing, gm_RandomFloat01() < chance is never true, so the guest offer and the dice game behind it are unreachable from this dialog. Whether a running game ever holds a positive value (for example from an edited savegame) was not checked.
- Constants read from GOLDTL data: 0.66 at 0x00664178, 0.1 at 0x00662a3c, 0.02 at 0x006628ac. The simulator uses integer thousandths, so its rounding differs slightly from the float arithmetic.
