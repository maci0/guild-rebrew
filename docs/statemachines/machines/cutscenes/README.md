# cutscenes: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

47 machines, 289 states, 482 transitions. 128 of 128 source files ruled on.

## Hierarchy

- [Cutscenes overview](cutscenes-overview.md) (dispatcher, level 1, 10 states)
  - [Auction of a lease (Auktion)](cut-auction.md) (sequence, level 2, 8 states)
    - [Bid of a computer character](cut-auction-ai-bid.md) (sequence, level 3, 5 states)
  - [Bankruptcy scene (Pleite)](cut-pleite-cutscene.md) (sequence, level 2, 8 states)
  - [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) (sequence, level 2, 13 states)
    - [Battle arena setup](cut-battle-arena-setup.md) (sequence, level 3, 10 states)
    - [Battle screen loop](cut-combat-tactical-loop.md) (sequence, level 3, 5 states)
      - [Deciding a battle](cut-combat-winner.md) (fsm, level 3, 4 states)
      - [One attack of a fighter](cut-combat-attack.md) (sequence, level 3, 6 states)
        - [Thrown weapon leaves the hand](cut-combat-thrown-weapon.md) (sequence, level 4, 3 states)
      - [Order by mouse click](cut-combat-order-click.md) (dispatcher, level 3, 3 states)
      - [Selecting fighters with the mouse](cut-combat-selection-box.md) (fsm, level 3, 3 states)
      - [Task mix of a computer-led party](cut-combat-team-mode-assignment.md) (sequence, level 3, 4 states)
        - [Order of one fighter](cut-combat-unit-order.md) (dispatcher, level 3, 5 states)
      - [Battle pause switch](cut-combat-pause.md) (flags, level 4, 2 states)
      - [Hidden fighter](cut-combat-cloak-visibility.md) (fsm, level 4, 4 states)
      - [Lingering damage of a fighter](cut-combat-poison-countdown.md) (fsm, level 4, 3 states)
      - [Mouse pointer on the battle map](cut-combat-hover-cursor.md) (fsm, level 4, 5 states)
    - [Combat intro flight and battle music](cut-gfx-combat-intro.md) (sequence, level 3, 5 states)
    - [Combat start dialog and escape offer](cut-combat-start-dialog.md) (fsm, level 3, 9 states)
    - [Give up, attack or flee (turn-based party AI)](cut-combat-team-ai.md) (fsm, level 3, 5 states)
    - [Combat gear wear](combat-gear-wear.md) (fsm, level 4, 2 states)
    - [Waiting for battle effects](cut-combat-busy-loops.md) (sequence, level 4, 3 states)
  - [Court trial (Prozess)](cut-prozess-trial.md) (sequence, level 2, 16 states)
    - [Carrying out a sentence](cut-prozess-punishment.md) (dispatcher, level 3, 8 states)
    - [Computer decisions in court](cut-prozess-ai-choice.md) (dispatcher, level 3, 3 states)
    - [Questions to a human in court](cut-prozess-prompt.md) (dispatcher, level 3, 10 states)
    - [Summons to court](cut-prozess-notify.md) (sequence, level 3, 5 states)
    - [Torture during a trial (Folter)](cut-prozess-torture.md) (sequence, level 3, 7 states)
  - [Cutscene queue scheduler](cut-cutscene-scheduler.md) (lifecycle, level 2, 6 states)
    - [Attendance check before a cutscene](cut-cutscene-ready.md) (protocol, level 3, 7 states)
    - [Cutscenes played at the round change](cut-pending-cutscenes.md) (sequence, level 3, 4 states)
    - [Playing one cutscene](cut-execute-cutscene.md) (sequence, level 3, 9 states)
      - [Turn round of a cutscene](cut-combat-turn-round.md) (protocol, level 3, 12 states)
        - [Turn clock of a cutscene](cut-turn-clock.md) (flags, level 4, 2 states)
      - [Birth event and cutscene (Geburt)](cut-birth-cutscene.md) (sequence, level 4, 6 states)
      - [Cutscene random seed](cut-random-seed.md) (fsm, level 4, 2 states)
      - [Ending waiting gfx scripts](cut-evt-script-exit.md) (lifecycle, level 4, 3 states)
      - [Wedding cutscene (KIRCHE_HOCHZEIT)](cut-hochzeit-cutscene.md) (sequence, level 4, 7 states)
  - [Death of a family head (Tod)](cut-death-cutscene.md) (sequence, level 2, 12 states)
  - [Duel (Duell)](cut-duel.md) (sequence, level 2, 13 states)
    - [Action of one duellist](cut-duel-move.md) (dispatcher, level 3, 8 states)
    - [Duel nobody watches](cut-duel-office-loss.md) (sequence, level 3, 5 states)
    - [Duel shuffled index pool](gm-cyclic-shuffled-index.md) (sequence, level 4, 2 states)
  - [Execution (Hinrichtung)](cut-hinrichtung.md) (sequence, level 2, 5 states)
  - [Toby test cutscene](cut-toby-cutscene.md) (sequence, level 2, 5 states)
- [Vote of one council member](cut-office-session-turn.md) (dispatcher, level 3, 7 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Action of one duellist](cut-duel-move.md) | dispatcher | 3 | 8 | 15 | source | Plays the action one duellist chose for the round. A taunt that works spoils the aim of the opponent, a dodge that works softens the next hit. |
| [Attendance check before a cutscene](cut-cutscene-ready.md) | protocol | 3 | 7 | 9 | source | The hosting machine checks that all participants of a planned cutscene can attend. Busy participants are struck off or make the event wait, an absent host is replaced, and at the end all machines have to confirm that they are ready. |
| [Auction of a lease (Auktion)](cut-auction.md) | sequence | 2 | 8 | 14 | native | Sells a Waldstueck (piece of forest), a Mine or a Steinbruch (quarry) to the highest bidder. Every bidder names one price per round, for at most five rounds. The machine that hosts the event moves the money and the property. |
| [Bankruptcy scene (Pleite)](cut-pleite-cutscene.md) | sequence | 2 | 8 | 11 | source | Shows the ruin of a family that has run out of money. In single player games the game ends, in network games the property is dissolved. |
| [Battle arena setup](cut-battle-arena-setup.md) | sequence | 3 | 10 | 19 | native | Builds the battlefield for a shown fight: picks the scenario scene from the fight type and the target building, clears all per-battle tables, loads weapon sounds and the voice sets of both sides, spawns the fighters, puts the raided carts and their goods on the map and blocks the map border. |
| [Battle pause switch](cut-combat-pause.md) | flags | 4 | 2 | 2 | source | The space bar freezes and releases all fighters on the battle map. |
| [Battle screen loop](cut-combat-tactical-loop.md) | sequence | 3 | 5 | 11 | source | Runs the real-time part of a fight on the battle map. Every frame it updates the battle picture, lets computer-led parties give new orders about every 420 timer ticks, and on the hosting machine moves the fighters and looks for a winner. In single player games the space bar stops the fight. |
| [Bid of a computer character](cut-auction-ai-bid.md) | sequence | 3 | 5 | 6 | source | Decides whether a computer character bids in an auction round and how much. He spends at most 30 to about 47 percent of his wealth (cut_RandFloat() / 6 + 0.3). |
| [Birth event and cutscene (Geburt)](cut-birth-cutscene.md) | sequence | 4 | 6 | 11 | source | gm_NotifyGeburt checks a birth event: without a living spouse the child is killed again, otherwise players of kind 6 or 7 get message 0x11c1. cut_PlayBirthCutscene sets the child's kind byte to 8, plays the Geburt scene with a parent and child dependent birth sound and two to five cries, then shows a naming form until the player confirms a non-empty name, and writes the name into the child record. cut_CheckDeathCutscene reports whether the entity of a death event has no health left. |
| [Carrying out a sentence](cut-prozess-punishment.md) | dispatcher | 3 | 8 | 10 | source | Turns the sentence of the judge into consequences for the convicted person. The hosting machine sends the needed commands. |
| [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) | sequence | 2 | 13 | 15 | source | Runs one fight between two parties (cart raid, building attack or ambush), registered as cutscene type 3. It checks that both sides still exist, then either resolves the fight by a strength roll when cutscenes are skipped, or loads the arena, plays the intro flight, asks the players, runs two turn rounds (handshake and real-time battle) and shows the ending. |
| [Combat gear wear](combat-gear-wear.md) | fsm | 4 | 2 | 5 | native | A fighter's weapons wear out over battles. Attacking sets the fought bit 0x20000000 in +0x1c8. When the combat ends, gm_CheckCombatGearWear rolls 0..9 against the wear counter byte +0x1c5: below it the weapons break and are removed and the counter returns to 0; otherwise the counter rises by one and the fought bit is cleared. |
| [Combat intro flight and battle music](cut-gfx-combat-intro.md) | sequence | 3 | 5 | 10 | source | Plays the camera flight that opens a fight. It first replaces the music with one of five battle tracks picked by a roll, refreshes weather and daylight, then runs the intro script with the overlay hidden. |
| [Combat start dialog and escape offer](cut-combat-start-dialog.md) | fsm | 3 | 9 | 18 | source | The form cutscenes\combat_start shown before a fight. A human aggressor confirms or calls off the attack. In a cart raid the victim may then leave 10, 50 or 90 percent of the goods behind to escape instead of fighting; a dice roll decides whether the escape works. A computer victim decides by dice. |
| [Computer decisions in court](cut-prozess-ai-choice.md) | dispatcher | 3 | 3 | 10 | source | Answers the questions of the trial for a computer character. The phase of the trial selects the rule of thumb that is used. |
| [Court trial (Prozess)](cut-prozess-trial.md) | sequence | 2 | 16 | 21 | native | Runs a whole trial in court, reversed from the native code. The accuser reads the charges, the defendant pleads guilty or not guilty, serious cases may lead to torture, then the Richter (judge) and two Beisitzer (assessors) vote, and the judge chooses the sentence. The losing side pays the court fee to the three judges. |
| [Cutscene queue scheduler](cut-cutscene-scheduler.md) | lifecycle | 2 | 6 | 14 | source | Follows one entry of the queue of 96 planned cutscenes (Prozess, Duell, Hinrichtung, Auktion and so on) from planning to removal. cut_UpdateCutscenes visits every entry once per frame while the player is in the world view. From 60 minutes before the due time the owning machine checks that everybody is free, may postpone or cancel the event, and at the due time the cutscene is played and its entry released. |
| [Cutscene random seed](cut-random-seed.md) | fsm | 4 | 2 | 6 | source | Cutscenes draw their random numbers from a private linear congruential generator, cut_RandomSeed, so that every machine in a network game computes the same fight, duel or trial. cut_ExecuteCutscene seeds it from the cutscene record, each draw advances it once, and the turn round and the fight save and restore it around player decisions. |
| [Cutscenes overview](cutscenes-overview.md) | dispatcher | 1 | 10 | 18 | native | Scripted scenes that take over the screen: fights, court, council, duels and the test scene. |
| [Cutscenes played at the round change](cut-pending-cutscenes.md) | sequence | 3 | 4 | 5 | source | At the end of a round the game plays all cutscenes marked with flag 1 for the local player, one after another in the order in which they were created. Events the player does not take part in are dropped. |
| [Death of a family head (Tod)](cut-death-cutscene.md) | sequence | 2 | 12 | 20 | source | Plays the death scene and decides how the family goes on. A character with a still unused second chance can be brought back to life. Otherwise an heir takes over, or the game ends for this player. |
| [Deciding a battle](cut-combat-winner.md) | fsm | 3 | 4 | 7 | source | Finds the side that has lost a battle. A side loses when none of its fighters can stand, and the attacked side also loses when the aggressor holds every conquest point. The loser then gives up on all machines. |
| [Duel (Duell)](cut-duel.md) | sequence | 2 | 13 | 16 | source | Two people settle a quarrel with pistols. Each may cheat by turning early. Then up to three rounds follow in which both choose to shoot, taunt or dodge. The loser also loses his office. |
| [Duel nobody watches](cut-duel-office-loss.md) | sequence | 3 | 5 | 6 | source | Works out a duel without showing it (cut_MainDuell calls it in skip mode). The duellist with the higher skill 3 wins, and the loser gives up his office. |
| [Duel shuffled index pool](gm-cyclic-shuffled-index.md) | sequence | 4 | 2 | 3 | source | A table of shuffled indices with a draw cursor. The duel cutscene fills the pool with 10 shuffled values; each draw reads the entry at the cursor modulo the pool size, reduces it modulo the caller's range and advances the cursor, so the duel's random choices (moves, shots) cycle through the shuffled order. |
| [Ending waiting gfx scripts](cut-evt-script-exit.md) | lifecycle | 4 | 3 | 4 | source | When a cutscene is cleaned up, all gfx scripts (scripted camera moves and actor animations) that are still waiting are told to finish. The view shows one of the 128 script slots. |
| [Execution (Hinrichtung)](cut-hinrichtung.md) | sequence | 2 | 5 | 6 | source | Shows the public execution of a condemned person on the Richtplatz (place of execution). One of five methods and one of three kinds of weather are used. |
| [Give up, attack or flee (turn-based party AI)](cut-combat-team-ai.md) | fsm | 3 | 5 | 9 | native | Older looking party AI. It compares the number of living fighters. An outnumbered party may give up as a whole. Otherwise each fighter attacks the nearest enemy or, when badly wounded, usually runs for an exit. No code refers to it, so it is probably unused. |
| [Hidden fighter](cut-combat-cloak-visibility.md) | fsm | 4 | 4 | 4 | source | A fighter who wears item 0x172 is hidden. His own side sees him half transparent. Enemies see him only when one of their people comes near, and then the more clearly the nearer that person is. |
| [Lingering damage of a fighter](cut-combat-poison-countdown.md) | fsm | 4 | 3 | 6 | source | A fighter hit by weapon 0x16e keeps losing health for a few intervals. The hosting machine counts them down every 350 ticks. That the weapon is poison is inferred from this effect. |
| [Mouse pointer on the battle map](cut-combat-hover-cursor.md) | fsm | 4 | 5 | 9 | source | The mouse pointer shows what a click would do with the selected fighters. It is worked out anew every frame. |
| [One attack of a fighter](cut-combat-attack.md) | sequence | 3 | 6 | 11 | source | Shows one blow, shot or throw on every machine after the host has rolled the result. The weapon decides about the animation and whether the fighter needs a new order afterwards. |
| [Order by mouse click](cut-combat-order-click.md) | dispatcher | 3 | 3 | 8 | source | Gives an order to one selected fighter after a left click on the battle map. What was clicked decides about the order. |
| [Order of one fighter](cut-combat-unit-order.md) | dispatcher | 3 | 5 | 13 | source | Turns the battle task of one computer-led fighter into a concrete order with a target. Without a suitable target the fighter keeps his old order. |
| [Playing one cutscene](cut-execute-cutscene.md) | sequence | 3 | 9 | 10 | native | Frame around every cutscene. It decides whether the local player sees the scene or only its result is computed, freezes the world, opens the text window, calls the handler of the event type, and puts the world back afterwards. |
| [Questions to a human in court](cut-prozess-prompt.md) | dispatcher | 3 | 10 | 24 | source | Shows the decision dialog that fits the current phase of the trial to the human player who has to decide. A bar counts down 1500 ticks; when it runs out the default answer counts. |
| [Selecting fighters with the mouse](cut-combat-selection-box.md) | fsm | 3 | 3 | 7 | source | Lets the player pull a frame around his fighters, gives an order with a left click and drops the selection with a right click. Selected fighters are tinted. |
| [Summons to court](cut-prozess-notify.md) | sequence | 3 | 5 | 7 | source | One hour before a trial the host checks whether all parties can come. If so, the human players among them get a summons. If not, they learn why the trial is cancelled and the crime returns to its former state. |
| [Task mix of a computer-led party](cut-combat-team-mode-assignment.md) | sequence | 3 | 4 | 6 | source | Hands out battle tasks to the men of a computer-led party. It draws as many tasks as there are men, using the weights of the party, and gives each task to the man who suits it best. Afterwards every man gets the matching order. |
| [Thrown weapon leaves the hand](cut-combat-thrown-weapon.md) | sequence | 4 | 3 | 4 | source | Last step of a throw. A bomb or a pot grenade appears in the world and the host takes one piece from the stock of the thrower. |
| [Toby test cutscene](cut-toby-cutscene.md) | sequence | 2 | 5 | 4 | source | Cutscene type 0. Loads the scene cutscene_toby.ed3, runs two turn rounds with a per-player step that does nothing, waits 5 ticks and cleans up. No code path creates a type 0 entry, so it is a leftover developer test scene. |
| [Torture during a trial (Folter)](cut-prozess-torture.md) | sequence | 3 | 7 | 8 | native | The accuser picks an instrument, the torturer may secretly go easy on the defendant, and then the pain of each round is added up. The defendant confesses when the total passes his endurance or a single round is too much for him. |
| [Turn clock of a cutscene](cut-turn-clock.md) | flags | 4 | 2 | 5 | native | Counts the time a player may take for a decision during a cutscene. A timer calls it every tick while a cutscene is shown. |
| [Turn round of a cutscene](cut-combat-turn-round.md) | protocol | 3 | 12 | 22 | native | Asks every participant of a cutscene for a decision, once each. It serves trials, duels, auctions, office sessions and combat. Human players get the dialog of the event type, computer characters get its AI function. In network games the answers are exchanged and everybody waits until all are in. |
| [Vote of one council member](cut-office-session-turn.md) | dispatcher | 3 | 7 | 13 | source | Asks one council member for his vote during an Aemtersitzung (office session). Human members see a dialog, computer characters follow their sympathies. A session first votes on motions to remove an office holder and then fills vacant offices. |
| [Waiting for battle effects](cut-combat-busy-loops.md) | sequence | 4 | 3 | 8 | source | Two small waiting loops for a battle. One runs until all movements, bombs and pot grenades have finished. The other runs for a fixed time and can be ended with a right click. |
| [Wedding cutscene (KIRCHE_HOCHZEIT)](cut-hochzeit-cutscene.md) | sequence | 4 | 7 | 12 | source | cut_PlayHochzeitCutscene plays the church wedding of two entities: it loads the HOCHZEIT_NEU sample bank, the KIRCHE_HOCHZEIT scene, the wedding music and a subtitle form, then runs the scripts hochzeit-create, intro and reden1 to reden4 with five spoken parts, each shown as a subtitle. Every wait ends the cutscene early on a right mouse click; the normal end and the abort both go through cut_ReleaseSceneContexts, which plays hochzeit-exit.esc and cleans up. |
