# game-rules: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

87 machines, 552 states, 1419 transitions. 338 of 338 functions ruled on.

## Hierarchy

- [Game rules overview](game-rules-overview.md) (dispatcher, level 1, 8 states)
  - [Buildings, goods and the market](map-game-rules-economy.md) (dispatcher, level 2, 10 states)
    - [Gebaeude (building) visit](gebaeude-visit.md) (lifecycle, level 2, 5 states)
      - [Room menu dispatcher](gebaeude-visit-room-dispatch.md) (dispatcher, level 3, 6 states)
        - [Room menus, room types 0x100 and above](gebaeude-room-menus-high.md) (dispatcher, level 4, 20 states)
        - [Room menus, room types below 0x100](gebaeude-room-menus-low.md) (dispatcher, level 4, 30 states)
    - [AI building slot upgrade](ai-slot-upgrade.md) (sequence, level 3, 3 states)
    - [Foreign town goods availability](market-foreign-slot.md) (fsm, level 3, 4 states)
    - [Workshop chimney smoke](building-smoke-effect.md) (fsm, level 3, 2 states)
    - [Money lender offer cache](bank-loan-offer-cache.md) (fsm, level 4, 3 states)
    - [Object base price cache](objekt-price-cache.md) (fsm, level 4, 2 states)
    - [Object query filter setup](object-query-setup.md) (dispatcher, level 4, 5 states)
    - [Production share adjust](production-share-adjust.md) (fsm, level 4, 3 states)
    - [Tavern deal direction bias](wirtshaus-offer-direction.md) (fsm, level 4, 2 states)
  - [Crimes, privileges and laws](map-game-rules-law.md) (dispatcher, level 2, 4 states)
    - [Privileg handler dispatch](privilege-dispatch.md) (dispatcher, level 2, 3 states)
      - [Information only privilege handler](privilege-info-handler.md) (protocol, level 3, 5 states)
      - [Office privilege handler with per round use flag](privilege-action-handler.md) (protocol, level 3, 7 states)
        - [Wunder (miracle) action](wunder-action.md) (sequence, level 4, 4 states)
      - [Privileg request protocol](privilege-request.md) (protocol, level 3, 8 states)
        - [Abbitte action](abbitte-action.md) (sequence, level 4, 5 states)
        - [Becircen action](becircen-action.md) (sequence, level 4, 5 states)
        - [Bekehren action](bekehren-action.md) (sequence, level 4, 5 states)
        - [Frieden stiften action](frieden-stiften-action.md) (sequence, level 4, 7 states)
        - [Gegenspionage action](gegenspionage-action.md) (sequence, level 4, 4 states)
        - [Interrogate someone privilege (drain target points)](drain-target-ap-action.md) (sequence, level 4, 6 states)
      - [Verhoer (interrogation) action](verhoer-action.md) (sequence, level 3, 6 states)
    - [Crime report attempt](crime-report-attempt.md) (sequence, level 3, 5 states)
    - [Loesegeld ransom action](loesegeld-action.md) (fsm, level 3, 6 states)
  - [Fights and movement](map-game-rules-combat.md) (dispatcher, level 2, 5 states)
    - [Tactical combat unit task](combat-unit-task.md) (fsm, level 2, 10 states)
      - [Combat hit resolution](duel-hit-resolution.md) (sequence, level 3, 6 states)
      - [Loot carry phases](loot-carry-phase.md) (fsm, level 3, 4 states)
    - [Cannon aim input](cannon-aim-input.md) (dispatcher, level 3, 4 states)
    - [Cannon shot solution cache](cannon-shot-solution.md) (fsm, level 3, 2 states)
    - [Grid path search](grid-path-search.md) (fsm, level 3, 6 states)
  - [Missions, scripts and debug keys](map-game-rules-missions.md) (dispatcher, level 2, 5 states)
    - [Debug key mode](debug-key-mode.md) (fsm, level 2, 3 states)
      - [Debug action test keys](debug-action-keys.md) (dispatcher, level 3, 2 states)
      - [Debug subsystem toggles](debug-subsystem-toggles.md) (flags, level 3, 2 states)
    - [Mission condition check](mission-condition-check.md) (dispatcher, level 2, 4 states)
    - [Mission deed counter](mission-action-counter.md) (fsm, level 4, 2 states)
    - [Script command AttachAnim wait](script-attach-anim-wait.md) (protocol, level 4, 2 states)
  - [People and dynasties](map-game-rules-people.md) (dispatcher, level 2, 13 states)
    - [Alliance command dispatch](alliance-command-dispatch.md) (dispatcher, level 2, 7 states)
    - [Character entity creation](character-entity-create.md) (sequence, level 2, 8 states)
    - [Character kind changes](entity-kind-lifecycle.md) (lifecycle, level 2, 9 states)
      - [Pregnancy and birth](pregnancy-cycle.md) (fsm, level 3, 2 states)
    - [Insult action (Beleidigung, may lead to a duel)](duel-challenge-action.md) (sequence, level 3, 4 states)
    - [Intimidation action](intimidation-action.md) (sequence, level 3, 4 states)
    - [Meisterpruefung (master exam) trigger](meisterpruefung-trigger.md) (sequence, level 3, 3 states)
    - [Special object use dispatcher](special-object-use.md) (dispatcher, level 3, 4 states)
    - [Title rank advance](title-rank-advance.md) (fsm, level 3, 5 states)
    - [Character flag +0x1b4 bit 0: master active, assistant idling](character-script-flag.md) (flags, level 4, 2 states)
    - [Entity defect levels](entity-defect-flags.md) (flags, level 4, 3 states)
    - [Historical entry cursor](historical-entry-cursor.md) (fsm, level 4, 2 states)
    - [Richest person cache](richest-person-cache.md) (fsm, level 4, 2 states)
  - [Rounds, time and weather](map-game-rules-time.md) (dispatcher, level 2, 11 states)
    - [Daily weather roll](weather-day.md) (fsm, level 2, 4 states)
    - [Player turn begin sequence](player-turn-begin.md) (sequence, level 2, 14 states)
    - [Random turn event dispatcher](entity-turn-event-dispatch.md) (dispatcher, level 2, 6 states)
      - [Random turn event handlers 0x00 to 0x1b](entity-turn-event-handlers-00-1b.md) (dispatcher, level 3, 32 states)
      - [Random turn event handlers 0x1c and 0x2d to 0x44](entity-turn-event-handlers-2d-44.md) (dispatcher, level 3, 25 states)
      - [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](entity-turn-event-handlers-1d-38.md) (dispatcher, level 3, 24 states)
    - [Round change update](round-update.md) (sequence, level 2, 17 states)
      - [City population drift](city-population.md) (fsm, level 3, 2 states)
      - [Per round character flag reset](round-entity-flag-reset.md) (flags, level 3, 2 states)
      - [Random disaster scheduler](disaster-scheduler.md) (fsm, level 3, 7 states)
      - [Round counters advance](round-counters-advance.md) (sequence, level 3, 6 states)
        - [Faith law tick](faith-law-tick.md) (dispatcher, level 4, 5 states)
      - [Round pass over the buildings of one owner](owner-building-round-pass.md) (sequence, level 3, 12 states)
      - [Yearly town price update](town-season-price-update.md) (sequence, level 3, 8 states)
    - [Ambient animal slot](ambient-animal-slot.md) (lifecycle, level 3, 4 states)
    - [Game clock advance](game-clock-advance.md) (fsm, level 3, 2 states)
    - [Interior ambience track](interior-ambient-track.md) (fsm, level 3, 2 states)
    - [Outdoor ambient sound](ambient-audio.md) (fsm, level 3, 4 states)
    - [Timed special object expiry](timed-object-expiry.md) (fsm, level 3, 3 states)
    - [Shift hour latch](worker-hour-latch.md) (flags, level 4, 2 states)
  - [Tavern games](map-game-rules-games.md) (dispatcher, level 2, 4 states)
    - [Tavern card game session](card-game-session.md) (lifecycle, level 2, 5 states)
      - [Card deck slot owner](card-deck-slot.md) (fsm, level 3, 3 states)
    - [Card game round sequencer](card-game-round.md) (sequence, level 3, 12 states)
      - [Card game AI fold decision](card-game-ai-fold.md) (flags, level 4, 2 states)
      - [Card game AI hand rating](card-game-ai-hand-rating.md) (fsm, level 4, 5 states)
    - [Tavern dice game state](dice-game-state.md) (fsm, level 3, 6 states)
      - [Dice game player stage](dice-game-player-stage.md) (fsm, level 4, 5 states)
- [Hausbau construction action](hausbau-action.md) (fsm, level 3, 10 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Abbitte action](abbitte-action.md) | sequence | 4 | 5 | 8 | source | Abbitte (apology) clears recorded Straftaten (crimes) against the actor for a chosen number of points. NPCs apply it at once from the request. The local player picks 1 to 9 on a slider in a modal dialog. |
| [AI building slot upgrade](ai-slot-upgrade.md) | sequence | 3 | 3 | 5 | source | gm_TryAutoUpgradeBuildingSlots lets a computer dynasty enlarge its residence at most once per round: if a roll succeeds, the home still has room for more slots and the spending budget is at least 24000, it starts an extension action, pays 8000 and tells the home owner. |
| [Alliance command dispatch](alliance-command-dispatch.md) | dispatcher | 2 | 7 | 14 | source | gm_HandleAllianceCommand reacts to five commands about a Stammtisch (regulars' table) of up to four persons attached to a building; the repository calls the group an alliance. It tells the human players involved and, for 'exec', moves money to the building owner and raises favor among all members. |
| [Ambient animal slot](ambient-animal-slot.md) | lifecycle | 3 | 4 | 8 | source | Life of one of the 32 decorative animals in the city view (dogs, cats, cows, sheep, other livestock, birds). gm_UpdateAmbientAnimals spawns at most one animal every 350 ticks and updates one slot per call in rotation. An animal is marked for removal in winter or once it is old enough, and a marked animal is removed when it is not visible, in winter, or while more animals exist than the detail setting allows. |
| [Becircen action](becircen-action.md) | sequence | 4 | 5 | 11 | source | Becircen (charm) raises a target's favor toward the actor for 1 to 5 points. NPCs apply it from the request. The player opens a target picker whose callback d2_ShowBecircenDialog finishes the action. |
| [Bekehren action](bekehren-action.md) | sequence | 4 | 5 | 10 | source | Bekehren (convert) costs 6 points and 6 percent of the actor's wealth and switches the faith byte of other characters to the actor's faith when the actor's skill beats a random roll plus theirs. |
| [Buildings, goods and the market](map-game-rules-economy.md) | dispatcher | 2 | 10 | 18 | native | Buildings, goods and the market: the 9 machines of this part of the game and what activates them. A building, its stock or a price is updated, and the matching machine takes over. |
| [Cannon aim input](cannon-aim-input.md) | dispatcher | 3 | 4 | 10 | source | Per-call aim handler (GOLDTL 0x00536740) without caller: the GOLDTL program has no call and no stored pointer to it, so the game never runs it. When called, it updates active bombs; while Right Shift is held it sets the aiming cursor, a left click fires at the character under the mouse and a right click drops a bomb on the ground point there. |
| [Cannon shot solution cache](cannon-shot-solution.md) | fsm | 3 | 2 | 14 | native | gm_ComputeCannonShot works out whether a Kanone (cannon) building can hit a target and stores the firing solution in globals keyed by gunner and building. Every call first invalidates the stored solution; only a call that passes all checks leaves one behind. |
| [Card deck slot owner](card-deck-slot.md) | fsm | 3 | 3 | 8 | source | Where one of the 24 cards of the tavern card game is: in the deck, in the hand of a seat, or discarded. The owner field of gm_CardGameSlots changes on draw, exchange, round settlement and table reset. |
| [Card game AI fold decision](card-game-ai-fold.md) | flags | 4 | 2 | 7 | source | ai_EvaluateCardGameFold decides for each AI player (index 1 and 2) whether it leaves the round. Folding stores the round state in its fold marker, which is negative while the player is in. |
| [Card game AI hand rating](card-game-ai-hand-rating.md) | fsm | 4 | 5 | 5 | native | gm_EvaluateCardGameBoard rates the hand of each of the two AI players (index 1 and 2) from the 24 slot card table and stores 0 to 3 in the player record. ai_EvaluateCardGameFold switches on this value. |
| [Card game round sequencer](card-game-round.md) | sequence | 3 | 12 | 11 | source | Advances one round of the tavern card game. Each call runs the step for the current state and returns a flag word that tells the dialog what to do before the next call. |
| [Character entity creation](character-entity-create.md) | sequence | 2 | 8 | 14 | native | gm_AllocClientSpieler (Gold) claims one of the 768 entity slots and fills a new character. Preset characters and rulers take short paths. Everyone else is built from the parents when both exist, otherwise as a founder with a new family id. |
| [Character flag +0x1b4 bit 0: master active, assistant idling](character-script-flag.md) | flags | 4 | 2 | 14 | native | Bit 0 of the character flag word at +0x1b4 (the bit he_SetEntityScriptFlag writes). On a building master (kind 1 or 2 with +0x164 set) it is the Meisterbrief option 'allowed to meddle in the business': the master runs the building and the player's own building dialogs answer 'X is taking care of that!'. On an assistant (role 0x1b or 0x1c, the Friedhof Gehilfe) it means the assistant is idling: the scene plays 'faulenzen', work counts for little and the player can thrash him back to work. |
| [Character kind changes](entity-kind-lifecycle.md) | lifecycle | 2 | 9 | 20 | native | The kind byte at character +2 says what a person is: human player, computer dynasty, ordinary citizen, newborn. This machine collects the kind changes made by the yearly update, inheritance, succession after a player character's death and the loss of a player dynasty. |
| [City population drift](city-population.md) | fsm | 3 | 2 | 5 | native | The shown city population moves toward a target. In the round update gm_UpdateEconomyStats sets the target from the occupancy statistics and sends target, population and slope to all clients (cm_ExUpdateCityEconomy, gm_UpdateCityEconomyStats); gm_StepCityPopulation moves the population along the slope during the day hours. |
| [Combat hit resolution](duel-hit-resolution.md) | sequence | 3 | 6 | 15 | source | gm_ResolveDuelHit runs when an attack animation reaches its hit frame. It decides whether the blow lands (weapon range and the damage value rolled by the task), plays hit or miss sounds by weapon type, applies the damage timer and lets the target flinch, parry, dodge or go down. |
| [Crime report attempt](crime-report-attempt.md) | sequence | 3 | 5 | 9 | source | gm_TryRecordCrime decides whether a deed becomes a Straftat (recorded crime). The law table entry for the deed kind compares its value with the deed parameter, then the culprit can escape notice by a chance roll, and an alibi object halves what is left. A recorded crime is sent to all machines. |
| [Crimes, privileges and laws](map-game-rules-law.md) | dispatcher | 2 | 4 | 6 | source | Crimes, privileges and laws: the 3 machines of this part of the game and what activates them. A deed, a privilege or a law is checked, and the matching machine takes over. |
| [Daily weather roll](weather-day.md) | fsm | 2 | 4 | 9 | source | Once per game day gm_UpdateWeatherAndSky rolls the weather for the active town: the season decides between rain weather and snow, 24 hourly strengths are drawn from the weather chance of the town, and the rain, snow and sky effects are rebuilt to match. |
| [Debug action test keys](debug-action-keys.md) | dispatcher | 3 | 2 | 12 | source | Developer hotkeys of debug mode 1 (GoldTL). Each key opens one game dialog or triggers one action directly, mostly for the building selected in the town view. |
| [Debug key mode](debug-key-mode.md) | fsm | 2 | 3 | 6 | source | gm_DispatchDebugMode (GoldTL) routes a pressed key to one of three sets of developer hotkeys. Numpad 0, 1 and 2 select the set, and the choice is kept in gm_CachedDebugMode for later keys. |
| [Debug subsystem toggles](debug-subsystem-toggles.md) | flags | 3 | 2 | 14 | source | Developer hotkeys of debug mode 0 (GoldTL). Eight keys each flip one global enable flag for a subsystem (actions, simulation, AI, 2D, characters, scripts, 3D scene, panels) and show a banner. Four more keys run one shot test actions. |
| [Dice game player stage](dice-game-player-stage.md) | fsm | 4 | 5 | 14 | native | Stage of one of the two players in the Wirtshaus (tavern) dice game. gm_ExecuteDiceStage accepts a requested stage only if the pair (current, requested) is one of nine edges in a constant table, then pays the stake, rolls and stores the new stage. |
| [Entity defect levels](entity-defect-flags.md) | flags | 4 | 3 | 13 | source | Four bit fields in the dword at +0x2c of a person hold the levels of four illnesses (modes 2 to 5: Dysentery, Pneumonia, Cough, Hair Loss). gm_ApplyRandomEntityDefect picks one that is still zero, gives it a random level and takes level times the mode's health factor off health (15 for mode 2, 20 for mode 3, 10 for mode 4, 0 for mode 5, so Hair Loss costs no health). gm_GetEntitySkill reads the levels as skill penalties. A cure clears one field, and the aging update halves every level. |
| [Faith law tick](faith-law-tick.md) | dispatcher | 4 | 5 | 7 | source | gm_ApplyFaithLaw enforces law 2, the law on religion, every fourth game year. With a state religion every adult townsman of the wrong faith is reported for a crime. With free choice of faith, townspeople of low piety switch faith at random. |
| [Fights and movement](map-game-rules-combat.md) | dispatcher | 2 | 5 | 8 | native | Fights and movement: the 4 machines of this part of the game and what activates them. A fight or a movement order runs, and the matching machine takes over. |
| [Foreign town goods availability](market-foreign-slot.md) | fsm | 3 | 4 | 14 | native | For towns other than the active one, a byte counter for each of the 85 goods slots of the market table decides whether the good is on offer there. Every market update adds 24 to 31 to it with byte wrap around; the good is offered while it is at most 0x80. |
| [Frieden stiften action](frieden-stiften-action.md) | sequence | 4 | 7 | 14 | source | Frieden stiften (make peace) costs 3 points and raises the favor between two chosen persons by a random 15 to 54 in each direction. |
| [Game clock advance](game-clock-advance.md) | fsm | 3 | 2 | 4 | source | gm_AdvanceGameClock is the timer callback that moves the game time forward during a round. It stops adding time once the clock reaches hour 23, which holds the day at its end until the round update starts a new one. |
| [Game rules overview](game-rules-overview.md) | dispatcher | 1 | 8 | 14 | source | The rules that move the world: rounds and time, people and dynasties, buildings and the market, crimes and privileges, fights, tavern games and missions. |
| [Gebaeude (building) visit](gebaeude-visit.md) | lifecycle | 2 | 5 | 10 | source | gm_RunGebaeudeVisit takes the player inside a building: it checks entry, plays the door sound, then loops over rooms, loading each interior scene and running the room menu until the player leaves, and finally restores the city view. |
| [Gegenspionage action](gegenspionage-action.md) | sequence | 4 | 4 | 8 | source | Gegenspionage (counter espionage) costs 4 points and ends every spying action (type 0x18) aimed at the actor by setting its due time to now. Each exposed spy gets an action record of type 0x18. |
| [Grid path search](grid-path-search.md) | fsm | 3 | 6 | 14 | source | RunBidirectionalPathSearch finds a walking route for a character on the town path grid. It expands one node from the start side and one from the goal side in turn until the two fronts meet, one side reaches the other end, or a side runs out of nodes. |
| [Hausbau construction action](hausbau-action.md) | fsm | 3 | 10 | 22 | native | Hausbau (house building) action record. Each tick of gm_HandleHausbau runs the step for action_state: pay, request the building record, create the scene model, clear the lot, then raise the build stages until the building is complete. Steps that change shared data advance through cm_SendSetHE, so the new state arrives with the processed command. |
| [Historical entry cursor](historical-entry-cursor.md) | fsm | 4 | 2 | 9 | source | Two cursors walk the lists of historical office holders and rulers. Each time amt_InitRulerEntity creates such a person its cursor moves on: the pending id becomes the current one and the following list entry becomes pending. |
| [Information only privilege handler](privilege-info-handler.md) | protocol | 3 | 5 | 10 | native | Shared behavior of 19 Privileg (privilege) handlers that grant a passive right and no action. They answer mode 1 with a menu label and mode 3 with a description box, and return whether the person holds the privilege. |
| [Insult action (Beleidigung, may lead to a duel)](duel-challenge-action.md) | sequence | 3 | 4 | 7 | source | gm_RunDuelChallengeAction insults a person, which may lead to a duel. AI persons send the insult (action 0x47, HE_BELEIDIGUNG) at once, human players pick an opponent and continue in d2_ShowDuelChallengeDialog. |
| [Interior ambience track](interior-ambient-track.md) | fsm | 3 | 2 | 8 | source | While the player is inside a building gm_UpdateAmbientAudio keeps one looping ambience track: tavern noise in the Wirtshaus guest room, a scriptorium track in room 0xf7, workshop noise in production buildings. The volume follows the number of people in the room. |
| [Interrogate someone privilege (drain target points)](drain-target-ap-action.md) | sequence | 4 | 6 | 14 | source | An office privilege that costs the actor 2 points and takes 3 points from a chosen person. Mask 0x8000 of flags +0x1c8 marks it as used and blocks a second use. |
| [Intimidation action](intimidation-action.md) | sequence | 3 | 4 | 7 | source | gm_RunIntimidationAction starts an intimidation of another person. AI persons send action 0x4b, HE_FURCHT_EINFLOESSEN (instill fear), at once, human players pick a victim and continue in d2_ShowIntimidationDialog. |
| [Loesegeld ransom action](loesegeld-action.md) | fsm | 3 | 6 | 12 | source | Loesegeld (ransom) action of the Diebesgilde (thieves guild). The entity in +0xac is asked to pay the amount in +0xb4 to the entity in +0xb0. A player answers a popup, an NPC decides by a roll once the due time passes. |
| [Loot carry phases](loot-carry-phase.md) | fsm | 3 | 4 | 9 | native | Sub phases of the carry loot task (state 6) in a tactical battle: walk to the goods item on the ground, pick it up, carry it to the WARENSAVE (goods store) marker of the own side and put it down. |
| [Meisterpruefung (master exam) trigger](meisterpruefung-trigger.md) | sequence | 3 | 3 | 5 | source | In the hourly character update gm_UpdateEntityAgingAndTraining lets craftsmen outside the dynasties (kinds below 10 other than 6 and 7) rise in their trade: when the training time for the next grade is complete and no exam is running, it starts action 0x24, the Meisterpruefung (master craftsman exam), at a cost of 4 action points. |
| [Mission condition check](mission-condition-check.md) | dispatcher | 2 | 4 | 55 | source | gm_CheckMissionCondition decides whether one victory condition of a mission is fulfilled. The condition number selects one of 24 tests on the player, the dynasty, its buildings or the town. |
| [Mission deed counter](mission-action-counter.md) | fsm | 4 | 2 | 8 | source | Campaign missions of five kinds count the player's deeds: gm_IncrementMissionActionCount adds one to the active mission's counter when the deed kind matches the mission kind. Other kinds are checked from game state and ignore this call. |
| [Missions, scripts and debug keys](map-game-rules-missions.md) | dispatcher | 2 | 5 | 8 | source | Missions, scripts and debug keys: the 4 machines of this part of the game and what activates them. A mission, a script command or a debug key is checked, and the matching machine takes over. |
| [Money lender offer cache](bank-loan-offer-cache.md) | fsm | 4 | 3 | 5 | source | A money lender building keeps three loan offers (principal, term in days, interest percent) at +0x71, +0x7d and +0x89 for player borrowers. gm_GenerateLoanOffers rolls new offers only while all three principals are 0; after that it hands out the stored ones. d2_ChooseNewLoan marks a taken offer with principal -1, so each offer can be taken once per round; the round end clears the three amounts. |
| [Object base price cache](objekt-price-cache.md) | fsm | 4 | 2 | 4 | source | Each object prototype caches its computed base price in price_cache (+0x38). The first eval_ObjektPreis2Credits call for an object computes the price from its capacity and divisor, the work cost bytes of the building that makes it and the prices of its ingredients, stores price * 0.06875 as an int and returns the price scaled by the percentage and 2.2. Later calls only scale the cache. |
| [Object query filter setup](object-query-setup.md) | dispatcher | 4 | 5 | 11 | source | gm_QueryEntities starts a search through an object list (inventory, room contents, the global instance table). Its variable arguments are filter opcodes that set the global query filters; the search itself is then stepped with gm_NextEntityQueryMatch. |
| [Office privilege handler with per round use flag](privilege-action-handler.md) | protocol | 3 | 7 | 20 | source | Flow of eight Privileg (privilege) handlers that start an office action: the two law proposals, Unterschlagung (embezzlement), change seats (named Gegenspionage, counter espionage, in the sources), Wunder (miracle), office support and two Verhoer (interrogation) variants. Modes 1 and 3 act for the office holder, modes 2 and 4 act through the proxy stored at request + 0x21c, a person the actor is blackmailing. |
| [Outdoor ambient sound](ambient-audio.md) | fsm | 3 | 4 | 17 | source | gm_UpdateAmbientAudio runs every frame. In the city view it plays season dependent one shot sounds (birds, dog barks, horses, chickens) on random timers and keeps a cricket loop running, quieter the higher the camera is. Rain, winter and interiors silence the loops. |
| [People and dynasties](map-game-rules-people.md) | dispatcher | 2 | 13 | 24 | native | People and dynasties: the 12 machines of this part of the game and what activates them. A fact about a person changes, and the matching machine takes over. |
| [Per round character flag reset](round-entity-flag-reset.md) | flags | 3 | 2 | 6 | source | At each round change gm_RunRoundUpdate masks two flag words of every character. The cleared bits are once per round latches: a privilege or action sets its bit when used and can be used again after the round change. |
| [Player turn begin sequence](player-turn-begin.md) | sequence | 2 | 14 | 19 | native | gm_BeginPlayerTurn runs once when a new round starts for the local player. It fades out, syncs with the host, makes sure the standing round actions exist, shows the round scroll, settles event costs, queues random events and resets per round NPC data. |
| [Pregnancy and birth](pregnancy-cycle.md) | fsm | 3 | 2 | 10 | source | Each time a married woman is aged, gm_UpdateEntityPregnancy adds a fertility step to the float at character +0x7c (cm_RequestChangeFloat adds its value). Once the sum exceeds 1.0 the next update brings a child and the value drops to between -0.5 and 0. |
| [Privileg handler dispatch](privilege-dispatch.md) | dispatcher | 2 | 3 | 63 | native | Routes a Privileg (privilege of rank, office or title) request to one of 58 handlers by index. gm_CheckPrivilege validates the index and the entity, then calls gm_PrivilegeHandlers[index] and returns its result code. |
| [Privileg request protocol](privilege-request.md) | protocol | 3 | 8 | 12 | native | Shared flow of a Privileg handler. The request mode selects a query or an execution, on the entity's own office or through the office of a person it is blackmailing. The handler returns 1 (not available), 2 (available), 9 (blocked, because the entity itself is being blackmailed) or 10 (available by proxy, the blackmailed person). |
| [Production share adjust](production-share-adjust.md) | fsm | 4 | 3 | 9 | source | gm_AdjustProductionShare sets the percentage of a workshop's capacity given to one product, chosen on a slider of the production settings dialog. The difference is taken from or given to the other unlocked products one point at a time, round robin from a cursor kept between calls. |
| [Random disaster scheduler](disaster-scheduler.md) | fsm | 3 | 7 | 16 | native | Once per round the host adds a random amount to a disaster meter. When the meter passes its threshold a city wide disaster action is started: Pest (plague, kind 0x59), Brand (fire, kind 0x4e) or a storm (kind 0x50). While that action runs the scheduler waits, then starts over. |
| [Random turn event dispatcher](entity-turn-event-dispatch.md) | dispatcher | 2 | 6 | 14 | native | Routes one random turn event (Zufallsereignis) for an entity to one of 69 handlers. gm_SendRandomTurnEvents queues the events as action 0x42 packets and gm_DispatchEntityMessage runs the handler when the action fires. |
| [Random turn event handlers 0x00 to 0x1b](entity-turn-event-handlers-00-1b.md) | dispatcher | 3 | 32 | 117 | source | Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied). |
| [Random turn event handlers 0x1c and 0x2d to 0x44](entity-turn-event-handlers-2d-44.md) | dispatcher | 3 | 25 | 89 | native | Outcome of each random turn event handler in this range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied). |
| [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](entity-turn-event-handlers-1d-38.md) | dispatcher | 3 | 24 | 88 | source | Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied). |
| [Richest person cache](richest-person-cache.md) | fsm | 4 | 2 | 5 | native | gm_FindRichestEntity keeps the richest living person in a cached record pointer with the year it was computed and that person's wealth. It rescans all 768 entity slots only when the year has advanced or the cached person is gone, so the turn start, the sermon collection and the chain statistics all see the same person within one year. |
| [Room menu dispatcher](gebaeude-visit-room-dispatch.md) | dispatcher | 3 | 6 | 8 | source | Inside a building the type id of the current room object selects one of 44 room menus (45 room types; 0xe5 and 0xe6 share the church menu), or the default interior for plain rooms. Tutorial hooks 0x19 and 0x1a fire before and after the menu. |
| [Room menus, room types 0x100 and above](gebaeude-room-menus-high.md) | dispatcher | 4 | 20 | 36 | source | Half of the room type switch in gm_RunGebaeudeVisit: which interior menu opens for room types from 0x100 (town hall, guild hall, customs, tavern host, brewery, alchemist, tailor, residence extras). |
| [Room menus, room types below 0x100](gebaeude-room-menus-low.md) | dispatcher | 4 | 30 | 56 | source | Half of the room type switch in gm_RunGebaeudeVisit: which interior menu opens for room types below 0x100 (residence rooms, tavern table, church, dungeon, guard rooms, workshops). |
| [Round change update](round-update.md) | sequence | 2 | 17 | 21 | native | gm_RunRoundUpdate runs once when a round (game year turn) ends: it clears the per round flags of all 768 characters, shows the round start form, and on the host runs the yearly passes (buildings, ageing, taxes, offices, titles, economy, disasters, immigrants) before the next round begins. |
| [Round counters advance](round-counters-advance.md) | sequence | 3 | 6 | 7 | source | gm_AdvanceRoundCounters runs inside the yearly round update. It shifts five statistic histories by one year, recomputes the tax slots of all 768 persons, applies the faith law and clears the per round counters of all 256 buildings. |
| [Round pass over the buildings of one owner](owner-building-round-pass.md) | sequence | 3 | 12 | 33 | native | Once per round the host runs gm_UpdateOwnerBuildings for every living character. It resets his buildings' counters, lets the buildings decay, hands ownerless ones to the city, pays the workers' wages, shifts their mood, sends unhappy workers into quitting or stealing, and finally empties the cash boxes into his purse. |
| [Rounds, time and weather](map-game-rules-time.md) | dispatcher | 2 | 11 | 20 | native | Rounds, time and weather: the 10 machines of this part and what activates them. A game minute, day or round passes, and the matching machine takes over. |
| [Script command AttachAnim wait](script-attach-anim-wait.md) | protocol | 4 | 2 | 4 | source | The scene script commands AttachAnim and AttachAnimLooped start an animation on a character. In blocking script mode the script then sleeps and the same function is polled until none of the character's three animation slots is busy. |
| [Shift hour latch](worker-hour-latch.md) | flags | 4 | 2 | 5 | source | gm_UpdateWorkerArrival acts once per character at 7:00, 12:00 and 18:00. Bit 0x1000 of the character flags at +0x1b4 remembers that the hour was handled; any other hour clears it. |
| [Special object use dispatcher](special-object-use.md) | dispatcher | 3 | 4 | 9 | source | Runs one use of a special object (potions, gifts, tools of mischief). gm_UseSpecialObject looks the object id up in gm_SpecialObjectOffers, refuses it when the user already carries one of the entry's blocking flags, calls the entry's effect handler and, when the effect succeeds, sets the entry's flags on the user, starts the reuse timer or consumes the object, records the entry's crime and shows the result text to the player. |
| [Tactical combat unit task](combat-unit-task.md) | fsm | 2 | 10 | 48 | native | In a tactical battle (building raid, duel of bands) each side has up to 16 unit task records. gm_UpdateTaskProgress steps every record once per battle frame: it waits for the last command of the unit, then walks, attacks, hides, captures the flag or carries loot according to the task state, and reports the task as finished by sending the record back with state 0. |
| [Tavern card game session](card-game-session.md) | lifecycle | 2 | 5 | 12 | native | Life of one card game in the Wirtshaus (tavern): gm_InitCardGame seats the local player against two random guests and sets the stake, each round takes an ante, and gm_SettleCardGameRound pays the pot to the player on a win. |
| [Tavern deal direction bias](wirtshaus-offer-direction.md) | fsm | 4 | 2 | 4 | source | When the player asks a tavern guest for a deal (d2_ShowWirtshausDialog), gm_ResolveWirtshausOffer prices it from the player's wealth and decides whether the player is the seller or the buyer. A per-player float at entity table +0x58 biases the choice: after the player sells it rises by 0.2 to 0.31, after the player buys it falls by the same amount, so deals tend to alternate. |
| [Tavern dice game state](dice-game-state.md) | fsm | 3 | 6 | 14 | source | Decides whose turn it is and who wins the Wirtshaus (tavern) dice game. Each call of gm_UpdateDiceGameState looks at both sides (dice thrown, status) and moves game field +8 to the next turn or to a result. |
| [Tavern games](map-game-rules-games.md) | dispatcher | 2 | 4 | 6 | source | Tavern games: the 3 machines of this part and what activates them. The player sits down at a tavern game, and the matching machine takes over. |
| [Timed special object expiry](timed-object-expiry.md) | fsm | 3 | 3 | 4 | source | Special objects with a duration (potions, scents, protective items in use) carry a minute counter. gm_TickStampedItems visits 32 character slots per call, subtracts the elapsed game minutes and, when the time is up, switches the object off, tells the player and removes it. |
| [Title rank advance](title-rank-advance.md) | fsm | 3 | 5 | 7 | source | gm_AdvanceTitle checks one person's wealth against the threshold of the next Titel (title of nobility, byte +0x0d, 1 to 9). Persons of the lowest title are only invited to acquire the next one. From title 2 on the title rises by one step. |
| [Verhoer (interrogation) action](verhoer-action.md) | sequence | 3 | 6 | 18 | source | gm_HandleVerhoer lets an office holder order a Verhoer (interrogation) of another. It costs 8 action points (entity value +0x194), sends an office command that removes the target from his office seat, and marks the privilege as used this round (mask 0x40000 of +0x1cc). |
| [Workshop chimney smoke](building-smoke-effect.md) | fsm | 3 | 2 | 5 | source | A building smokes while someone works in it. gm_UpdateBuildingSmokeEffect starts the script effekte\Schornstein_dunkel.esc at the chimney marker when a worker of the building is in work state 4 during opening hours, and stops it when nobody works. |
| [Wunder (miracle) action](wunder-action.md) | sequence | 4 | 4 | 10 | source | gm_HandleWunder lets a church office holder work a Wunder (miracle) for 4 action points (entity value +0x194), applying one of six random miracle effects. AI persons do it at once, the local player confirms in a dialog. |
| [Yearly town price update](town-season-price-update.md) | sequence | 3 | 8 | 16 | native | gm_UpdateTownSeasonPrices refreshes one town's goods table. It reads the town's size for the current date from a curve of yearly points, then moves basis stock, supply and price of all 85 goods, and on the host refreshes what is on offer. |
