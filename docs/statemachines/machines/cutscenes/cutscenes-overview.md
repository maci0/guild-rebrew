# Cutscenes overview

Generated from [`data/cutscenes/cutscenes-overview.json`](../../data/cutscenes/cutscenes-overview.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md)

Scripted scenes that take over the screen: fights, court, council, duels and the test scene.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cutscenes-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 10 | 18 |  |

![Cutscenes overview](../../svg/cutscenes/cutscenes-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No cutscene" as s0
    state "Auction of a lease" as s1
    state "Bankruptcy scene" as s2
    state "Combat cutscene main sequence" as s3
    state "Court trial" as s4
    state "Cutscene queue scheduler" as s5
    state "Death of a family head" as s6
    state "Duel" as s7
    state "Execution" as s8
    state "Toby test cutscene" as s9
    [*] --> s0
    s0 --> s1: to-cut-auction
    s1 --> s0: done
    s0 --> s2: to-cut-pleite-cutscene
    s2 --> s0: done
    s0 --> s3: to-cut-combat-cutscene
    s3 --> s0: done
    s0 --> s4: to-cut-prozess-trial
    s4 --> s0: done
    s0 --> s5: to-cut-cutscene-scheduler
    s5 --> s0: done
    s0 --> s6: to-cut-death-cutscene
    s6 --> s0: done
    s0 --> s7: to-cut-duel
    s7 --> s0: done
    s0 --> s8: to-cut-hinrichtung
    s8 --> s0: done
    s0 --> s9: to-cut-toby-cutscene
    s9 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No cutscene |  | initial | The player sees the normal game view. |  |
| Auction of a lease |  | normal | Sells a Waldstueck (piece of forest), a Mine or a Steinbruch (quarry) to the highest bidder. Every bidder names one price per round, for at most five rounds. The machine that hosts the event moves the money and the property. | [Auction of a lease (Auktion)](cut-auction.md) |
| Bankruptcy scene |  | normal | Shows the ruin of a family that has run out of money. In single player games the game ends, in network games the property is dissolved. | [Bankruptcy scene (Pleite)](cut-pleite-cutscene.md) |
| Combat cutscene main sequence |  | normal | Runs one fight between two parties (cart raid, building attack or ambush), registered as cutscene type 3. | [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) |
| Court trial |  | normal | Runs a whole trial in court, reversed from the native code. | [Court trial (Prozess)](cut-prozess-trial.md) |
| Cutscene queue scheduler |  | normal | Follows one entry of the queue of 96 planned cutscenes (Prozess, Duell, Hinrichtung, Auktion and so on) from planning to removal. cut_UpdateCutscenes visits every entry once per frame while the player is in the world view. | [Cutscene queue scheduler](cut-cutscene-scheduler.md) |
| Death of a family head |  | normal | Plays the death scene and decides how the family goes on. A character with a still unused second chance can be brought back to life. Otherwise an heir takes over, or the game ends for this player. | [Death of a family head (Tod)](cut-death-cutscene.md) |
| Duel |  | normal | Two people settle a quarrel with pistols. Each may cheat by turning early. Then up to three rounds follow in which both choose to shoot, taunt or dodge. The loser also loses his office. | [Duel (Duell)](cut-duel.md) |
| Execution |  | normal | Shows the public execution of a condemned person on the Richtplatz (place of execution). One of five methods and one of three kinds of weather are used. | [Execution (Hinrichtung)](cut-hinrichtung.md) |
| Toby test cutscene |  | normal | Cutscene type 0. Loads the scene cutscene_toby.ed3, runs two turn rounds with a per-player step that does nothing, waits 5 ticks and cleans up. No code path creates a type 0 entry, so it is a leftover developer test scene. | [Toby test cutscene](cut-toby-cutscene.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No cutscene | to-cut-auction |  | Auction of a lease | A forest, a mine or a quarry is sold to the highest bidder. |  |  |  |
| 1 | Auction of a lease | done |  | No cutscene | Auction of a lease has finished its step and control returns to the caller. |  |  |  |
| 2 | No cutscene | to-cut-pleite-cutscene |  | Bankruptcy scene | A family has run out of money. |  |  |  |
| 3 | Bankruptcy scene | done |  | No cutscene | Bankruptcy scene has finished its step and control returns to the caller. |  |  |  |
| 4 | No cutscene | to-cut-combat-cutscene |  | Combat cutscene main sequence | Two parties meet and the fight scene starts. |  |  |  |
| 5 | Combat cutscene main sequence | done |  | No cutscene | Combat cutscene main sequence has finished its step and control returns to the caller. |  |  |  |
| 6 | No cutscene | to-cut-prozess-trial |  | Court trial | A trial opens at the court. |  |  |  |
| 7 | Court trial | done |  | No cutscene | Court trial has finished its step and control returns to the caller. |  |  |  |
| 8 | No cutscene | to-cut-cutscene-scheduler |  | Cutscene queue scheduler | A cutscene is due and the players who take part are called. |  |  |  |
| 9 | Cutscene queue scheduler | done |  | No cutscene | Cutscene queue scheduler has finished its step and control returns to the caller. |  |  |  |
| 10 | No cutscene | to-cut-death-cutscene |  | Death of a family head | The head of a player family dies. |  |  |  |
| 11 | Death of a family head | done |  | No cutscene | Death of a family head has finished its step and control returns to the caller. |  |  |  |
| 12 | No cutscene | to-cut-duel |  | Duel | Two persons meet for their duel. |  |  |  |
| 13 | Duel | done |  | No cutscene | Duel has finished its step and control returns to the caller. |  |  |  |
| 14 | No cutscene | to-cut-hinrichtung |  | Execution | A death sentence is carried out. |  |  |  |
| 15 | Execution | done |  | No cutscene | Execution has finished its step and control returns to the caller. |  |  |  |
| 16 | No cutscene | to-cut-toby-cutscene |  | Toby test cutscene | The test cutscene is started. |  |  |  |
| 17 | Toby test cutscene | done |  | No cutscene | Toby test cutscene has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-cut-auction` | Auction of a lease | A forest, a mine or a quarry is sold to the highest bidder: Auction of a lease (Auktion). |
| `to-cut-pleite-cutscene` | Bankruptcy scene | A family has run out of money: Bankruptcy scene (Pleite). |
| `to-cut-combat-cutscene` | Combat cutscene main sequence | Two parties meet and the fight scene starts: Combat cutscene (Kampf) main sequence. |
| `to-cut-prozess-trial` | Court trial | A trial opens at the court: Court trial (Prozess). |
| `to-cut-cutscene-scheduler` | Cutscene queue scheduler | A cutscene is due and the players who take part are called: Cutscene queue scheduler. |
| `to-cut-death-cutscene` | Death of a family head | The head of a player family dies: Death of a family head (Tod). |
| `to-cut-duel` | Duel | Two persons meet for their duel: Duel (Duell). |
| `to-cut-hinrichtung` | Execution | A death sentence is carried out: Execution (Hinrichtung). |
| `to-cut-toby-cutscene` | Toby test cutscene | The test cutscene is started: Toby test cutscene. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunAuction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e33a0` | [`cut_RunAuction.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunAuction.c) |
| `cut_RunPleiteCutscene` | C source | RELOC | GOLDTL `0x004e3020` | [`cut_RunPleiteCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunPleiteCutscene.c) |
| `cut_RunCombatCutscene` | C source | RELOC | GOLDTL `0x004d77e0` | [`cut_RunCombatCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunCombatCutscene.c) |
| `cut_RunProzess` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004dcf50` | [`cut_RunProzess.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunProzess.c) |
| `cut_UpdateCutscenes` | C source | RELOC | GOLDTL `0x004e6650` | [`cut_UpdateCutscenes.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCutscenes.c) |
| `cut_PlayDeathCutscene` | native disassembly | NEAR_MATCHING | GOLDTL `0x004e2b70` | [`cut_PlayDeathCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PlayDeathCutscene.c) |
| `cut_MainDuell` | native disassembly | NEAR_MATCHING | GOLDTL `0x004e0620` | [`cut_MainDuell.c`](../../../../src/Develop/DieGildeAddOn/game/cut_MainDuell.c) |
| `cut_PlayHinrichtung` | C source | RELOC | GOLDTL `0x004e1b00` | [`cut_PlayHinrichtung.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PlayHinrichtung.c) |
| `cut_RunTobyCutscene` | C source | RELOC | GOLDTL `0x004e1920` | [`cut_RunTobyCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunTobyCutscene.c) |

## Sub-machines

- [Auction of a lease (Auktion)](cut-auction.md): Sells a Waldstueck (piece of forest), a Mine or a Steinbruch (quarry) to the highest bidder. Every bidder names one price per round, for at most five rounds. The machine that hosts the event moves the money and the property.
- [Bankruptcy scene (Pleite)](cut-pleite-cutscene.md): Shows the ruin of a family that has run out of money. In single player games the game ends, in network games the property is dissolved.
- [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md): Runs one fight between two parties (cart raid, building attack or ambush), registered as cutscene type 3. It checks that both sides still exist, then either resolves the fight by a strength roll when cutscenes are skipped, or loads the arena, plays the intro flight, asks the players, runs two turn rounds (handshake and real-time battle) and shows the ending.
- [Court trial (Prozess)](cut-prozess-trial.md): Runs a whole trial in court, reversed from the native code. The accuser reads the charges, the defendant pleads guilty or not guilty, serious cases may lead to torture, then the Richter (judge) and two Beisitzer (assessors) vote, and the judge chooses the sentence. The losing side pays the court fee to the three judges.
- [Cutscene queue scheduler](cut-cutscene-scheduler.md): Follows one entry of the queue of 96 planned cutscenes (Prozess, Duell, Hinrichtung, Auktion and so on) from planning to removal. cut_UpdateCutscenes visits every entry once per frame while the player is in the world view. From 60 minutes before the due time the owning machine checks that everybody is free, may postpone or cancel the event, and at the due time the cutscene is played and its entry released.
- [Death of a family head (Tod)](cut-death-cutscene.md): Plays the death scene and decides how the family goes on. A character with a still unused second chance can be brought back to life. Otherwise an heir takes over, or the game ends for this player.
- [Duel (Duell)](cut-duel.md): Two people settle a quarrel with pistols. Each may cheat by turning early. Then up to three rounds follow in which both choose to shoot, taunt or dodge. The loser also loses his office.
- [Execution (Hinrichtung)](cut-hinrichtung.md): Shows the public execution of a condemned person on the Richtplatz (place of execution). One of five methods and one of three kinds of weather are used.
- [Toby test cutscene](cut-toby-cutscene.md): Cutscene type 0. Loads the scene cutscene_toby.ed3, runs two turn rounds with a per-player step that does nothing, waits 5 ticks and cleans up. No code path creates a type 0 entry, so it is a leftover developer test scene.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
