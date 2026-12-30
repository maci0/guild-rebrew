# Curiosities

Generated from [`curiosities.json`](curiosities.json). Do not edit.

Funny, strange, dead or broken things the atlas work found in the game code, and logic bugs a player
can use. Each entry cites the code that shows it. Basis: native means read in the shipped program's
code, source means byte-verified C, observed means seen in a recorded game.

## Exploits (2)

### Lease bought for -1

When nobody bids in a later lease-auction round, non-bidders (including the leader) get bid -1 while the leader still wins, writing -1 to the building and payment.

Machine: [Auction of a lease (Auktion)](machines/cutscenes/cut-auction.md) · Evidence: `GOLDTL 0x004e3a19`, `GOLDTL 0x004e3b24`, `replayed recorded game (maintainer, 2026-12-17)` · Basis: seen in a recorded game

### Shared monopoly

In multiplayer, `mis_ChkMonopol_Handwerk` ignores the queried player and counts buildings owned by any human (kind 6/7), so humans splitting the 6 building classes all satisfy the goal.

Machine: [Mission condition check](machines/game-rules/mission-condition-check.md) · Evidence: `mis_ChkMonopol_Handwerk:1`, `mis_CheckGebaeudeBesitzerCooperative:21` · Basis: byte-verified C source

## Bugs (112)

### Unobtainable AI loans

AI Domizil/sculpture loan branches pass method ID 0x40/0x43 to `am_PssblKreditNehmen`, which returns 0 for everything except 0x33, 0x13, 0x10, and 0x11.

Machine: [AI method 0x40 Domizil (pick)](machines/ai/ai-start-domizil.md), [AI method 0x43 Sculpture (pick)](machines/ai/ai-start-sculpture.md) · Evidence: `GOLDTL 0x0048d810`, `GOLDTL 0x0048e9a0`, `am_PssblKreditNehmen:23` · Basis: read in the shipped program's code

### Cart inside person hangs game

Cart creation walks parents for a building; reaching a person loops forever on the same ID (server logs "Karren in Spieler erzeugt?!?").

Machine: [Karren (cart) object setup](machines/game-core/gm-alloc-karren-spawn.md) · Evidence: `gm_AllocObjekt:159`, `gm_AllocObjekt:172`, `GOLDTL 0x00503259` · Basis: byte-verified C source

### 17th dynasty leaks half-built person

`gm_AllocSpieler` claims a person slot, writes index/ID/traits, and increments character count before seeing 16 dynasties exist and returning 0xffff.

Machine: [gm_AllocSpieler creation sequence](machines/game-core/gm-alloc-spieler-sequence.md) · Evidence: `gm_AllocSpieler:82`, `gm_AllocSpieler:363` · Basis: byte-verified C source

### Ransom cap rerolls

Ransom base should be a 1.2-2.0M roll capped by wealth, but if the first roll is below wealth an independent second roll is used, which can exceed a wealth of 1.2-2.0M; ransom asks 2-10% of base by remaining rounds.

Machine: [Loesegeld dialog](machines/ui/ui-d2-loesegeld-dialog.md) · Evidence: `d2_RunLoesegeldDialog:64` · Basis: byte-verified C source

### Two weapons per click

After equipping a weapon from building storage, the same click also equips a selected trade-cart weapon without checking "already armed".

Machine: [Worker equipment dialog](machines/ui/ui-d2-equipment-dialog.md) · Evidence: `ob_EquipPlayer:84`, `ob_EquipPlayer:124` · Basis: byte-verified C source

### Double Stammtisch favour

At a Stammtisch meeting, owner-member favour rises +3, but the member loop visits every ordered pair and sends both directions, giving member pairs +6 each way.

Machine: [Alliance command dispatch](machines/game-rules/alliance-command-dispatch.md) · Evidence: `gm_HandleAllianceCommand:136`, `cm_ExCopyEntityData:178` · Basis: byte-verified C source

### Control index -1

When all 1023 UI control slots are full, the free search returns -1, which passes signed `< 0x400`, writing before the control table.

Machine: [GUI control slot lifecycle by kind](machines/ui/ui-element-lifecycle.md) · Evidence: `GOLDTL 0x0046989a`, `GOLDTL 0x004699fa` · Basis: read in the shipped program's code

### Animation freed mid-release

Releasing an animation's last ref marks it unused; cache trim may evict it, still fail budget (returning 0), and `d3a_Delete` continues using the freed record.

Machine: [Animation cache](machines/engine3d/d3-anim-cache.md) · Evidence: `d3a_Delete:43`, `MakeAnimCacheSpace:22` · Basis: byte-verified C source

### "Show all improvements" misroutes

A click on no element (`-1`) should open the overview, but is first compared with every option handle; absent options keep `-1`, so the first missing option's dialog opens unless all earlier options are present.

Machine: [Gebaeude options panel](machines/ui/ui-d2-gebaeude-optionen-dialog.md) · Evidence: `GOLDTL 0x005c410b`, `GOLDTL 0x005c4531`, `GOLDTL 0x005c480d` · Basis: read in the shipped program's code

### Never-ending object build

Action 0x0c (`HE_OBJEKT_BAUEN`) polls its progress counter once/minute for `>32` before binding the 3D model and freeing itself, but sets it to 0 and nothing increments it.

Machine: [Action 0x0c (HE_OBJEKT_BAUEN) object creation](machines/actions/action-0x0c-objekt-bauen.md) · Evidence: `he_RunObjektBauen:30`, `he_RunObjektBauen:41` · Basis: byte-verified C source

### Uninit favour window

AI favour-range target search (such as cannon tower shots, at most 32-63) compares candidate favour against an uninitialized local for both bounds, matching only equal stale values.

Machine: [AI method 0x42 Cannon Tower (pick)](machines/ai/ai-start-cannon-tower.md) · Evidence: `amt_SelectBuilding:38`, `GOLDTL 0x004a5f6d`, `ai_StartCannonTower:47` · Basis: byte-verified C source

### 5-coin blood feud curse

The fortune teller's blood feud curse costs 32000/level, but the cash check tests only level (0-5) coins before requesting full price.

Machine: [Zigeuner Blutrache (curse) dialog](machines/ui/ui-d2-blutrache-curse-dialog.md) · Evidence: `GOLDTL 0x005e5cdb`, `GOLDTL 0x005e5d37`, `sv_CompareSpielerWaehrung` · Basis: read in the shipped program's code

### Damaging conquered building heals it

Post-combat damage choice passes positive `20 - rand(0..19)` to `gm_ChangeGebaeudeZustand` (real damage passes negative), adding 1-20 condition.

Machine: [Combat end cutscene (result pages and spoils)](machines/ui/ui-d2-combat-end-cutscene.md) · Evidence: `GOLDTL 0x004d73f0`, `gm_ChangeGebaeudeZustand` · Basis: read in the shipped program's code

### Spring music outstays spring

Season changes stop outdoor music except when spring ends: `snd_UpdateMsx` treats stored season `0` (spring) as "unknown" and only records the new season.

Machine: [Background music scheduler](machines/audio/music-scheduler.md) · Evidence: `snd_UpdateMsx:23`, `gm_time_GetRealSeason` · Basis: byte-verified C source

### Half of won carts fail

Random event 0x31 (winning a cart in a bet) silently fails half the time: a coin toss picks a downward search for the person to name, whose loop tests `index < end` (always false counting down).

Machine: [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](machines/game-rules/entity-turn-event-handlers-1d-38.md) · Evidence: `rndm_ExKarrenPlus:41`, `rndm_ExKarrenPlus:58`, `GOLDTL 0x0068127c`, `GOLDTL 0x004ba9f0` · Basis: byte-verified C source

### Blood feud hits one ally

AI blood feud should turn up to 4 people against the victim, but its count grows only on failed lookups, affecting only the first valid participant and reading empty entries for failures.

Machine: [Run: Blutrache (blood feud)](machines/ai/ai-run-blutrache.md) · Evidence: `ai_RunBlutrache:24`, `ai_RunBlutrache:30`, `ai_RunBlutrache:38` · Basis: byte-verified C source

### AI study targets person 0

`am_ExecStudium` looks up hardcoded ID 0 instead of reading the planned student ID.

Machine: [Run: Studium (university study)](machines/ai/ai-run-studium.md) · Evidence: `am_ExecStudium:11`, `GOLDTL 0x004a10a5` · Basis: byte-verified C source

### Lobby seat collision

On duplicate seat request, `lb_ExPlayerHasJoined` marks taken seats by connection index rather than seat number, so the assigned seat may be occupied.

Machine: [Join request handling](machines/lobby/lb-player-has-joined.md) · Evidence: `lb_ExPlayerHasJoined:110`, `lb_ExPlayerHasJoined:116` · Basis: byte-verified C source

### Empty Stammtisch unjoinable

Stammtisch dialog renders seats and "Join" only when a seat changes; an empty table never changes, blocking joining.

Machine: [Player Stammtisch dialog](machines/ui/ui-d2-player-stammtisch-dialog.md) · Evidence: `GOLDTL 0x005a210d`, `GOLDTL 0x005a2213`, `GOLDTL 0x005a23d4` · Basis: read in the shipped program's code

### Curse pays AI caster

GoldTL: `ai_RunVerfluchen` sends a negated cost to destination -1; the debit handler subtracts the negative value, crediting the caster.

Machine: [AI method 0x45 Verfluchen](machines/ai/ai-method-verfluchen.md) · Evidence: `GOLDTL 0x004abb47`, `ai_RunVerfluchen:5`, `cm_ExTransferCurrencyNoKill:1`, `gm_SubObjectNoKill:31` · Basis: read in the shipped program's code

### Late storm overflows weather table

GoldTL: a storm starting >=21:00 writes both weather tables at the next 3 hour indices past the 24-slot end without wrapping/clamping.

Machine: [Wirbelsturm (whirlwind) event, kind 0x50](machines/actions/he-run-weather-storm.md) · Evidence: `GOLDTL 0x0056da4f`, `GOLDTL 0x0056da5e`, `GOLDTL 0x0056da65` · Basis: read in the shipped program's code

### Repeat upgrade double-charges

GoldTL's upgrade dialog charges before sending a repeat order; if the building's upgrade bit is set, the start handler frees it without refund.

Machine: [Building upgrade request](machines/ui/ui-d2-building-upgrade-dialog.md), [Building upgrade (Gebaeude = building), kind 0x1e](machines/actions/he-run-set-geb-upgrade.md) · Evidence: `GOLDTL 0x005c3452`, `GOLDTL 0x005c345c`, `GOLDTL 0x005c35a5`, `GOLDTL 0x00563c90` · Basis: read in the shipped program's code

### 9th cannon writes before table

GoldTL: when all 8 cannon slots are full, free-index `-1` passes the bounds check, writing one record before the table and returning success.

Machine: [Cannon tower volley slots](machines/engine3d/d3-cannon-projectile-slots.md) · Evidence: `GOLDTL 0x004f0995`, `GOLDTL 0x004f09a5` · Basis: read in the shipped program's code

### Cancelled sound preview sticks

Dragging GoldTL sliders changes live music/SFX volumes; Cancel/Esc closes without restoring them (only OK saves).

Machine: [Sound options dialog](machines/ui/ui-d2-sound-options-dialog.md) · Evidence: `GOLDTL 0x005e3150`, `opt_SfxOptions:73`, `opt_SfxOptions:86`, `opt_SfxOptions:98` · Basis: byte-verified C source

### Cancelled hire checks ticket 0

Cancelling the hire or losing its building frees and clears the action, then falls into state 0 checking command ticket 0.

Machine: [Random journeyman (Geselle) hire action](machines/actions/action-hire-journeyman.md) · Evidence: `GOLDTL 0x00550150`, `GOLDTL 0x00546190`, `he_RunRandomGeselle:15`, `he_FreeHandlungsEinheit:37` · Basis: byte-verified C source

### Stack removal leaks child slots

`gm_RemoveObjectByType` clears parent type/count, but recursive cleanup unlinks children and releases their resources, leaving their slot types set.

Machine: [Objekt (object) record lifecycle](machines/game-core/gm-objekt-lifecycle.md) · Evidence: `GOLDTL 0x00502e30`, `GOLDTL 0x00502f80`, `gm_RemoveObjectByType:25`, `gm_FreeObjectListRecursive:11` · Basis: byte-verified C source

### Ransom accept skips state 3

Player ransom acceptance sets state 3, then shared exit overwrites it with -1 (AI keeps state 3).

Machine: [Loesegeld ransom action](machines/game-rules/loesegeld-action.md) · Evidence: `GOLDTL 0x00569a90`, `he_RunLoesegeld:102`, `he_RunLoesegeld:125`, `he_RunLoesegeld:189` · Basis: byte-verified C source

### Divorce displays larger sum

Prompt displays `8% + rounded 4%` of wealth, while funds check and transfer use only 8%.

Machine: [Divorce action](machines/ui/ui-d2-divorce-action.md) · Evidence: `GOLDTL 0x005d52d0`, `d2_RunDivorceAction:40`, `d2_RunDivorceAction:47`, `d2_RunDivorceAction:61`, `d2_RunDivorceAction:79` · Basis: byte-verified C source

### Demolition waits on missing building

If target building is gone at start, `he_RunGebAbreissen` returns in state 0 still allocated and repeats the lookup.

Machine: [GebAbreissen (demolish building) action](machines/actions/he-update-geb-abreissen.md) · Evidence: `GOLDTL 0x00564210`, `he_RunGebAbreissen:11` · Basis: byte-verified C source

### Failed death pact double-frees

When treasury <= debt, `he_RunDeathPactCollection` frees the action in the branch and again at exit, double-decrementing active count if the first free succeeds.

Machine: [Pakt mit dem Tod (death pact) debt collection, action 0x8e](machines/actions/action-death-pact-collection.md) · Evidence: `GOLDTL 0x0057a180`, `GOLDTL 0x00546190`, `he_RunDeathPactCollection:20`, `he_RunDeathPactCollection:39`, `he_FreeHandlungsEinheit:36` · Basis: byte-verified C source

### Cancel unload picker clears good

Right-clicking out of trade-route unload picker returns 0, stored directly into the slot.

Machine: [Trade route: choose good](machines/ui/ui-d2-choose-routing-good-dialog.md) · Evidence: `GOLDTL 0x004bea00`, `GOLDTL 0x004bf74c`, `GOLDTL 0x004bf758`, `d2_RunChooseRoutingGoodDialog:15`, `d2_RunChooseRoutingGoodDialog:51` · Basis: read in the shipped program's code

### Cleared crime leaks slot

`gm_KillSpieler` clears IDs of crimes matching the person at `+0x16` but keeps their state; if nonzero, `cm_FindFreeCrimeSlot` skips the slot.

Machine: [Straftat (crime) record state](machines/commands/cm-straftat-record-state.md) · Evidence: `GOLDTL 0x00506ab0`, `GOLDTL 0x004f57e0`, `gm_KillSpieler:40`, `gm_KillSpieler:53`, `cm_FindFreeCrimeSlot:8` · Basis: byte-verified C source

### Dog barks use bird chance

Dog barks and first bird call roll the same season-table probability on separate timers.

Machine: [Outdoor ambient sound](machines/game-rules/ambient-audio.md) · Evidence: `GOLDTL 0x004c16c0`, `GOLDTL 0x004c1c20`, `snd_UpdateAmbientSfx:39`, `snd_UpdateAmbientSfx:189` · Basis: byte-verified C source

### Cancelled threat still crashes

`he_StartAction0x2e` requests cancel on failed person lookup, then still sends start and dereferences both pointers.

Machine: [Drohen (threaten), kind 0x2e (HE_DROHEN)](machines/actions/action-0x2e.md) · Evidence: `GOLDTL 0x0054b150`, `he_StartAction0x2e:15`, `he_StartAction0x2e:22` · Basis: byte-verified C source

### Master exam assumes study exists

Accepting master exam notice reads study ID from a null search result if the building lacks a study.

Machine: [Meisterpruefung training notice (action 0x25)](machines/actions/action-meisterpruefung-notice.md) · Evidence: `GOLDTL 0x00565100`, `he_RunMeisterPruefungMsg:52` · Basis: byte-verified C source

### Missed cannon carries stale hit

Out-of-bounds cannonball clears only its hit ID before the cannon window copies the full shared buffer, including older fields.

Machine: [Cannon tower volley slots](machines/engine3d/d3-cannon-projectile-slots.md) · Evidence: `GOLDTL 0x004efde0`, `GOLDTL 0x00586bd0`, `d3_UpdateCannonProjectiles:84`, `d2_OnKanoneSlotUpdate:9` · Basis: byte-verified C source

### Crime severity can boost AI score

If actor `+0x10C < 2`, higher crime severity shrinks the positive-effect divisor, boosting positive AI scores while divisor stays positive.

Machine: [Method selection for one entity](machines/ai/ai-method-selection.md) · Evidence: `GOLDTL 0x004a4680`, `ai_ComputeActionScore:32`, `ai_ComputeActionScore:73` · Basis: byte-verified C source

### Woodcutter compares against 0

When assigning workers, product order lookup compares against a zero-initialized slot field, missing nonzero active orders and allowing duplicates.

Machine: [Holzfaeller interior HUD](machines/ui/ui-d2-holzfaeller-interior-hud.md) · Evidence: `GOLDTL 0x0059c000`, `lc_InitSlotInfo:33`, `d2_RunMetalProduktionDialog:113`, `d2_RunMetalProduktionDialog:142` · Basis: byte-verified C source

### Last rumor reads past array

Hints action reads index 26 after 26 shuffled entries, then parks in unhandled state 1.

Machine: [Event 0x84: rumor hint messages](machines/actions/action-event-0x84-rumors.md) · Evidence: `GOLDTL 0x00570250`, `GOLDTL 0x0077e020`, `he_InitEvent0x84Rumors:15`, `he_RunEvent0x84Rumors:14` · Basis: byte-verified C source

### Some 0-HP buildings don't collapse

`gm_ChangeGebaeudeZustand` requests collapse only for building categories `<0x17` (with exclusions).

Machine: [AI method 0x39 Upgrade Zunft (pick)](machines/ai/ai-start-upgrade-zunft.md) · Evidence: `GOLDTL 0x0050ff70`, `gm_ChangeGebaeudeZustand:19` · Basis: byte-verified C source

### Departed worker leaks item buttons

`d2_UpdateTrainingRows` frees portrait/bg/window when a worker leaves but skips the 6 item-button records.

Machine: [Training dialog unit row](machines/ui/ui-d2-training-row.md) · Evidence: `GOLDTL 0x005c6a10`, `d2_UpdateTrainingRows:28`, `d2_UpdateTrainingRows:45` · Basis: byte-verified C source

### Protection money charges twice

Accepting pays immediately and sets state 3 accepted, whose branch requests the same payment again.

Machine: [Schutzgeld (protection money) action](machines/actions/action-schutzgeld.md) · Evidence: `GOLDTL 0x00553110`, `GOLDTL 0x00553823`, `GOLDTL 0x00553875`, `he_RunSchutzgeldMsg:47` · Basis: read in the shipped program's code

### Freed protection prompt reopens

Cancel/missing target frees and clears the action, then switches on cleared state 0 to reopen.

Machine: [Schutzgeld (protection money) answer dialog](machines/actions/he-run-schutzgeld-dialog.md) · Evidence: `GOLDTL 0x00553110`, `GOLDTL 0x00546190`, `he_RunSchutzgeldMsg:15`, `he_RunSchutzgeldMsg:79`, `he_FreeHandlungsEinheit:37` · Basis: byte-verified C source

### Protection text only 2 languages

Formats demand only for language indices 0 and 1; others open the form without that text.

Machine: [Schutzgeld (protection money) answer dialog](machines/actions/he-run-schutzgeld-dialog.md) · Evidence: `GOLDTL 0x00553110`, `he_RunSchutzgeldMsg:80`, `he_RunSchutzgeldMsg:86` · Basis: byte-verified C source

### Sabotage charge arg order bugs

One template reverses victim/building for French vs DE/EN; Italian/Spanish leave the output untouched.

Machine: [Charge text by crime kind](machines/offices/gs-straftat-text-format.md) · Evidence: `GOLDTL 0x004f53a0`, `gs_FormatStraftatTextHigh:42` · Basis: byte-verified C source

### Exact cash cannot buy building

Buy button requires strictly `cash > price`, blocking exact cash.

Machine: [Gebaeude options panel](machines/ui/ui-d2-gebaeude-optionen-dialog.md) · Evidence: `GOLDTL 0x005c3f10`, `d2_RunGebaeudeOptionenDialog:283` · Basis: byte-verified C source

### Lender ignores global loan count

Both 9-loan global and 3-loan local refusals check only current-bank loans, so nine loans elsewhere don't block.

Machine: [Geldleihe (money lender) loan dialog](machines/ui/ui-d2-loan-dialog.md) · Evidence: `GOLDTL 0x005a45c8`, `GOLDTL 0x005a45e9`, `GOLDTL 0x005a4609`, `GOLDTL 0x005a4622` · Basis: read in the shipped program's code

### Death pact skips players

Prompt charges player and sets rescue flag, but `gm_AgeAndUpdateEntity` consumes it (restoring health) only for non-player kinds (not 6/7).

Machine: [Pakt mit dem Tod (death pact) collector walk, action 0x8a](machines/actions/action-death-pact.md) · Evidence: `GOLDTL 0x00579460`, `GOLDTL 0x00579390`, `GOLDTL 0x004fe5f0`, `he_HandleDeathPactPrompt:55`, `he_AcceptDeathPactPayment:11`, `gm_AgeAndUpdateEntity:219` · Basis: byte-verified C source

### Progress overlay leaks fade slot

Starts fade with flag 2 and drops pointer; sweep only frees flag 8, so the slot stays occupied. With all 32 used, allocation returns null.

Machine: [Full screen fade overlay](machines/ui/ui-d2-screen-fade-overlay.md) · Evidence: `GOLDTL 0x00526bf0`, `GOLDTL 0x004730c0`, `GOLDTL 0x00473320`, `sv_HandleLoadingProgress:94`, `d2_CreateFade:19` · Basis: byte-verified C source

### Trade reserve unsigned underflow

Buy path compares `stock - reserve` unsigned against request, letting underflow pass (bounded by budget).

Machine: [Handelsroute (trade route) stop handler, kind 0x0b](machines/actions/action-handelsroute-trade.md) · Evidence: `GOLDTL 0x00573684`, `GOLDTL 0x0057368b`, `GOLDTL 0x005736bd` · Basis: read in the shipped program's code

### Object-build never increments counter

State 2 zeroes the progress counter and only advances due time; it finishes normally only if something else raises the counter above 32.

Machine: [Action 0x0c (HE_OBJEKT_BAUEN) object creation](machines/actions/action-0x0c-objekt-bauen.md) · Evidence: `GOLDTL 0x00573a80`, `he_RunObjektBauen:29`, `he_RunObjektBauen:34` · Basis: byte-verified C source

### Haunting sends pre-delay due date

Sets due date to now and sends state 5 (`cm_SendSetHE` copies immediately) before adding extra rounds locally.

Machine: [Heimsuchung (haunting) action](machines/actions/action-heimsuchung.md) · Evidence: `GOLDTL 0x005784d0`, `GOLDTL 0x004c5620`, `he_RunHeimsuchung:98`, `cm_SendSetHE:8` · Basis: byte-verified C source

### Cancelled refinement stays active

Valid-prereq recipe refinement marked `-1` returns without freeing during open hours (only invalid prereqs set `-2` and free).

Machine: [Action 0x96 alchemist recipe refinement](machines/actions/action-0x96-ahm-refine-recipe.md) · Evidence: `GOLDTL 0x00575e10`, `he_RunAhmRefineRecipe:13`, `he_RunAhmRefineRecipe:39`, `he_RunAhmRefineRecipe:55` · Basis: byte-verified C source

### Cancelled resource search yields 1

Cancel enters normal yield branch, clamping truncated progress to `>=1` if space exists.

Machine: [Rohstoffsuchen (raw material search) action](machines/actions/action-rohstoffsuchen.md) · Evidence: `GOLDTL 0x00579a29`, `GOLDTL 0x00579a49`, `GOLDTL 0x00579a62`, `he_RunRohstoffsuchen:115` · Basis: read in the shipped program's code

### Sub-zero cart wear ignored

`gm_ChangeObjektZustand` sends 0 delta if condition would go negative, so carts `<10` take no 10-point wear.

Machine: [Transport tick counter, loss roll and wear roll](machines/actions/he-run-transport-wear-check.md) · Evidence: `GOLDTL 0x0050fef0`, `gm_ChangeObjektZustand:13`, `he_RunTransport:158` · Basis: byte-verified C source

### Unknown inverse room = type 0

`gm_GetObjektByName` returns 0 on miss; inverse visibility skips only `-1`, querying type 0 and showing subtree if none is found.

Machine: [Building furniture slot visibility](machines/engine3d/d3-building-slot-visibility.md) · Evidence: `GOLDTL 0x00501490`, `GOLDTL 0x005156a0`, `gm_GetObjektByName:10`, `init_SetObjectVisible:198` · Basis: byte-verified C source

### Sabotage prompt/receipt owner split

Order prompt names current holder (`+0x27`); receipt names the `+0x25` owner, who may differ.

Machine: [Sabotage order dialog](machines/ui/ui-d2-sabotage-dialog.md) · Evidence: `GOLDTL 0x005bf0d0`, `d2_RunSabotageDialog:93`, `d2_RunSabotageDialog:121` · Basis: byte-verified C source

### Secret room compares wealth to AP

Compares participants' combined wealth against AP thresholds from the target's rank, then prices by the lower of the wealth and AP tiers.

Machine: [Secret room mode setup (modes 1 to 3)](machines/ai/ai-secret-room-mode-setup.md) · Evidence: `GOLDTL 0x0048ddd0`, `ai_SetupSecretRoomMode2:19`, `ai_SetupSecretRoomMode2:32` · Basis: byte-verified C source

### Office insert demotes higher rank

Backward scan inserts new opening at the higher-ranked entry's index, pushing it down.

Machine: [AI method 0xa Amtsbewerbung (pick)](machines/ai/ai-start-amtsbewerbung.md) · Evidence: `GOLDTL 0x004e8d10`, `amt_SelectOfficeCandidates:79`, `amt_SelectOfficeCandidates:99` · Basis: byte-verified C source

### Alchemy panel rebuilds every frame

Stats rebuild if activity differs or `>50` ticks passed since opening; the baseline never updates, so this stays true.

Machine: [Alchemist contract (workshop) dialog](machines/ui/ui-d2-alchemistry-workshop-dialog.md) · Evidence: `GOLDTL 0x00585910`, `d2_RunAlchemistryWorkshopDialog:37`, `d2_RunAlchemistryWorkshopDialog:174` · Basis: byte-verified C source

### Missing inter-town cart hits INT3

If cart search fails in and outside transporter container, second-leg handler hits `INT3`.

Machine: [Transport stepper, Stadt to Stadt (type 3)](machines/actions/he-transport-stadt-stadt.md) · Evidence: `GOLDTL 0x0055e1eb`, `GOLDTL 0x0055e1f7`, `GOLDTL 0x0055e475` · Basis: read in the shipped program's code

### NPCs inherit earlier flag rolls

Round update initializes mask once; each type-3 NPC adds bits passed to subsequent NPCs.

Machine: [Round change update](machines/game-rules/round-update.md) · Evidence: `GOLDTL 0x00495890`, `ai_RollNpcActionFlags:6`, `ai_RollNpcActionFlags:11`, `main_RundenEnde:138` · Basis: byte-verified C source

### One church service suppresses others

`he_SupervisorKirche` never resets its found flag across churches, blocking services for later churches.

Machine: [Gottesdienst (church service) with Predigt (sermon)](machines/actions/action-predigt.md) · Evidence: `GOLDTL 0x005471c0`, `he_SupervisorKirche:3`, `he_SupervisorKirche:9` · Basis: byte-verified C source

### Missing borrower notifies bank twice

Interest update notifies bank & queues `-1`; cleanup branch notifies again if the borrower is still missing, then frees the loan.

Machine: [Kredit (loan) action](machines/actions/action-kredit.md) · Evidence: `GOLDTL 0x00564b90`, `he_RunKredit:31`, `he_RunKredit:117` · Basis: byte-verified C source

### 1st illness writes 4th slot

`gm_ApplyRandomAffliction` checks slot 0 as candidate but writes severity to slot 3, leaving slot 0 re-selectable.

Machine: [Entity defect levels](machines/game-rules/entity-defect-flags.md) · Evidence: `GOLDTL 0x005086f0`, `gm_ApplyRandomAffliction:21`, `gm_ApplyRandomAffliction:59` · Basis: byte-verified C source

### Last law counted twice in justice

`gm_GetJusticeRating` sums 7 weighted laws and adds the 7th again.

Machine: [Buildings, goods and the market](machines/game-rules/map-game-rules-economy.md) · Evidence: `GOLDTL 0x004fc520`, `gm_GetJusticeRating:11`, `gm_GetJusticeRating:16` · Basis: byte-verified C source

### Freed building aura keeps running

States `-1`/`-2` free/clear aura record then continue with cleared building ID, queuing a 2nd cancel if lookup fails.

Machine: [Action 0x90 fog of horror pulses](machines/actions/action-0x90-building-aura.md) · Evidence: `GOLDTL 0x0057ad50`, `GOLDTL 0x00546190`, `he_RunAction0x90:6`, `he_RunAction0x90:14`, `he_FreeHandlungsEinheit:37` · Basis: byte-verified C source

### Stench curse helps commoners

For non-player commoners, `he_ApplyZigeunerFavorPenalty` adds +20..35 favour with a random office tier (officeholder and player branches subtract).

Machine: [Zigeuner effect dispatch (he_DispatchZigeunerEvent)](machines/actions/action-zigeuner-event-dispatch.md) · Evidence: `GOLDTL 0x0057c020`, `he_ApplyZigeunerFavorPenalty:11`, `he_ApplyZigeunerFavorPenalty:15` · Basis: byte-verified C source

### Side-change flips whole group

Adds remaining passes to headcount then caps at headcount, letting the first pass flip everyone eligible.

Machine: [Side change of city entities](machines/actions/he-run-side-change.md) · Evidence: `GOLDTL 0x0055a97b`, `GOLDTL 0x0055a98f`, `GOLDTL 0x0055a9a4`, `he_RunSideChange:26` · Basis: read in the shipped program's code

### Lone idle gravedigger ignored

`ai_PickIdleGraveyardWorker` returns empty if `<2` idle workers.

Machine: [AI method 0x3d Graveyard Owner (pick)](machines/ai/ai-start-graveyard-owner.md) · Evidence: `GOLDTL 0x0048f450`, `ai_PickIdleGraveyardWorker:23` · Basis: byte-verified C source

### Combat target caches wrong score

Ranks by `distance * health_ratio` but saves raw distance as threshold, so a candidate with a worse score can win.

Machine: [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md) · Evidence: `GOLDTL 0x004d2f70`, `cut_FindCombatTarget:16`, `cut_FindCombatTarget:28` · Basis: byte-verified C source

### AI bomb order rejected early

Passes grid cell without target entity; order builder rejects missing entity before reading cell.

Machine: [Order of one fighter](machines/cutscenes/cut-combat-unit-order.md) · Evidence: `GOLDTL 0x004d1020`, `GOLDTL 0x004d4250`, `cut_AssignCombatUnitOrder:26`, `cut_AssignTargetOrder:18` · Basis: byte-verified C source

### Healing shares combat/stealth cap

Order loop starts from `stealth + combat` active count (cap 3), so those can block healing despite its separately displayed count.

Machine: [Worker training and regeneration dialog](machines/ui/ui-d2-worker-training-dialog.md) · Evidence: `GOLDTL 0x005c79a0`, `ob_HandleTraining:120`, `ob_HandleTraining:136` · Basis: byte-verified C source

### Office salary truncates multiplier

`amt_GetAmtCost` stores float pay multiplier in `int` (`<1` -> 0; `1.05`/`1.1` -> 1).

Machine: [AI proposal for the tax rate laws 9 and 10](machines/ai/ai-law-rate-proposal.md) · Evidence: `GOLDTL 0x004ec710`, `amt_GetAmtCost:4`, `amt_GetAmtCost:9`, `amt_OfficePayLawMultipliers:1` · Basis: byte-verified C source

### Unpause drops master SFX scale

Pause-menu exit applies raw effects byte to ambient sound without multiplying master volume.

Machine: [Pause options menu](machines/ui/ui-d2-pause-options-menu.md) · Evidence: `GOLDTL 0x005e2590`, `GOLDTL 0x005e43f0`, `opt_SetSfxOptions:6`, `opt_InGameOptions:138` · Basis: byte-verified C source

### Divorce confirmation self-closes

Button handler clears text, writes confirmation, and requests close in one step.

Machine: [Divorce action](machines/ui/ui-d2-divorce-action.md) · Evidence: `GOLDTL 0x005d52d0`, `d2_RunDivorceAction:79`, `d2_RunDivorceAction:88` · Basis: byte-verified C source

### Lone AI regular divides 0/0

If 1-in-4 leave draw fails, favour average divides `0/0`, failing the comparison that would produce a further plan.

Machine: [AI method 0x35 Stammtisch (pick)](machines/ai/ai-start-stammtisch.md) · Evidence: `GOLDTL 0x0049f290`, `am_PssblStammtisch:76`, `am_PssblStammtisch:82` · Basis: byte-verified C source

### Lending reserve opens above max

Starts at building cash while max is holder's cash, allowing initial value `> max`.

Machine: [Kreditfreigabe dialog](machines/ui/ui-d2-kredit-freigabe-dialog.md) · Evidence: `GOLDTL 0x005a4bb0`, `d2_RunKreditFreigabeDialog:17`, `d2_RunKreditFreigabeDialog:26` · Basis: byte-verified C source

### Ending anim suppresses later slots

`shp_Timer` reuses one flag across slots, so an earlier wrap/end lets later slots advance without redrawing that pass.

Machine: [2D animation slot playback](machines/ui/ui-d2-animation-slot.md) · Evidence: `GOLDTL 0x0047a090`, `shp_Timer:83`, `shp_Timer:108`, `shp_Timer:141` · Basis: byte-verified C source

### Unticking all keeps graveyard worker

Clearing all ticks leaves previously remembered worker active for buttons and upgrades.

Machine: [Friedhof improve helper dialog](machines/ui/ui-d2-friedhof-upgrade-worker-dialog.md) · Evidence: `GOLDTL 0x00590070`, `d2_RunFriedhofUpgradeWorkerDialog:48`, `d2_RunFriedhofUpgradeWorkerDialog:90` · Basis: byte-verified C source

### Quick chat hidden first 570 ticks

Unsigned `tick - 570` wraps huge before tick 570, failing ordinary chat timestamps.

Machine: [Quick chat line overlay](machines/ui/ui-d2-quick-chat-overlay.md) · Evidence: `GOLDTL 0x00536b10`, `d2_UpdateQuickChatOverlay:6` · Basis: byte-verified C source

### Full lobby chat skips oldest line

Negative `write_idx - count` starts after `write_idx` and stops at `write_idx`, dropping oldest line.

Machine: [Network lobby chat log ring](machines/ui/ui-d2-lobby-chat-log.md) · Evidence: `GOLDTL 0x004ce000`, `GOLDTL 0x004ce040`, `lb_GetFirstChatRecord:4-6`, `lb_GetNextChatRecord:13` · Basis: byte-verified C source

### Other players' whisper repeats line

Skips formatting non-participant whispers but still appends prior formatting buffer.

Machine: [Network lobby chat log ring](machines/ui/ui-d2-lobby-chat-log.md) · Evidence: `GOLDTL 0x005941e0`, `d2_RefreshNetLobbyChatLog:23`, `d2_RefreshNetLobbyChatLog:32` · Basis: byte-verified C source

### Séance hangs with SFX off

Driver present takes voiced path; SFX off returns null handle, stalling playback wait forever.

Machine: [Seance formula playback](machines/ui/ui-d2-seance.md) · Evidence: `GOLDTL 0x0058e220`, `GOLDTL 0x00423460`, `d2_RunSeance:43`, `d2_RunSeance:52`, `snd_SpeechQueued:5` · Basis: byte-verified C source

### Wedding stalls without sound driver

`sb_IsSamplePlaying` always returns true without driver; wedding advances only via input skip.

Machine: [Wedding cutscene (KIRCHE_HOCHZEIT)](machines/cutscenes/cut-hochzeit-cutscene.md) · Evidence: `GOLDTL 0x004e2090`, `GOLDTL 0x00423460`, `cut_MainHochzeit:59`, `sb_IsSamplePlaying:9` · Basis: byte-verified C source

### Load reshuffles current alchemy order

Loader restores seed and shuffles the in-memory prototype array rather than resetting first.

Machine: [ls_LoadGame read sequence](machines/loadsave/ls-load-savegame.md) · Evidence: `GOLDTL 0x004edec0`, `GOLDTL 0x004ecaa0`, `GOLDTL 0x004ecb40`, `ls_LoadAlchemyDrawSlots:52`, `ahm_ResetAlchemyState:6` · Basis: byte-verified C source

### Shelter search skips last hit

Resumes at next slot and checks 255/256 slots, missing a lone shelter on alternate calls.

Machine: [Fallback public building cursor](machines/game-core/sim-service-building-cursor.md) · Evidence: `GOLDTL 0x00500480`, `gm_FindFallbackPublicBuilding:8`, `gm_FindFallbackPublicBuilding:20`, `gm_FindFallbackPublicBuilding:36` · Basis: byte-verified C source

### Single-stmt script eats closing `}`

Semicolon pops single-statement block only when nesting `>1`; depth-1 blocks consume the function's `}`.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00428800`, `GOLDTL 0x004291c0`, `evt_ParseExpression:201`, `evt_ParseLine:13` · Basis: byte-verified C source

### Failed cat spawn leaks animal count

Allocator increments count before spawn; `anm_CreateCat` finding no position leaves an empty slot, which the updater skips without decrementing.

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bc010`, `GOLDTL 0x004bc1e0`, `GOLDTL 0x004bbd70`, `anm_CreateAnimal:13`, `anm_CreateCat:5`, `anm_Update:46` · Basis: byte-verified C source

### Animal retirement depends on spawn tick

With `t = create_tick + grace`, retirement can roll only when `t / (now - t) < 1`, so later spawns can wait longer (winter retires separately).

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bbf18`, `GOLDTL 0x004bbf2f`, `GOLDTL 0x004bbf45`, `anm_Update:63` · Basis: read in the shipped program's code

### Vanished voter stalls cutscene

`cut_AreAllPlayersDone` checks used/handle/done flags without verifying person still exists.

Machine: [Turn round of a cutscene](machines/cutscenes/cut-combat-turn-round.md) · Evidence: `GOLDTL 0x004e4fc0`, `cut_AreAllPlayersDone:7` · Basis: byte-verified C source

### Boosted skill draws full star

Front row renders odd last segment of boosted skill as full star instead of half star.

Machine: [Person tooltip dialog](machines/ui/ui-d2-person-dialog.md) · Evidence: `GOLDTL 0x00534210`, `d2_DrawSkillBar:54`, `d2_DrawSkillBar:72` · Basis: byte-verified C source

### Missing UI entry blocks action free

For active-list actions, `he_FreeHandlungsEinheit` returns early without clearing/decrementing if UI lookup fails.

Machine: [Action record lifecycle (he_State.he_ActionSlots)](machines/actions/action-record-lifecycle.md) · Evidence: `GOLDTL 0x00546190`, `he_FreeHandlungsEinheit:13`, `he_FreeHandlungsEinheit:19`, `he_FreeHandlungsEinheit:36` · Basis: byte-verified C source

### Width before `%i` emits `%0%ii`

Integer width branch builds second format string with `%0%ii` and passes it directly.

Machine: [Text formatting directives (io_sprintf)](machines/app/app-io-format-text-directives.md) · Evidence: `GOLDTL 0x0051b52e`, `GOLDTL 0x0051b534`, `GOLDTL 0x0051b547`, `GOLDTL 0x006a2354` · Basis: read in the shipped program's code

### Unknown terrain matches empty string

15th terrain substring is `""`, mapping unmatched textures to surface type 14.

Machine: [Terrain surface type cache](machines/engine3d/d3-terrain-surface-type-cache.md) · Evidence: `GOLDTL 0x0045a2e0`, `GOLDTL 0x00662dc8`, `FloorEntry2Type:13` · Basis: byte-verified C source

### Comma drops global script var

`evt_AllocGlobalVars` allocates at `;` but returns early on `,`, leaving the first name undeclared.

Machine: [Script statement interpreter](machines/events/script-statement-dispatch.md) · Evidence: `GOLDTL 0x00427830`, `evt_AllocGlobalVars:28`, `evt_AllocGlobalVars:33`, `evt_AllocGlobalVars:92`, `evt_Open:35` · Basis: byte-verified C source

### Script prototype steals next body

After args, searches forward for `{` ignoring intervening `;`.

Machine: [Script statement interpreter](machines/events/script-statement-dispatch.md) · Evidence: `GOLDTL 0x00427830`, `evt_AllocGlobalVars:73`, `evt_AllocGlobalVars:79` · Basis: byte-verified C source

### Typed action search misses lone slot

When first used slot == last used slot, initial cursor equals end and returns empty immediately.

Machine: [Handlung search: filtered iterator over the action slots](machines/actions/he-start-handlung-search.md) · Evidence: `GOLDTL 0x005463a0`, `GOLDTL 0x005462ef`, `GOLDTL 0x005462f1` · Basis: read in the shipped program's code

### Width before `%I` leaves `%`

Grouped-int width reserves 1 separator per 3 chars but inserts them only between groups, copying backward, so 3-char positives can keep a leading `%`.

Machine: [Text formatting directives (io_sprintf)](machines/app/app-io-format-text-directives.md) · Evidence: `GOLDTL 0x0051b6fa`, `GOLDTL 0x0051b71d`, `GOLDTL 0x0051b731`, `GOLDTL 0x0051b754`, `GOLDTL 0x0051b798` · Basis: read in the shipped program's code

### Deposit search reuses stale goods

`gm_CollectTradeItemsByKind` keeps prior list on miss; `he_RunResourceSuchen` uses it anyway.

Machine: [Neue Vorkommen suchen (search for new deposits) action](machines/actions/action-resource-suchen.md) · Evidence: `GOLDTL 0x005039e0`, `GOLDTL 0x00572a50`, `gm_CollectTradeItemsByKind:13`, `he_RunResourceSuchen:39` · Basis: byte-verified C source

### Imperial office notice lacks popup bit

Requests action with flag 1, but popups need bit 8; `d2_ShowTitleAward` frees announcements without popup.

Machine: [Title award popup](machines/ui/ui-d2-title-award-popup.md) · Evidence: `GOLDTL 0x004ad6a0`, `GOLDTL 0x00545670`, `GOLDTL 0x0055b020`, `amt_AssignSpecialOffices:73`, `he_OpenForm:7`, `d2_ShowTitleAward:73` · Basis: byte-verified C source

### Room controls keep stale rights

Frame update refreshes scratch rights, but room-control rights update only on building/room change or refresh flag.

Machine: [Right click and Enter handling in the world and building views](machines/ui/ui-d2-building-view-right-click.md) · Evidence: `GOLDTL 0x00533719`, `GOLDTL 0x00533738`, `GOLDTL 0x0053374f`, `GOLDTL 0x00533772` · Basis: read in the shipped program's code

### Route picker reuses stale goods

Load picker ignores `gm_CollectTradeItemsByKind` failure (building type without goods row) and filters previous list against current stock.

Machine: [Trade route stop editor](machines/ui/ui-d2-route-point-edit-dialog.md) · Evidence: `GOLDTL 0x004be7a2`, `GOLDTL 0x004be7c0`, `GOLDTL 0x004be7e4`, `GOLDTL 0x005039e0`, `gm_CollectTradeItemsByKind:13` · Basis: read in the shipped program's code

### Fortune teller reward picks item 0

The reward seeks an offer valued 3..6, but GoldTL compares text ID (`+24`); none of 66 offers match, passing item ID 0 to the inventory check.

Machine: [Zigeuner event 0xa4: random reward](machines/actions/he-update-event0a4.md) · Evidence: `GOLDTL 0x0057dc4a`, `GOLDTL 0x0057dc69`, `GOLDTL 0x005b571e`, `GOLDTL 0x005b5738`, `GOLDTL 0x006abb08`, `GOLDTL 0x006ac240` · Basis: read in the shipped program's code

### AI methods return wrong status/ID

Loan routine can request transfer yet return 0 (skipping drive update); Ehrerbietung (`0x47`) returns `0x45` (Verfluchen).

Machine: [Execute the stored method and book its effects](machines/ai/ai-run-selected-method.md) · Evidence: `GOLDTL 0x0049eeca`, `GOLDTL 0x0049ef21`, `GOLDTL 0x004956e4`, `GOLDTL 0x004abe5c`, `GOLDTL 0x004abf78` · Basis: read in the shipped program's code

### Reusable item timer accumulates

Each success additively updates reuse delay, active counter and clock timestamp. Inventory disables the button while the counter is nonzero; any further use reaching the handler accumulates them again.

Machine: [Special object use dispatcher](machines/game-rules/special-object-use.md) · Evidence: `GOLDTL 0x005dc05c`, `GOLDTL 0x005dc077`, `GOLDTL 0x005dc0ac`, `GOLDTL 0x005dc108`, `cm_RequestChangeAttribute:5`, `ob_UpdateInventory:38-41` · Basis: read in the shipped program's code

### Combat deselection leaves fighter grey

GoldTL applies grey when mesh flag `0x80` is clear without setting it, but deselect clears tint only when `0x80` is set (combat effects may set it).

Machine: [Selecting fighters with the mouse](machines/cutscenes/cut-combat-selection-box.md) · Evidence: `GOLDTL 0x004d18cc`, `GOLDTL 0x004d18e5`, `GOLDTL 0x00414c30`, `GOLDTL 0x00414be0`, `GOLDTL 0x004d02c8` · Basis: read in the shipped program's code

### Interior view skips build map rebuild

At exactly stage 2, GoldTL's authoritative side sends sysmsg `0xc` (rebuilds every client's outdoor map) only in main scene context; skipped and unretried if host is indoors. The completion message triggers the next rebuild.

Machine: [Hausbau construction action](machines/game-rules/hausbau-action.md) · Evidence: `GOLDTL 0x00574e7b`, `GOLDTL 0x00574ec9`, `GOLDTL 0x005752ee`, `cm_ExSysMessage:107-113` · Basis: read in the shipped program's code

### Terrain scan misses triangle footprint

For triangles with 3 distinct vertex rows, GoldTL starts the lower edge at middle vertex minus 1 slope step despite scanning 1 row later. It can include outside cells and miss inside ones, changing object height on uneven terrain.

Machine: [Terrain, sky and light](machines/engine3d/map-engine3d-terrain.md) · Evidence: `GOLDTL 0x00413b8c`, `GOLDTL 0x00413bb4`, `GOLDTL 0x00413bd6`, `d3t_GetFloorHeightInQuad:10-11`, `d3t_DropObject:84-114` · Basis: read in the shipped program's code

### Player party invite faults at 0x27

If a player house's invitation creates its first popup, GoldTL reads unresolved host building at address `0x27`, faulting if unmapped.

Machine: [Invitation (Fest guest invitation) event](machines/actions/action-invitation.md) · Evidence: `GOLDTL 0x0054b8cb`, `GOLDTL 0x0054b8f7`, `GOLDTL 0x0054b911`, `GOLDTL 0x0054bcab`, `GOLDTL 0x0054c1ad`, `he_AllocHandlungsEinheit:69` · Basis: read in the shipped program's code

### Missing raider sends uninit fine

If raiding house lookup fails when releasing a caught raid but target and patrol building resolve, GoldTL sends an uninitialized stack value as the fine, a delta to patrol building `+0x65`.

Machine: [Raubzug (robbery raid) action](machines/actions/action-raubzug.md) · Evidence: `GOLDTL 0x0056f3ce`, `GOLDTL 0x0056f3f6`, `GOLDTL 0x0056f42d`, `GOLDTL 0x0056f4b1`, `GOLDTL 0x0056f4d2`, `cm_ApplyFieldDeltaPacket:62-68` · Basis: read in the shipped program's code

### Failed graveyard hire reports success

GoldTL's allocator returns negatives for several invalid requests; command checks only `0xffff`, reporting success without a worker. A supplied result buffer gets a pointer before the person table.

Machine: [Graveyard worker allocation result](machines/commands/cm-graveyard-worker-allocation.md) · Evidence: `GOLDTL 0x004f332b`, `GOLDTL 0x004f33a6`, `GOLDTL 0x004f33ba`, `GOLDTL 0x004f33d8`, `GOLDTL 0x004f36e6`, `GOLDTL 0x004cdae0`, `GOLDTL 0x004cdb01` · Basis: read in the shipped program's code

## Dead code and content (18)

### Dead robber knights command

History command `FERNHANDEL_RAUBRITTER` (robber knights on a long-distance trade route) requires a leading direction letter (N/S/O/W/A), then runs `atoi` on it, gets 0, and skips event 0x51.

Machine: [Chronicle command line](machines/events/history-command-dispatch.md) · Evidence: `hexc_FernhandelRaubritter:13`, `hexc_FernhandelRaubritter:17`, `GOLDTL 0x004b1900` · Basis: byte-verified C source

### Instant-end demo tour

Demo town-tour action 0x85 checks flag `0x7747f0` (read in 3 places, never written, zero-initialized), ending immediately.

Machine: [Event 0x85: automatic building tour](machines/actions/action-event-0x85.md) · Evidence: `GOLDTL 0x005703b0`, `GOLDTL 0x004e2ac1`, `GOLDTL 0x005403a5` · Basis: read in the shipped program's code

### Unreachable shooting gallery

An unreferenced input handler turns the cursor into a crosshair under Right Shift (left click plays a shot and makes the person flinch, right click drops a bomb on the ground).

Machine: [Cannon aim input](machines/game-rules/cannon-aim-input.md) · Evidence: `GOLDTL 0x00536740` · Basis: read in the shipped program's code

### Tavern dice AI never folds

AI fold check runs only when ratio `<1` and requires `ratio - 3.5*dice > 6 - seat`, where the `seat` field is always 0 in this dialog.

Machine: [AI move in the Wirtshaus dice game (ain_WS_AIEvalCommand)](machines/ai/ai-blackjack-action.md) · Evidence: `GOLDTL 0x00492f7b`, `GOLDTL 0x00492fc1` · Basis: read in the shipped program's code

### Unevictable sound sample

`sb_GetLruEntry` tests `(flags | 0x10) != 0` (always true), aborting whenever any voice uses the sample and never detaching it.

Machine: [Sound effect sample bank](machines/audio/sb-sample-bank.md) · Evidence: `sb_GetLruEntry:51`, `sb_GetLruEntry:55` · Basis: byte-verified C source

### Dead Rainier copy check

GoldTL loads `math64.dll` and computes on `_Rainier@0`'s result, but its sole caller has no code/data references.

Machine: [math64.dll copy protection probe](machines/app/app-rainier-protection-check.md) · Evidence: `main_RunRainierProtectionCheck:18`, `GOLDTL 0x00544a90`, `GOLDTL 0x00544c30` · Basis: read in the shipped program's code

### Unused battle party AI

A second battle AI allowing outnumbered parties to surrender has no references; battles use team-mode assignment.

Machine: [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md) · Evidence: `GOLDTL 0x004d7fa0`, `GOLDTL 0x004d4430` · Basis: read in the shipped program's code

### Unused End-round dialog

A "Runde beenden" dialog (second button ends the round) exists in GoldTL with only self-references; rounds end via End key or HUD clock.

Machine: [Round end request flag](machines/app/app-round-end-request.md) · Evidence: `GOLDTL 0x00538480`, `GOLDTL 0x005384e5` · Basis: read in the shipped program's code

### Unopened combat command form

The fighter popup command form's opener is unreferenced; only its closer is called.

Machine: [Combat command popup form](machines/ui/ui-d2-combat-command-form.md) · Evidence: `GOLDTL 0x004cffe0`, `GOLDTL 0x004d0050` · Basis: read in the shipped program's code

### Dead scene-editor controls

Free camera and object drag/rotate/lighting hotkey handlers remain in GoldTL with no references.

Machine: [Scene editor free camera input](machines/engine3d/d3-free-camera-input.md), [Debug object mouse drag](machines/engine3d/d3-debug-object-drag.md), [Debug render hotkeys](machines/engine3d/d3-debug-camera-hotkeys.md) · Evidence: `GOLDTL 0x00449130`, `GOLDTL 0x00449630` · Basis: read in the shipped program's code

### Unreachable scheduler wrap

`ai_UpdateNPCS` checks `cursor == 768` after stepping modulo 768, so the hour/carry block never runs.

Machine: [AI entity turn scheduler](machines/ai/ai-entity-turn-scheduler.md) · Evidence: `ai_UpdateNPCS:65`, `ai_UpdateNPCS:68` · Basis: byte-verified C source

### Dead quick-start switch

`WinMain`'s quick-start flag (`0x7747ec`; skips the menu, randomizes the character) is read twice, never written, and zero-initialized.

Machine: [Client program flow (WinMain)](machines/app/app-winmain-program-flow.md) · Evidence: `GOLDTL 0x0054518d`, `GOLDTL 0x00545329` · Basis: read in the shipped program's code

### Unused citizen parent search

The citizen generator's only GoldTL caller, the employment command, passes flags 6, leaving bit 0 clear so random parent search and its slot-0 failure never run.

Machine: [Citizen creation by flags](machines/game-core/sim-create-citizen.md), [Random parent pair search](machines/game-core/sim-find-and-match-parents.md) · Evidence: `GOLDTL 0x004cbe8f`, `GOLDTL 0x00500585`, `GOLDTL 0x00500590` · Basis: read in the shipped program's code

### Brawl skips walk-home state

Brawl resolution jumps directly to state 4; its state-3 walk-home branch is unreachable.

Machine: [Pruegel (hired beating) action](machines/actions/action-pruegel.md) · Evidence: `GOLDTL 0x00562ba0`, `he_RunPruegel:80`, `he_RunPruegel:107`, `he_RunPruegel:144` · Basis: byte-verified C source

### Dead AI séance starter

Graveyard table registers `ai_StartUseSeance`, which only returns 0.

Machine: [Execute the stored method and book its effects](machines/ai/ai-run-selected-method.md) · Evidence: `GOLDTL 0x004901b0`, `ai_StartUseSeance:1`, `ai_RegisterGraveyardMethods:155` · Basis: byte-verified C source

### Dead round-host fanfare flag

Byte `0x774965` is only cleared at init and read before showing scroll, never set.

Machine: [Round change update](machines/game-rules/round-update.md) · Evidence: `GOLDTL 0x0053f959`, `GOLDTL 0x005434ae`, `GOLDTL 0x00774965`, `main_RundenEnde:169` · Basis: read in the shipped program's code

### Script `Print*` commands no-op

`Print`, `PrintInt`, and `PrintFloat` all return 0 without output.

Machine: [Script engine command call](machines/events/script-command-call.md) · Evidence: `GOLDTL 0x0040c7c0`, `GOLDTL 0x0040c400`, `GOLDTL 0x0040c410`, `GOLDTL 0x0040c420`, `ecmd_sc_Open:16` · Basis: byte-verified C source

### History comments range stays -1

Loader/reset sets both comment offsets to `-1`, rejecting every cursor even after load.

Machine: [Town chronicle reader](machines/events/history-text-reader.md) · Evidence: `GOLDTL 0x004b1b60`, `GOLDTL 0x004b1e60`, `GOLDTL 0x004b1f80`, `hst_LoadHistoryText:63`, `hst_TriggerDueEvent:10` · Basis: byte-verified C source

## Oddities (73)

### Host downloads own save

Starting a saved network game marks every active connection as a download target and never clears the host, so the server relays the save back to the host.

Machine: [ServerMainThread phases](machines/server/server-main-thread-phases.md) · Evidence: `ServerMainThread:142`, `ServerMainThread:207`, `ServerMainThread:277` · Basis: byte-verified C source

### Stink bomb halves production

Besides its described 33% staff-eviction chance, an active Stink Bomb flag also multiplies building production rate by 0.5.

Machine: [Timed special object expiry](machines/game-rules/timed-object-expiry.md) · Evidence: `GOLDTL 0x00571e16`, `GOLDTL 0x00571e3a` · Basis: read in the shipped program's code

### Timeout requires disconnect

The server never drops silent clients: nonblocking sockets return would-block; "Connection timed out" runs only when `recv` returns 0 (peer closed).

Machine: [Server connection idle deadline](machines/server/server-connection-timeout.md) · Evidence: `srv_CreateListenSocket:53`, `srv_ReceivePacketHeader:23`, `srv_ReceivePacketHeader:31` · Basis: byte-verified C source

### Duel knockout lags one shot

Duel knockout (`health < 20%`) runs before applying the current shot, so a fighter collapses on the next shot (even a miss) with no damage on the knockout shot.

Machine: [Action of one duellist](machines/cutscenes/cut-duel-move.md) · Evidence: `cut_ResolveDuelShot:50`, `gm_CheckDuelKnockout:5` · Basis: byte-verified C source

### Doctor rejects cheating duellists

AI duellists turn early ~1/5 of duels; afterward the doctor heals honest fighters 5 HP/damage taken, but refuses cheaters with only a remark.

Machine: [Duel (Duell)](machines/cutscenes/cut-duel.md) · Evidence: `cut_AIDuell:6`, `GOLDTL 0x004e0f4a`, `GOLDTL 0x004e0fb4` · Basis: read in the shipped program's code

### Pact with death

The 3rd séance pays 1/4 wealth (160000-800000); 72h later death collects it (to nobody) if wealth exceeds the debt, else deals 1001 HP loss to all listed children (or player if childless).

Machine: [Pakt mit dem Tod (death pact) debt collection, action 0x8e](machines/actions/action-death-pact-collection.md) · Evidence: `GOLDTL 0x0058e813`, `GOLDTL 0x0058e8f2`, `he_StartAction0x8e:4`, `he_RunDeathPactCollection:20`, `he_RunDeathPactCollection:30` · Basis: byte-verified C source

### Action 0x9A matches itself

GoldTL: creation searches for another matching action and can hit the newly created record, skipping 24h scheduling.

Machine: [Action 0x9a: create decision](machines/actions/he-start-action0x9a.md) · Evidence: `GOLDTL 0x005776e4`, `GOLDTL 0x005776f4`, `GOLDTL 0x00577a60` · Basis: read in the shipped program's code

### Multi-class immigrant draw

GoldTL: every 5th round, if the probability check passes, the random draw starts an eligibility-mask search, but the allocation loop still tests the full mask, so several classes can immigrate.

Machine: [Round change update](machines/game-rules/round-update.md) · Evidence: `GOLDTL 0x0054856a`, `GOLDTL 0x00548589`, `GOLDTL 0x005485b6` · Basis: read in the shipped program's code

### Left-to-right script math

GoldTL script expressions evaluate left-to-right (`2 + 3 * 4 = 20`), recursing only for parentheses and comparison RHS.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00428800`, `evt_ParseExpression:145`, `evt_ParseExpression:169` · Basis: byte-verified C source

### Prefix-matched script keywords

GoldTL's script lexer matches tokens starting with a keyword even with trailing characters.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00426680`, `evt_GetToken:61`, `evt_MatchTokenPrefix:6` · Basis: byte-verified C source

### Action points cap at 50

GoldTL command 0x5a adds a signed delta and clamps AP to 0..50 (46 + 14 -> 50).

Machine: [Action point change with clamp (command 0x5a)](machines/commands/cm-health-clamp.md) · Evidence: `GOLDTL 0x004cd620`, `cm_ExChangePlayerAp:15`, `main_RundenBeginn:118` · Basis: byte-verified C source

### Cannon window ignores Esc

GoldTL's cannon UI exits only on right-button release or exit button while idle, not Esc.

Machine: [Kanone (cannon) aiming screen](machines/ui/ui-d2-kanone-ui.md) · Evidence: `GOLDTL 0x00586c10`, `d2_RunKanoneUI:236` · Basis: byte-verified C source

### AI/player ransom-refusal split

Both post the same refusal notice, but AI refusal also sends `copy-entity-data` with args 10 and 1.

Machine: [Kerkermeister bestechen (bribe the jailer), kind 0x39 (HE_KERKER_MEISTER_BESTECHEN)](machines/actions/action-captive-release-offer.md) · Evidence: `GOLDTL 0x00566d00`, `he_RunCaptiveReleaseOffer:49`, `he_RunCaptiveReleaseOffer:73` · Basis: byte-verified C source

### Turn events reseed from clock

`rndv_AllocRandomEvents` draws event count from private RNG, then reseeds with `GetTickCount` before each payload.

Machine: [Random turn event dispatcher](machines/game-rules/entity-turn-event-dispatch.md) · Evidence: `GOLDTL 0x004bbc30`, `rndv_AllocRandomEvents:7`, `rndv_AllocRandomEvents:16` · Basis: byte-verified C source

### Trial timeout keeps preset sentence

The trial prompt can preset the middle sentence; when its timer expires, it exits with the saved selection without reevaluating buttons.

Machine: [Questions to a human in court](machines/cutscenes/cut-prozess-prompt.md) · Evidence: `GOLDTL 0x004dfa5f`, `GOLDTL 0x004dfafc`, `GOLDTL 0x004dfb4c` · Basis: read in the shipped program's code

### Remark clicks advance RNG

`sv_HandleCitizenComments` discards one shared-RNG draw before picking topic/text, which can draw again.

Machine: [What a clicked person says](machines/ui/ui-d2-person-speech-click.md) · Evidence: `GOLDTL 0x00531d20`, `GOLDTL 0x0042e410`, `sv_HandleCitizenComments:30`, `sv_HandleCitizenComments:57`, `sv_HandleCitizenComments:81`, `sv_HandleCitizenComments:256`, `gm_RandomMod:1` · Basis: byte-verified C source

### Deaths & accidents share filter

Employee death and accident notices both use message category `0x60A`.

Machine: [Message filter mask bits](machines/ui/ui-d2-message-filter-mask.md) · Evidence: `GOLDTL 0x004fe5f0`, `GOLDTL 0x00549580`, `gm_AgeAndUpdateEntity:251`, `he_HandleAccidentOutcome:51` · Basis: byte-verified C source

### Wealth checks first owner field

`gm_CalcPersonWealth` uses filter 3 (`+0x25`), crediting that owner even when current holder (`+0x27`) differs.

Machine: [Building filter search iterator](machines/game-core/gm-gebaeude-filter-search.md) · Evidence: `GOLDTL 0x0050dac0`, `GOLDTL 0x00503e80`, `gm_FindNextFilteredEntity:55`, `gm_CalcPersonWealth:16` · Basis: byte-verified C source

### Daily weather reseeds game RNG

Day-change message carries system timer; recipients reseed shared game RNG before rolling weather.

Machine: [Daily weather roll](machines/game-rules/weather-day.md) · Evidence: `GOLDTL 0x005401c6`, `GOLDTL 0x005401dc`, `GOLDTL 0x004c9596`, `GOLDTL 0x004c95b6`, `GOLDTL 0x004c95c1` · Basis: read in the shipped program's code

### Two AP items share label

Round report formats both +6 (`0x2C1`) and +1 (`0x15B`) AP bonuses with text `0x2052` but different arguments.

Machine: [Round loop of a session](machines/app/app-round-loop.md) · Evidence: `GOLDTL 0x0053fc80`, `main_RundenBeginn:60`, `main_RundenBeginn:67` · Basis: byte-verified C source

### First wage credits dynasty +0x4C

Hiring pays first wage and adds the same amount to dynasty `+0x4C`.

Machine: [Hire worker (kind 6) action](machines/actions/action-hire-worker-job.md) · Evidence: `GOLDTL 0x0055c740`, `he_RunArbeiterEinstellen:162`, `he_RunArbeiterEinstellen:174` · Basis: byte-verified C source

### Essence boost rechecks strength

Start consumes positive capacity and schedules the boost; run separately aborts if existing essence `<=0`.

Machine: [Action 0x97 alchemist essence boost](machines/actions/action-0x97-ahm-boost-essence.md) · Evidence: `GOLDTL 0x00576070`, `GOLDTL 0x00576180`, `he_StartAhmBoostEssence:7`, `he_RunAhmBoostEssence:13` · Basis: byte-verified C source

### Path generation wraps at 65,536

Forward and bidirectional pathfinding share a 16-bit generation counter, stamped on the starting node.

Machine: [Grid path search](machines/game-rules/grid-path-search.md) · Evidence: `GOLDTL 0x00421890`, `GOLDTL 0x004214c0`, `pf_DoFindPathForward:25`, `pf_DoFindPath:27` · Basis: byte-verified C source

### Foreign market drains command queue

Foreign stock update drains the entire command queue; active-town branch only waits for individual sale commands.

Machine: [Foreign town goods availability](machines/game-rules/market-foreign-slot.md) · Evidence: `GOLDTL 0x005019d3`, `GOLDTL 0x00501bba`, `GOLDTL 0x00501cfd`, `GOLDTL 0x00501d06` · Basis: read in the shipped program's code

### Pickpocket take & payout separate

Theft debits victims; return pays the action's owner a fresh independent roll per remaining thief.

Machine: [Taschendieb (pickpocket) round](machines/actions/he-run-taschendieb.md) · Evidence: `GOLDTL 0x00552a60`, `he_RunTaschendieb:129`, `he_RunTaschendieb:205`, `he_RunTaschendieb:237` · Basis: byte-verified C source

### Visitor camera needs pos & rot

In others' category 1/8 buildings, visitor cam uses the 6th pair only if both pos and rot have a component `>0.1` from zero, else the original camera.

Machine: [Gebaeude (building) visit](machines/game-rules/gebaeude-visit.md) · Evidence: `GOLDTL 0x005a76b0`, `GOLDTL 0x00451840`, `gm_RunGebaeudeVisit:91`, `vCmp:3` · Basis: byte-verified C source

### Tied church donors share lower rank

Rank after an indulgence purchase counts others with `>=` totals, while top-5 inserts with strict `>`, showing ties separately.

Machine: [Ablass (indulgence) dialog](machines/ui/ui-d2-ablass-dialog.md) · Evidence: `GOLDTL 0x0050e600`, `GOLDTL 0x0050e670`, `gm_GetKircheRank:13`, `gm_GetKircheTop5:12`, `lc_KircheAblass:98` · Basis: byte-verified C source

### Only master ad blocks master ad

Master ad checks only hiring actions at that building with job byte 0; worker vacancies don't block it.

Machine: [Meisterbrief request dialog](machines/ui/ui-d2-confirm-meisterbrief-dialog.md) · Evidence: `GOLDTL 0x005ceb20`, `d2_ConfirmMeisterbrief:39` · Basis: byte-verified C source

### Indulgence price/proceeds owner split

Fixes price and crime count from church owner at open, then re-reads current owner to pay proceeds.

Machine: [Ablass (indulgence) dialog](machines/ui/ui-d2-ablass-dialog.md) · Evidence: `GOLDTL 0x005ab3e0`, `lc_KircheAblass:23`, `lc_KircheAblass:67` · Basis: byte-verified C source

### Save load resets product locks

Loader zeroes `HP_PROD_SHARE` records before reading saved fields, resetting locks and share-adjustment cursor.

Machine: [Production settings dialog](machines/ui/ui-d2-prod-settings-dialog.md) · Evidence: `GOLDTL 0x005b1f10`, `GOLDTL 0x005b1ff0`, `ls_SaveProdSettings:15`, `ls_LoadProdSettings:14`, `HP_PROD_SHARE:2` · Basis: byte-verified C source

### Local char alloc reseeds RNG

Offline `cm_ExAllocCharacter` stamps system timer and reseeds game RNG (online uses packet value).

Machine: [Command ids 0x40 to 0x5f](machines/commands/cm-command-dispatch-40-5f.md) · Evidence: `GOLDTL 0x004cc590`, `cm_ExAllocCharacter:7`, `cm_ExAllocCharacter:18` · Basis: byte-verified C source

### Precipitation consumes game RNG

Each rain/snow particle makes 6 calls to shared C RNG for coords, size, and drift.

Machine: [Rain effect option list](machines/engine3d/d3-rain-effect-options.md) · Evidence: `GOLDTL 0x0041560f`, `GOLDTL 0x004156a0`, `GOLDTL 0x0042e41a`, `d3t_SetRain:45`, `gm_RandomMod:1` · Basis: read in the shipped program's code

### Script particles step per callback

`upd_particle` adds velocity directly per callback; elapsed time affects vertical velocity and size.

Machine: [Blood spray burst](machines/engine3d/d3-blood-spray-particles.md) · Evidence: `GOLDTL 0x0040fb80`, `GOLDTL 0x0040f9d0`, `ecmd_CreateParticle:12`, `upd_particle:10` · Basis: byte-verified C source

### Law book uses mismatched keys

List formats law name by record ID; details dialog computes template from row index + category base.

Machine: [Gesetzbuch (law book) dialog](machines/ui/ui-d2-gesetzbuch-dialog.md) · Evidence: `GOLDTL 0x004f5110`, `GOLDTL 0x005ce460`, `gm_FormatLawName:15`, `d2_RunGesetzbuchDialog:73` · Basis: byte-verified C source

### Office session reuses council callback

Both frame-loop sites in office session and council vote pass `d2_RunCouncilVoteDialog`.

Machine: [Council vote dialog](machines/ui/ui-d2-council-vote-dialog.md) · Evidence: `GOLDTL 0x004dc561`, `GOLDTL 0x004dc5c5`, `GOLDTL 0x004dc313` · Basis: read in the shipped program's code

### AI requires 4x cannon price

After the normal cost check, planner rejects cannon shots if 1/4 of actor cash cannot cover the cost.

Machine: [Cannon shot solution cache](machines/game-rules/cannon-shot-solution.md) · Evidence: `GOLDTL 0x004a6210`, `gm_ComputeCannonShot:79-86`, `gm_ComputeCannonShot:90` · Basis: byte-verified C source

### Upgrade sets pending bit twice

`he_StartAction0x1e` sets bit `0x40` locally before queuing a command to set it again.

Machine: [Building upgrade (Gebaeude = building), kind 0x1e](machines/actions/he-run-set-geb-upgrade.md) · Evidence: `GOLDTL 0x00563bb0`, `he_StartAction0x1e:26`, `he_StartAction0x1e:31` · Basis: byte-verified C source

### Wine cellar sends 0-credit transfers

Confirming always sends the hidden-money balance delta, including 0 when unchanged.

Machine: [Weinkeller (wine cellar) money dialog](machines/ui/ui-d2-weinkeller-dialog.md) · Evidence: `GOLDTL 0x005a3e10`, `d2_RunWeinkellerDialog:26`, `d2_RunWeinkellerDialog:34` · Basis: byte-verified C source

### Off-scene figure fade completes instantly

Leaving scene/sector before fade sets visibility immediately and removes fade (normal ramp = 50 ticks).

Machine: [Fade action (kind 56)](machines/characters/ch-fade-action.md) · Evidence: `GOLDTL 0x0040ba30`, `ch_Fade:9`, `ch_Fade:14`, `ch_Fade:50` · Basis: byte-verified C source

### Winter animal check draws RNG

Rolls against population limit before checking winter (detail 0 passes 0, skipping RNG).

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bbd70`, `GOLDTL 0x0042e410`, `anm_Update:11`, `anm_Update:17`, `gm_RandomMod:1` · Basis: byte-verified C source

### Ambient animal RNG tied to FPS

Each frame update with the ambient flag set visits 1 slot and may roll retirement of older animals, tying RNG consumption to frame count.

Machine: [Ambient animal slot](machines/game-rules/ambient-animal-slot.md) · Evidence: `GOLDTL 0x004bbd70`, `GOLDTL 0x005331cf`, `GOLDTL 0x005331dd`, `anm_Update:66-70`, `anm_Update:86` · Basis: read in the shipped program's code

### Cannon dialog writes local cache

`d2_UpdateKanoneDialog` writes settings locally to shared cache (`0x009a921c`), not via command.

Machine: [Kanone (cannon) aiming screen](machines/ui/ui-d2-kanone-ui.md) · Evidence: `GOLDTL 0x00588200`, `GOLDTL 0x009a921c`, `d2_UpdateKanoneDialog:81` · Basis: byte-verified C source

### Skipping birth skips RNG draws

Interrupting either wait before baby cries skips the cry loop and its RNG draws.

Machine: [Birth event and cutscene (Geburt)](machines/cutscenes/cut-birth-cutscene.md) · Evidence: `GOLDTL 0x004e2890`, `cut_MainGeburt:31`, `cut_MainGeburt:46` · Basis: byte-verified C source

### Cart dispatch cancels msgs early

`ob_StartTransport` sets matching msg actions due now / state `-1` locally before tutorial check or send, even if no order follows.

Machine: [Cart dispatch](machines/commands/cm-cart-transfer.md) · Evidence: `GOLDTL 0x005b9df0`, `ob_StartTransport:9`, `ob_StartTransport:13` · Basis: byte-verified C source

### Charter re-offered each round

After checking rank, wealth and charter-office availability, `gm_AdvanceTitle` sets charter flag and notifies without checking if already set.

Machine: [Title rank advance](machines/game-rules/title-rank-advance.md) · Evidence: `GOLDTL 0x004f6d60`, `gm_AdvanceTitle:32`, `gm_AdvanceTitle:41` · Basis: byte-verified C source

### Borrower notice needs player banker

When the borrower cannot cover interest, goods may be liquidated; the borrower is notified only if bank owner is a player.

Machine: [Kredit (loan) action](machines/actions/action-kredit.md) · Evidence: `GOLDTL 0x00564b90`, `he_RunKredit:39`, `he_RunKredit:44` · Basis: byte-verified C source

### Char alloc truncates item ID

Packet stores item ID in 1 byte, truncating IDs `>255`.

Machine: [Command ids 0x40 to 0x5f](machines/commands/cm-command-dispatch-40-5f.md) · Evidence: `GOLDTL 0x004c64b0`, `cm_SendAllocCharacter:7`, `cm_SendAllocCharacter:19` · Basis: byte-verified C source

### Cart departure rolls unused stop

Can calculate a random transporter stop position, then walks to earlier grid coords instead.

Machine: [Transport stepper, Stadt to Stadt (type 3)](machines/actions/he-transport-stadt-stadt.md) · Evidence: `GOLDTL 0x0055e0eb`, `GOLDTL 0x0055e101`, `GOLDTL 0x0055e141`, `he_TransportStadtStadt:68` · Basis: read in the shipped program's code

### Daylight lamps draw game RNG

Stage changes draw lamp offsets (`+0.3..0.9` / `-0.3..-0.9`) from game random float.

Machine: [Daily lamp fade stage](machines/engine3d/d3-daylight-lamp-stage.md) · Evidence: `GOLDTL 0x0052a910`, `GOLDTL 0x0052a960`, `d3_ToggleSceneObjFlag:6`, `sv_SetLightByTime:83` · Basis: byte-verified C source

### Mission continuation chosen locally

History dialog allocates continuation locally; system message carries only player ID + stop flag.

Machine: [History mission wrap up](machines/ui/ui-d2-finish-history-mission-dialog.md) · Evidence: `GOLDTL 0x004b6425`, `GOLDTL 0x004b643c`, `mis_MissionCompleteSingleplayer:48` · Basis: read in the shipped program's code

### Patrol state 0x400 truncates to 0

Command sends 1 byte -> receiver stores 0; patrol update recovers state from offender action serial.

Machine: [Streife (patrol) action, kind 0x43 (HE_STREIFE)](machines/actions/he-update-robbery-action.md) · Evidence: `GOLDTL 0x004c5620`, `GOLDTL 0x004c940b`, `GOLDTL 0x004c9414`, `GOLDTL 0x0054da10`, `he_DetectNearbyPatrolAction:59`, `he_RunStreife:50` · Basis: read in the shipped program's code

### Vote round restores cutscene seed

Saves cutscene RNG seed at entry and restores on exit, hiding round draws from next caller.

Machine: [Turn round of a cutscene](machines/cutscenes/cut-combat-turn-round.md) · Evidence: `GOLDTL 0x004e51da`, `GOLDTL 0x004e595e` · Basis: read in the shipped program's code

### Fine-grid height extrapolates

Adds 0.5 before truncating; cell may start past sample point, evaluating with negative fraction.

Machine: [Terrain, sky and light](machines/engine3d/map-engine3d-terrain.md) · Evidence: `GOLDTL 0x00441720`, `d3fl_Project:35`, `d3fl_Project:57` · Basis: byte-verified C source

### AI profession change grants +8 AP

`am_ExecChangeProfession` issues +8 AP (subject to 50 cap).

Machine: [Run: change profession](machines/ai/ai-run-change-profession.md) · Evidence: `GOLDTL 0x0049f230`, `GOLDTL 0x004cd620`, `am_ExecChangeProfession:6`, `cm_ExChangePlayerAp:9` · Basis: byte-verified C source

### Rich guild hall picks donation

Missing ware becomes subgoal only if `market_price >= hall_cash`; lower prices take the separate funding path.

Machine: [AI method 0x39 Upgrade Zunft (pick)](machines/ai/ai-start-upgrade-zunft.md) · Evidence: `GOLDTL 0x004a04b0`, `am_PssblUpgradeZunft:48`, `am_PssblUpgradeZunft:97`, `am_PssblUpgradeZunft:116` · Basis: byte-verified C source

### Buildings share scene slot by category

First building type per category sets cached scene name; later types reuse it.

Machine: [Character work animation scripts in buildings](machines/engine3d/d3-building-scene-scripts.md) · Evidence: `GOLDTL 0x005155e0`, `init_GetGebaeudeUniverse:6`, `init_GetGebaeudeUniverse:16` · Basis: byte-verified C source

### Cart transport ptr rebuilt on load

Saver writes raw ptr; load clears and reconstructs it from saved action + cart ID.

Machine: [ls_LoadGame read sequence](machines/loadsave/ls-load-savegame.md) · Evidence: `GOLDTL 0x0051ebc0`, `GOLDTL 0x00525779`, `GOLDTL 0x005258eb`, `GOLDTL 0x005258f7`, `ls_SaveObjects:40` · Basis: read in the shipped program's code

### Spy head set rerolls per lookup

`sim_GetCharacterInfo` draws 1 of 3 head sets from game RNG on each query.

Machine: [Custom portrait head set ring](machines/characters/gm-portrait-scratch-ring.md) · Evidence: `GOLDTL 0x004fdb0d`, `GOLDTL 0x004fdb18`, `sim_GetCharacterInfo:44` · Basis: read in the shipped program's code

### Script `&&`/`||` don't short-circuit

Always evaluates RHS and combines operands with bitwise `&`/`|`.

Machine: [Script expression evaluator](machines/events/script-expression-eval.md) · Evidence: `GOLDTL 0x00428800`, `evt_ParseExpression:164`, `evt_Open:41` · Basis: byte-verified C source

### New ruler wipes favour matrix

`amt_InitRulerEntity` refills all 768×768 favour cells with `-32..31` and clears change matrix.

Machine: [Historical rulers of slots 0x26 and 0x27](machines/offices/amt-historical-ruler-lifecycle.md) · Evidence: `GOLDTL 0x004adcd0`, `amt_InitRulerEntity:21` · Basis: byte-verified C source

### Night watch option affects RNG

Disabling announcements skips some lines' speech and their shared game-RNG draws.

Machine: [Night watchman announcements (action 0x73)](machines/actions/action-night-watchman-announcements.md) · Evidence: `GOLDTL 0x0056e980`, `he_RunNachtwaechter:24`, `he_RunNachtwaechter:79`, `he_RunNachtwaechter:131` · Basis: byte-verified C source

### Full event bar evicts oldest popup

Closes oldest popup started before now; if all started now, new message gets no popup.

Machine: [Action record lifecycle (he_State.he_ActionSlots)](machines/actions/action-record-lifecycle.md) · Evidence: `GOLDTL 0x005455b0`, `GOLDTL 0x00545670`, `d2_EvictOldestActionPopupSlot:13-23`, `he_OpenForm:22` · Basis: byte-verified C source

### Room bind clears item bits locally

`init_SetObjectVisible` clears 2 item flag bits directly without sending a command.

Machine: [Building furniture slot visibility](machines/engine3d/d3-building-slot-visibility.md) · Evidence: `GOLDTL 0x005156a0`, `init_SetObjectVisible:195` · Basis: byte-verified C source

### Stage-play dialog advances RNG

Draws random hour on open and, if no play is running, on timed refresh/re-selection without confirming.

Machine: [Theaterstueck (theatre performance) booking dialog, action 0xa0](machines/ui/ui-d2-show-blutrache-dialog.md) · Evidence: `GOLDTL 0x005e5ea0`, `d2_ShowBlutracheDialog:18`, `d2_ShowBlutracheDialog:66`, `d2_ShowBlutracheDialog:84` · Basis: byte-verified C source

### Graveyard chatter uses game RNG

Incidental chatter check and speaker picks draw from shared game RNG.

Machine: [Friedhof bystander chat cooldown](machines/ui/ui-friedhof-chat-cooldown.md) · Evidence: `GOLDTL 0x00590500`, `d3_TriggerFriedhofChatScript:22`, `d3_TriggerFriedhofChatScript:35` · Basis: byte-verified C source

### Deselect clears cart bits locally

`sv_DeselectAllObjects` clears mask 2 directly on carts in the relevant building.

Machine: [Scene click handling (sv_HandleObjects)](machines/app/app-sv-click-target.md) · Evidence: `GOLDTL 0x00530510`, `sv_DeselectAllObjects:9`, `sv_DeselectAllObjects:37` · Basis: byte-verified C source

### Dying worker loses workplace early

Clears workplace before death animation ends; person stays in table until removal command.

Machine: [Player character death animation, action 0x71](machines/actions/action-death-animation.md) · Evidence: `GOLDTL 0x0056e170`, `GOLDTL 0x0056e3c0`, `he_RunDiePlayer:31`, `he_RunDiePlayer:46`, `he_RunKillPlayer:68` · Basis: byte-verified C source

### Message filters shift local serials

Filtered messages drop before event creation, skipping serials locally (online takes command serial first).

Machine: [Message filter mask bits](machines/ui/ui-d2-message-filter-mask.md) · Evidence: `GOLDTL 0x004c9160`, `GOLDTL 0x0057de80`, `cm_ExCreateEvent:23`, `cm_ExCreateEvent:25` · Basis: byte-verified C source

### First item valuation differs

Returns full recipe value while caching truncated units in prototype for subsequent calls.

Machine: [Object base price cache](machines/game-rules/objekt-price-cache.md) · Evidence: `GOLDTL 0x0050b980`, `eval_ObjektPreis2Credits:16`, `eval_ObjektPreis2Credits:60` · Basis: byte-verified C source

### Cell menu creates temp figure

Opens local scene figure for figureless non-player prisoner and destroys it on close.

Machine: [Kerker cell menu loop](machines/ui/ui-d2-kerker-zelle-menu.md) · Evidence: `GOLDTL 0x005af140`, `d2_RunKerkerZelleMenu:18-20`, `d2_RunKerkerZelleMenu:61` · Basis: byte-verified C source

### Animated dice consume game RNG

Each face-icon refresh during roll draws from shared game RNG, at growing intervals.

Machine: [Tavern dice game display step](machines/ui/ui-d2-wirtshaus-dice-step.md) · Evidence: `GOLDTL 0x005a0a40`, `GOLDTL 0x005a0ad0`, `GOLDTL 0x005a0cd0`, `d2_ShowWirtshausDiceStep:29`, `d2_RenderDiceRollIcons:23-28` · Basis: byte-verified C source

### Cart dispatch aborts prior transport

`ob_AbortTransport` makes existing transport due now and queues state `-1`.

Machine: [Cart dispatch](machines/commands/cm-cart-transfer.md) · Evidence: `GOLDTL 0x005b9fb0`, `GOLDTL 0x004c5620`, `ob_AbortTransport:5` · Basis: byte-verified C source

### History flag doesn't stop rulers

Historical ruler retirement/appointment ignores the history-scroll setup flag.

Machine: [Historical rulers of slots 0x26 and 0x27](machines/offices/amt-historical-ruler-lifecycle.md) · Evidence: `GOLDTL 0x0053de0b`, `GOLDTL 0x004b20d0`, `GOLDTL 0x004acf60`, `GOLDTL 0x004ad1c0`, `amt_RetireExpiredRulers:22`, `amt_SpawnHistoricalOfficeHolders:16` · Basis: read in the shipped program's code

