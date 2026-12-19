# Curiosities

Generated from [`curiosities.json`](curiosities.json). Do not edit.

Funny, strange, dead or broken things the atlas work found in the game code, and logic bugs a player
can use. Each entry cites the code that shows it. Basis: native means read in the shipped program's
code, source means byte-verified C, observed means seen in a recorded game.

## Exploits (2)

### A lease bought for -1

If nobody bids in a later round of a lease auction, the stored bid of the current leader becomes -1 while he stays the winner. The lease goes to him at a price of -1, that -1 is written into the building and the payment is sent with amount -1. The round loop writes -1 into the bid of everyone who did not bid this round, and the result reads the winner's bid from that same array.

Machine: [Auction of a lease (Auktion)](machines/cutscenes/cut-auction.md) · Evidence: `GOLDTL 0x004e3a19`, `GOLDTL 0x004e3b24`, `replayed recorded game (maintainer, 2026-12-17)` · Basis: seen in a recorded game

### A shared monopoly

In a game with several human players, the building monopoly mission goal counts the buildings of all human players together. gm_HasBuildingGroupMonopoly ignores the player it is asked about, and the ownership count accepts any building whose owner is a human player (kind 6 or 7), so humans who split the six building classes between them all meet the goal.

Machine: [Mission condition check](machines/game-rules/mission-condition-check.md) · Evidence: `gm_HasBuildingGroupMonopoly.c:12`, `gm_SummarizeBuildingOwnership.c:36` · Basis: byte-verified C source

## Bugs (112)

### Loans the computer can never get

The loan branch of a computer dynasty's plan to build a Domizil (residence) or a sculpture never succeeds. Both pass their own method id (0x40 and 0x43) to ai_StartKreditNehmen, which returns 0 for every id except 0x33, 0x13, 0x10 and 0x11.

Machine: [AI method 0x40 Domizil (pick)](machines/ai/ai-start-domizil.md), [AI method 0x43 Sculpture (pick)](machines/ai/ai-start-sculpture.md) · Evidence: `GOLDTL 0x0048d810`, `GOLDTL 0x0048e9a0`, `ai_StartKreditNehmen.c:68` · Basis: read in the shipped program's code

### A cart inside a person hangs the game

Creating a cart walks up its parent chain to find the building it stands in. If the chain reaches a person instead of a building, the loop resolves the same id again forever and the game hangs; the server build logs "Karren in Spieler erzeugt?!?" (cart created inside a player) on every pass.

Machine: [Karren (cart) object setup](machines/game-core/gm-alloc-karren-spawn.md) · Evidence: `spiel.c:2310`, `spiel.c:2323`, `GOLDTL 0x00503259` · Basis: byte-verified C source

### The 17th dynasty leaves a half-built person

Creating a 17th dynasty fails only after a person slot has been claimed. By the time gm_AllocSpieler sees that the dynasty counter is already 16 and returns 0xffff, it has written the slot's index, id and traits and raised the character count, so a half-built person stays in the people table.

Machine: [gm_AllocSpieler creation sequence](machines/game-core/gm-alloc-spieler-sequence.md) · Evidence: `spiel.c:5523`, `spiel.c:5803` · Basis: byte-verified C source

### A ransom cap that rolls again

The ransom base is meant to be a roll of 1.2 to 2.0 million capped at the captive's wealth. The cap compares the wealth with one roll and, when that roll is lower, uses a second independent roll instead, so for a captive worth between 1.2 and 2.0 million the base can be higher than his wealth. The ransom asked is 2 to 10 percent of that base, depending on how many rounds the captive is still to be held.

Machine: [Loesegeld dialog](machines/ui/ui-d2-loesegeld-dialog.md) · Evidence: `d2_RunLoesegeldDialog.c:142` · Basis: byte-verified C source

### Two weapons for one click

One click in the equipment dialog can hand a worker two weapons. After a weapon from the building's store is handed out, the same click also scans the trade cart slots and hands out a selected cart weapon, and the cart path skips the "already armed" test that the store path makes.

Machine: [Worker equipment dialog](machines/ui/ui-d2-equipment-dialog.md) · Evidence: `d2_RunEquipmentDialog.c:141`, `d2_RunEquipmentDialog.c:174` · Basis: byte-verified C source

### Twice the friendship at the regulars' table

When a Stammtisch (regulars' table) meets, favour between the owner and each member rises by 3, but favour between two members rises by 6 in each direction. The member loop visits every ordered pair and sends both directions each time, so each direction gets two +3 updates.

Machine: [Alliance command dispatch](machines/game-rules/alliance-command-dispatch.md) · Evidence: `gm_HandleAllianceCommand.c:195`, `command.c:5467` · Basis: byte-verified C source

### Control number -1

When all 1023 interface control slots are in use, creating another control does not fail cleanly. The free-slot search returns -1, and the table limit test compares that with 0x400 as a signed number, so -1 passes and the new control is written just before the start of the control table.

Machine: [GUI control slot lifecycle by kind](machines/ui/ui-element-lifecycle.md) · Evidence: `GOLDTL 0x0046989a`, `GOLDTL 0x004699fa` · Basis: read in the shipped program's code

### An animation freed while it is being released

Releasing the last reference to an animation can free that animation in the middle of the release. The cache trim counts it as unused and may evict it as the oldest entry; when the trim then still cannot get under the budget it returns 0, and d3_ReleaseAnim goes on working with the freed record.

Machine: [Animation cache](machines/engine3d/d3-anim-cache.md) · Evidence: `d3_ReleaseAnim.c:100`, `d3_ReleaseUnusedAnimations.c:20` · Basis: byte-verified C source

### "Show all improvements" opens something else

The building options panel opens the improvements overview for a click with no list element (-1). Before that test it compares the element with every option's handle, and options not on the panel keep handle -1, so the click opens the first missing option's dialog instead. The overview opens only when every earlier option is on the panel.

Machine: [Gebaeude options panel](machines/ui/ui-d2-gebaeude-optionen-dialog.md) · Evidence: `GOLDTL 0x005c410b`, `GOLDTL 0x005c4531`, `GOLDTL 0x005c480d` · Basis: read in the shipped program's code

### An object build that never finishes

Action 0x0c (HE_OBJEKT_BAUEN, build object) waits once a minute for a progress counter to pass 32 before it binds the new object to its 3D model and frees itself. It sets that counter to 0 and nothing counts it up, so the action never ends.

Machine: [Action 0x0c (HE_OBJEKT_BAUEN) object creation](machines/actions/action-0x0c-objekt-bauen.md) · Evidence: `he_RunAction0x0c.c:46`, `he_RunAction0x0c.c:57` · Basis: byte-verified C source

### A favour window measured against garbage

When a computer player searches for a target within a favour range, for example a building of someone it likes at most 32 to 63 for a cannon tower shot, the search compares each favour with an uninitialised local variable for both bounds. A candidate passes only if its favour equals that stale value.

Machine: [AI method 0x42 Cannon Tower (pick)](machines/ai/ai-start-cannon-tower.md) · Evidence: `ai_FindEntityInFavorRange.c:48`, `GOLDTL 0x004a5f6d`, `ai_StartCannonTower.c:87` · Basis: byte-verified C source

### A blood feud curse for five coins

The fortune teller's blood feud curse costs 32000 per level, but the money check asks only for as many coins as the curse level (0 to 5). A nearly broke player therefore passes the check, and the full price is then requested from him anyway.

Machine: [Zigeuner Blutrache (curse) dialog](machines/ui/ui-d2-blutrache-curse-dialog.md) · Evidence: `GOLDTL 0x005e5cdb`, `GOLDTL 0x005e5d37`, `gm_CheckEntityStock.c` · Basis: read in the shipped program's code

### Damaging a conquered building repairs it

After a won fight, choosing to damage the conquered building raises its condition by 1 to 20 points. The choice passes 20 minus a roll of 0 to 19, a positive number, to gm_AdjustGebaeudeCondition, which adds it; the game's real damage events pass negative numbers.

Machine: [Combat end cutscene (result pages and spoils)](machines/ui/ui-d2-combat-end-cutscene.md) · Evidence: `GOLDTL 0x004d73f0`, `gm_AdjustGebaeudeCondition.c` · Basis: read in the shipped program's code

### Spring music outstays the spring

The outdoor music track is stopped when the season changes, except when spring ends. The code treats a stored season of 0 as "not known yet" and only records the new season, but 0 is spring.

Machine: [Background music scheduler](machines/audio/music-scheduler.md) · Evidence: `msx_StopOutdoorTrackOnSeason.c:62`, `gm_GetSeason.c` · Basis: byte-verified C source

### Half of the won carts never arrive

Random event 0x31, in which a dynasty wins a cart in a bet, silently fails half the time. A coin toss picks a downward search for the person to name in the message, but that loop only runs while the index is below its end, which is never true when counting down, so nobody is found and the event is declined.

Machine: [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](machines/game-rules/entity-turn-event-handlers-1d-38.md) · Evidence: `gm_DamageRandomBuilding.c:155`, `gm_DamageRandomBuilding.c:172`, `GOLDTL 0x0068127c`, `GOLDTL 0x004ba9f0` · Basis: byte-verified C source

### A blood feud that hits one ally

A computer player's blood feud should turn the victim against up to four people, but its participant count only grows when a lookup fails. With valid participants only the first is affected, and each failed lookup adds an empty entry that the loop then reads through.

Machine: [Run: Blutrache (blood feud)](machines/ai/ai-run-blutrache.md) · Evidence: `ai_RunBlutrache.c:35`, `ai_RunBlutrache.c:41`, `ai_RunBlutrache.c:50` · Basis: byte-verified C source

### Studies ordered for person 0

When a computer player sends someone to study, the order goes to the person whose id is 0 instead of the planned student. The handler looks up the fixed id 0 and never reads the student id from the order.

Machine: [Run: Studium (university study)](machines/ai/ai-run-studium.md) · Evidence: `ai_RunStudium.c:22`, `GOLDTL 0x004a10a5` · Basis: byte-verified C source

### A lobby seat that may be taken

When a player joins the lobby asking for a seat someone else already holds, the server looks for a free seat number but marks the taken ones by connection position, not by seat number. The newcomer gets the first unmarked position as his seat number, which another player may still hold.

Machine: [Join request handling](machines/lobby/lb-player-has-joined.md) · Evidence: `lobbycommands.c:218`, `lobbycommands.c:224` · Basis: byte-verified C source

### An empty regulars' table cannot be joined

The Stammtisch dialog draws its seat list and the "Join the regulars' table" line only when a seat changed since the last frame. At a table that is empty when the dialog opens nothing ever changes, so the join line never appears and the player cannot start the table from this dialog.

Machine: [Player Stammtisch dialog](machines/ui/ui-d2-player-stammtisch-dialog.md) · Evidence: `GOLDTL 0x005a210d`, `GOLDTL 0x005a2213`, `GOLDTL 0x005a23d4` · Basis: read in the shipped program's code

### A curse pays the computer dynasty

In GoldTL, the computer dynasty can gain the quoted cost of a curse. Its run callback sends a transfer from the caster to destination -1 with the amount negated, and the debit handler subtracts that negative amount from the caster’s balance.

Machine: [AI method 0x45 Verfluchen](machines/ai/ai-method-verfluchen.md) · Evidence: `GOLDTL 0x004abb47`, `ai_RunVerfluchen.c:18`, `command.c:3507`, `spiel.c:2651` · Basis: read in the shipped program's code

### A late storm writes past the weather tables

In GoldTL, a storm started at 21:00 or later writes beyond the 24 hourly slots. The start handler writes both weather values at the next three hour indices without wrapping or clamping them.

Machine: [Wirbelsturm (whirlwind) event, kind 0x50](machines/actions/he-run-weather-storm.md) · Evidence: `GOLDTL 0x0056da4f`, `GOLDTL 0x0056da5e`, `GOLDTL 0x0056da65` · Basis: read in the shipped program's code

### A repeat upgrade order can charge twice

In GoldTL, when the upgrade dialog accepts a repeat order for a building whose upgrade is still running, it requests payment before sending the order. The action start handler frees the new order on seeing the building’s upgrade bit and issues no refund.

Machine: [Building upgrade request](machines/ui/ui-d2-building-upgrade-dialog.md), [Building upgrade (Gebaeude = building), kind 0x1e](machines/actions/he-run-set-geb-upgrade.md) · Evidence: `GOLDTL 0x005c3452`, `GOLDTL 0x005c345c`, `GOLDTL 0x005c35a5`, `GOLDTL 0x00563c90` · Basis: read in the shipped program's code

### A ninth cannon registers in front of the cannon table

In GoldTL, registering a new cannon with all eight records occupied returns success and writes its ID one record before the table. The free index stays at -1 and the bounds check accepts -1.

Machine: [Cannon tower volley slots](machines/engine3d/d3-cannon-projectile-slots.md) · Evidence: `GOLDTL 0x004f0995`, `GOLDTL 0x004f09a5` · Basis: read in the shipped program's code

### Cancelling sound options keeps the previewed volumes

Dragging a slider in GoldTL immediately previews the music and effects levels. Cancel and Esc close the dialog without restoring those live levels. Only OK saves the settings.

Machine: [Sound options dialog](machines/ui/ui-d2-sound-options-dialog.md) · Evidence: `GOLDTL 0x005e3150`, `d2_ShowSoundOptions.c:120`, `d2_ShowSoundOptions.c:132`, `d2_ShowSoundOptions.c:144` · Basis: byte-verified C source

### A cancelled hire still checks a command ticket

Cancelling the hire or losing its building frees and clears the action. The handler then continues into state 0 and checks command ticket 0 from the cleared record.

Machine: [Random journeyman (Geselle) hire action](machines/actions/action-hire-journeyman.md) · Evidence: `GOLDTL 0x00550150`, `GOLDTL 0x00546190`, `he_RunHireJourneymanAction.c:30`, `he_FreeAction.c:65` · Basis: byte-verified C source

### Removing a stack leaves its child slots occupied

Removing an object from a stack clears its type and decrements the object count. The recursive cleanup unlinks its children and releases their resources while leaving their slot types set.

Machine: [Objekt (object) record lifecycle](machines/game-core/gm-objekt-lifecycle.md) · Evidence: `GOLDTL 0x00502e30`, `GOLDTL 0x00502f80`, `spiel.c:2008`, `spiel.c:2097` · Basis: byte-verified C source

### Accepting a ransom skips state 3

Accepting the ransom in the player prompt sets state 3, then the shared exit overwrites it with -1. The computer branch returns with state 3 still set.

Machine: [Loesegeld ransom action](machines/game-rules/loesegeld-action.md) · Evidence: `GOLDTL 0x00569a90`, `gm_HandleLoesegeld.c:140`, `gm_HandleLoesegeld.c:162`, `gm_HandleLoesegeld.c:225` · Basis: byte-verified C source

### The divorce prompt shows a larger settlement

The divorce prompt displays the sum of an 8% share and a separately rounded 4% share of wealth. The funds check and the actual transfer use only the 8% share.

Machine: [Divorce action](machines/ui/ui-d2-divorce-action.md) · Evidence: `GOLDTL 0x005d52d0`, `d2_RunDivorceAction.c:87`, `d2_RunDivorceAction.c:94`, `d2_RunDivorceAction.c:108`, `d2_RunDivorceAction.c:125` · Basis: byte-verified C source

### A demolition order waits for a missing building

If the target building is already missing when the demolition order starts, the handler returns in state 0 with the action still allocated. The next update starts at the same building lookup.

Machine: [GebAbreissen (demolish building) action](machines/actions/he-update-geb-abreissen.md) · Evidence: `GOLDTL 0x00564210`, `he_UpdateGebAbreissen.c:51` · Basis: byte-verified C source

### A failed death pact collection frees the action twice

If the debtor’s treasury is at or below the amount due, the collection frees the action in that branch and again at the end of the handler. Both calls decrement the active action count when the first free succeeds.

Machine: [Pakt mit dem Tod (death pact) debt collection, action 0x8e](machines/actions/action-death-pact-collection.md) · Evidence: `GOLDTL 0x0057a180`, `GOLDTL 0x00546190`, `he_RunDeathPactCollection.c:29`, `he_RunDeathPactCollection.c:48`, `he_FreeAction.c:64` · Basis: byte-verified C source

### Dismissing the unload picker clears the selected good

Right-clicking out of the trade route’s unload picker without choosing a good returns 0. The route editor stores that value directly in the slot.

Machine: [Trade route: choose good](machines/ui/ui-d2-choose-routing-good-dialog.md) · Evidence: `GOLDTL 0x004bea00`, `GOLDTL 0x004bf74c`, `GOLDTL 0x004bf758`, `d2_RunChooseRoutingGoodDialog.c:63`, `d2_RunChooseRoutingGoodDialog.c:99` · Basis: read in the shipped program's code

### Clearing a crime record can leave its slot occupied

Removing a person clears the identifiers of crime records that match the person in the field at +0x16. The record keeps its state, so the allocator still skips that slot if the state is nonzero.

Machine: [Straftat (crime) record state](machines/commands/cm-straftat-record-state.md) · Evidence: `GOLDTL 0x00506ab0`, `GOLDTL 0x004f57e0`, `spiel.c:4090`, `spiel.c:4103`, `cm_FindFreeCrimeSlot.c:18` · Basis: byte-verified C source

### Dog barks use the birds’ seasonal chance

Dog barks and the first bird call roll against the same probability in the season table. They use separate timers.

Machine: [Outdoor ambient sound](machines/game-rules/ambient-audio.md) · Evidence: `GOLDTL 0x004c16c0`, `GOLDTL 0x004c1c20`, `gm_UpdateAmbientAudio.c:103`, `gm_UpdateAmbientAudio.c:221` · Basis: byte-verified C source

### A threat starts even after a missing person cancels it

The threat start handler requests cancellation if either person lookup fails. It then sends the start command and uses both lookup results, so the missing person causes a crash.

Machine: [Drohen (threaten), kind 0x2e (HE_DROHEN)](machines/actions/action-0x2e.md) · Evidence: `GOLDTL 0x0054b150`, `he_StartAction0x2e.c:44`, `he_StartAction0x2e.c:51` · Basis: byte-verified C source

### The master exam prompt assumes there is a study

Accepting the master exam notice searches the current building for a study. If the building exists but the search fails, the handler tries to read the study ID from the empty result.

Machine: [Meisterpruefung training notice (action 0x25)](machines/actions/action-meisterpruefung-notice.md) · Evidence: `GOLDTL 0x00565100`, `he_RunMeisterpruefungNotice.c:79` · Basis: byte-verified C source

### A missed cannon shot can carry stale hit data

A cannonball that leaves the map clears just its own hit ID before passing the shared hit buffer to the cannon window. The window copies the full record, including other fields left over from earlier updates.

Machine: [Cannon tower volley slots](machines/engine3d/d3-cannon-projectile-slots.md) · Evidence: `GOLDTL 0x004efde0`, `GOLDTL 0x00586bd0`, `d3_UpdateCannonProjectiles.c:135`, `d2_OnKanoneSlotUpdate.c:20` · Basis: byte-verified C source

### Crime severity can boost an AI action’s score

The AI adds a crime adjustment to the divisor for positive effects. If the actor’s value at +0x10C is below 2, more severity lowers the divisor and increases a positive contribution while the divisor stays positive.

Machine: [Method selection for one entity](machines/ai/ai-method-selection.md) · Evidence: `GOLDTL 0x004a4680`, `ai_ComputeActionScore.c:44`, `ai_ComputeActionScore.c:85` · Basis: byte-verified C source

### The woodcutter’s order lookup compares against zero

When selected workers are assigned to a product, the dialog searches existing orders against a slot field initialized to zero. A running order for a nonzero product therefore fails the comparison, and the dialog can submit a new order for that product.

Machine: [Holzfaeller interior HUD](machines/ui/ui-d2-holzfaeller-interior-hud.md) · Evidence: `GOLDTL 0x0059c000`, `d2_ResetBuildingUiSlots.c:74`, `d2_ResetBuildingUiSlots.c:327`, `d2_ResetBuildingUiSlots.c:351` · Basis: byte-verified C source

### The last rumor reads past the shuffled order

The hints action uses index 26 after reading all 26 shuffled entries. It then parks in state 1, which has no handler branch.

Machine: [Event 0x84: rumor hint messages](machines/actions/action-event-0x84-rumors.md) · Evidence: `GOLDTL 0x00570250`, `GOLDTL 0x0077e020`, `he_InitEvent0x84Rumors.c:26`, `he_RunEvent0x84Rumors.c:29` · Basis: byte-verified C source

### Some buildings can reach zero condition without collapsing

The condition update requests a collapse only for building categories below 0x17, with additional exclusions among those categories. Buildings outside that range can reach zero condition without a collapse request from this routine.

Machine: [AI method 0x39 Upgrade Zunft (pick)](machines/ai/ai-start-upgrade-zunft.md) · Evidence: `GOLDTL 0x0050ff70`, `gm_AdjustGebaeudeCondition.c:37` · Basis: byte-verified C source

### A departed worker’s equipment buttons stay in the row cache

When a worker leaves the equipment list, the row updater clears the worker reference and destroys the portrait, background and window. It skips the six item-button records, which are checked separately for rows with a worker still present.

Machine: [Training dialog unit row](machines/ui/ui-d2-training-row.md) · Evidence: `GOLDTL 0x005c6a10`, `d2_UpdateTrainingRows.c:62`, `d2_UpdateTrainingRows.c:79` · Basis: byte-verified C source

### Accepting protection money requests two transfers

Accepting the demand issues a payment and sets the running protection action to state 3 with the accepted outcome. The accepted branch of state 3 requests the same payment again.

Machine: [Schutzgeld (protection money) action](machines/actions/action-schutzgeld.md) · Evidence: `GOLDTL 0x00553110`, `GOLDTL 0x00553823`, `GOLDTL 0x00553875`, `he_RunSchutzgeldDialog.c:81` · Basis: read in the shipped program's code

### A closed protection prompt can reopen after it is freed

Cancelling the prompt or losing its referenced action or building frees and clears its action record. The handler then switches on the cleared state and enters the dialog setup again.

Machine: [Schutzgeld (protection money) answer dialog](machines/actions/he-run-schutzgeld-dialog.md) · Evidence: `GOLDTL 0x00553110`, `GOLDTL 0x00546190`, `he_RunSchutzgeldDialog.c:49`, `he_RunSchutzgeldDialog.c:110`, `he_FreeAction.c:65` · Basis: byte-verified C source

### The protection demand formats text in only two languages

The protection-money prompt formats the demand only for language indices 0 and 1. It opens the form for other indices and skips the text insertion.

Machine: [Schutzgeld (protection money) answer dialog](machines/actions/he-run-schutzgeld-dialog.md) · Evidence: `GOLDTL 0x00553110`, `he_RunSchutzgeldDialog.c:110`, `he_RunSchutzgeldDialog.c:118` · Basis: byte-verified C source

### The sabotage charge has two argument orders

The sabotage formatter uses the same template with victim and building in one order for German and English, and reversed for French. The Italian and Spanish language cases leave the output untouched by this branch.

Machine: [Charge text by crime kind](machines/offices/gs-straftat-text-format.md) · Evidence: `GOLDTL 0x004f53a0`, `gs_FormatStraftatTextHigh.c:60` · Basis: byte-verified C source

### Exact cash cannot buy an offered building

The buy button checks whether the player has strictly more cash than the asking price. A player with exactly the asking price never reaches the confirmation prompt.

Machine: [Gebaeude options panel](machines/ui/ui-d2-gebaeude-optionen-dialog.md) · Evidence: `GOLDTL 0x005c3f10`, `d2_RunGebaeudeOptionenDialog.c:391` · Basis: byte-verified C source

### The lender checks the same loan count against both limits

The dialog counts loans across all lenders and loans at the current bank. Both the nine-loan and three-loan refusal checks use the current bank’s count, so nine loans elsewhere do not trigger the overall limit.

Machine: [Geldleihe (money lender) loan dialog](machines/ui/ui-d2-loan-dialog.md) · Evidence: `GOLDTL 0x005a45c8`, `GOLDTL 0x005a45e9`, `GOLDTL 0x005a4609`, `GOLDTL 0x005a4622` · Basis: read in the shipped program's code

### The death pact’s rescue excludes player characters

The pact prompt can take payment from the local player and set the rescue flag on that character. The ageing routine only consumes the flag to restore health for characters outside player kinds 6 and 7.

Machine: [Pakt mit dem Tod (death pact) collector walk, action 0x8a](machines/actions/action-death-pact.md) · Evidence: `GOLDTL 0x00579460`, `GOLDTL 0x00579390`, `GOLDTL 0x004fe5f0`, `he_HandleDeathPactPrompt.c:84`, `he_AcceptDeathPactPayment.c:39`, `gm_AgeAndUpdateEntity.c:245` · Basis: byte-verified C source

### The progress overlay leaves a fade slot occupied

When the progress overlay finishes, it starts a fade with flag 2 and discards the returned pointer. The sweep frees overlays marked with flag 8, so this path leaves its slot occupied. The fade allocator returns null when all 32 slots are in use.

Machine: [Full screen fade overlay](machines/ui/ui-d2-screen-fade-overlay.md) · Evidence: `GOLDTL 0x00526bf0`, `GOLDTL 0x004730c0`, `GOLDTL 0x00473320`, `d2_UpdateProgressOverlay.c:127`, `d2_StartScreenFade.c:40` · Basis: byte-verified C source

### A trade order can pass the reserve check below reserve

The buy path subtracts the reserve from stock and compares the result with the requested amount as unsigned. A negative difference can therefore leave the requested amount in place, subject to the later budget limit.

Machine: [Handelsroute (trade route) stop handler, kind 0x0b](machines/actions/action-handelsroute-trade.md) · Evidence: `GOLDTL 0x00573684`, `GOLDTL 0x0057368b`, `GOLDTL 0x005736bd` · Basis: read in the shipped program's code

### The object-building action waits on a counter it never advances

The action zeroes its progress counter on entering state 2. It advances the due clock each time through that state, but it can only finish normally when something else raises the counter above 32.

Machine: [Action 0x0c (HE_OBJEKT_BAUEN) object creation](machines/actions/action-0x0c-objekt-bauen.md) · Evidence: `GOLDTL 0x00573a80`, `he_RunAction0x0c.c:45`, `he_RunAction0x0c.c:50` · Basis: byte-verified C source

### Haunting sends its next due date before adding the delay

The haunting handler sets the due date to now and sends the transition to state 5. The packet copies the due date immediately, before the handler adds the extra rounds to its local record.

Machine: [Heimsuchung (haunting) action](machines/actions/action-heimsuchung.md) · Evidence: `GOLDTL 0x005784d0`, `GOLDTL 0x004c5620`, `he_RunHeimsuchung.c:116`, `cm_SendSetHE.c:22` · Basis: byte-verified C source

### A cancelled recipe refinement can stay active

An alchemy refinement with valid prerequisites keeps processing after it is marked -1. During open hours its state check returns without freeing the record. The invalid-prerequisite path sets -2 and frees it.

Machine: [Action 0x96 alchemist recipe refinement](machines/actions/action-0x96-ahm-refine-recipe.md) · Evidence: `GOLDTL 0x00575e10`, `he_RunAhmRefineRecipe.c:34`, `he_RunAhmRefineRecipe.c:60`, `he_RunAhmRefineRecipe.c:76` · Basis: byte-verified C source

### Cancelling a resource search can still yield one unit

The cancelled search takes the same yield branch as normal completion and raises truncated progress to at least one. If the destination exists and has space, it can receive a unit even when progress was zero.

Machine: [Rohstoffsuchen (raw material search) action](machines/actions/action-rohstoffsuchen.md) · Evidence: `GOLDTL 0x00579a29`, `GOLDTL 0x00579a49`, `GOLDTL 0x00579a62`, `he_RunRohstoffsuchen.c:167` · Basis: read in the shipped program's code

### Wear that would take a cart below zero is discarded

When a condition loss would make an object’s condition negative, the update sends a zero delta. A cart with less than ten condition therefore keeps its condition when the transport handler requests a loss of ten.

Machine: [Transport tick counter, loss roll and wear roll](machines/actions/he-run-transport-wear-check.md) · Evidence: `GOLDTL 0x0050fef0`, `gm_ChangeObjektZustand.c:22`, `he_RunTransport.c:237` · Basis: byte-verified C source

### An unknown inverse room name is treated as object type zero

The prototype lookup returns 0 for an unknown name. The inverse visibility handler skips only -1, so it queries type 0 and shows the subtree if that query finds nothing.

Machine: [Building furniture slot visibility](machines/engine3d/d3-building-slot-visibility.md) · Evidence: `GOLDTL 0x00501490`, `GOLDTL 0x005156a0`, `gm_FindObjektPrototypeByName.c:24`, `d3_UpdateBuildingSlotVisibility.c:221` · Basis: byte-verified C source

### The sabotage prompt and receipt use different ownership fields

The order prompt names the building’s current holder from its field at +0x27. The confirmation receipt uses the field at +0x25, so it can name someone else when those fields differ.

Machine: [Sabotage order dialog](machines/ui/ui-d2-sabotage-dialog.md) · Evidence: `GOLDTL 0x005bf0d0`, `d2_RunSabotageDialog.c:122`, `d2_RunSabotageDialog.c:147` · Basis: byte-verified C source

### A secret-room cost tier compares wealth to action-point thresholds

The planner derives three action-point thresholds from the target’s rank. It also compares the participants’ combined wealth against those same thresholds, then uses the lower of the wealth tier and the action-point tier to pick a price.

Machine: [Secret room mode setup (modes 1 to 3)](machines/ai/ai-secret-room-mode-setup.md) · Evidence: `GOLDTL 0x0048ddd0`, `ai_SetupSecretRoomMode2.c:36`, `ai_SetupSecretRoomMode2.c:49` · Basis: byte-verified C source

### An open office can move a higher-ranked seat down the list

The office picker scans backward for an entry that outranks the new one, then inserts at that entry’s index. This pushes the higher-ranked entry down instead of placing the new opening after it.

Machine: [AI method 0xa Amtsbewerbung (pick)](machines/ai/ai-start-amtsbewerbung.md) · Evidence: `GOLDTL 0x004e8d10`, `aemter.c:2096`, `aemter.c:2114` · Basis: byte-verified C source

### The alchemy workshop keeps rebuilding after its first 50 ticks

The panel records its opening tick and activity. Each update rebuilds the statistics page if the activity differs or more than 50 ticks have elapsed from opening. The rebuild keeps the original baseline, so the elapsed-time condition stays true.

Machine: [Alchemist contract (workshop) dialog](machines/ui/ui-d2-alchemistry-workshop-dialog.md) · Evidence: `GOLDTL 0x00585910`, `d2_RunAlchemistryWorkshopDialog.c:114`, `d2_RunAlchemistryWorkshopDialog.c:240` · Basis: byte-verified C source

### A missing town-to-town cart trips a breakpoint

The second-leg handler searches for the cart in the transporter’s container and then outside it. If both searches fail, the handler reaches an INT3 instruction.

Machine: [Transport stepper, Stadt to Stadt (type 3)](machines/actions/he-transport-stadt-stadt.md) · Evidence: `GOLDTL 0x0055e1eb`, `GOLDTL 0x0055e1f7`, `GOLDTL 0x0055e475` · Basis: read in the shipped program's code

### Later NPCs inherit earlier action-flag rolls

The round update initializes the mask once before visiting type-3 NPCs. Each NPC can add flags to the mask, and the next NPC starts with all the flags already set.

Machine: [Round change update](machines/game-rules/round-update.md) · Evidence: `GOLDTL 0x00495890`, `ai_RollNpcActionFlags.c:19`, `ai_RollNpcActionFlags.c:24`, `gm_RunRoundUpdate.c:231` · Basis: byte-verified C source

### An existing church service can suppress later services

The city scans churches for an existing service action. Once it finds one, it keeps the found flag set for the rest of the scan, so later churches without a service receive no new action in that pass.

Machine: [Gottesdienst (church service) with Predigt (sermon)](machines/actions/action-predigt.md) · Evidence: `GOLDTL 0x005471c0`, `he_EnsureCityBuilding0x2bActions.c:43`, `he_EnsureCityBuilding0x2bActions.c:49` · Basis: byte-verified C source

### The bank can receive two notices for one missing borrower

When the interest update finds that the borrower is missing, it notifies the bank owner and queues state -1. On the next run the cleanup branch posts the same notice if the borrower is still missing, then frees the loan.

Machine: [Kredit (loan) action](machines/actions/action-kredit.md) · Evidence: `GOLDTL 0x00564b90`, `he_RunKredit.c:55`, `he_RunKredit.c:145` · Basis: byte-verified C source

### The first illness writes into the fourth illness slot

The random affliction routine checks the first illness slot when building its list of candidates. When that illness is selected, it writes the severity into the fourth slot, leaving the first eligible for selection again.

Machine: [Entity defect levels](machines/game-rules/entity-defect-flags.md) · Evidence: `GOLDTL 0x005086f0`, `gm_ApplyRandomAffliction.c:45`, `gm_ApplyRandomAffliction.c:83` · Basis: byte-verified C source

### The last law counts twice in the city’s justice rating

The justice calculation sums seven weighted law values. It returns that sum plus the last weighted value again.

Machine: [Buildings, goods and the market](machines/game-rules/map-game-rules-economy.md) · Evidence: `GOLDTL 0x004fc520`, `gm_GetLiteracyRate.c:15`, `gm_GetLiteracyRate.c:20` · Basis: byte-verified C source

### A cancelled building aura keeps running after it frees its action

State -1 or -2 frees and clears the aura record. The handler continues with the cleared building ID and can queue a second cancellation when its lookup fails.

Machine: [Action 0x90 fog of horror pulses](machines/actions/action-0x90-building-aura.md) · Evidence: `GOLDTL 0x0057ad50`, `GOLDTL 0x00546190`, `he_RunAction0x90.c:19`, `he_RunAction0x90.c:27`, `he_FreeAction.c:65` · Basis: byte-verified C source

### The stench curse can improve a commoner’s standing

For a target without an office in the ordinary non-player branch, the curse raises favour with a random office tier by 20 to 35. The officeholder and player branches subtract favour.

Machine: [Zigeuner effect dispatch (he_DispatchZigeunerEvent)](machines/actions/action-zigeuner-event-dispatch.md) · Evidence: `GOLDTL 0x0057c020`, `he_ApplyZigeunerFavorPenalty.c:32`, `he_ApplyZigeunerFavorPenalty.c:36` · Basis: byte-verified C source

### A side-change pass targets the entire remaining group

The action adds the remaining pass count to the remaining headcount, then caps the result at the headcount. With passes still to go, the cap is already the full remaining group, so the first pass can flip everyone eligible.

Machine: [Side change of city entities](machines/actions/he-run-side-change.md) · Evidence: `GOLDTL 0x0055a97b`, `GOLDTL 0x0055a98f`, `GOLDTL 0x0055a9a4`, `he_RunSideChange.c:47` · Basis: read in the shipped program's code

### A lone idle gravedigger fails the AI worker pick

The picker builds a list of eligible idle graveyard workers but returns empty if the list has fewer than two. One available worker therefore cannot satisfy callers of this picker.

Machine: [AI method 0x3d Graveyard Owner (pick)](machines/ai/ai-start-graveyard-owner.md) · Evidence: `GOLDTL 0x0048f450`, `ai_PickIdleGraveyardWorker.c:39` · Basis: byte-verified C source

### Combat target selection keeps the wrong comparison score

The target selector ranks each candidate by distance times health ratio. When a candidate wins, it saves the raw distance as the threshold, so the next candidate can win without beating the previous candidate’s weighted score.

Machine: [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md) · Evidence: `GOLDTL 0x004d2f70`, `cut_FindCombatTarget.c:26`, `cut_FindCombatTarget.c:38` · Basis: byte-verified C source

### The AI’s ground-target order is rejected before the cell is used

The AI can find a grid cell for its bomb order and pass the cell without a target entity. The order builder rejects the missing entity before it reads the cell.

Machine: [Order of one fighter](machines/cutscenes/cut-combat-unit-order.md) · Evidence: `GOLDTL 0x004d1020`, `GOLDTL 0x004d4250`, `cut_AssignCombatUnitOrder.c:48`, `cut_AssignTargetOrder.c:49` · Basis: byte-verified C source

### Healing slots share the stealth and combat training count

The dialog displays a separate count for healing. Its order loop instead starts from the sum of active stealth and combat training and stops at three, so those trainings can block new healing orders.

Machine: [Worker training and regeneration dialog](machines/ui/ui-d2-worker-training-dialog.md) · Evidence: `GOLDTL 0x005c79a0`, `d2_RunWorkerTrainingDialog.c:219`, `d2_RunWorkerTrainingDialog.c:235` · Basis: byte-verified C source

### The office salary estimate truncates the pay multiplier

The office salary total stores the selected law’s floating-point multiplier in an integer before multiplying any salaries. A multiplier below one becomes zero, while 1.05 and 1.1 both become one.

Machine: [AI proposal for the tax rate laws 9 and 10](machines/ai/ai-law-rate-proposal.md) · Evidence: `GOLDTL 0x004ec710`, `amt_CalcTotalOfficeSalaries.c:12`, `amt_CalcTotalOfficeSalaries.c:17`, `type_adjustments.c:38` · Basis: byte-verified C source

### Unpausing restores ambient volume without master scaling

The standard audio apply routine multiplies the effects volume by the master volume scale before applying it to ambient sound. The pause-menu exit sends the raw effects byte instead.

Machine: [Pause options menu](machines/ui/ui-d2-pause-options-menu.md) · Evidence: `GOLDTL 0x005e2590`, `GOLDTL 0x005e43f0`, `msx_ApplyAudioSettings.c:19`, `d2_RunPauseOptionsMenu.c:180` · Basis: byte-verified C source

### The divorce confirmation closes as it is written

After submitting the settlement, the dialog clears its text, writes the confirmation and requests closure in the same button handler. There is no separate confirmation screen to acknowledge.

Machine: [Divorce action](machines/ui/ui-d2-divorce-action.md) · Evidence: `GOLDTL 0x005d52d0`, `d2_RunDivorceAction.c:125`, `d2_RunDivorceAction.c:134` · Basis: byte-verified C source

### A lone regular can fail the AI’s table decision

An AI player alone at the regulars’ table first has a one-in-four chance of planning to leave. If that draw fails, the favour average divides zero by zero, and the comparison that would produce a further plan fails.

Machine: [AI method 0x35 Stammtisch (pick)](machines/ai/ai-start-stammtisch.md) · Evidence: `GOLDTL 0x0049f290`, `ai_StartStammtisch.c:112`, `ai_StartStammtisch.c:118` · Basis: byte-verified C source

### The lending reserve control can open above its maximum

The lending reserve control starts at the money already held in the building, but its maximum comes from the current holder’s cash. These are separate balances, so the initial value can be above the maximum.

Machine: [Kreditfreigabe dialog](machines/ui/ui-d2-kredit-freigabe-dialog.md) · Evidence: `GOLDTL 0x005a4bb0`, `d2_RunKreditFreigabeDialog.c:63`, `d2_RunKreditFreigabeDialog.c:69` · Basis: byte-verified C source

### One finishing animation can suppress another slot’s displayed frame

The animation updater uses one flag for its entire scan. When an earlier slot wraps or ends, a later slot can advance its frame counter without updating the sprite it displays on that pass.

Machine: [2D animation slot playback](machines/ui/ui-d2-animation-slot.md) · Evidence: `GOLDTL 0x0047a090`, `d2_UpdateAnimations.c:110`, `d2_UpdateAnimations.c:135`, `d2_UpdateAnimations.c:167` · Basis: byte-verified C source

### Unticking every worker leaves the last graveyard upgrade target selected

The dialog updates its remembered worker when it finds a ticked person. If all ticks are cleared, both the buttons and the upgrade request still use the previous worker.

Machine: [Friedhof improve helper dialog](machines/ui/ui-d2-friedhof-upgrade-worker-dialog.md) · Evidence: `GOLDTL 0x00590070`, `d2_RunFriedhofUpgradeWorkerDialog.c:91`, `d2_RunFriedhofUpgradeWorkerDialog.c:133` · Basis: byte-verified C source

### Quick chat stays hidden during the first 570 ticks

The overlay compares the last message tick with the current tick minus 570 using unsigned arithmetic. Before tick 570 the cutoff wraps to a large value and ordinary chat timestamps fail the display test.

Machine: [Quick chat line overlay](machines/ui/ui-d2-quick-chat-overlay.md) · Evidence: `GOLDTL 0x00536b10`, `d2_UpdateQuickChatOverlay.c:10`, `d2_UpdateQuickChatOverlay.c:43` · Basis: byte-verified C source

### A full lobby chat ring skips its oldest line

The lobby chat reader computes the initial slot by subtracting its line count from the write index. When this goes negative it starts after the write index, and the iterator stops at the write index, so a full ring omits its oldest line.

Machine: [Network lobby chat log ring](machines/ui/ui-d2-lobby-chat-log.md) · Evidence: `GOLDTL 0x004ce000`, `GOLDTL 0x004ce040`, `d2_GetCurrentTextLogRecord.c:11`, `d2_NextTextLogRecord.c:19` · Basis: byte-verified C source

### A whisper to other players can repeat the preceding line

The lobby formatter writes a private message only for its sender or recipient. It still appends the formatting buffer for a whisper between other players, so it can display the preceding line again.

Machine: [Network lobby chat log ring](machines/ui/ui-d2-lobby-chat-log.md) · Evidence: `GOLDTL 0x005941e0`, `d2_profession_lobby_dialogs.c:152`, `d2_profession_lobby_dialogs.c:160` · Basis: byte-verified C source

### The séance can wait for a voice that never starts

With a sound driver present, the séance takes the voiced path. If effects are disabled, the sound queue returns null and the first wait for playback keeps pumping frames without advancing the incantation.

Machine: [Seance formula playback](machines/ui/ui-d2-seance.md) · Evidence: `GOLDTL 0x0058e220`, `GOLDTL 0x00423460`, `d2_RunSeance.c:82`, `d2_RunSeance.c:91`, `d3snd_QueueSound.c:14` · Basis: byte-verified C source

### Without a sound driver the wedding waits for input

The wedding waits while each voice is reported playing. With no sound driver the voice check always reports playing, so at the first voice the scene can advance only through the input exit.

Machine: [Wedding cutscene (KIRCHE_HOCHZEIT)](machines/cutscenes/cut-hochzeit-cutscene.md) · Evidence: `GOLDTL 0x004e2090`, `GOLDTL 0x00423460`, `cut_PlayHochzeitCutscene.c:84`, `sb_CheckVoicePlaying.c:14` · Basis: byte-verified C source

### Loading shuffles the alchemist pool in its current order

The loader restores the alchemy seed and starts another shuffle of the prototype array already in memory. The same seed applies the same swaps to whatever order preceding shuffles left behind.

Machine: [ls_LoadSavegame read sequence](machines/loadsave/ls-load-savegame.md) · Evidence: `GOLDTL 0x004edec0`, `GOLDTL 0x004ecaa0`, `GOLDTL 0x004ecb40`, `ls_LoadAlchemyDrawSlots.c:67`, `ahm_alchemy_recipe_state.c:32` · Basis: byte-verified C source

### The shelter search skips the last building it returned

The fallback search resumes at the next building slot and examines only 255 of the 256 slots. With one qualifying shelter, one search finds it and the next scans every other slot and returns empty.

Machine: [Fallback public building cursor](machines/game-core/sim-service-building-cursor.md) · Evidence: `GOLDTL 0x00500480`, `sim.c:695`, `sim.c:707`, `sim.c:720` · Basis: byte-verified C source

### A single-statement script block can consume its function’s closing brace

The semicolon handler only pops an open single-statement block when the nesting count exceeds one. A block at the first level can stay on the stack until the function’s closing brace, which pops the block instead of returning from the function.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00428800`, `GOLDTL 0x004291c0`, `evt_EvaluateExpression.c:263`, `evt_ExecuteStatements.c:58` · Basis: byte-verified C source

### A failed animal spawn can still use up the population count

The slot allocator increments the active count before spawning the animal. A cat spawn that cannot find a position can leave that slot empty, and the update loop skips empty slots instead of decrementing the count.

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bc010`, `GOLDTL 0x004bc1e0`, `GOLDTL 0x004bbd70`, `gm_AllocAmbientAnimalSlot.c:23`, `gm_SpawnAmbientCat.c:15`, `gm_UpdateAmbientAnimals.c:74` · Basis: byte-verified C source

### An animal’s retirement threshold depends on when it spawned

The ageing check divides the absolute creation tick plus the grace period by the ticks elapsed since that threshold. The unsigned quotient must fall below one before the random draw can mark an animal done, so later spawns can wait longer. Winter can mark animals done separately.

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bbf18`, `GOLDTL 0x004bbf2f`, `GOLDTL 0x004bbf45`, `gm_UpdateAmbientAnimals.c:91` · Basis: read in the shipped program's code

### A vanished voter can leave a cutscene round waiting

The all-voted check reads the participant record without checking whether the associated person still exists. A seat that is still marked used and has a handle keeps the round waiting while its done flag remains clear.

Machine: [Turn round of a cutscene](machines/cutscenes/cut-combat-turn-round.md) · Evidence: `GOLDTL 0x004e4fc0`, `cut_AreAllPlayersDone.c:22` · Basis: byte-verified C source

### A boosted skill can show a full star in place of a half

For a skill above its base value, the front row draws the odd last segment with the same graphic as the full segments. The ordinary row switches to the half-star graphic for that segment.

Machine: [Person tooltip dialog](machines/ui/ui-d2-person-dialog.md) · Evidence: `GOLDTL 0x00534210`, `d2_DrawSkillBar.c:84`, `d2_DrawSkillBar.c:102` · Basis: byte-verified C source

### A timed action can fail to free if its UI entry is missing

When an action carries the active-list flag, the free routine searches the UI list first. If the pointer check fails it returns before clearing the action or decrementing the active count.

Machine: [Action record lifecycle (he_ActionSlots)](machines/actions/action-record-lifecycle.md) · Evidence: `GOLDTL 0x00546190`, `he_FreeAction.c:41`, `he_FreeAction.c:47`, `he_FreeAction.c:64` · Basis: byte-verified C source

### A width before %i builds an extra percent into the format

The integer width branch uses the template %0%ii to construct a second format string. It passes that result directly to the next formatting call.

Machine: [Text formatting directives (io_FormatTextBuffer)](machines/app/app-io-format-text-directives.md) · Evidence: `GOLDTL 0x0051b52e`, `GOLDTL 0x0051b534`, `GOLDTL 0x0051b547`, `GOLDTL 0x006a2354` · Basis: read in the shipped program's code

### An unknown terrain texture matches the empty surface name

The terrain cache tests 15 substrings to classify a nonempty texture name. The last substring is empty, so any name that misses all earlier entries is assigned surface type 14 instead of keeping the default.

Machine: [Terrain surface type cache](machines/engine3d/d3-terrain-surface-type-cache.md) · Evidence: `GOLDTL 0x0045a2e0`, `GOLDTL 0x00662dc8`, `d3sm_GetCellMaterial.c:19` · Basis: byte-verified C source

### A comma can leave a global script variable undeclared

The declaration parser consumes the token after the name. It allocates a plain variable at a semicolon, but the comma takes an early return before the allocation. In a comma-separated global declaration the first name can therefore go undeclared.

Machine: [Script statement interpreter](machines/events/script-statement-dispatch.md) · Evidence: `GOLDTL 0x00427830`, `evt_ParseVarDecl.c:43`, `evt_ParseVarDecl.c:48`, `evt_ParseVarDecl.c:110`, `evt_InitScriptEngine.c:50` · Basis: byte-verified C source

### A script prototype can claim the next function body

After parsing a function’s arguments, the declaration parser looks for the next opening brace with a character search. A semicolon between the declaration and that brace does not stop the search.

Machine: [Script statement interpreter](machines/events/script-statement-dispatch.md) · Evidence: `GOLDTL 0x00427830`, `evt_ParseVarDecl.c:91`, `evt_ParseVarDecl.c:97` · Basis: byte-verified C source

### A typed action search can miss its only candidate

When the first used slot is also the last used slot, the iterator’s initial cursor equals its end address. It returns empty before testing that slot against the requested action type.

Machine: [Handlung search: filtered iterator over the action slots](machines/actions/he-start-handlung-search.md) · Evidence: `GOLDTL 0x005463a0`, `GOLDTL 0x005462ef`, `GOLDTL 0x005462f1` · Basis: read in the shipped program's code

### A width before %I can leave a leading percent sign

The grouped integer width path reserves one separator for every three rendered characters. It copies backward and inserts separators only between groups, so a positive number with exactly three characters can leave the original percent sign at the front.

Machine: [Text formatting directives (io_FormatTextBuffer)](machines/app/app-io-format-text-directives.md) · Evidence: `GOLDTL 0x0051b6fa`, `GOLDTL 0x0051b71d`, `GOLDTL 0x0051b731`, `GOLDTL 0x0051b754`, `GOLDTL 0x0051b798` · Basis: read in the shipped program's code

### A deposit search can reuse an earlier goods list

When the goods lookup finds no matching building type, it leaves the shared list and count intact. The deposit handler uses that list even after a failed lookup, so it can consider goods left by a previous query.

Machine: [Neue Vorkommen suchen (search for new deposits) action](machines/actions/action-resource-suchen.md) · Evidence: `GOLDTL 0x005039e0`, `GOLDTL 0x00572a50`, `gm_CollectTradeItemsByKind.c:27`, `he_RunResourceSuchen.c:65` · Basis: byte-verified C source

### The imperial office announcement lacks the popup flag

The office allocator sends the appointment separately from the award announcement. The announcement requests an action with flag 1, but the popup allocator requires bit 8 and the title handler frees an announcement that has no popup.

Machine: [Title award popup](machines/ui/ui-d2-title-award-popup.md) · Evidence: `GOLDTL 0x004ad6a0`, `GOLDTL 0x00545670`, `GOLDTL 0x0055b020`, `amt_AssignSpecialOffices.c:161`, `d2_CreateActionPopupSlot.c:24`, `d2_ShowTitleAward.c:300` · Basis: byte-verified C source

### Room controls can keep an earlier set of rights

The frame updater recalculates a scratch rights word separately from the word used by room controls. The latter recalculates on a building or room change, or an explicit refresh flag, so it can remain stale while the player stays in the room.

Machine: [Right click and Enter handling in the world and building views](machines/ui/ui-d2-building-view-right-click.md) · Evidence: `GOLDTL 0x00533719`, `GOLDTL 0x00533738`, `GOLDTL 0x0053374f`, `GOLDTL 0x00533772` · Basis: read in the shipped program's code

### A route’s goods picker can reuse the previous lookup

The route load picker calls the goods lookup and proceeds without checking its return value. If the current building type has no goods row, the picker filters the previous shared list against the current building’s stock.

Machine: [Trade route stop editor](machines/ui/ui-d2-route-point-edit-dialog.md) · Evidence: `GOLDTL 0x004be7a2`, `GOLDTL 0x004be7c0`, `GOLDTL 0x004be7e4`, `GOLDTL 0x005039e0`, `gm_CollectTradeItemsByKind.c:27` · Basis: read in the shipped program's code

### The fortune teller’s item reward selects item zero

The reward asks for an offer with a value from 3 through 6. GoldTL compares that range with the text ID at offset 24 in each offer. None of the 66 rows matches, so the handler passes item ID zero to the inventory check.

Machine: [Zigeuner event 0xa4: random reward](machines/actions/he-update-event0a4.md) · Evidence: `GOLDTL 0x0057dc4a`, `GOLDTL 0x0057dc69`, `GOLDTL 0x005b571e`, `GOLDTL 0x005b5738`, `GOLDTL 0x006abb08`, `GOLDTL 0x006ac240` · Basis: read in the shipped program's code

### Dynasty methods can report failure after acting

The loan routine can request a credit transfer and still returns zero, so the dispatcher skips its success-side drive adjustments. The Ehrerbietung start callback accepts method 0x47 and returns 0x45, the ID of Verfluchen.

Machine: [Execute the stored method and book its effects](machines/ai/ai-run-selected-method.md) · Evidence: `GOLDTL 0x0049eeca`, `GOLDTL 0x0049ef21`, `GOLDTL 0x004956e4`, `GOLDTL 0x004abe5c`, `GOLDTL 0x004abf78` · Basis: read in the shipped program's code

### Reusable item updates add to the existing timer

A successful reusable-item action sends an additive attribute update. It adds the reuse delay, increments the active counter and adds the current clock fields to the stored timestamp. The inventory disables the item button while its active counter is nonzero. If another use reaches the handler and the callback succeeds, the fields accumulate again.

Machine: [Special object use dispatcher](machines/game-rules/special-object-use.md) · Evidence: `GOLDTL 0x005dc05c`, `GOLDTL 0x005dc077`, `GOLDTL 0x005dc0ac`, `GOLDTL 0x005dc108`, `cm_RequestChangeAttribute.c:15`, `d2_UpdateActiveItemSlots.c:62-65` · Basis: read in the shipped program's code

### Combat deselection can leave a fighter grey

GoldTL applies grey to a selected fighter when mesh flag 0x80 is clear, but the tint helper changes only the colour. The deselection pass clears the colour only when that flag is set. Combat effects can set the flag separately, so the tint can persist when those effects leave it clear.

Machine: [Selecting fighters with the mouse](machines/cutscenes/cut-combat-selection-box.md) · Evidence: `GOLDTL 0x004d18cc`, `GOLDTL 0x004d18e5`, `GOLDTL 0x00414c30`, `GOLDTL 0x00414be0`, `GOLDTL 0x004d02c8` · Basis: read in the shipped program's code

### A host looking into a room skips a construction's map rebuild

When a construction reaches exactly stage 2, the authoritative side requests system message 0xc, which rebuilds the outdoor scene map on every client. GoldTL makes that request only while the main scene context is active. If the host is looking into a room on that tick, the request is skipped and is not retried. The next rebuild comes from the completion message.

Machine: [Hausbau construction action](machines/game-rules/hausbau-action.md) · Evidence: `GOLDTL 0x00574e7b`, `GOLDTL 0x00574ec9`, `GOLDTL 0x005752ee`, `command.c:5762-5770` · Basis: read in the shipped program's code

### A terrain height scan can miss part of an object footprint

For a triangle with three different row coordinates, GoldTL starts the lower edge at the middle vertex minus one slope step even though the first lower scanline is one row after the vertex. The scan can include cells outside the triangle and miss cells inside it. Object alignment uses the resulting height range, so the chosen height can differ on uneven terrain.

Machine: [Terrain, sky and light](machines/engine3d/map-engine3d-terrain.md) · Evidence: `GOLDTL 0x00413b8c`, `GOLDTL 0x00413bb4`, `GOLDTL 0x00413bd6`, `d3_ComputeQuadHeightRange.c:22-23`, `d3_AlignObjectToTerrain.c:119-145` · Basis: read in the shipped program's code

### A party invitation to a player can stop the game

A party sends invitations to its selected guests, including player houses. If the player invitation reaches its first popup and the popup slot is created, GoldTL reads the unresolved host building at address 0x27 while preparing the message. The game faults when that address is unmapped.

Machine: [Invitation (Fest guest invitation) event](machines/actions/action-invitation.md) · Evidence: `GOLDTL 0x0054b8cb`, `GOLDTL 0x0054b8f7`, `GOLDTL 0x0054b911`, `GOLDTL 0x0054bcab`, `GOLDTL 0x0054c1ad`, `he_CreateEventFromRequest.c:113` · Basis: read in the shipped program's code

### A missing raider can leave a patrol building with a stale fine

When a patrol releases a caught raid, GoldTL calculates the fine only if it can resolve the raiding house. If that lookup fails but the target and patrol building still resolve, the game sends an uninitialized stack value as a delta to the patrol building’s field at +0x65. The game can therefore change the field by an unrelated amount.

Machine: [Raubzug (robbery raid) action](machines/actions/action-raubzug.md) · Evidence: `GOLDTL 0x0056f3ce`, `GOLDTL 0x0056f3f6`, `GOLDTL 0x0056f42d`, `GOLDTL 0x0056f4b1`, `GOLDTL 0x0056f4d2`, `cm_ApplyFieldDeltaPacket.c:68-74` · Basis: read in the shipped program's code

### A failed graveyard hire can report success

GoldTL’s graveyard worker allocator returns negative values for several invalid requests, but the command handler recognizes only 0xffff as failure. It reports success without creating a worker; when a result buffer is supplied, its 32-bit address calculation returns a pointer before the person table.

Machine: [Graveyard worker allocation result](machines/commands/cm-graveyard-worker-allocation.md) · Evidence: `GOLDTL 0x004f332b`, `GOLDTL 0x004f33a6`, `GOLDTL 0x004f33ba`, `GOLDTL 0x004f33d8`, `GOLDTL 0x004f36e6`, `GOLDTL 0x004cdae0`, `GOLDTL 0x004cdb01` · Basis: read in the shipped program's code

## Dead code and content (18)

### Robber knights that never come

The history script command FERNHANDEL_RAUBRITTER (robber knights on a long-distance trade route) never does anything. It checks that its argument starts with a direction letter (N, S, O, W or A), then converts that same letter with atoi, gets 0 and skips sending event 0x51.

Machine: [Chronicle command line](machines/events/history-command-dispatch.md) · Evidence: `hst_CmdFernhandelRaubritter.c:26`, `hst_CmdFernhandelRaubritter.c:30`, `GOLDTL 0x004b1900` · Basis: byte-verified C source

### A demo town tour that ends at once

Action 0x85 is a guided town tour for a demo. Its enable flag (0x7747f0) is read in three places and written nowhere, and it lies in zero-filled data, so the action ends as soon as it starts.

Machine: [Event 0x85: automatic building tour](machines/actions/action-event-0x85.md) · Evidence: `GOLDTL 0x005703b0`, `GOLDTL 0x004e2ac1`, `GOLDTL 0x005403a5` · Basis: read in the shipped program's code

### A shooting gallery nobody can open

A leftover input handler turns the cursor into a crosshair while Right Shift is held: a left click plays a shot and makes the person under the cursor flinch, a right click drops a bomb on the clicked ground. Nothing calls it and no table points to it.

Machine: [Cannon aim input](machines/game-rules/cannon-aim-input.md) · Evidence: `GOLDTL 0x00536740` · Basis: read in the shipped program's code

### Tavern dice players never give up

A computer opponent in the tavern dice game has a give-up answer that can never be chosen. It is tested only after a ratio is found to be below 1, and then needs that ratio minus 3.5 times the opponent's dice to exceed 6 minus a seat field that is always 0 in the tavern dialog.

Machine: [AI move in the Wirtshaus dice game (ai_EvalBlackjackAction)](machines/ai/ai-blackjack-action.md) · Evidence: `GOLDTL 0x00492f7b`, `GOLDTL 0x00492fc1` · Basis: read in the shipped program's code

### A sample that can never be evicted

The sound cache tries to evict the oldest sample by detaching it from the voices that use it, but the test written as (flags | 0x10) != 0 is always true. The search gives up as soon as any voice uses the sample, and the detaching line after it never runs.

Machine: [Sound effect sample bank](machines/audio/sb-sample-bank.md) · Evidence: `sb_FindVoiceBySample.c:97`, `sb_FindVoiceBySample.c:101` · Basis: byte-verified C source

### A copy protection check that never runs

GoldTL contains a protection check that loads math64.dll, calls its _Rainier@0 export and does arithmetic on the result. Its only caller has no call, jump or pointer referring to it, so the check never runs.

Machine: [math64.dll copy protection probe](machines/app/app-rainier-protection-check.md) · Evidence: `main_RunRainierProtectionCheck.c:25`, `GOLDTL 0x00544a90`, `GOLDTL 0x00544c30` · Basis: read in the shipped program's code

### A battle AI left on the shelf

The program contains a second party AI for battles in which an outnumbered side may give up as a whole. No call, jump or pointer refers to it; battles use the team mode assignment instead.

Machine: [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md) · Evidence: `GOLDTL 0x004d7fa0`, `GOLDTL 0x004d4430` · Basis: read in the shipped program's code

### An End round dialog nobody opens

A small "Runde beenden" (end round) dialog that ends the round on its second button exists in GoldTL, but the only reference to it is inside the function itself. Rounds are ended with the End key or the HUD clock.

Machine: [Round end request flag](machines/app/app-round-end-request.md) · Evidence: `GOLDTL 0x00538480`, `GOLDTL 0x005384e5` · Basis: read in the shipped program's code

### A combat command form that never appears

The small command form meant to pop up next to a fighter in battle is never opened. The function that shows it has no call, jump or pointer referring to it; only the function that closes it is used.

Machine: [Combat command popup form](machines/ui/ui-d2-combat-command-form.md) · Evidence: `GOLDTL 0x004cffe0`, `GOLDTL 0x004d0050` · Basis: read in the shipped program's code

### The scene editor's controls

The program still contains the input code of a built-in scene editor: a free flying camera and dragging, rotating and lighting of single 3D objects with hotkeys. Neither entry function has a call, jump or pointer referring to it, so the shipped game never reaches them.

Machine: [Scene editor free camera input](machines/engine3d/d3-free-camera-input.md), [Debug object mouse drag](machines/engine3d/d3-debug-object-drag.md), [Debug render hotkeys](machines/engine3d/d3-debug-camera-hotkeys.md) · Evidence: `GOLDTL 0x00449130`, `GOLDTL 0x00449630` · Basis: read in the shipped program's code

### A turn scheduler wrap that cannot happen

After stepping the people's turns, the scheduler tests whether its cursor reached 768 to advance its hour and reset its carry. The cursor is already taken modulo 768 inside the loop, so the test is never true and that block never runs.

Machine: [AI entity turn scheduler](machines/ai/ai-entity-turn-scheduler.md) · Evidence: `ai_StepEntityTurns.c:104`, `ai_StepEntityTurns.c:107` · Basis: byte-verified C source

### A quick start switch nobody can flip

WinMain has a quick start path that skips the main menu and sets up a character from random picks. Its switch (0x7747ec) is read twice and never written, and it lies in zero-filled data, so the menu always appears.

Machine: [Client program flow (WinMain)](machines/app/app-winmain-program-flow.md) · Evidence: `GOLDTL 0x0054518d`, `GOLDTL 0x00545329` · Basis: read in the shipped program's code

### The citizen generator has an unused parent search

In GoldTL, the employment command is the only caller of the citizen generator and passes flags 6. The generator calls the random parent search only when bit 0 is set, so this command never reaches the parent search or its slot-zero failure path.

Machine: [Citizen creation by flags](machines/game-core/sim-create-citizen.md), [Random parent pair search](machines/game-core/sim-find-and-match-parents.md) · Evidence: `GOLDTL 0x004cbe8f`, `GOLDTL 0x00500585`, `GOLDTL 0x00500590` · Basis: read in the shipped program's code

### The brawl skips its walk-home state

When the brawl resolves, the handler jumps to state 4. It has a walk-home branch for state 3, but its own transitions never enter it.

Machine: [Pruegel (hired beating) action](machines/actions/action-pruegel.md) · Evidence: `GOLDTL 0x00562ba0`, `he_RunPruegel.c:119`, `he_RunPruegel.c:145`, `he_RunPruegel.c:182` · Basis: byte-verified C source

### The AI’s séance method cannot start a séance

The graveyard method table registers a séance starter. That function only returns zero, so selecting this method never starts the action.

Machine: [Execute the stored method and book its effects](machines/ai/ai-run-selected-method.md) · Evidence: `GOLDTL 0x004901b0`, `ai_StartUseSeance.c:2`, `ai_RegisterGraveyardMethods.c:175` · Basis: byte-verified C source

### The round host’s fanfare flag is only cleared

The round host has a scroll and fanfare behind a one-byte flag. The shipped executable directly references the flag only to clear it at session initialization and to read it before showing the scroll.

Machine: [Round change update](machines/game-rules/round-update.md) · Evidence: `GOLDTL 0x0053f959`, `GOLDTL 0x005434ae`, `GOLDTL 0x00774965`, `gm_RunRoundUpdate.c:262` · Basis: read in the shipped program's code

### The script print commands return without printing

The script command table registers Print, PrintInt and PrintFloat. Each handler returns zero without producing output.

Machine: [Script engine command call](machines/events/script-command-call.md) · Evidence: `GOLDTL 0x0040c7c0`, `GOLDTL 0x0040c400`, `GOLDTL 0x0040c410`, `GOLDTL 0x0040c420`, `evt_RegisterCoreCommands.c:26` · Basis: byte-verified C source

### The history loader leaves comments with no active range

The history loader and reset routine set both comment offsets to -1. With those two bounds the due-event gate rejects every cursor position, even if a saved cursor is restored.

Machine: [Town chronicle reader](machines/events/history-text-reader.md) · Evidence: `GOLDTL 0x004b1b60`, `GOLDTL 0x004b1e60`, `GOLDTL 0x004b1f80`, `hst_LoadHistoryText.c:95`, `hst_TriggerDueEvent.c:38` · Basis: byte-verified C source

## Oddities (73)

### The host downloads its own savegame

When a saved network game is started, the server receives the savegame from the host and then sends it to every player, the host included. The start phase marks every active connection as a download target, and nothing clears the host's mark before the relay.

Machine: [ServerMainThread phases](machines/server/server-main-thread-phases.md) · Evidence: `server.c:390`, `server.c:455`, `server.c:535` · Basis: byte-verified C source

### The stink bomb also halves production

The Stink Bomb's description only promises a 33 percent chance to drive the staff out of a competitor's business. While the bomb is active and the building carries its flag, the production step also multiplies the building's production rate by 0.5.

Machine: [Timed special object expiry](machines/game-rules/timed-object-expiry.md) · Evidence: `GOLDTL 0x00571e16`, `GOLDTL 0x00571e3a` · Basis: read in the shipped program's code

### A time-out that needs a hang-up

The server never drops a client that simply goes silent. Its sockets are non-blocking, so reading from a quiet connection reports "would block" and returns at once; the "Connection timed out" branch runs only when the read returns 0, which means the client has already closed the connection.

Machine: [Server connection idle deadline](machines/server/server-connection-timeout.md) · Evidence: `server.c:924`, `server.c:1166`, `server.c:1174` · Basis: byte-verified C source

### The knockout shot comes one shot late

In a duel, the test for a knockout (health below 20 percent) runs before the current shot's damage is applied. A duellist who was brought below 20 percent stays up for that shot and collapses at the next shot fired at him, even if it misses, and the shot that knocks him out takes no health.

Machine: [Action of one duellist](machines/cutscenes/cut-duel-move.md) · Evidence: `cut_ResolveDuelShot.c:84`, `gm_CheckDuelKnockout.c:27` · Basis: byte-verified C source

### Cheating duellists and the doctor

A computer duellist turns early (cheats) in about one duel in five. After the duel the doctor gives an honest fighter back 5 health per damage point he took, but refuses to treat a cheater, whose only reward is a remark about the cheating.

Machine: [Duel (Duell)](machines/cutscenes/cut-duel.md) · Evidence: `cut_SelectDuellResponse.c:11`, `GOLDTL 0x004e0f4a`, `GOLDTL 0x004e0fb4` · Basis: read in the shipped program's code

### A pact with death

The third séance pays the player a quarter of his wealth (at least 160000, at most 800000), and 72 hours later death collects the same amount and pays it to nobody. The debt is paid only if the player then has more than the amount; otherwise every listed child of his takes a health loss of 1001, or he takes it himself when he has no children.

Machine: [Pakt mit dem Tod (death pact) debt collection, action 0x8e](machines/actions/action-death-pact-collection.md) · Evidence: `GOLDTL 0x0058e813`, `GOLDTL 0x0058e8f2`, `he_StartAction0x8e.c:12`, `he_RunDeathPactCollection.c:29`, `he_RunDeathPactCollection.c:39` · Basis: byte-verified C source

### Action 0x9A can find itself

In GoldTL, the creation handler can find the new action itself when it searches the list for another action with the same kind and participants. If the search reaches that record, the match prevents the handler from scheduling the action 24 hours ahead.

Machine: [Action 0x9a: create decision](machines/actions/he-start-action0x9a.md) · Evidence: `GOLDTL 0x005776e4`, `GOLDTL 0x005776f4`, `GOLDTL 0x00577a60` · Basis: read in the shipped program's code

### The immigrant draw can leave several classes eligible

In GoldTL, the branch for a round counter divisible by five can request immigrants from multiple classes. After the probability check, the random draw starts a search of the eligibility mask, and the subsequent allocation loop still tests the full mask.

Machine: [Round change update](machines/game-rules/round-update.md) · Evidence: `GOLDTL 0x0054856a`, `GOLDTL 0x00548589`, `GOLDTL 0x005485b6` · Basis: read in the shipped program's code

### Script arithmetic runs left to right

GoldTL evaluates script arithmetic in reading order, so 2 + 3 * 4 yields 20. The evaluator applies each pending operator to the accumulated value and recurses for parentheses and the right side of a comparison.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00428800`, `evt_EvaluateExpression.c:207`, `evt_EvaluateExpression.c:231` · Basis: byte-verified C source

### Script keywords are prefix-matched

The GoldTL script lexer accepts a token that starts with a keyword, even if more characters follow. Its comparison succeeds as soon as it reaches the end of the keyword.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00426680`, `evt_ReadToken.c:100`, `evt_MatchTokenPrefix.c:8` · Basis: byte-verified C source

### Action points end at 50

GoldTL command 0x5a adds a signed change to a character’s action-point total and clamps it to 0 through 50. A character with 46 points who gains 14 ends up with 50.

Machine: [Action point change with clamp (command 0x5a)](machines/commands/cm-health-clamp.md) · Evidence: `GOLDTL 0x004cd620`, `cm_ExModifyHealth.c:25`, `main_RundenBeginn.c:144` · Basis: byte-verified C source

### The cannon window has no Esc exit

The GoldTL cannon window’s exit check listens for a right-button release or its exit button while the cannon is idle. Esc alone does not satisfy the check.

Machine: [Kanone (cannon) aiming screen](machines/ui/ui-d2-kanone-ui.md) · Evidence: `GOLDTL 0x00586c10`, `d2_RunKanoneUI.c:326` · Basis: byte-verified C source

### Players and AI refuse captive release differently

A refusal posts the same notice for players and AI. The AI refusal also sends a copy-entity-data command with arguments 10 and 1.

Machine: [Kerkermeister bestechen (bribe the jailer), kind 0x39 (HE_KERKER_MEISTER_BESTECHEN)](machines/actions/action-captive-release-offer.md) · Evidence: `GOLDTL 0x00566d00`, `he_RunCaptiveReleaseOffer.c:64`, `he_RunCaptiveReleaseOffer.c:88` · Basis: byte-verified C source

### Random turn events reseed from the clock

The turn-event routine draws the number of extra events from its current private random state. It then seeds the generator from GetTickCount before drawing each event’s payload value.

Machine: [Random turn event dispatcher](machines/game-rules/entity-turn-event-dispatch.md) · Evidence: `GOLDTL 0x004bbc30`, `gm_entity_turn_events.c:60`, `gm_entity_turn_events.c:69` · Basis: byte-verified C source

### The trial timer leaves the preset sentence selected

The trial prompt can preset the middle sentence. When the timer reaches zero, the dialog exits with the saved selection instead of reevaluating the sentence buttons.

Machine: [Questions to a human in court](machines/cutscenes/cut-prozess-prompt.md) · Evidence: `GOLDTL 0x004dfa5f`, `GOLDTL 0x004dfafc`, `GOLDTL 0x004dfb4c` · Basis: read in the shipped program's code

### Clicking for a remark advances the game RNG

The person-remark handler makes a random draw and discards the result before picking a topic. Topic and text selection can draw again from the same game random stream.

Machine: [What a clicked person says](machines/ui/ui-d2-person-speech-click.md) · Evidence: `GOLDTL 0x00531d20`, `GOLDTL 0x0042e410`, `d2_UpdateHoverTooltip.c:77`, `d2_UpdateHoverTooltip.c:105`, `d2_UpdateHoverTooltip.c:129`, `d2_UpdateHoverTooltip.c:319`, `zufall.c:19` · Basis: byte-verified C source

### Employee deaths and accidents share a message filter

Employee death and accident notices both use message category 0x60A. The same filter applies to notifications from both paths.

Machine: [Message filter mask bits](machines/ui/ui-d2-message-filter-mask.md) · Evidence: `GOLDTL 0x004fe5f0`, `GOLDTL 0x00549580`, `gm_AgeAndUpdateEntity.c:276`, `he_HandleAccidentOutcome.c:97` · Basis: byte-verified C source

### Wealth uses the building’s first ownership field

The wealth calculation sums buildings matched by filter 3, which compares the ownership field at +0x25. A building whose current holder at +0x27 differs is counted for the person in the first field.

Machine: [Building filter search iterator](machines/game-core/gm-gebaeude-filter-search.md) · Evidence: `GOLDTL 0x0050dac0`, `GOLDTL 0x00503e80`, `spiel.c:2785`, `spiel.c:7195` · Basis: byte-verified C source

### The daily weather message reseeds the game RNG

The turn setup puts the system timer value into the day-change message. Recipients use the value to seed the shared game random generator before rolling the day’s weather.

Machine: [Daily weather roll](machines/game-rules/weather-day.md) · Evidence: `GOLDTL 0x005401c6`, `GOLDTL 0x005401dc`, `GOLDTL 0x004c9596`, `GOLDTL 0x004c95b6`, `GOLDTL 0x004c95c1` · Basis: read in the shipped program's code

### Two action-point items use the same label

The round-opening report formats both the six-point bonus from item 0x2C1 and the one-point bonus from item 0x15B with text 0x2052. It passes different arguments and registers different point values.

Machine: [Round loop of a session](machines/app/app-round-loop.md) · Evidence: `GOLDTL 0x0053fc80`, `main_RundenBeginn.c:86`, `main_RundenBeginn.c:93` · Basis: byte-verified C source

### The first wage also adds to the dynasty’s record

On the hiring step the handler pays the first wage and adds the same amount to the dynasty record’s field at +0x4C. The credit to that field is part of the hire action.

Machine: [Hire worker (kind 6) action](machines/actions/action-hire-worker-job.md) · Evidence: `GOLDTL 0x0055c740`, `he_RunHireWorkerJob.c:189`, `he_RunHireWorkerJob.c:200` · Basis: byte-verified C source

### Essence boosting rechecks the existing essence strength

The start handler schedules the boost after consuming positive essence capacity. The run handler checks the existing essence value separately and aborts if that value is zero or negative.

Machine: [Action 0x97 alchemist essence boost](machines/actions/action-0x97-ahm-boost-essence.md) · Evidence: `GOLDTL 0x00576070`, `GOLDTL 0x00576180`, `he_StartAhmBoostEssence.c:22`, `he_RunAhmBoostEssence.c:34` · Basis: byte-verified C source

### The path search generation wraps after 65,536 searches

Forward and bidirectional path search increment a shared 16-bit generation marker and stamp the starting node with it. After 65,536 increments the marker repeats.

Machine: [Grid path search](machines/game-rules/grid-path-search.md) · Evidence: `GOLDTL 0x00421890`, `GOLDTL 0x004214c0`, `RunForwardPathSearch.c:72`, `RunBidirectionalPathSearch.c:74` · Basis: byte-verified C source

### Foreign market updates drain the command queue

The foreign-town stock update ends by stepping the command queue until it is empty. The active-town branch waits for individual sale commands but bypasses that final queue drain.

Machine: [Foreign town goods availability](machines/game-rules/market-foreign-slot.md) · Evidence: `GOLDTL 0x005019d3`, `GOLDTL 0x00501bba`, `GOLDTL 0x00501cfd`, `GOLDTL 0x00501d06` · Basis: read in the shipped program's code

### Pickpocket takings and the final payout are separate rolls

Successful theft debits the victim. The return phase rolls a fresh take for each remaining thief and pays the action’s owner from that total, independently of the amounts debited earlier.

Machine: [Taschendieb (pickpocket) round](machines/actions/he-run-taschendieb.md) · Evidence: `GOLDTL 0x00552a60`, `he_RunTaschendieb.c:163`, `he_RunTaschendieb.c:238`, `he_RunTaschendieb.c:270` · Basis: byte-verified C source

### A visitor camera needs both an alternate position and rotation

The visitor camera for someone else’s category 1 or 8 building uses the sixth position and rotation pair only if each vector has a component more than 0.1 from zero. A position alone leaves the original camera in place.

Machine: [Gebaeude (building) visit](machines/game-rules/gebaeude-visit.md) · Evidence: `GOLDTL 0x005a76b0`, `GOLDTL 0x00451840`, `gm_RunGebaeudeVisit.c:186`, `CompareVector3WithinTolerance.c:10` · Basis: byte-verified C source

### Tied church donors share the lower rank

The rank shown after an indulgence purchase counts every other eligible person whose total is at least as large. The church’s top-five list inserts with a strict greater-than comparison, so it still shows tied people in separate positions.

Machine: [Ablass (indulgence) dialog](machines/ui/ui-d2-ablass-dialog.md) · Evidence: `GOLDTL 0x0050e600`, `GOLDTL 0x0050e670`, `gm_GetKircheRank.c:17`, `gm_GetKircheTop5.c:26`, `d2_RunAblassDialog.c:139` · Basis: byte-verified C source

### Only an outstanding master advertisement blocks another

The master advertisement searches for hiring actions at the same building and blocks on the master job byte 0. Worker vacancies with a different job byte do not stop the advertisement.

Machine: [Meisterbrief request dialog](machines/ui/ui-d2-confirm-meisterbrief-dialog.md) · Evidence: `GOLDTL 0x005ceb20`, `d2_ConfirmMeisterbrief.c:111` · Basis: byte-verified C source

### Indulgence prices and proceeds can use different owners

The dialog calculates the price using the church owner at opening. It keeps that price and crime count while open, then reads the current owner again to decide who receives the proceeds.

Machine: [Ablass (indulgence) dialog](machines/ui/ui-d2-ablass-dialog.md) · Evidence: `GOLDTL 0x005ab3e0`, `d2_RunAblassDialog.c:74`, `d2_RunAblassDialog.c:115` · Basis: byte-verified C source

### Workshop product locks reset on loading a save

The save stores the building, random state, price factor and seven product/share pairs. The loader zeroes each record before reading those fields, so the product locks and the share-adjustment cursor reset.

Machine: [Production settings dialog](machines/ui/ui-d2-prod-settings-dialog.md) · Evidence: `GOLDTL 0x005b1f10`, `GOLDTL 0x005b1ff0`, `ls_SaveProdSettings.c:22`, `ls_LoadProdSettings.c:27`, `hp_prod_entry.h:5` · Basis: byte-verified C source

### Allocating a local character reseeds the game RNG

With no network connection, character allocation stamps the system timer into the command and seeds the game random generator from it. In network play the handler seeds it from the value already in the packet.

Machine: [Command ids 0x40 to 0x5f](machines/commands/cm-command-dispatch-40-5f.md) · Evidence: `GOLDTL 0x004cc590`, `cm_ExAllocCharacter.c:33`, `cm_ExAllocCharacter.c:44` · Basis: byte-verified C source

### Rain and snow consume the game’s random stream

Each new precipitation particle uses six calls to the same C runtime random generator used by the game’s random-number helper. The calls set its three coordinates, size and drift.

Machine: [Rain effect option list](machines/engine3d/d3-rain-effect-options.md) · Evidence: `GOLDTL 0x0041560f`, `GOLDTL 0x004156a0`, `GOLDTL 0x0042e41a`, `d3_SetRainEffectOptions.c:92`, `zufall.c:19` · Basis: read in the shipped program's code

### Script particles move one velocity step per callback

The script particle callback adds each velocity component directly to its position once per update. Elapsed time since the particle spawned affects its vertical velocity and point size.

Machine: [Blood spray burst](machines/engine3d/d3-blood-spray-particles.md) · Evidence: `GOLDTL 0x0040fb80`, `GOLDTL 0x0040f9d0`, `CreateParticle.c:55`, `d3_UpdateBloodParticles.c:56` · Basis: byte-verified C source

### The law book uses different keys for the name and details

The list formats the law name using the ID stored in the law record. Its details dialog instead computes the template from the law’s row position and category base.

Machine: [Gesetzbuch (law book) dialog](machines/ui/ui-d2-gesetzbuch-dialog.md) · Evidence: `GOLDTL 0x004f5110`, `GOLDTL 0x005ce460`, `gm_FormatLawName.c:20`, `d2_RunGesetzbuchDialog.c:111` · Basis: byte-verified C source

### The office session dialog reuses the council vote callback

Both frame-loop call sites in the office session dialog pass d2_RunCouncilVoteDialog. The council vote dialog passes its own address too, so the two dialogs use the same callback identity.

Machine: [Council vote dialog](machines/ui/ui-d2-council-vote-dialog.md) · Evidence: `GOLDTL 0x004dc561`, `GOLDTL 0x004dc5c5`, `GOLDTL 0x004dc313` · Basis: read in the shipped program's code

### The AI demands four times the price of a cannon shot

After the shot passes the normal cost check, the planner rejects it if a quarter of the actor’s cash cannot cover the shot cost.

Machine: [Cannon shot solution cache](machines/game-rules/cannon-shot-solution.md) · Evidence: `GOLDTL 0x004a6210`, `gm_ComputeCannonShot.c:149`, `gm_ComputeCannonShot.c:153` · Basis: byte-verified C source

### An upgrade sets its pending flag before the command runs

The building upgrade start handler sets bit 0x40 in the building record immediately, then queues a command to set that bit again.

Machine: [Building upgrade (Gebaeude = building), kind 0x1e](machines/actions/he-run-set-geb-upgrade.md) · Evidence: `GOLDTL 0x00563bb0`, `he_StartAction0x1e.c:49`, `he_StartAction0x1e.c:54` · Basis: byte-verified C source

### The wine cellar sends a transfer even for an unchanged balance

The control starts at the hidden-money balance in display units. Confirming always sends a transfer request for the difference, including a zero-credit request when the displayed amount converts back to the original balance.

Machine: [Weinkeller (wine cellar) money dialog](machines/ui/ui-d2-weinkeller-dialog.md) · Evidence: `GOLDTL 0x005a3e10`, `d2_RunWeinkellerDialog.c:53`, `d2_RunWeinkellerDialog.c:60` · Basis: byte-verified C source

### A figure’s fade can finish before it starts drawing

If a figure leaves the current scene or sector before its fade starts, the handler sets its visibility immediately and removes the fade action. Figures in the shown scene normally get a 50-tick transparency ramp.

Machine: [Fade action (kind 56)](machines/characters/ch-fade-action.md) · Evidence: `GOLDTL 0x0040ba30`, `ch_UpdateFade.c:51`, `ch_UpdateFade.c:56`, `ch_UpdateFade.c:80` · Basis: byte-verified C source

### The winter animal spawn check still draws a random number

At a spawn interval the animal updater rolls against the population limit before checking for winter. At detail zero it calls the helper with zero, which returns without consuming a random number.

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bbd70`, `GOLDTL 0x0042e410`, `gm_UpdateAmbientAnimals.c:39`, `gm_UpdateAmbientAnimals.c:45`, `zufall.c:19` · Basis: byte-verified C source

### Ambient animal updates tie random draws to frame updates

The frame handler calls the animal updater when its ambient update flag is set. Besides the timed spawn checks, it visits one slot per call and can roll to retire an older animal, so the number of frame updates can affect when the game consumes those draws.

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bbd70`, `GOLDTL 0x005331cf`, `GOLDTL 0x005331dd`, `gm_UpdateAmbientAnimals.c:94`, `gm_UpdateAmbientAnimals.c:114` · Basis: read in the shipped program's code

### The cannon dialog updates a local settings cache

Updating the cannon dialog writes a group of settings directly to a shared cache for later use by the cannon UI. The cache write itself is local and is not a command.

Machine: [Kanone (cannon) aiming screen](machines/ui/ui-d2-kanone-ui.md) · Evidence: `GOLDTL 0x00588200`, `GOLDTL 0x009a921c`, `d2_UpdateKanoneDialog.c:265` · Basis: byte-verified C source

### Skipping the birth scene can skip game random draws

The birth scene draws a game random number for each cry. If input interrupts either of the two waits before the cries, the loop and its draws are skipped.

Machine: [Birth event and cutscene (Geburt)](machines/cutscenes/cut-birth-cutscene.md) · Evidence: `GOLDTL 0x004e2890`, `cut_birth_death_events.c:106`, `cut_birth_death_events.c:121` · Basis: byte-verified C source

### Dispatching a cart ends its pending messages before ordering transport

The dispatcher sets each matching message action’s due time to now and its state to -1 directly. It does this before the tutorial check and transport request, so the local change can happen even if no order is sent.

Machine: [Cart dispatch](machines/commands/cm-cart-transfer.md) · Evidence: `GOLDTL 0x005b9df0`, `cm_DispatchCartTransfer.c:47`, `cm_DispatchCartTransfer.c:51` · Basis: byte-verified C source

### The charter can be offered again each round

The title update checks rank, wealth and the availability of the charter office. It sets the charter flag and can notify the player again without checking whether that flag was already set.

Machine: [Title rank advance](machines/game-rules/title-rank-advance.md) · Evidence: `GOLDTL 0x004f6d60`, `gm_AdvanceTitle.c:69`, `gm_AdvanceTitle.c:78` · Basis: byte-verified C source

### The borrower’s interest notice depends on who owns the bank

If the borrower cannot cover the interest, the collection routine can liquidate goods. The loan handler sends its notice to the borrower only if the bank’s owner is a player character.

Machine: [Kredit (loan) action](machines/actions/action-kredit.md) · Evidence: `GOLDTL 0x00564b90`, `he_RunKredit.c:63`, `he_RunKredit.c:68` · Basis: byte-verified C source

### Character allocation sends the item ID as one byte

The allocation packet has a one-byte item field. Item IDs above 255 lose their high bits before the receiver reads them.

Machine: [Command ids 0x40 to 0x5f](machines/commands/cm-command-dispatch-40-5f.md) · Evidence: `GOLDTL 0x004c64b0`, `cm_SendAllocCharacter.c:15`, `cm_SendAllocCharacter.c:27` · Basis: byte-verified C source

### A cart’s departure can roll an unused stop

The town-to-town handler can choose a random transporter stop in the source building and calculate its position. The walk request uses the grid coordinates computed earlier instead of the new position.

Machine: [Transport stepper, Stadt to Stadt (type 3)](machines/actions/he-transport-stadt-stadt.md) · Evidence: `GOLDTL 0x0055e0eb`, `GOLDTL 0x0055e101`, `GOLDTL 0x0055e141`, `he_TransportStadtStadt.c:118` · Basis: read in the shipped program's code

### Daylight transitions draw lamp offsets from the game RNG

When the daylight stage changes, the frame update visits the lamps and draws their offsets from the game’s random-float helper. It chooses a positive offset from 0.3 to 0.9 for one stage and a negative offset in the same range for the other.

Machine: [Daily lamp fade stage](machines/engine3d/d3-daylight-lamp-stage.md) · Evidence: `GOLDTL 0x0052a910`, `GOLDTL 0x0052a960`, `d3_ToggleSceneObjFlag.c:13`, `d3_UpdateDaylightPhase.c:131` · Basis: byte-verified C source

### The mission continuation is picked outside the completion message

The history mission dialog clears the completed mission and allocates the selected continuation on the local machine. Its follow-up system message carries the player ID and a stop flag, so that message alone does not identify the selected continuation.

Machine: [History mission wrap up](machines/ui/ui-d2-finish-history-mission-dialog.md) · Evidence: `GOLDTL 0x004b6425`, `GOLDTL 0x004b643c`, `d2_FinishHistoryMissionDialog.c:92` · Basis: read in the shipped program's code

### The patrol’s caught-offender state travels as zero

The patrol requests state 0x400, but the command sends one byte and the receiver stores zero. The patrol update can recover the caught-offender state from the separate field that holds the offender’s action serial.

Machine: [Streife (patrol) action, kind 0x43 (HE_STREIFE)](machines/actions/he-update-robbery-action.md) · Evidence: `GOLDTL 0x004c5620`, `GOLDTL 0x004c940b`, `GOLDTL 0x004c9414`, `GOLDTL 0x0054da10`, `he_DetectNearbyPatrolAction.c:84`, `he_UpdateRobberyAction.c:84` · Basis: read in the shipped program's code

### A vote round restores the cutscene random seed

The scripted round saves the cutscene generator’s seed at entry and restores it on exit. The round’s draws therefore do not advance the cutscene generator seen by the next caller.

Machine: [Turn round of a cutscene](machines/cutscenes/cut-combat-turn-round.md) · Evidence: `GOLDTL 0x004e51da`, `GOLDTL 0x004e595e` · Basis: read in the shipped program's code

### Fine-grid height interpolation can extend into the next cell

The floor lookup adds 0.5 before truncating to a grid index. In fine-grid mode, the chosen cell can start beyond the sample point, so its height plane is evaluated with a negative fractional coordinate.

Machine: [Terrain, sky and light](machines/engine3d/map-engine3d-terrain.md) · Evidence: `GOLDTL 0x00441720`, `d3_GetFloorHeight.c:42`, `d3_GetFloorHeight.c:62` · Basis: byte-verified C source

### An AI profession change grants eight action points

After a successful profession change, the AI issues a positive eight-point adjustment. The action-point command applies that delta subject to the normal cap.

Machine: [Run: change profession](machines/ai/ai-run-change-profession.md) · Evidence: `GOLDTL 0x0049f230`, `GOLDTL 0x004cd620`, `ai_RunChangeProfession.c:14`, `cm_ExModifyHealth.c:19` · Basis: byte-verified C source

### A guild hall with enough cash can choose the donation path

When an upgrade is missing a ware, the planner asks for that ware as a subgoal if the market price is at least the money already in the hall. If the price is lower, it takes the separate funding path instead.

Machine: [AI method 0x39 Upgrade Zunft (pick)](machines/ai/ai-start-upgrade-zunft.md) · Evidence: `GOLDTL 0x004a04b0`, `ai_StartUpgradeZunft.c:81`, `ai_StartUpgradeZunft.c:129`, `ai_StartUpgradeZunft.c:148` · Basis: byte-verified C source

### Building types can reuse another type’s scene slot

The building scene slot is cached by category. On its allocation path, the first type to reserve an empty category slot supplies the scene name, and later types of that category reuse the slot.

Machine: [Character work animation scripts in buildings](machines/engine3d/d3-building-scene-scripts.md) · Evidence: `GOLDTL 0x005155e0`, `init_AllocateGebaeudeSceneSlot.c:67`, `init_AllocateGebaeudeSceneSlot.c:77` · Basis: byte-verified C source

### A saved cart’s transport pointer is rebuilt on load

The object saver writes the bytes that contain a cart’s current transport pointer. The load fix-up clears that field and rebuilds the pointer from the saved transport action and cart ID.

Machine: [ls_LoadSavegame read sequence](machines/loadsave/ls-load-savegame.md) · Evidence: `GOLDTL 0x0051ebc0`, `GOLDTL 0x00525779`, `GOLDTL 0x005258eb`, `GOLDTL 0x005258f7`, `ls_fio_SaveObjekteINST.c:45` · Basis: read in the shipped program's code

### An espionage agent’s head set is drawn anew on lookup

The portrait selector chooses one of three head sets with a new game random draw each time it handles an espionage agent. Callers that query it again can get a different head set.

Machine: [Custom portrait head set ring](machines/characters/gm-portrait-scratch-ring.md) · Evidence: `GOLDTL 0x004fdb0d`, `GOLDTL 0x004fdb18`, `gm_SelectEntityHeadSet.c:73` · Basis: read in the shipped program's code

### Script logic evaluates both sides and combines the bits

The expression evaluator always reads the right side of && and ||. It combines the operands with bitwise AND or OR, so the right side still runs when the left side alone would determine a conventional Boolean result.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00428800`, `evt_EvaluateExpression.c:226`, `evt_InitScriptEngine.c:56` · Basis: byte-verified C source

### A new ruler resets everyone’s favour matrix

Initializing a pope or emperor refills every cell in the 768-by-768 favour matrix with a random value from -32 to 31. It clears the entire favour-change matrix alongside it.

Machine: [Historical rulers of slots 0x26 and 0x27](machines/offices/amt-historical-ruler-lifecycle.md) · Evidence: `GOLDTL 0x004adcd0`, `amt_InitRulerEntity.c:76` · Basis: byte-verified C source

### The night watch option changes which random draws run

Some night watch lines roll against the shared game generator only when the announcement option is enabled. Turning the option off skips those draws along with the speech.

Machine: [Night watchman announcements (action 0x73)](machines/actions/action-night-watchman-announcements.md) · Evidence: `GOLDTL 0x0056e980`, `he_RunNightWatchmanAnnouncements.c:61`, `he_RunNightWatchmanAnnouncements.c:134`, `he_RunNightWatchmanAnnouncements.c:203` · Basis: byte-verified C source

### A full event bar may discard an action to make room

When the bar is full, its allocator closes and frees the oldest popup that started before the current time. If every popup started at the current time, the new message is left without a popup.

Machine: [Action record lifecycle (he_ActionSlots)](machines/actions/action-record-lifecycle.md) · Evidence: `GOLDTL 0x005455b0`, `GOLDTL 0x00545670`, `d2_EvictOldestActionPopupSlot.c:20`, `d2_CreateActionPopupSlot.c:37` · Basis: byte-verified C source

### Binding room equipment clears two effect flags locally

After the visibility update binds an equipment slot, it clears two bits in the item’s flags directly. That mask update is local to the binding routine and is not sent as a command.

Machine: [Building furniture slot visibility](machines/engine3d/d3-building-slot-visibility.md) · Evidence: `GOLDTL 0x005156a0`, `d3_UpdateBuildingSlotVisibility.c:218` · Basis: byte-verified C source

### Watching the stage-play dialog can advance the game RNG

The dialog draws a random hour when it opens. If no play is running, a timed refresh or a different choice can roll the hour again even without confirming an order.

Machine: [Theaterstueck (theatre performance) booking dialog, action 0xa0](machines/ui/ui-d2-show-blutrache-dialog.md) · Evidence: `GOLDTL 0x005e5ea0`, `d2_ShowBlutracheDialog.c:97`, `d2_ShowBlutracheDialog.c:138`, `d2_ShowBlutracheDialog.c:156` · Basis: byte-verified C source

### Graveyard chatter uses the game random generator

The graveyard’s scene update makes a random check before starting incidental chatter. When it proceeds, it uses the same game generator to select speakers for the local script.

Machine: [Friedhof bystander chat cooldown](machines/ui/ui-friedhof-chat-cooldown.md) · Evidence: `GOLDTL 0x00590500`, `d3_TriggerFriedhofChatScript.c:39`, `d3_TriggerFriedhofChatScript.c:52` · Basis: byte-verified C source

### Clearing the selection also clears local cart selection bits

The selection reset clears the selected item and building, then scans objects in the relevant building. It directly clears mask 2 on each cart record it finds.

Machine: [Scene click handling (sv_HandleObjects)](machines/app/app-sv-click-target.md) · Evidence: `GOLDTL 0x00530510`, `sv_ResetSelectionState.c:23`, `sv_ResetSelectionState.c:51` · Basis: byte-verified C source

### Dying workers lose their workplace before the death animation ends

The death handler clears the workplace reference before the figure finishes its animation. The person remains in the table until the later removal command.

Machine: [Player character death animation, action 0x71](machines/actions/action-death-animation.md) · Evidence: `GOLDTL 0x0056e170`, `GOLDTL 0x0056e3c0`, `he_RunDeathAnimation.c:48`, `he_RunDeathAnimation.c:63`, `he_RunCharacterDeath.c:103` · Basis: byte-verified C source

### Message filters can change local action serials

A disabled message is dropped before its event record is created. In local play this skips allocating the serial it would have used. In network play the handler first takes the serial from the incoming command.

Machine: [Message filter mask bits](machines/ui/ui-d2-message-filter-mask.md) · Evidence: `GOLDTL 0x004c9160`, `GOLDTL 0x0057de80`, `cm_ExCreateEvent.c:41`, `cm_ExCreateEvent.c:43` · Basis: byte-verified C source

### The first item valuation can differ from later calls

The price routine can return a newly calculated recipe value and save a truncated version in the item prototype. Later calls use the cached units, which can produce a different price for the same item.

Machine: [Object base price cache](machines/game-rules/objekt-price-cache.md) · Evidence: `GOLDTL 0x0050b980`, `eval_ObjektPreis2Credits.c:138`, `eval_ObjektPreis2Credits.c:182` · Basis: byte-verified C source

### Entering a cell can create the prisoner’s figure locally

If a non-player prisoner lacks a figure, opening the cell menu creates one for the scene. Closing the menu destroys the figure that this visit created and clears the link.

Machine: [Kerker cell menu loop](machines/ui/ui-d2-kerker-zelle-menu.md) · Evidence: `GOLDTL 0x005af140`, `d2_RunKerkerZelleMenu.c:40`, `d2_RunKerkerZelleMenu.c:79` · Basis: byte-verified C source

### The animated dice faces spend game random draws

The dice animation draws random face icons each time it refreshes. The refresh intervals grow during the roll, and each refresh consumes draws from the game generator.

Machine: [Tavern dice game display step](machines/ui/ui-d2-wirtshaus-dice-step.md) · Evidence: `GOLDTL 0x005a0a40`, `GOLDTL 0x005a0ad0`, `GOLDTL 0x005a0cd0`, `d2_ShowWirtshausDiceStep.c:41`, `d2_RenderDiceRollIcons.c:32` · Basis: byte-verified C source

### Dispatching a cart can finish its previous transport order

The transport cleanup helper finds the cart’s existing transport action, makes it due immediately and queues state -1 for that action.

Machine: [Cart dispatch](machines/commands/cm-cart-transfer.md) · Evidence: `GOLDTL 0x005b9fb0`, `GOLDTL 0x004c5620`, `cm_CompleteAction0x0f.c:16` · Basis: byte-verified C source

### The history scroll setting leaves ruler succession on the historical table

The setup dialog changes the history scroll flag. Ruler retirement and appointment still use their historical entries, regardless of that flag.

Machine: [Historical rulers of slots 0x26 and 0x27](machines/offices/amt-historical-ruler-lifecycle.md) · Evidence: `GOLDTL 0x0053de0b`, `GOLDTL 0x004b20d0`, `GOLDTL 0x004acf60`, `GOLDTL 0x004ad1c0`, `amt_RetireExpiredRulers.c:50`, `amt_SpawnHistoricalOfficeHolders.c:30` · Basis: read in the shipped program's code

