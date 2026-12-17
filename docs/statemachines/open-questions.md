# Open questions

Generated. Do not edit.

Findings are places where the native code behaves differently from the
recovered C source. Notes list parts not verified instruction by
instruction, and edition differences.

## Findings

- [Angriff (attack on a building) action (kind 0x49)](machines/actions/action-angriff.md): Difference found: in state 2 the native code looks up the building at +0xac first (0x0056c1a3) and writes -1 when it is missing. he_RunAngriff.c:118 reads +0xb0 there. The machine follows the native code.
- [Child birth cycle (kind 0x5d)](machines/actions/action-child-birth.md): Difference found: the native code passes 0x1e as the minute argument of gm_AddTime for the staged packet (0x005514ab); he_RunChildBirth.c:77 has 0x16.
- [Kraeuter (herb gathering) action](machines/actions/action-kraeuter.md): The nearest site loop in the native code continues while gm_FindNextFilteredEntity returns an entity (0x005603e5); the C body tests a different variable at he_RunKraeuter.c:103.
- [Umland (countryside) patrol action (kind 101)](machines/actions/he-run-umland-patrol.md): The C body differs from native code in state 3: the C tests the command result inverted (he_RunUmlandPatrol.c:200). Native code at 0x00554656 goes to state 5 on a null result and to state 4 otherwise, which is what this machine shows.
- [AI Meister general trade (request type 0x116)](machines/ai/ai-meister-trade-allgemein.md): ai_MeisterTradeAllgemein.c clears the sent flag before the purchase list. Native code does not: the flag at [esp+0x24] is set by cart loads (0x48bfb3, 0x48c12c, 0x48c336) and by purchase lines (0x48c3de), so a cart with sale lines only is still sent.
- [AI Meister general trade (request type 0x116)](machines/ai/ai-meister-trade-allgemein.md): ai_MeisterTradeAllgemein.c:327 compares with a quarter of the storage slot capacity before the emergency sale. The native threshold is capacity * 3 / 4 (0x48b541).
- [AI Meister trade pass](machines/ai/ai-meister-trade.md): ai_MeisterTrade.c:942 clears the sent flag before the purchase list. Native code does not: [esp+0x24] is zeroed once per cart at 0x48a1f7 and set by every cart load (0x48aa0f, 0x48ac26, 0x48adb1, 0x48afc9) and every purchase line (0x48b05c). A cart with sale lines only therefore still gets its departure message (kind 0x0b) in the original.
- [AI method 0x11 Wohnsitz bauen](machines/ai/ai-method-wohnsitz-bauen.md): ai_StartWohnsitzBauen.c:104..111 computes the successor types differently from the GOLDTL code at 0x00497ec0, where the successors are 4 to 5, 5 to 6 and 6 to 7. The machine follows the native code.
- [AI method 0x2e Buergermeister (pick)](machines/ai/ai-start-buergermeister.md): The C body tests the growth condition the other way round (ai_StartBuergermeister.c:84, buf[3] <= limit). The native code at 0x0049d421..0x0049d43c takes the growth branch when the limit is below city_stats[3]. The machine follows the native code.
- [AI method 5 Bildung (Beruf) (pick)](machines/ai/ai-start-bildung-beruf.md): ai_StartBildungBeruf.c:195 tests the eligibility of the second talent where the native (0x00495fe0, selection after the pricing loop) tests the first. The machine follows the native: the second talent is used when the first is not eligible.
- [Lager Meister Fern-Einkauf (long distance purchase)](machines/ai/ai-meister-trade-fern-einkauf.md): ai_MeisterTradeFernEinkauf.c shows 'purchase line count at most 3' as a loop condition. Natively the loop head at 0x48c618 compares the count with 3 and a larger value runs into an int3 instruction at 0x48c61f, so it is an assertion, not an exit.
- [Meister trade pricing pass](machines/ai/ai-meister-trade-price-pass.md): In the overfull dump native code stores max(stock / 4, 5) at 0x489e54 before it compares the value with the stock. The clamp at 0x489e57 only changes the copy used for the debug line, so the stored sell quantity can exceed the stock. The C body of ai_MeisterTrade clamps the stored value.
- [Meister trade: unload one cart position](machines/ai/ai-meister-trade-cart-unload.md): ai_MeisterTrade.c leaves the unload step after the first store path (goto next_auto). Natively all three store paths fall through to the leftover check at 0x48a71b.
- [Meister trade: unload one cart position](machines/ai/ai-meister-trade-cart-unload.md): The third store loop of ai_MeisterTrade.c tests other conditions than the native code at 0x48a4ec to 0x48a529.
- [Raw material Meister production pass](machines/ai/ai-run-resource-master.md): ai_RunResourceMaster.c:300: after the owner's wish succeeds the C jumps to the fallback scan (goto after). Native code jumps to the ai_PlanGoodIngredients call at 0x0047fd52 and continues at 0x0047fd5b, past the fallback scan. This machine follows the native code.
- [Game session lifecycle (main_RunGameLoop)](machines/app/app-game-session.md): Native differs from the C source at the session end: the two termination message boxes ("A player has left the game" and "A network error has occured") are shown when mode bit 0x04 is set (test at 0x5446e9), not when it is clear.
- [Left button click, double click and drag detector](machines/app/app-io-mouse-left-click.md): The C source clears the press time (0x6b5c98) unconditionally after the left button block. The native code has no such store, so the press timer survives between calls as modelled here.
- [Round loop of a session](machines/app/app-round-loop.md): The C source has the round end condition inverted. Native code at 0x5444e9 skips the round end when main_ExitGameLoopFlag is set and runs it when the flag is clear.
- [Round loop of a session](machines/app/app-round-loop.md): Native code calls sv_WaitForNetworkSync(0x24087) before gm_RunRoundUpdate when mode bit 0x04 is set (0x5446b1). The C source tests the opposite.
- [Context character update (Gold combat scene)](machines/characters/ch-context-characters-update.md): src/Develop/DieGildeAddOn/game/ch_UpdateContextCharacters.c:77 skips a table entry when its pointer equals the local `found`, which is uninitialized on the first pass and holds the previous character's nearby flag afterwards, while native GOLD 0x004cf0cb compares the pointer with zero (ebx cleared at 0x004cf0c9).
- [Turn 90 start (direction choice)](machines/characters/ch-turn90-start.md): src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c:28 and :32 attach dreh_90_links for angles below -0.2 and dreh_90_rechts for angles of 0.2 and above, while native GOLDTL 0x004092d0 pushes dreh_90_links at 0x00409311 for angles of 0.2 and above and dreh_90_rechts at 0x00409308 for angles below -0.2.
- [Walk on path action, variant 58](machines/characters/ch-walk-on-path-58.md): src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c:93 to :95 read through the null waypoint pointer when m_alloc returns 0, while native GOLDTL executes an int3 at 0x0040ab39 after the test at 0x0040ab35 and then continues at 0x0040ab3a.
- [Auction of a lease (Auktion)](machines/cutscenes/cut-auction.md): cut_RunAuction.c:276 and :279 delay the voice by 500, native 0x004e3a4d by 250.
- [Auction of a lease (Auktion)](machines/cutscenes/cut-auction.md): cut_RunAuction.c:312 writes the end-of-auction flag into building field 0x69, native 0x004e3bc9 writes the winning bid.
- [Auction of a lease (Auktion)](machines/cutscenes/cut-auction.md): cut_RunAuction.c:302 announces the stored bid of the winner, native 0x004e3b4e the running price, which is normally the same.
- [Court trial (Prozess)](machines/cutscenes/cut-prozess-trial.md): cut_RunProzess.c:338 reads the plea from the answer slot of the accuser, native 0x004dd7f5 from the slot of the defendant.
- [Court trial (Prozess)](machines/cutscenes/cut-prozess-trial.md): cut_RunProzess.c:538 reads the decision to go easy from the slot of the judge, native 0x004de2b5 from the slot of the torturer.
- [Court trial (Prozess)](machines/cutscenes/cut-prozess-trial.md): cut_RunProzess.c:418 passes the text 1 to the script prozess-folter-3.esc, native 0x004ddb0e passes an empty text.
- [Duel (Duell)](machines/cutscenes/cut-duel.md): cut_MainDuell.c:382 finds the local player with slot * 15, native 0x004e1169 to 0x004e1172 uses slot * 135 words, the size of an entity record. In the C only player 0 can trigger the loss of office.
- [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md): cut_UpdateCombatTeamAI.c:107 sends healthy fighters to the exit and wounded ones into the attack, while native 0x004d8122 to 0x004d81d2 does the opposite.
- [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md): cut_UpdateCombatTeamAI.c:131 stores the attack target in word 5 of the order, native 0x004d8162 stores it in word 4 (slot +0x10), where the battle code reads it.
- [Torture during a trial (Folter)](machines/cutscenes/cut-prozess-torture.md): cut_RunProzess.c:538 reads the decision to go easy from the slot of the judge, native 0x004de2b5 from the slot of the torturer.
- [Turn round of a cutscene](machines/cutscenes/cut-combat-turn-round.md): cut_RunTurnRound.c:235 advances the pointer to the done flag by one int per participant, while the native loop around 0x004e585b advances it by a whole 0x35c byte answer slot, so the C tests the wrong field from the second participant on.
- [Camera edge scrolling and scroll cursor](machines/engine3d/d3-camera-edge-pan.md): Read from GOLDTL 0x0052b720 (SIZE_MISMATCH in all three editions). C and native disagree on damping: the native left and right branches jump to 0x0052bcb6 and damp only the forward speed, up and down jump to 0x0052bc48 and damp only the sideways speed. d3_PanCameraFromInput.c:160 and :170 send left and right to the sideways damping instead. The native reading is used.
- [Display mode filter per adapter](machines/engine3d/d3-display-adapter-enumeration.md): The 0x50 branch differs from the C text. C lines 121 to 131 remove the mode when the format check fails or the match check succeeds, and keep it otherwise. The native code keeps the mode when the format check succeeds (jge at 0x0041a717 to 0x0041a741), and otherwise removes it when the match check succeeds and keeps it when the match check fails. The last two outcomes look inverted against the intent, so this reading should be checked again before it is relied on.
- [Object path animation playback](machines/engine3d/d3-path-anim-playback.md): C and native disagree at the last test of the loop: the native code returns when the clock is below record[next].duration (0x0043373b jl) and otherwise loops again only in reverse play. The C text at d3_UpdateSceneObjectAnimCallback.c:838 returns on the opposite comparison. The native reading is used.
- [Scene update cycle (d3_UpdateScene)](machines/engine3d/d3-scene-update-cycle.md): Read from GoldTL 0x0043b170 because the C body is NEAR_MATCHING. The native flow matches the C text. The C header comment that re-entrant calls still run the trailing mode hook is wrong: the native code returns before d3_IncrementScenePass when the lock is nonzero.
- [Script keyword dispatch](machines/events/script-keyword-dispatch.md): evt_AllocScriptEngineBuffers.c:406-408 sets la to 0 before it stores the middle four bytes of #normalstep, so the C body writes zeros there and the keyword would be cut to #nor. Native 0x00429c3b and 0x00429c58 load the bytes from 0x006796f8 and store them unchanged.
- [Script keyword dispatch](machines/events/script-keyword-dispatch.md): evt_AllocScriptEngineBuffers.c:419-425 stores la (bytes 4 to 7 of #multistep) into evt_GlobalVariables, evt_GlobalVariableCount and the global variable capacity. Native clears eax at 0x00429c7f and stores 0 in all three (0x00429c99, 0x00429cb7, 0x00429cbc).
- [Tactical combat unit task](machines/game-rules/combat-unit-task.md): gm_UpdateTaskProgress.c line 368: after the walk order of a melee approach (gear field +0x58 == 0) C falls through to the ranged test "f_58 == 1 || f_0 == 0x176", while native jumps from 0x004d948d to 0x004d9588 past that block; the results differ only if gear type 0x176 has class 0.
- [Yearly town price update](machines/game-rules/town-season-price-update.md): gm_UpdateCityMarketAndPrices.c lines 62 to 65 and 112 to 115 (Gold, STUB): C reads previousYear without ever assigning it, while native loads the year of the point before the current one (0x004ff659 for the first curve, 0x004ff78a for the second), as the GoldTL twin does.
- [Gebaeude options panel](machines/ui/ui-d2-gebaeude-optionen-dialog.md): Difference to the C body: the C tests gm_ClientModeFlags >= 0, the native code tests the sign of its low byte (0x005c4566, 0x005c456e).
- [Graphics options screen](machines/ui/ui-d2-graphics-options.md): The C body in the repository has no handler for the third button; the native GOLDTL code at 0x005e3011 to 0x005e303e does. GOLD (0x005d6120, 1454 bytes, status RELOC) creates only two buttons according to the C body.
- [Law target select dialog](machines/ui/ui-d2-law-target-select-dialog.md): GOLDTL is NEAR_MATCHING. The C body tests d2_DialogButtonAction == -1 before the row search (line 270). The native code at 0x005d039a skips the search when d2_DialogButtonAction is -1, so a row is picked only on a real button action. The machine follows the native code.
- [Network lobby setup screen](machines/ui/ui-d2-net-lobby-setup.md): The C body jumps past the scene refresh after the leave button (goto last). The native code at 0x00592c5d jumps to 0x00592ef9 and still runs the scene-changed check in that frame.
- [New game: player data wizard](machines/ui/ui-d2-choose-player-dialog.md): Difference to the C body: at step 5 the native code stores 1 to the result unconditionally (0x0053db08). The byte at 0x6a3440 is compared with 0xff but the loaded a1 value is not used, so the C lines 316 to 325 do not describe the result.
- [Personalbuch dialog](machines/ui/ui-d2-personalbuch-dialog.md): The C body reuses one variable for the bonus button and the fire button and another for the radio group and the fire button. Native keeps three separate stack slots: bonus button at esp+0x48, fire button at esp+0x38, radio group at esp+0x34. The machine follows native.
- [Produktion panel elements](machines/ui/ui-d2-produktion-panel.md): d2_UpdateProduktionPanels.c:217-229: the teardown loop of the C body never advances its entry pointer; the native loop adds 0x58 per entry at 0x00595315 and stops at 0x779710 (16 entries from 0x779160).
- [Rohstoffsuchen dialog](machines/ui/ui-d2-rohstoffsuchen-dialog.md): Native differences from the C body: the first he_StartHandlungSearch call passes 2 as its first argument (the C passes the button count), and the third good for a building that is not category 0x1f is the constant 0x227.
- [Soeldnerbuch dialog](machines/ui/ui-d2-soeldnerbuch-dialog.md): Native differs from the C body in the bonus path: when gm_CheckEntityStock fails, the jump at 0x005b7d6a goes to 0x005b7e3d and skips the final cm_RequestMoveCredits too. The C body runs that final call in both cases.
- [Unterschlagung (embezzlement) dialog](machines/ui/ui-d2-unterschlagung-dialog.md): Native check for request kind 4 is a null test of field +0x21c (0x005d6ca1); the C body in the repository compares with 2 there, so the C is wrong at that point.

## Notes and unverified parts

### [Abbau (mining) action](machines/actions/action-abbau.md)

- The file header comment in he_RunAbbau.c describes a ball flight machine and does not match this body. The model follows the code.
- State -1 is handled like -2 (he_RunAbbau.c:197) but has no reachable writer for this kind: he_RunAbbau.c:181 cannot run, and he_AssignActionSlot writes -1 only for kinds 20, 21 and 140. It is left out of the state list.
- Kind 3 is not in the kind list of he_CancelInvalidBuildingAction, so the cancel event fires only when the owner slot no longer matches or has type 0xf, not on health <= 0.
- GOLD (0x00568e80) and GOLDDETL (0x005571f0) build from the same file.

### [Action 0x0c (HE_OBJEKT_BAUEN) object creation](machines/actions/action-0x0c-objekt-bauen.md)

- he_RunAction0x0c never increments +0xc4. No writer was found by grep in the game sources, so what makes progress_done true is unverified; it may arrive through the 0xa0 byte payload of cm_ExSetHE.
- State -1 is freed like -2 (line 65) but no writer of -1 for this kind was found; it is left out of the state list.
- In state 2 the loop at lines 54-62 calls he_FreeAction and then still evaluates gm_CompareGameTime on the cleared record before leaving.

### [Action 0x17 (HE_GEHEIM_TREFFEN) dispatch step](machines/actions/action-0x17-geheim-treffen.md)

- The writers of states 3 and 9 were not found among the files of this assignment. Values 1, 2 and 4 to 8 probably exist in the dialog or script that drives the meeting; the handler ignores every value except 3 and 9, including -1 and -2, so a record cancelled by he_CancelInvalidBuildingAction is not freed here.

### [Action 0x27 (HE_GELDBOTE) money messenger](machines/actions/action-0x27-geldbote.md)

- State -1 is handled like -2 (line 56) but no writer of -1 for this kind was found.

### [Action 0x2c (HE_PROZESS) court trial filing](machines/actions/action-0x2c-prozess.md)

- Lines 77 and 124 test b->entity_state == 6 || a->entity_state == 7 (accuser and accused mixed). This is the matched code, not a transcription error.
- The staged packet layout at he_RunAction0x2c.c:134-151 was not traced to its consumer; the value 0xa2 at +0x26 matches the kind registered by he_RegisterAction0xa2Handler (he_InitSpecialOffices, he_RunSpecialOffices).

### [Action 0x35 (HE_PAMPHLET) smear campaign](machines/actions/action-0x35-pamphlet.md)

- The first dispatch comes 1 minute after creation. After each batch he_RunAction53.c:85-88 sets due_time = now + 1 hour while the end time has not passed, so about 25 * 16 = 400 of the 768 slots are reached before the 24 hours end. This reading is from the matched C (RELOC) and was not cross-checked in the binary.
- On a replica the create handler initialises nothing; the state stays 0 from he_CreateEventFromRequest and the handler returns at line 45 until cm_ExSetHE delivers -1.

### [Action 0x42 (HE_RANDOM_EVENT) delayed entity message](machines/actions/action-0x42-random-event.md)

- State -1 also dispatches the message (only -2 is tested).

### [Action 0x52 (HE_EVT_KOMMENTARE) 24 hour marker](machines/actions/action-0x52-evt-kommentare.md)

- A record in any state other than 0 or -2 (for example -1) is never freed by this handler; no writer of such a state was found.

### [Action 0x5a (HE_ESKORTE_VERHINDERN) 96 hour marker](machines/actions/action-0x5a-eskorte-verhindern.md)

- States below -2 and above 0 are ignored by the handler (lines 17-19).

### [Action 0x79: periodic player ranking broadcast](machines/actions/action-0x79-leaderboard.md)

- The handler has no case for -1 or -2 and never calls he_FreeAction, so this record lives until the action table is reset. The framework can still write -2, after which every call does nothing.
- Who receives nt_SendBroadcast packets (record type 1, subtypes 3 and 2) was not traced. The header comment in the C file calls it a trade or shop inventory page; the callees and the two German labels point to a player ranking.
- The kind 0x79 handler pair is registered in he_RegisterEventHandlers.c (121, he_InitAction0x79Report, he_BroadcastLeaderboard).

### [Action 0x7f: offer of money at the cost of health](machines/actions/action-0x7f-offer.md)

- Only lines 60-61 of he_RunMeisterpruefungNoticePrompt.c (the write of +0xb0) were read for this machine.
- The game meaning of kind 0x7f is not named in the code. The 0x7e handlers carry Meisterpruefung (master craftsman exam) names, but kinds 0x24 to 0x26 run that exam; the texts here are 0x10ba and 0x10bb.

### [Action 0x82 (timed skill modifier expiry)](machines/actions/action-0x82-skill-modifier.md)

- The name 'SkillModifier' comes from the function names. Which code reads the live record to apply a modifier was not traced in this slice part.
- Any state value other than -1 and -2 takes the expiry path, not only 0.
- Kind 0x82 is not in the dead-owner list of he_CancelInvalidBuildingAction, so -2 is only written when the owner slot no longer matches or has entity type 0xf.

### [Action 0x90 building aura pulses](machines/actions/action-0x90-building-aura.md)

- he_RunAction0x90.c:19-27 has no return after he_FreeAction: the handler goes on to read flags and, on the driving peer, writes due_time into the cleared record and may call cm_SendSetHE(-1) for a record whose kind is now 0. The model stops at freed.

### [Action 0x90: create decision](machines/actions/he-start-action0x90.md)

- Create handler registered for action kind 0x90; the per-step handler is he_RunAction0x90, which owns the states after this decision.
- Kind 0x91 is registered with he_StartNecromancerFog and he_UpdateNecromancerFog, which suggests 0x90 is the necromancer fog cast; the name is not confirmed in this file.

### [Action 0x93 cemetery worker script cycle](machines/actions/action-0x93-friedhof-worker-cycle.md)

- he_RunAction0x93 is NEAR_MATCHING in GOLDTL and GOLDDETL. The jump table at 0x0057b758 (state + 2, six entries: -2 and -1 to 0x57b742, 0 to 0x57b3b7, 1 to 0x57b573, 2 to 0x57b6ac, 3 to 0x57b6f7), every write to +0x70 (0x57b69e inc, 0x57b6e9 inc, 0x57b730 zero), the gm_AddTime arguments and the call order of both loops were checked against the disassembly and agree with the C body.
- Not verified instruction by instruction: the floating point comparisons inside the phase 0 and phase 1 loops (thresholds 0.75, 0.5, 0.0025). They are taken from the C body.
- In phase 0 a building with slot_index 0xffff jumps to 0x57b566 and leaves the search loop without calling gm_FindNextFilteredEntity (the C body at he_RunAction0x93.c:65-101 only advances inside the if). The state still advances.
- The record is created with owner -1 in normal use, so the cancel event is not expected in play; state -1 takes the same free path as -2 (jump table entry 1) but has no writer in this function and is left out of the state list.

### [Action 0x95 alchemist recipe research](machines/actions/action-0x95-ahm-unlock-recipe.md)

- These handlers have no replica check and no cm_SendSetHE: every peer steps its own copy from local time. The -2 state is consumed in the same call that writes it (the write and the free are in one handler pass); the model shows it as a state so the cancel path is visible.
- State 1 is checked before the lab busy test (lines 36 and 47), so a finished research completes even while the lab is in use. Refine (0x96) orders the two tests the other way.
- State -1 also frees the record (line 33).

### [Action 0x96 alchemist recipe refinement](machines/actions/action-0x96-ahm-refine-recipe.md)

- These handlers have no replica check and no cm_SendSetHE: every peer steps its own copy from local time. The -2 state is consumed in the same call that writes it (the write and the free are in one handler pass); the model shows it as a state so the cancel path is visible.
- Unlike 0x95 and 0x97 this handler tests only -2 at line 37, so a record in state -1 is not freed: inside opening hours it falls through lines 45 and 60 and returns without rescheduling.

### [Action 0x97 alchemist essence boost](machines/actions/action-0x97-ahm-boost-essence.md)

- These handlers have no replica check and no cm_SendSetHE: every peer steps its own copy from local time. The -2 state is consumed in the same call that writes it (the write and the free are in one handler pass); the model shows it as a state so the cancel path is visible.
- State -1 also frees the record (line 37).

### [Action 0x98 alchemist daily lab roll](machines/actions/action-0x98-ahm-daily-lab.md)

- Who sets +0xac to nonzero was not traced. he_GetActionProgress is in the parent agent's file list.

### [Action 0x9a: create decision](machines/actions/he-start-action0x9a.md)

- Create handler registered for action kind 0x9a; the per-step handler is he_FreeActionEvent154Thunk, which owns the states after this decision.
- The cancel at line 23 is unconditional. With the per-step handler being a free thunk the action seems to exist only as a one day marker that he_HasNoActiveAction0x9a can find; how the two queued requests are ordered against the due time is decided outside this file.
- Not present in the GOLD function table.

### [Action 0x9b: skills halved for 48 hours](machines/actions/action-0x9b-delayed-notice.md)

- he_RunAction0x9b.c:28 dereferences p1 when only p2 was found. The handler has no replica check, so every peer posts the messages.
- he_TryTriggerAction0x9b compares skill 2 and skill 3 of the building owner with half of those of the victim plus a random part. On failure nothing is created and texts 0x4032 and 0x4034 are posted; on success texts 0x4031 and 0x4033.

### [Action 0x9d Zigeuner service](machines/actions/action-0x9d-zigeuner-visit.md)

- he_DispatchZigeunerEvent and he_ChargeOrCurseZigeuner are handled by the parent agent's files; their internals are not part of this machine.

### [Action 0x9f Zigeuner 24 hour marker](machines/actions/action-0x9f-zigeuner-cooldown.md)

- State -2 is freed the same way (he_RunAction0x9f.c:10). Any other state would leave the record in place; no writer of another state was found.

### [Action info marker over a building (event_gfx_slot)](machines/actions/action-event-gfx-marker.md)

- he_RunBardeEvent is cited as one example of a handler that releases the marker; other handlers do the same with d3_FreeEventGfxSlot.
- The 'stale' state follows from the code: d3_FreeEventGfxSlot does not touch the record and he_CreateEventGfxInfo returns when event_gfx_slot is nonzero. Whether any handler relies on this was not checked.
- Marker entry layout (16 bytes): +0 record serial, +4 record pointer, +8 parent object, +0xc icon object.

### [Action record lifecycle (he_ActionSlots)](machines/actions/action-record-lifecycle.md)

- Handlers are registered per kind by he_RegisterHandler(kind, create, run) from he_InitEventSystem and the he_Register*Handlers functions; kinds run from 0 to 0xa6.
- Most run handlers start with the same three checks, modelled in the child machines: free the record when action_state is -1 or -2; return while cm_GetCommandStatus(pending_command_id) is 0 (the last SetHE has not come back yet); skip the deciding work when record flag 4 is set. cm_ExCreateEvent turns request flag 2 into flag 4 when the command did not originate locally (cm_ExCreateEvent.c:37), so flag 2 marks the driving peer and flag 4 a follower copy.
- cm_SendSetHE(mode, record) only queues packet 0x1d; the state changes when cm_ExSetHE runs. Some handlers also write action_state directly.
- he_RunDueActions also calls he_CreateEventGfxInfo for every live timed record before the due test; see action-event-gfx-marker.
- The state 'scheduled' links to action-queued-dispatch, the pass for records in the active list. The timed pass and the round pass have the same shape and are covered by the transitions here.
- he_FreeAction returns early without zeroing the record when flag 8 is set but the record is not found in he_ActiveActions (he_FreeAction.c:47). Not modelled.
- he_AssignActionSlot has status SIZE_MISMATCH. The two transitions taken from it were read from GOLDTL native code at 0x00529160; see action-slot-assignment.
- he_FreeActionsByKind is named after its use; its body only calls he_CancelInvalidBuildingAction on each record that he_StartHandlungSearch(1, 2, id) returns, it frees nothing itself.

### [Action request handlers: query and execute modes](machines/actions/action-request-mode-dispatch.md)

- No state persists between calls. The machine shows the routing of one call; every event may fire from any state.
- Preconditions. Medicus (doctor), he_HandleMedicusRequest.c:15-17: entity flag 0x40 at +0x1c8 clear, and the int at +0x24 below -20 or any bit above the low four set at +0x2c. Beweise sichten (review evidence), he_HandleBeweiseSichtenRequest.c:18-27: entity class byte +0x166 is not 0xd and no kind 0x2c action record has +0xac equal to this entity id. Erpressung (blackmail), he_HandleErpressungRequest.c:14: entity flag 0x100 at +0x1c8 clear. Divorce, he_HandleDivorceRequest.c:20-42: entity[0xd] >= 5, spouse id at +0x5c is not -1, the spouse record exists and its byte +8 is not 0, and a scan of the entity table ends before slot 0x300. Expel workers, he_HandleExpelWorkersRequest.c:14: entity class byte +0x166 is 1 to 0x1b.
- he_HandleExpelWorkersRequest opens its dialog only when entity[2] == 6; for other entities mode 3 returns 2 without a dialog.
- The loop condition in he_HandleDivorceRequest.c:23-28 is true for every used slot (class != 0x12 || class <= 0x15), so the scan stops at the first used slot. It is quoted as written.
- No caller of these handlers was found in the C source under src/Develop; they are presumably reached through a data table. The meaning of return value 2 as 'available' is inferred from the tooltip path.

### [Actions (Handlungen) overview](machines/actions/actions-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Active action list dispatch (he_RunQueuedActions)](machines/actions/action-queued-dispatch.md)

- he_ActiveActions is filled by he_CreateEventFromRequest (he_CreateEventFromRequest.c:97) and cleared by he_FreeAction (he_FreeAction.c:54); both belong to other machines of this slice.
- The file carries only the GOLDDETL address annotation; functions.tsv lists GOLD 0x0053f050, GOLDDETL 0x0052d410 and GOLDTL 0x00546d90, all 71 bytes, status RELOC.

### [Alchemist laboratory event picker](machines/actions/he-trigger-ahm-lab-event.md)

- The guards fold the retry loop at lines 69 to 75: from roll 1 the order is 1, 2, 3; from 2 it is 2, 3; from 3 it is 3; from 4 it is 4, 1, 2, 3.
- Outcome 1 picks its object starting at a random index of three; outcome 4 picks its recipe slot starting at a random index of six.
- The caller he_RunAhmAction0x98 belongs to another part of this slice; this machine is not linked from it.

### [Angriff (attack on a building) action (kind 0x49)](machines/actions/action-angriff.md)

- he_RunAngriff is SIZE_MISMATCH in all three clients. The machine was read from GoldTL 0x0056bfd0: the jump table at 0x0056c8c4 (index = action_state + 2, 8 entries), every write to +0x70 and every call were compared with he_RunAngriff.c.
- The fight result itself (who wins the cutscene, loot after a fight) is not decided in this function. After the cutscene the handler only sends the attackers home.
- Float constants of the roll (100, 125, 0.01) are taken from the C source; the native constants at 0x00662cf8 and 0x00665e88 were not decoded.
- GOLD 0x00563c60 and GoldDETL 0x00551fd0 were not disassembled. The C file differs between editions only in data addresses.
- he_AssignActionSlot.c:161 (C body, function is SIZE_MISMATCH and was not checked natively by this machine) calls he_FreeAction directly on a kind 73 (0x49) record when one of its actors gets another assignment. That path skips the cleanup of state 5.
- All state changes are direct writes; no cm_SendSetHE and no replica check.

### [Anschwaerzen (denigration) verdict, kind 47](machines/actions/he-run-skill-duel-event.md)

- When the decider stops being a human player while the popup of state 1 is open, the forced jump to state 2 at line 48 does not close the popup; he_FreeAction runs with the slot still set.
- The abort path frees the record first and reads the slot pointer at +0x74 afterwards (lines 40 to 42).

### [Assassin action (kind 0x99)](machines/actions/action-assassin.md)

- No code path writes state 2.
- Every state change goes through cm_SendSetHE, so the new state is visible only after the command round-trip. In states 0 (to 1) and the mode branches the command id is not always stored in pending_command_id.
- Mode 3 in state 3 sends cm_SendSetHE(6) and then cm_SendSetHE(4) in the same call (he_RunAssassinAction.c:164 and 171). The machine follows the later packet. In practice mode 3 leaves state 0 directly for state 6 and does not pass state 3.
- On a replica the handler returns before the switch; the state follows the driving peer's packets.
- GoldDETL uses a different address for the movement label string (ADDR_6A7E3C), no logic difference.

### [Assassin spy hunt check](machines/actions/he-run-spy-killer-check.md)

- The caller treats 0 as keep hunting (state 7 again) and both 1 and -1 as go to assassin state 6.
- The caller passes f_c4 of the assassin action as the house filter of he_StartHandlungSearch and this function increments the same field as its attempt counter (he_RunAssassinAction.c:271, he_RunSpyKillerCheck.c:47).
- After a catch the caller leaves state 7, so the final state stands for the end of the hunt, not for a stored value.

### [Assassin: create decision (kind 0x99)](machines/actions/he-start-assassin-action.md)

- Create handler registered for action kind 0x99; the per-step handler is he_RunAssassinAction, which owns the states after this decision.

### [Barde (bard) event (kind 0x6b)](machines/actions/action-barde-event.md)

- On a replica (flags & 4) states 0 and 1 do nothing; the state advances when the cm_ExSetHE packet of the driving peer arrives (command.c:5568). The simulator shows that as no change.
- State 3 is entered by a direct write (he_RunBardeEvent.c:116), not by cm_SendSetHE, so each peer reaches it from its own clock.
- GOLD.he_RunBardeEvent.c (GOLD 0x0054dcd0) differs from the GoldTL file only in includes and one extern; the body is the same.
- The first field of the 14-byte time (+0x52) is treated as a day count and +0x56 as the hour because of the values written (10, 6, 0x14). The field names are not in the headers.

### [Befoerdern (promote worker) action (kind 0x32)](machines/actions/action-befoerdern.md)

- State 3 reads character_instance+0x28 before the null check at he_RunBefoerdern.c:96. A missing character in state 3 is not handled separately by the code.
- States 0 to 1 and 2 to 3 are local writes; only state 2 is sent with cm_SendSetHE.
- Any other state value returns without freeing (default case, he_RunBefoerdern.c:152).

### [Beleidigung (insult) and duel, kind 0x47 (HE_BELEIDIGUNG)](machines/actions/action-duell-cutscene.md)

- he_RunDuellCutscene is NEAR_MATCHING in GOLDTL and GOLDDETL. Its 820 native bytes at GOLDTL 0x0054fd60 were read in full: command gate at 0x0054fd86, jump table at 0x00550080 (-2 and -1 to 0x0054ffbf, 0 to return, 1 to 0x0054ff09, 2 to 0x0054fdac). The control flow and every cm_SendSetHE mode agree with the C body.
- Create handler guard, confirmed in native code at 0x0054f99b: the bit 0x400 test runs only when challenger or target is NULL, and it then dereferences that pointer. When both are found the test is skipped, so a pair that is already marked is not rejected here. Modelled as written (inputs lookup_failed and already_duelling).
- The cutscene itself (packet id 0xa2, presumably cut_MainDuell) is outside this machine.
- he_AcceptDuell and he_DeclineDuell do not check the current state of this record; the model fires them from state 1 because the prompt action exists only on that path.
- Create handler registered for action kind 0x47; the per-step handler is he_RunDuellCutscene, which owns the states after this decision.
- Lines 49 to 57: the code tests the 0x400 bit only when one of the two lookups returned 0, so it reads through a null record in that case and never rejects a busy pair whose lookups both succeeded. The model follows the code as written; the simulator falls through to the later branches when lookup_failed is set without busy_0x400, where the native code would fault.
- The meaning of flags & 2 is not established in this file.

### [Berufsausbildung (vocational training), kind 0x5e (HE_BERUFSAUSBILDUNG)](machines/actions/action-level-training.md)

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- The function writes -1 itself through cm_SendSetHE; -2 is only written from outside (cancel event).
- ai_ScheduleLevelTraining.c creates these actions; it was not read for this machine.
- GOLD 0x00549680 and GOLDDETL 0x00537a90 have the same size (697 bytes), status RELOC.

### [Beteiligung (share in a venture): offer, kind 0x55 (HE_EVT_BETEILIGUNG_MSG)](machines/actions/action-meisterpruefung-exam.md)

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source). GOLD 0x005489a0 is 534 bytes, GOLDTL and GOLDDETL 537.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.

### [Beteiligung (share in a venture): payout, kind 0x56 (HE_EVT_BETEILIGUNG)](machines/actions/action-gamble-bet.md)

- GOLDTL 0x00550be0 and GOLDDETL 0x00537010 are RELOC. There is no GOLD row in functions.tsv.
- A state of -1 is not handled: the handler returns and the record stays allocated.
- he_InitAction0x56 sets +0x52 to now + 24 hours (he_InitAction0x56.c:10). The handler does not rearm +0x52 while counting down, so the remaining calls follow on the next passes.

### [Betriebspruefung (business inspection) action (kind 0x64)](machines/actions/action-betriebs-pruefung.md)

- All state changes are direct writes; the handler never calls cm_SendSetHE and has no replica check.
- The create handler sets bit 0x800 at building+0x5a. The run handler never clears it; where it is cleared is outside these files.
- State -1 is not freed by this handler (he_RunBetriebsPruefung.c:64 tests only -2).

### [Build storage slots in a building (kind 0x12)](machines/actions/action-building-expansion.md)

- The initial counter values come from the request payload; the simulator defaults (2 and 1) are examples.
- The handler compares the due time itself in state 1 (he_RunBuildingExpansion.c:49) in addition to the framework check.
- No cm_SendSetHE and no replica check: every peer steps the record on its own.

### [Building room upgrade (Gebaeude = building), kind 0x1f](machines/actions/he-run-sell-gebaeude-objekt.md)

- GOLD 0x0055bd20 has status SIZE_MISMATCH (688 bytes against 592 in GoldTL). The GOLD body was not examined; the machine describes GoldTL and GoldDETL (RELOC).
- In state 1 the gm_CheckEntityType branch runs whenever the building exists, also when no object of the type is left.

### [Building upgrade (Gebaeude = building), kind 0x1e](machines/actions/he-run-set-geb-upgrade.md)

- States below -2 and above 0 return without doing anything (lines 27 to 33).
- owner_state is shown for documentation; it only selects which messages are posted.

### [Character death (kind 0x72)](machines/actions/action-character-death.md)

- State changes are direct writes; the handler never calls cm_SendSetHE.
- State -2 is freed only after the entity lookup and the +0x20c check (he_RunCharacterDeath.c:52 to 60), so a busy entity delays it.
- Meaning of entity+0x20c (labelled in_cutscene here) and of the staged packet bytes 8 and 0xa0 is inferred from use, not from a header.
- Kind 0x71 (he_AllocDiePlayer, he_RunDeathAnimation) is a separate action handled by another fork.

### [Character to action assignment (he_AssignActionSlot)](machines/actions/action-slot-assignment.md)

- he_AssignActionSlot is SIZE_MISMATCH in all three client editions. The machine was read from GOLDTL 0x00529160 (1296 bytes): call order, both jump tables (0x0052951c with index bytes at 0x00529534, and 0x005295d4) and the direct write of -1 to +0x70 agree with the C body. The GOLD and GOLDDETL copies were not disassembled.
- Not modelled: when a scene object is passed (walking into a building), 0x005291c0 to 0x00529330 resolve the scene context, test the building's opening hours for the season (types 4, 0x13 and 0x1d are always open) and queue two character actions (0x33 and 0x39, tagged sv_ChangePlayerHE) that move the character into that scene, then stop the character's current script.
- Index 0x300 or above returns at once (0x00529167).
- Kind names for groups 3 and for kinds 140 and 161 were not all traced; they are listed by number.

### [Child birth cycle (kind 0x5d)](machines/actions/action-child-birth.md)

- he_RunChildBirth is SIZE_MISMATCH in GoldTL and GoldDETL. The machine was read from GoldTL 0x005513d0 and agrees with he_RunChildBirth.c in every branch and state write.
- The thresholds 3.0 (0x00662930), 1.0 (0x006629c8) and 0.1 (0x006629f8) are taken from the C source; the native double constants were not decoded.
- The due time field at +0x52 is the day, so a pregnancy step in state 1 lasts one day.
- GoldDETL 0x00537780 was not disassembled. No GOLD row exists for this function in functions.tsv.
- All state changes are direct writes; no cm_SendSetHE and no replica check.

### [Countdown action, kind 0x80](machines/actions/action-countdown.md)

- The handler has no effect besides the countdown; what the counter stands for is decided by whoever queries records of kind 0x80. That reader was not traced here.
- The handler does not test pending_command_id.
- GOLD 0x00552770 and GOLDDETL 0x00540b50 are the same function (119 bytes each).

### [Court trial: create decision (kind 0x2c)](machines/actions/he-start-court-trial.md)

- Create handler registered for action kind 0x2c; the per-step handler is he_RunAction0x2c, which owns the states after this decision.
- The scan visits records in slot order and returns on the first same-accuser hit, so a stamp push from an earlier record can precede the rejection. The model checks the rejection first.
- The meaning of flags & 2 is not established in this file.

### [Courtship step counter](machines/actions/action-courtship-steps.md)

- The bonus is added after the comparison, so it only counts at the next daily check.

### [Courtship: create decision (kind 0x41)](machines/actions/he-start-courtship.md)

- Create handler registered for action kind 0x41; the per-step handler is he_RunCourtship, which owns the states after this decision.
- Lines 36 to 49 write -1 to field 0x5c (spouse_entity_id) of each party that has a spouse before the duplicate scan, so the links are cleared even when the action is then rejected.
- The duplicate scan includes the new record itself; it matches only when its f_b0 equals the suitor's own id.
- The meaning of flags & 2 is not established in this file.

### [Daily office candidate event (action 0x86)](machines/actions/action-daily-council-event.md)

- he_RunDailyCouncilEvent and he_AllocDailyCouncilEvent are RELOC in GOLDTL; the C bodies are the evidence.
- The name DailyCouncilEvent is the reconstruction's. The code only shows office applicant handling through amt_FindOfficeWantingApplicants, amt_SpawnOfficeCandidate and amt_PurchaseOfficeApplication.
- The meaning of the constant 0x1b passed to amt_FindOfficeWantingApplicants was not traced.

### [Daily routine per-worker flags (entity +0x1c8 bits 0x1000 and 0x800)](machines/actions/action-daily-routine-worker-flags.md)

- cm_RequestChangeBits(id, 0x1c8, 4, a, b) is read as: set mask a, clear mask b. This fits all three call patterns seen (0x800/0x1000 in the evening pass, 0/0x1000 and 0x1000/0 in gm_SimulatePoliticians); cm_RequestChangeBits itself was not read here.
- The local copy of the flag word keeps 0x1000 after the evening pass until the change-bits command is applied.
- Other bits of +0x1c8 belong to other features and are not modelled.
- gm_BeginPlayerTurn (NEAR_MATCHING) and gm_SimulatePoliticians (SIZE_MISMATCH) were checked in the GoldTL disassembly only at the instructions cited. The conditions under which gm_SimulatePoliticians sets or clears the bit are not modelled; the second call (set) has no counterpart at gm_SimulatePoliticians.c:108, which shows only the clear.

### [Daily staff routine (HE_SIM_PERSONAL), action 0x3a](machines/actions/action-daily-routine.md)

- he_RunDailyRoutine is SIZE_MISMATCH in GoldTL, GOLD and GoldDETL. Verified from the GoldTL disassembly: the jump table on action_state + 2 (0x00567fd8: -2 and -1 free, 0 and 1 as modelled), the single state write (0x0056795d), the three he_FreeAction sites, the hour comparisons against the open and close tables, the day and mode tests at 0x00567979, the flag tests and writes (0x1000 and 0x800) and the order of all calls. These agree with the C body.
- Not verified instruction by instruction: the field offsets of the per-entity filter conditions inside the five scan loops (employment bytes +0x164/+0x165, home +0x16c, object +0x184, the building type exclusions 4, 0x10 and 0x13 in state 1) and the float constants at 0x6628a0 (C: 1.0), 0x662918 (C: 2.0) and 0x665ec4 (distance limit). The model takes these from the C body.
- Buildings whose prototype type is 4, 0x10 or 0x13 are skipped by the evening passes.
- In the evening pass for player owned workplaces the walk home with an inner target is skipped once 0x40 characters were handled in the pass; the character is still flagged.
- GOLD (0x0055f2b0) is 8 bytes longer (2656 against 2648). The difference was not examined.
- +0xac is written with the index of the last handled entity slot; no reader was found in this function.

### [Death pact: create decision (kind 0x8a)](machines/actions/he-start-death-pact.md)

- Create handler registered for action kind 0x8a; the per-step handler is he_RunDeathPact, which owns the states after this decision.
- The C body is SIZE_MISMATCH in GOLDTL and GOLDDETL, so the transitions were read from GOLDTL 0x00578e10 (181 bytes, fully read). The C body shows the same control flow.

### [Drohen (threaten), kind 0x2e (HE_DROHEN)](machines/actions/action-0x2e.md)

- The name comes from he_ActionNames (client_tables.c:1145), index 46. he_CancelInvalidBuildingAction lists 0x2e among the kinds cancelled when the owner's health is 0 or less.
- he_StartAction0x2e.c:44-47 sends cm_SendSetHE(-1) when an entity is missing but has no return, so it also sends cm_SendSetHE(0) and reads the missing entity. The machine models the -1 as the result; the real outcome with a null entity is not defined by the source.
- cm_SendSetHE changes action_state on every peer through cm_ExSetHE after the command round trip. The machine applies it at once.
- Create handler registered for action kind 0x2e; the per-step handler is he_HandleAction0x2e, which owns the states after this decision.
- Lines 44 to 51: after cm_SendSetHE(-1) for a missing entity there is no return, so cm_SendSetHE(0) is sent as well and the entity pointers are read while one is null. The function status is RELOC in all three clients, so this is the shipped behavior.
- The meaning of flags & 2 is not established in this file.

### [Duell prompt popup, kind 0x46 (HE_BELEIDIGUNG_MSG)](machines/actions/action-duell-intro.md)

- Gold edition: accept button value is 0 instead of 2 and the popup uses the Gold control layout (he_RunDuellIntro.c:59-65). The state logic is the same.
- Any action_state other than 0, 1, -1, -2 returns without action (default case).
- The flags value 9 comes from the create request built in he_StartDuellCutscene.c:134; bit 8 puts the record in he_ActiveActions, which he_RunQueuedActions walks without a due time check.

### [Dunkle Ecke (dark corner informant) action 0x74](machines/actions/action-dunkle-ecke.md)

- he_RunDunkleEcke is SIZE_MISMATCH in GOLDTL and GOLDDETL. The entry checks, the jump table at 0x00557e30, every cm_SendSetHE mode and the writes to +0x70, +0xbc and +0xc0 were checked against the GOLDTL disassembly at 0x00557460 and agree with he_RunDunkleEcke.c. The inner record scan loops were compared by their calls and constants only.
- Unlike most handlers this one does not reset pending_command_id to -1 after the command completed.
- State 0 treats a still pending spawn command (status 0) like a failed one and goes to state 4.
- he_ClearDunkleEcke (daily maintenance, he_ClearDunkleEcke.c) removes a corner object whose day stamp (+0x28, written by he_InitDunkleEcke) is more than one day old. It does not touch the action record.
- The third argument of ch_StartMovement on the way home and the quickjump target come from +0xb4, which the create request fills; its meaning was not traced.

### [Dunkle Ecke evidence and visit counters](machines/actions/action-dunkle-ecke-evidence.md)

- Native addresses refer to the GOLDTL function at 0x00557460; the same logic is at he_RunDunkleEcke.c:160-170.

### [Einbruch (burglary) action, kind 0x3f (HE_EINBRUCH)](machines/actions/action-einbruch.md)

- he_RunEinbruch is SIZE_MISMATCH in all editions. Verified against the 3772 native bytes at GOLDTL 0x00569ff0: the jump table at 0x0056ae8c (-2 and -1 to 0x0056adc4, 0 to 0x0056a02d, 1 to 0x0056a0f9, 2 to 0x0056a1f0, 3 to 0x0056a31b, 4 to 0x0056a3de, 5 to 0x0056a654), every write to +0x70, the full call sequence and the branch conditions of states 0 to 4 and the entry, success roll and exit of state 5 agree with the C body.
- Unverified remainder in state 5 (0x0056a8cb to 0x0056acc7): the floating point arithmetic of the money amount, the per-object loot quantity and the exact message arguments were not checked instruction by instruction. The formulas in the transition docs are taken from the C body; only the call order and the constants 0x32 and 0x64 of the per-object roll were matched.
- cm_RequestTransferCurrencyNoKill names the receiver first. Both calls pass (employer id, other party id, town, amount). In state 5 the loot goes from the victim to the burglars' employer. In state 4 the same order means that the patrol's owner pays the employer of the caught burglars, although the messages and the caught branch suggest a fine in the other direction. The sister action Raubzug passes the patrol's owner first in the same place (he_RunRaubzug.c:227), so the raiders pay there. Whether the order in Einbruch is an error of the original game is unknown.
- State 5 also writes action_state = -1 at 0x0056a6d6 when the address of the victim's slot record is NULL. That address is a table base plus an offset and cannot be NULL, so the transition is omitted.
- The handler never calls cm_SendSetHE: action_state is written locally. Whether other peers run this record was not determined from these two functions.
- Kind 0x62 is registered with he_InitSchutzgeld and he_RunSchutzgeld (Schutzgeld, protection money); he_HasNoActiveAction0x62 itself was not read.
- GoldDETL and Gold differ only in the addresses of the amount format string and the empty loot text (he_RunEinbruch.c:61-74).
- Create handler registered for action kind 0x3f; the per-step handler is he_RunEinbruch, which owns the states after this decision.
- Not present in the GOLD function table.

### [Einwanderung (immigration), kind 0x6d (HE_SIM_EINWANDERUNG): town population](machines/actions/action-city-population-event.md)

- he_RunCityPopulationEvent is SIZE_MISMATCH in GOLDTL and GOLDDETL. All transitions were checked against the GOLDTL disassembly at 0x00556170 (jump table at 0x00556a00). The C body in he_RunCityPopulationEvent.c shows the same states and cm_SendSetHE modes.
- States 4 and 5 are jump table entries that return without action. No writer of 4 or 5 was found in this function.
- This handler does not gate on pending_command_id. It only stores the cm_SendSetHE result there.
- The meaning of the gm_GetCityStatsSummary fields (float 3, float 9, int 4, int 8) was not traced. stat_low and stat_high are named after the comparisons only.
- due_minutes is a simulation aid. The code compares the hour word of the due time at +0x56; the minute part is approximated.
- GOLDDETL uses different addresses for the entity slot fields (0x79cd48, 0x79ceac, 0x79ceb0); the logic is the same per the shared C source.

### [Entfuehren (kidnapping) action, kind 0x3c](machines/actions/action-entfuehren.md)

- GOLDTL 0x00568ed0 and GOLD 0x00560bf0 are RELOC. GOLDDETL 0x0054ef10 is NEAR_MATCHING with the same size (2088 bytes); it was not disassembled.
- The header comment in he_RunEntfuehren.c that speaks of a trade window does not describe this code.
- The queued kind 0x3d action is action-entfuehrung-hostage.
- -2 is never written by this function or its start handler; the cancel event covers external writers of -1 and -2.

### [Entfuehren: create decision (kind 0x3c)](machines/actions/he-start-entfuehren.md)

- Create handler registered for action kind 0x3c; the per-step handler is he_RunEntfuehren, which owns the states after this decision.
- The due time is now + 1 second on every path (lines 38 and 39). The meaning of entity byte +0x1b1 and building field +0x65 is not established in this file.

### [Entfuehrung hostage (held kidnap victim) action, kind 0x3d](machines/actions/action-entfuehrung-hostage.md)

- Status is NEAR_MATCHING in GOLD (0x00561480), GOLDTL (0x00569760) and GOLDDETL (0x0054f7a0), all 723 bytes. The machine was read from the GOLDTL disassembly; the C body agrees with it.
- The handler does not change +0x52 in state 0. he_InitAction0x3d copies gm_GameTime to +0x52 and +0xb4 (he_InitAction0x3d.c:9), so how often the holding branch repeats depends on the scheduler and on who changes victim byte +0x1b1; both are outside this function.
- The writers of victim byte +0x1b1 (hostage counter) are not in this file. Kind 0x3e is handled by gm_HandleLoesegeld.
- If held_level were above 4 the share is 0.1 (unsigned compare jb at 0x569939). If it matched none of the cases the share local would be uninitialised; that cannot happen for a nonzero byte.

### [Entlassen (dismiss worker) action](machines/actions/action-entlassen.md)

- he_InitEntlassen.c carries no ADDRESS annotation; functions.tsv lists it as RELOC at GOLDTL 0x005660d0.
- The handler has no replica (flags & 4) check and no pending-command gate.
- States other than 0, -1 and -2 are ignored by the switch.
- ch_StartMovement gets mode 0 with the object id when gm_FindFallbackPublicBuilding returns an object, otherwise mode 1 with object -1.

### [Ernten (harvest) action](machines/actions/he-update-ernten.md)

- he_UpdateErnten is NEAR_MATCHING in GOLDTL and GOLDDETL and SIZE_MISMATCH in GOLD. The transitions were checked against the GOLDTL disassembly at 0x00565ab0 (jump table at 0x005660b0, index action_state + 2). The C body in he_UpdateErnten.c shows the same control flow.
- States 0 and 2 share the tail at 0x00565e37 that copies gm_GameTime to +0x52, calls gm_AddTime and increments action_state.
- script_running is a simplification: the script id is only stored when the script file exists and loads.
- Registered in he_RegisterActionHandlers.c:188 as kind 0x28.

### [Erpressung (blackmail), kind 0x45 (HE_ERPRESSUNG)](machines/actions/action-duell-challenge.md)

- No code path from this action creates the duel action (kind 0x47) or its prompt (kind 0x46); the only creator found is amt_SendAction0x45. The name Duell in the function names does not fit the kind.
- States 0 and 1 are not handled by he_RunDuellChallenge: the switch has cases -2, -1 and 2 only.
- The handler does not use pending_command_id as a gate; it only stores the cm_SendSetHE result there.
- In mode 0 the follow-up message for a player actor (text 0x1d5c) is posted to the target's entity id, as written in he_RunDuellChallenge.c:98.
- cm_RequestModifyHealth changes entity field +0x194, the action points (0 to 50, main_RundenBeginn.c adds 4 plus a personal bonus each round), not the life of the character; the word Health in its name is wrong.
- Create handler registered for action kind 0x45; the per-step handler is he_RunDuellChallenge, which owns the states after this decision.
- Both armed outcomes set bit 0x100 on the first entity and bit 0x200 on the second (lines 94 and 95). The state value 2 is written directly at line 43, not sent with cm_SendSetHE.
- The meaning of flags & 2 is not established in this file. The values of f_b4 come from amt_SendAction0x45, see the parent machine.

### [Event 0x53 (HE_EVT_STADTFEST, town festival): money for the dynasties](machines/actions/action-event-053.md)

- GOLDTL 0x005505b0 and GOLDDETL 0x00536a10 are RELOC. There is no GOLD row in functions.tsv.
- A state of -1 is not special here: it runs the event like state 0.
- he_InitEvent053 sets +0xb0 = -1, copies the 14-byte time at +0x44 to +0x52, adds gm_RandomMod(4) + 2 to the short at +0x56 and writes action_state = 0 (he_InitEvent053.c:11).
- cm_RequestTransferCurrencyNoKill takes the receiver first. The call passes (slot entity id, -1, town, amount), so the dynasties receive the money and nobody is charged.

### [Event 0x83: profession help text queue](machines/actions/action-event-0x83-text-queue.md)

- GOLD 0x00567d20, GOLDTL 0x005700d0 and GOLDDETL 0x00556090 are RELOC with the same size.
- he_OpenProfessionHelpEvents picks the script by the local player's profession class (help_events_hw, help_events_alpa, help_events_kirche, help_events_wirt, help_events_dieb) and seeds +0x52, +0x56 and +0x58 from the first step (he_OpenProfessionHelpEvents.c:43).
- The writer of -1 / -2 is outside this function.

### [Event 0x84: rumor hint messages](machines/actions/action-event-0x84-rumors.md)

- GOLD 0x00567ea0, GOLDTL 0x00570250 and GOLDDETL 0x00556210 are RELOC with the same size.
- he_InitEvent0x84Rumors shuffles the order with gm_GenerateShuffledIndices(0x1a, he_RumorMessageOrder) and sets the first call to 8:00 today, or 8:00 four days later when a kind 0x83 action exists (he_InitEvent0x84Rumors.c:19). The shuffle is called with 0x1a while the run handler reads indices 0 through 0x1a; whether entry 0x1a is initialised was not checked.
- The writer of -1 / -2 is outside this function.

### [Event 0x85: automatic building tour](machines/actions/action-event-0x85.md)

- GOLD 0x00568000, GOLDTL 0x005703b0 and GOLDDETL 0x00556370 are RELOC with the same size.
- The purpose (a self-running tour, for example a demo mode) is inferred from the calls; the code gives no name. he_Event0x85Enabled is also read in gm_BeginPlayerTurn.c:316 and cut_birth_death_events.c:149.
- Externally written -1 or -2 also free the record (he_RunEvent0x85.c:69); no writer was found in this slice.
- he_StartEvent0x85 sets +0x52 to gm_GameTime with the short at +0x56 = 7 and +0x58 = 0 (he_StartEvent0x85.c:10).

### [Event deal countdown](machines/actions/he-tick-event-deals.md)

- The comparison is an exact == 0 test on a signed char. An expired or unused record wraps after 256 calls and has its dword cleared again, which has no visible effect. The simulator stops at -128.
- Record addresses differ by edition: first countdown byte at 0x7d2024 (GOLDTL), 0x74e1e4 (GOLD), 0x77a3a4 (GOLDDETL).

### [Event message box action](machines/actions/he-run-event-messagebox.md)

- he_RunEventMessagebox is SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL disassembly at 0x0055f5c0 (jump table at 0x0055fcb8, index action_state + 2: -2 and -1 share 0x0055fc62, 0 is 0x0055f606, 1 is 0x0055f915). The C body in he_event_messagebox.c shows the same control flow.
- The answer check returns at once when the slot pointer +0x74 is 0 (0x0055fa0e). That case is not modelled because state 1 is only entered with a slot.
- The modal input merges two native tests. At 0x0055fa67 only the flag d2_UiActionModalActive is tested, without the slot comparison, so an unknown button value with the flag set for another popup also closes this box.
- In the button 2 path of a cutscene box the native code dereferences the cutscene record without a null test (0x0055fbc8).
- he_StartEventMessagebox is RELOC and taken from the C source. Registered in he_RegisterActionHandlers.c:122.

### [Event slot countdown for action points and money (he_ApEvents)](machines/actions/he-tick-ap-events.md)

- The function does not test whether a slot is in use. The byte is a signed char, so an empty slot wraps from -128 to 127 after 128 more rounds and is then left alone until it reaches zero again; its payload is already zero. The simulator stops the count at -128 instead of wrapping.
- A cleared slot becomes active again when another function writes a new countdown and payload; that writer is he_RegisterApEvent.

### [Fest (dinner party) action](machines/actions/he-update-fest.md)

- he_UpdateFest also has a case 1 (line 190) that only sends cm_SendSetHE(-1). No code in the two source files sets action_state to 1, so the state is left out.
- In the branch where the room object is missing (g == 0, line 165) the C reads g->ids[i]; this matches the recompiled bytes and is kept as is.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0054b940 as RELOC.
- Registered in he_RegisterEventHandlers.c:119 as kind 55.

### [Fire event (Brand) spread controller, kind 0x4e](machines/actions/action-fire-event.md)

- GOLDTL 0x0056caf0 and GOLDDETL 0x00552af0 are NEAR_MATCHING (892 bytes). GOLD 0x00564780 is a STUB of 896 bytes and was not disassembled, so a GOLD difference of 4 bytes is unexplained. The machine was read from the GOLDTL disassembly; the C body agrees with it.
- The dispatch is a 6-entry jump table at 0x56ce54 indexed by action_state + 2.
- In state 2, when the building named by +0xec no longer exists, no fire is queued and the id stays in the list, but state 1 then finds no current building and writes +0xec = -1, which ends the spread.
- he_StartFireEvent fills the list: slot 0 (+0xac) is the origin (random non-warehouse building with a scene object when +0xac was -1), further slots are buildings within the radius at +0xf0, and +0xec starts as the origin (he_StartFireEvent.c:43 and following). Because state 1 skips the current building, the origin itself is ignited only after the fire has moved on.
- Kind 0x4f is he_RunHausbrand (house fire), documented by another machine of this slice.

### [Friedhof (graveyard) theft action](machines/actions/action-friedhof-steal.md)

- GOLD 0x00573290, GOLDTL 0x0057b7a0 and GOLDDETL 0x00561600 are RELOC with the same size.
- he_StartFriedhofStealAction copies the 14-byte time at +0x44 to +0x52 (he_StartFriedhofStealAction.c:7). The handler pair is registered in he_RegisterFriedhofHandlers.c:53.
- The writer of -1 / -2 is outside this function.

### [Furcht einfloessen (instill fear), kind 0x4b (HE_FURCHT_EINFLOESSEN)](machines/actions/action-0x4b.md)

- The name comes from he_ActionNames (client_tables.c:1145), index 75. The message uses the string str_NACHRICHTEN_HS_20.
- The dispatch handler tests flags & 2, not flags & 4. A record without flags & 2 stays in state 0 until cm_ExSetHE delivers -1 from the driving peer or the framework writes -2.
- cm_SendSetHE takes effect through cm_ExSetHE after the command round trip; the machine applies it at once.
- Create handler registered for action kind 0x4b; the per-step handler is he_HandleAction0x4b, which owns the states after this decision.
- The meaning of flags & 2 is not established in this file.

### [GebAbreissen (demolish building) action](machines/actions/he-update-geb-abreissen.md)

- The cancel path does not clear bit 0x400 that the start handler set.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x00564210 as RELOC.
- Registered in he_RegisterActionHandlers.c:164.

### [Gebaeude Kaufangebot (building purchase offer) action, kind 0x21 (HE_GEB_KAUFANGEBOT)](machines/actions/action-gebaeude-kaufangebot.md)

- Status is SIZE_MISMATCH in GOLDTL (0x00564460, 1388 bytes) and GOLD (0x0055c220, 1392 bytes). There is no GOLDDETL row in functions.tsv. The machine was read from the GOLDTL disassembly; the C body shows the same control flow.
- Edition difference recorded in the C source: GOLD compares d2_DialogButtonAction with 0 for accept (OFFER_ACCEPT_ACTION), GOLDTL with 2 (cmp eax, 2 at 0x564843). The GOLD binary was not disassembled.
- The AI reject path frees the record twice in the native code (calls at 0x564797 and 0x5647a0). The player reject path frees it once.
- In state 1 the bidder and building lookups are not null-checked before use.
- he_StartGebaeudeKaufangebot sets +0x52 to now + gm_RandomMod(10) + 10 and sets building flag 0x200 in field +0x5a (he_StartGebaeudeKaufangebot.c:23).
- The dispatch is a 4-entry jump table at 0x5649bc indexed by action_state + 2. cm_RequestTransferCurrencyNoKill(owner id, bidder id, town, offer) names the receiver first, so the bidder pays the owner.

### [Gebaeude renovieren (renovate a building) action](machines/actions/action-gebaeude-reparieren.md)

- action_state values below -2 or above 0 make the function return without doing anything (he_RunGebaeudeReparieren.c:30, :34).
- he_StartGebaeudeReparieren frees the record immediately when the building is not found; in that case the machine never starts.
- he_StartGebaeudeReparieren also stores an estimated end time at +0xb8, scaled by the house entity mode (0.4 for mode 9 and above, 0.6 for 8, 0.8 for 7, else 1.0). he_RunGebaeudeReparieren does not read it.
- GOLD 0x0055b780 and GOLDDETL 0x00549b70 are the same function, status RELOC.

### [Gebaeude verkaufen (building for sale) offer action (kind 0x1b)](machines/actions/action-building-offer.md)

- The first two dispatches (tries 0 and 1) never roll.
- The request of kind 0x6e is handled by he_StartInitBetrieb and he_RunInitBetrieb (another part of this slice). What that action does with the building is not covered here.
- The create handler lives in he_StartAction0x1b.c under the name he_StartGebVerkaufen.

### [GebSpionage (building espionage) action, kind 0x40](machines/actions/action-geb-spionage.md)

- GOLDTL 0x0056aef0 and GOLDDETL 0x00550ef0 are NEAR_MATCHING (1932 bytes). There is no GOLD row in functions.tsv. Control flow, state writes and call order were checked in the GOLDTL disassembly and agree with the C body; the floating point formulas in the transition docs are taken from the C body and were not re-derived instruction by instruction.
- The dispatch is a 5-entry jump table at 0x56b668 indexed by action_state + 2.
- he_InitGebSpionage sets +0x52 to now + 1 second (he_InitGebSpionage.c:9).
- -2 is never written by this function; the cancel event covers external writers.

### [Gelage (feast for the workers), kind 0x38](machines/actions/he-run-worker-bonus.md)

- State values below -2 and above 0 return without freeing.
- RELOC in GOLDTL 0x00566b80 and GOLDDETL 0x0054cc10; no GOLD address is recorded. Registered with he_InitAction0x38 in he_RegisterActionHandlers.c:204.

### [Geldstrafe (fine), kind 0x5b (HE_GELDSTRAFE): daily payments](machines/actions/action-periodic-stipend.md)

- The loop ends when the decremented counter equals 0, so a start value of 0 or less never ends by itself.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00549230 and GOLDDETL 0x00537640 have the same size (159 bytes).
- cm_RequestMoveCredits takes the receiver first. The call passes -1 as receiver and the house as payer, so the name he_RunPeriodicStipend is wrong: the house pays.

### [Geliebte (lover) relationship, kind 0x6f (HE_GELIEBTE)](machines/actions/action-0x6f-geliebte.md)

- State 3 falls through the generic branch at he_RunAction0x6f.c:88 only; while the record is in state 3 the same dispatch that resets it to 0 does not charge upkeep. Because line 89 sets due_time to now, the upkeep branch then runs on the next tick, so using the lover brings the next daily charge forward.
- The dialog code after cm_SendSetHE(3) (d2_RunGeliebteDetailDialog.c:140 onward) was read only as far as the favor transfer call; its exact effect on the target is not modelled.
- he_ClearEntityActions.c:37 also walks kind 0x6f records; it was not read for this machine.

### [Geliebte: create decision (kind 0x6f)](machines/actions/he-start-alloc-geliebte.md)

- Create handler registered for action kind 0x6f; the per-step handler is he_RunAction0x6f, which owns the states after this decision.
- The owner record (f_ac) is used at line 39 without a null check.
- Not present in the GOLD edition function table; GOLDDETL 0x0053cdd0 is the German twin.

### [Getier fangen (catch small animals) action](machines/actions/action-getier.md)

- The jump target object is looked up with gm_QueryEntities(list, 1, 0, 0xdd), falling back to gm_FindBuildingPrimarySlot. When it is found the message box gets -1 as the second jump id; when it is null the native code at 0x560c80 still reads its +2 field (comment at he_RunGetier.c:137).
- GOLD has no he_RunGetier entry in functions.tsv; GOLDDETL 0x00546b90 and GOLDTL 0x005609c0 are RELOC.

### [Gottesdienst (church service) with Predigt (sermon)](machines/actions/action-predigt.md)

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- he_RunPredigt is NEAR_MATCHING in GOLDTL and GOLDDETL (965 bytes each); states, guards and state writes were read from GOLDTL 0x0054a6a0 and agree with the C body. No GOLD entry in the function table.
- The function writes -1 itself; -2 and outside writes of -1 are the cancel event.
- Choosing the sermon topic (ai_SelectThemaPredigt.c, the player's dialog) and the collection (gm_ApplyPredigtCollection.c) are outside this machine.

### [Grabpflege (grave care) action](machines/actions/action-grabpflege.md)

- The function keeps going after a failed building search: gv_GetSlotEntry at he_RunGrabpflege.c:89 dereferences the null building pointer. The machine folds building and slot into grave_found.
- he_StartGrabpflege frees the record at once when the worker or the building is missing.
- he_HasActiveGrabpflege scans active kind 0x8d actions for the same grave (+0xb0, +0xb4) and is the duplicate check used before a new action starts; it does not change state.
- action_state values below -2 or above 0 make the call return after the per-call checks (lines 112 to 117).
- GOLD 0x00571940 and GOLDDETL 0x0055fc40 are the same function, status RELOC.

### [Grave plot lease renewal, kind 0x92 (he_RunMeisterpruefung)](machines/actions/action-meisterpruefung.md)

- Nothing in this function writes -2; the cancel event stands for an outside writer.
- State -1 is not handled: the action would stay allocated and idle.
- GOLDDETL 0x00561050, same size (308 bytes). No GOLD entry in the function table.

### [Handelsroute (trade route) stop handler, kind 0x0b](machines/actions/action-handelsroute-trade.md)

- he_RunHandelsrouteTrade is SIZE_MISMATCH in all editions. The branch structure, the calls and the writes to +0x70, +0xb0, +0xe8, +0xec and +0xf0 were read from the GOLDTL disassembly at 0x00572ff0 and agree with the C body in he_RunHandelsrouteTrade.c. Unverified remainder: the float price factors (0.9, 0.8, 1.1), the exact quantity arithmetic in the blocks 0x005733b6 to 0x00573482 and 0x00573655 to 0x0057376d, and the layout of the kind 0xf request built at 0x005738f7 to 0x005739b0 were taken from the C body and not checked instruction by instruction.
- Only action_state -2 and 0 are read. -1 is not handled: a record with -1 runs like state 0.
- The states without a value are phases inside one call (choice states); the function always returns to state 0 or frees the record.
- The order lists are folded into the counters sell_left and buy_left and the inputs sell_here and buy_here. One simulator call executes at most one order per phase; the native loop handles every order of the current stop in one call.
- The buy retry is taken when any buy order of the stop bought nothing, even if another order succeeded in the same call (flag at 0x00573797).
- he_CountActiveTradeActions counts kind 0xb records with +0xf1 == 0 (real routes); it is a reader and changes nothing.
- AI planners (ai_MeisterTrade, ai_MeisterTradeAllgemein, ai_CollectGoodsResources and others) search kind 0xb records by home building; they were not read for this machine.
- The kind 0xf action that moves the cart is he_RunTransport, outside this file set.
- GOLD 0x0056ac00 and GOLDDETL 0x00558f70 have the same size (2583 bytes) and status SIZE_MISMATCH; they were not disassembled.

### [Handlung search: filtered iterator over the action slots](machines/actions/he-start-handlung-search.md)

- he_fn_Handlung is SIZE_MISMATCH in all three clients; its transitions were read from GOLDTL 0x005462a0 (252 bytes, fully read). he_StartHandlungSearch is RELOC and read from C.
- Native match rule per slot (0x00546334 to 0x0054636f): an empty slot never matches. A kind, serial or house filter that is set must equal the record field and marks the slot as matched. If the target filter is set, the slot matches exactly when +0x10 equals it. If the target filter is the wildcard, the slot matches only when at least one other filter marked it, so a search with no filter at all returns nothing.
- he_fn_Handlung returns 0 immediately when the cursor is null, equals the address of slot he_LastEventSlot, or lies above it (0x005462e7 to 0x005462f7), and in that case does not clear the cursor. A cursor that returned the record in the last used slot therefore ends the search on the next call without the state change to a null cursor; the model folds this into exhausted.
- When he_LastEventSlot is outside 0..0x3ff the function reports "he_fn_Handlung(): invalid Handlungen_LAST" and uses a null base, which makes every call return 0.
- There is one global cursor and one filter set. A search started inside the loop of another search (for example from a callee) restarts the iterator for both.
- Callers in this slice use it for duplicate checks in create handlers: selector pairs (0, kind) and (3, target building).

### [Hauch des Verfalls (breath of decay) action](machines/actions/action-hauch-des-verfalls.md)

- he_RunHauchDesVerfalls is SIZE_MISMATCH in GOLDTL and GOLDDETL; all run transitions were read from the GOLDTL disassembly at 0x00578a10 (jump table at 0x00578df0, five cases). The C body in he_RunHauchDesVerfalls.c has the same control flow.
- he_NotifyHauchDesVerfalls posts text 0x40ad as message 0x5fa (sound str_NACHRICHTEN_FRIEDHOF_00) to the house; a nonzero last argument appends text 0x40ae with the agent role title.
- In state 2 a second lookup of the agent failing writes -1 (0x00578ac9); the machine covers this with the per-call agent check.
- he_StartHauchDesVerfalls returns without doing anything when bit 4 of flags is set.
- GOLD has no he_RunHauchDesVerfalls entry in functions.tsv.

### [Hauch des Verfalls: create decision (kind 0x89)](machines/actions/he-start-hauch-des-verfalls.md)

- Create handler registered for action kind 0x89; the per-step handler is he_RunHauchDesVerfalls, which owns the states after this decision.
- Registered in he_RegisterFriedhofHandlers.c:31.

### [Hausbrand (house fire) action](machines/actions/action-hausbrand.md)

- he_RunHausbrand.c:267 zeroes the local building pointer after the burn step and reloads it only inside the helper loop when a helper id is not -1. The test at line 303 (fuel > 0 and building pointer set) therefore fails when no helper is registered, and the fire ends after one burn step. The C body is status RELOC in GOLDTL, so this is the native behavior.
- cm_SendSetHE(-1, action) is a network command; the machine applies the state at once and folds the wait into blocked.
- When the building is not found in state 0 on the master instance with stage 1, the helper search still runs with a null building pointer (line 201).
- he_StartHausbrand resets the 16 helper ids to -1, sets stage 0 and frees the record when the building is not found.
- GOLD 0x00564c50 (2304 bytes) has status STUB and differs in size from GOLDTL (2300 bytes); the GOLD body was not compared. GOLDDETL 0x00552fc0 is RELOC.

### [Hausbrand fire stage counter](machines/actions/action-hausbrand-stage.md)

- Each effect is placed at the named dummy object, or at dummy_FAHNE when that is missing, with a random offset of up to 32 units in x and z and 20 units lower (he_RunHausbrand.c:150 to 177).
- Without a scene object no effect or sound starts but the byte still counts up on instances without flags bit 2.

### [Heilen (healing) action](machines/actions/action-heilen.md)

- The time now + 400 that he_StartHeilen stores at +0xb4 is not read by he_RunHeilen.
- The budget is compared as unsigned and reduced by a float step, so it can wrap below zero in the native code; the simulator uses signed arithmetic and treats budget <= 0 as used up.
- Other action_state values return without effect (he_RunHeilen.c:75).
- he_RunHeilen.c carries only the GOLDDETL address annotation; functions.tsv lists GOLD 0x005658c0, GOLDDETL 0x00553c30 and GOLDTL 0x0056dc30, all RELOC.

### [Heimsuchung (haunting) action](machines/actions/action-heimsuchung.md)

- cm_SendSetHE(n, action) is a network command; the new action_state arrives when the command completes. The machine applies it at once and folds the wait into the blocked input.
- State value 1 is never written or handled.
- State 0 also returns when cm_GetCommandStatus(-1) is 0 (he_RunHeimsuchung.c:50); what that call reports for id -1 was not traced.
- he_StartAction0x88 returns without doing anything when bit 4 of flags is set.
- In the ending state he_AssignActionSlot(0, 0, haunter, action) is called with the action pointer, as in state 0, before the free (line 35).
- GOLD has no he_RunHeimsuchung entry in functions.tsv; GOLDDETL 0x0055e3a0 and GOLDTL 0x005784d0 are RELOC.

### [Heimsuchung: create decision (kind 0x88)](machines/actions/he-start-action0x88.md)

- Create handler registered for action kind 0x88; the per-step handler is he_RunHeimsuchung, which owns the states after this decision.

### [Hire master (kind 7) action](machines/actions/action-hire-master-job.md)

- The loops over +0xb0 run for one element only (count < 1); the sibling action kind 6 (action-hire-worker-job) uses 12 counters.
- The move target in state 2 depends on +0xb4: 0 looks up the object with the building id in the building object list, -1 looks up object type 0xfd, any other value is used as the target id (he_RunHireMasterJob.c:180).
- In state 2 the retry delay is added to the existing +0x52 value without resetting it to the current game time (line 212).
- he_InitAction0x07Kugel is the registered start handler for kind 7 (he_RegisterActionHandlers.c:113) despite its name.
- GOLD 0x00554ab0 and GOLDDETL 0x00542e90 are the same function, status RELOC.

### [Hire worker (kind 6) action](machines/actions/action-hire-worker-job.md)

- GOLD.he_RunHireWorkerJob.c (GOLD 0x00554570, RELOC) has the same body; the only difference from he_RunHireWorkerJob.c is the address annotation.
- State 2 returns without waiting when +0xe4 is -1 (he_RunHireWorkerJob.c:101); nothing in this function writes -1 there.
- The twelve counters are folded into one to_hire total; which counter is decremented does not change the control flow.
- GOLDDETL 0x00542990 is the same function, status RELOC.

### [InitBetrieb (staff a business) action](machines/actions/action-init-betrieb.md)

- he_StartInitBetrieb frees the record at once when gm_SearchTable67(+0xb4) finds no building.
- The owner slot pointer at he_RunInitBetrieb.c:59 is computed from owner_slot_index even when it is 0xffff; the null test on line 60 cannot fail. The machine does not model that out-of-range read.
- he_RunInitBetrieb.c carries only the GOLDDETL annotation; functions.tsv lists GOLD 0x00565be0, GOLDDETL 0x00553f50, GOLDTL 0x0056df50, all RELOC.

### [Invitation (Fest guest invitation) event](machines/actions/action-invitation.md)

- he_RunInvitation is SIZE_MISMATCH in GOLDTL and GOLDDETL; transitions were read from the GOLDTL disassembly at 0x0054bc90 (state test chain at 0x0054bdb4). The C body in he_RunInvitation.c shows the same control flow.
- The state 2 paths that free the record do not close a popup; after a deadline expiry the popup was already closed at 0x0054bf80.
- The host of variant 1 is found with he_StartHandlungSearch(2, 1, +0xc0, 0, 0x37); kind 0x37 is the Fest action, modeled outside this file set.
- d2_ShowFestInvitation (SIZE_MISMATCH) is a dialog that references invitations; it was not read for this machine.
- GOLD has no he_RunInvitation entry in functions.tsv.

### [Kerkermeister bestechen (bribe the jailer), kind 0x39 (HE_KERKER_MEISTER_BESTECHEN)](machines/actions/action-captive-release-offer.md)

- Edition difference: GOLD.he_RunCaptiveReleaseOffer.c:57 releases character A on selection == 0, GoldTL and GoldDETL on selection == 2. Nothing else differs.
- The player refusal (selection 1) posts text 0x19b4 without cm_RequestCopyEntityData, unlike the automatic refusal. The handler moves no money on any path, so the bribe at +0xb4 is not paid here.
- The texts 0x19b2 to 0x19b4 were not read. Accept and refuse follow from the calls: cm_SendBlockCharacter adds its delta to the block counter, and only the 0x19b3 path passes a negative delta.

### [Kraeuter (herb gathering) action](machines/actions/action-kraeuter.md)

- he_RunKraeuter is SIZE_MISMATCH in all editions; transitions were read from the GOLDTL disassembly at 0x00560290 (jump table at 0x00560918 indexed by action_state + 2). The C body in he_RunKraeuter.c shows the same states.
- action_state 0 has no case: the table entry for 0 is the plain return at 0x0056090c. he_StartKraeuter starts the action in state 1.
- In state 4, when the goods id at +0xae is 0 the record is freed after gm_eval_SlotVoll without storing or reporting (0x00560756).
- The tech effect index is 0x1e when the building prototype category is 0x20 and 0xb otherwise (0x0056067e).
- he_StartKraeuter frees the record when none of the listed workers exists.
- GOLD 0x00558070 is 1712 bytes against 1700 in GOLDTL and GOLDDETL; the GOLD body was not disassembled.

### [Kredit (loan) action](machines/actions/action-kredit.md)

- he_RunKredit does not reschedule +0x52; the period between calls is set by the scheduler or by code outside these two files and was not traced here.
- At the end of the term the lender building is searched again (he_RunKredit.c:97). If it is missing the record is freed without collecting; the machine folds this into lender_found being checked once per call.
- The interest is computed in float and truncated; the simulator uses integer division.
- Readers of the same records outside this slice file set: he_GetActiveKrediteByBorrower and he_GetActiveKrediteByLender (he_handlung_a.c) and the d2 Kredit dialogs list active loans; they were not modeled.
- action_state values below -2 or above 0 return after clearing pending_command_id (lines 43 to 48).
- GOLD 0x0055c950 and GOLDDETL 0x0054ad40 are the same function, status RELOC.

### [Lager erweitern (warehouse extension) action](machines/actions/action-lager-erweitern.md)

- The code that writes -1 or -2 into action_state is outside this function; the cancel event stands for it.
- GOLD 0x00557dc0 and GOLDDETL 0x005461b0 are the same function with status RELOC.

### [Marauding mercenaries, kind 0x58 (HE_EVT_SOELDNER_MARODIEREN)](machines/actions/action-building-damage-event.md)

- A record left in state -1 is never freed by this handler (he_RunBuildingDamageEvent.c:26).

### [Markt supervisor (market stock and price tick)](machines/actions/action-markt-supervisor.md)

- he_RunMarktSupervisor is SIZE_MISMATCH in all three editions (3459 bytes each). Gates, state tests and state writes were read from GOLDTL 0x00568060.
- he_StartMarktSupervisor does not write action_state; the machine assumes the record starts at 0. It sets the due time through sim_SetSyncParams(t, 5, 0, 0) plus one hour and copies it to +0x60.
- Who writes a negative state for this action was not traced.

### [Markt supervisor: phases of one market pass](machines/actions/action-markt-supervisor-pass.md)

- Verified in the GOLDTL disassembly: the phase order, loop bounds (0x2a80 bytes = 0x55 slots, town table 0x868354 to 0x868c30), the object ids 0x1db and 0x1dc and the call sequence.
- Not verified against native code: the arithmetic inside the slot loops (0x00568150 to 0x005684d3, 0x005684e9 to 0x00568836, 0x005688af to 0x00568ae6, 0x00568b22 to 0x00568d25). The per-slot descriptions in the transition docs come from the C body, whose status is SIZE_MISMATCH, so thresholds and factors there are unconfirmed.
- The phases are not stored anywhere; they are positions in one call.

### [Meisterpruefung (master craftsman exam), kind 0x24 (HE_MEISTER_PRUEFUNG): delayed promotion](machines/actions/action-delayed-entity-demotion.md)

- The handler never changes the due time, so after the first due dispatch it runs on every he_RunDueActions pass until the counter is below zero.
- If the character lookup fails the counter keeps decreasing and the record stays allocated until a cancel value is written.
- GOLD 0x0055cd50 and GOLDDETL 0x0054b140 are the same function (262 bytes each).
- occupation_code - 1 is a promotion: he_RunMeisterpruefungPassed sets the same code - 1 while it shows the popup Berufe\Meisterpruefung_BESTANDEN (exam passed), and gm_SetEntityLevel keeps the lowest code reached as the best rank per profession. The word demotion in the file name is wrong.

### [Meisterpruefung passed diploma (action 0x26)](machines/actions/action-meisterpruefung-passed.md)

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source). GOLD 0x0055d0e0 is 1192 bytes, GOLDTL and GOLDDETL 1196.
- Before the switch, when byte +0xb1 is 0, the function copies the character's level byte (+0x164) into +0xb0 and level - 1 into +0xb1.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.

### [Meisterpruefung training notice (action 0x25)](machines/actions/action-meisterpruefung-notice.md)

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source).
- State 1 reads the slot pointer at +0x74 without a null check.
- Hand-off: creating the passed diploma (action 0x26, machine action-meisterpruefung-passed) cancels a pending notice.
- GOLD 0x0055ce90 and GOLDDETL 0x0054b250 have the same size (492 bytes).

### [Mission check action (0x4c)](machines/actions/action-mission-check.md)

- job_flag is never reset in this function; who clears byte +0x20 of the job record was not traced.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x0056d0e0 and GOLDDETL 0x0055b440 have the same size (524 bytes).

### [Necromancer fog effect keeper](machines/actions/he-update-necromancer-fog.md)

- action_state is written once (0) and never read by this handler; the working state is the script id in +0xb0.
- When the stored id resolves to a script with a different tag or owner, +0xb0 is reset to -1 before reloading. When the id does not resolve at all, +0xb0 keeps the stale id until a load succeeds.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0057ae50 as RELOC.
- Registered in he_RegisterFriedhofHandlers.c:48.

### [Neue Vorkommen suchen (new deposit found) message](machines/actions/action-neue-vorkommen-suchen.md)

- GOLD compares the button with 0 instead of 2; GOLD 0x0056a9b0 is 156 bytes, GOLDTL and GOLDDETL 160.
- State 0 does not check the popup slot before it reads +0x74.
- The registered start handler he_StartVorkommenGefundenMsg is an empty function (1 byte).
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.

### [Neue Vorkommen suchen (search for new deposits) action](machines/actions/action-resource-suchen.md)

- The comment above he_RunResourceSuchen in the C file describes a message action; the body is the search action described here.
- The storage object id at +0xb0 is resolved without a null check (he_RunResourceSuchen.c:55).
- The code that writes -2 into action_state is outside this function; the cancel event stands for it.
- The slot release loop walks gm_GameTime+0xa0 to gm_GameTime+0x654a0 in 0x21c byte steps, which is the entity slot table.
- he_StartResourceSuchen exists in GOLD (0x0056a600), GOLDTL and GOLDDETL (0x00558970). he_RunResourceSuchen has ADDRESS annotations for GOLDTL and GOLDDETL (0x005589e0); functions.tsv also lists GOLD 0x0056a670, status RELOC in all three.

### [Night watchman announcements (action 0x73)](machines/actions/action-night-watchman-announcements.md)

- The sync_time path calls gm_AddTime on gm_GameTime itself (first argument is &gm_GameTime), not on the action's due time, as written in the C body (status RELOC).
- Sound names are addressed as offsets from str_NACHTWAECHTER_NACHTS_ENDE; the individual names were not resolved.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00566610 and GOLDDETL 0x00554980 have the same size (1208 bytes). he_StartNightWatchmanAnnouncements has no GOLD entry in the function table.

### [Objekt Reparatur (object repair) action](machines/actions/action-objekt-reparatur.md)

- he_StartReparatur dereferences the object pointer for the target computation even when the lookup failed (C body, status RELOC).
- State 1 does not check the result of gm_ResolveEntityById.
- The start handler lives in he_AllocTimedFlagAction.c and is registered for kind 0x10 in he_RegisterActionHandlers.c.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLDDETL 0x00545510, same size (656 bytes); no GOLD entry in the function table.

### [Office audit event (action 125)](machines/actions/action-office-audit.md)

- Per holder (not modeled as states): skipped when the holder's entity_state is 3; each entity whose +0x168 record points at the holder gets cm_RequestCopyEntityData(holder, entity, -(random(3 * rank) + 3 * rank), 1); a holder of kind 6 or 7 with at least one such entity gets message 0x10bd or 0x10bf.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00551fc0 and GOLDDETL 0x005403f0 have the same size (715 bytes).

### [Pacht (lease auction) announcement action](machines/actions/action-pacht.md)

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- he_RunPacht is SIZE_MISMATCH in all three editions (826 bytes each); states, guards and state writes were read from GOLDTL 0x00554b90. The C body agrees with the native control flow.
- The function does not test pending_command_id, although it stores the command id of cm_SendSetHE there.
- The function writes -1 itself; the cancel event stands for an outside writer of -1. -2 is not handled.
- The staged packet's receiver (the lease bidding itself) is outside this file.

### [Pakt mit dem Tod (death pact) collector walk, action 0x8a](machines/actions/action-death-pact.md)

- he_RunDeathPact is NEAR_MATCHING and he_StartDeathPact is SIZE_MISMATCH in GoldTL. Both were read from the GoldTL disassembly; the control flow, every write to +0x70 and every call agree with the C bodies.
- States 1 and 2 loop once per collected building: state 2 decrements action_state back to 1 while +0xb4[idx] is nonzero and idx < 5.
- State 2 repeats the actor lookup and writes -1 if it fails. The function entry already frees the record in that case, so this path is not modelled.
- The prompt for a human victim is a separate record of kind 0x8b, see action-death-pact-prompt. Accepting sets bit 1 of the victim's field +0x1cc through cm_RequestChangeBits, which is the bit tested in victim_can_pay.
- GOLDDETL (0x0055eda0) uses the same code with different data addresses. No GOLD row for he_RunDeathPact exists in the function table.
- Another slice part documents the create handler separately as he-start-death-pact.

### [Pakt mit dem Tod (death pact) debt collection, action 0x8e](machines/actions/action-death-pact-collection.md)

- The handler returns without doing anything when action_state < -2 or > 0 (he_RunDeathPactCollection.c:18-23). No writer of such a value was found in the files read, so those states are not modelled.
- On the health penalty path he_FreeAction is called twice (lines 48 and 51). The second call runs on the zeroed record and decrements he_ActiveActionCount a second time.
- The code that creates the 0x8e request was not located in this slice part.
- GOLDDETL 0x0055ffe0 is the same function. No GOLD row exists in the function table.

### [Pakt mit dem Tod (death pact) payment prompt, action 0x8b](machines/actions/action-death-pact-prompt.md)

- GOLD (0x00570fc0) accepts on d2_DialogButtonAction == 0, GoldTL and GoldDETL on 2 (DEATH_PACT_ACCEPT in the source). The model uses the GoldTL value.
- he_StartDeathPactPrompt is defined in he_AcceptDeathPactPayment.c.
- The creating request (he_RunDeathPact, 0x005791ca) sets flags to 9. Bit 8 puts the record into he_ActiveActions and excludes it from he_RunDueActions ((flags & 0x18) == 0 test), so +0x52 acts only as the answer deadline.

### [Pamphlet: create decision (kind 0x35)](machines/actions/he-start-pamphlet.md)

- Create handler registered for action kind 0x35; the per-step handler is he_RunAction53, which owns the states after this decision.
- What special object 0x15c is has not been checked in this slice.

### [Plague event (action 89)](machines/actions/action-plague-event.md)

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- Infection step in state 2 (only when the building has an owner slot): the residents of kind 0 in the building are listed (16 at most); a random share of them, at least one, goes through gm_ApplyPlagueInfection; a kind 1 entity in the building is infected with chance 1 in 8 and the owner with 1 in 256; he_NotifyPlagueInfection runs when anyone was hit and he_ResolveAccidentOutcome for each score below the global at g_6640b4.
- The 's2 -> s3' transition folds the case 'origin does not resolve' (cm_SendSetHE(-1)) into the following s3 tick.
- The function writes -1 itself; -2 and outside writes of -1 are the cancel event.
- GOLDTL 0x005522d0 is RELOC. GOLDDETL 0x00538680 has the same size (1740 bytes) but status SIZE_MISMATCH; it was not disassembled. No GOLD entry for he_RunPlagueEvent; he_RunPlagueSpread exists in all three editions with 652 bytes.

### [Player character death animation, action 0x71](machines/actions/action-death-animation.md)

- has_object only selects whether the collapse animation is queued in state 2; both paths go to state 3. It is declared for documentation and does not gate a transition.
- Kind 0x71 is not in the list of he_CancelInvalidBuildingAction, so the cancel event fires only when the owner slot no longer matches or has entity type 0xf.
- GOLD 0x00565e00 and GOLDDETL 0x00554170 are the same function (428 bytes each).

### [Politicians simulation (action 122)](machines/actions/action-politicians.md)

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files). Here every tick ends with cm_SendSetHE(0), which also carries the changed due time and slot payload.
- The two working states are one native state (action_state 0); they differ in the test f_56 >= 0x11.
- The per-slot behavior is in gm_SimulatePoliticians.c and he_ReturnPoliticianFromJob.c, which were not modeled here.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x00551dc0 and GOLDDETL 0x005401f0 have the same size (396 bytes).

### [Pranger (pillory), kind 0x5c (HE_PRANGER): daily loss of action points](machines/actions/action-periodic-ap-drain.md)

- The loop ends when the decremented counter equals 0, so a start value of 0 or less never ends by itself.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
- GOLD 0x005492d0 and GOLDDETL 0x005376e0 have the same size (137 bytes).
- The third argument of he_RegisterApEvent is the change of action points, the fourth the money. This handler passes (-f_ac, 0), so the pillory costs no money. The sum is applied at the start of the round (main_RundenBeginn.c:145).

### [Pregnancy counter (+0xac in state 1)](machines/actions/action-child-birth-gestation.md)

- The same float holds the conception value in state 0. It is reset to 0 on both state changes.

### [Produktion (workshop production) action](machines/actions/action-produktion.md)

- he_RunProduktion is NEAR_MATCHING in all three client editions (3816 bytes), so states, state writes and guards were confirmed in the GOLDTL native code: dispatch at 0x5718d3 (action_state + 2, jump table at 0x572744 with 5 entries for -2..2). The C body in he_RunProduktion.c agrees with the control flow that was checked.
- Not verified instruction by instruction: the floating point output formula (0x571d9f to 0x572063 and 0x5722ea to 0x57234e). Its inputs and the calls around it match the C.
- he_AllocProduktion is the creation handler for kind 4 (he_RegisterCoreActionHandlers.c:50).
- Kind 4 is not on he_CancelInvalidBuildingAction's health list, so only an owner mismatch or house type 0xf cancels it.
- The header comment in he_RunProduktion.c says the original event type and its allocation remain unresolved.

### [Produktion hourly efficiency refresh counter](machines/actions/action-produktion-efficiency-refresh.md)

- Native evidence: test `cmp byte ptr [ebp + 0xd0], 0x3c; jb` at 0x571e44, reset at 0x571ff0, add at 0x57201e. The per-worker factors are taken from the C body, whose calls match the native call sequence between 0x571e51 and 0x571fe2; the floating point constants were not checked one by one.
- This counter runs inside state 1 of action-produktion. That state's `machine` link points to action-produktion-work-cycle, so this machine is linked through its parent only.

### [Produktion work cycle and stall flag](machines/actions/action-produktion-work-cycle.md)

- he_RunProduktion is NEAR_MATCHING in all three client editions (3816 bytes), so states, state writes and guards were confirmed in the GOLDTL native code: dispatch at 0x5718d3 (action_state + 2, jump table at 0x572744 with 5 entries for -2..2). The C body in he_RunProduktion.c agrees with the control flow that was checked.
- A finished command (status 1) leaves its id in +0xc4. The id is replaced by the next ProdObjekt command; until then it suppresses the SellObjekt call at 0x572581.
- gm_eval_SlotVoll's return convention is taken from use only: 0 leads to the two storage messages. The German texts 0x1bb2 to 0x1bb4 were not read.
- The failed-command path checks only the two slot conditions, not the ingredients; a failure with store_problem 3 reaches the reason-8 branch.

### [Pruegel (hired beating) action](machines/actions/action-pruegel.md)

- Case 3 (he_RunPruegel.c:182) starts the walk back to +0x10 and advances to 4, but nothing in he_RunPruegel writes 3: states 1 and 7 go straight to 4, so the walk home is started from state 9 only. State 3 is left out of the machine because it is unreachable. State 6 has no case.
- States 2, 5 and 9 have no due-time test of their own; they only move +0x52 forward. he_RunDueActions (he_RunDueActions.c:22) calls a handler only when gm_GameTime is past the record's due time at +0x52, so those writes set the delay until the next tick. That gate is not modelled here.
- The pre-switch check treats +0xc8 == 0 as unset but the -1/-2 case only skips cm_RequestKillSpieler for -1, so a 0 id is passed to cm_RequestKillSpieler. fighter_killed approximates this.
- he_AllocPruegelAction (creation handler for kind 0x1a) sets +0xc8 = -1, queues the thug allocation and picks the destination building +0xd0.
- GOLD 0x0055a980 and GOLDDETL 0x00548d70 have the same size (2104) and status RELOC.
- gm_ModifyHealth changes entity field +0x194, the action points (0 to 50, main_RundenBeginn.c adds 4 plus a personal bonus each round), not the life of the character; the word Health in its name is wrong.

### [Question for the kind 0x7f offer (action 126)](machines/actions/action-meisterpruefung-notice-prompt.md)

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source). GOLD 0x005522e0 is 355 bytes, GOLDTL and GOLDDETL 358.
- The accept branch writes through the pointer returned by he_StartHandlungSearch without a null check. he_RunAction0x7f creates this prompt and stores its own serial in f_b0, so the search returns that kind 0x7f record.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.

### [Random journeyman (Geselle) hire action](machines/actions/action-hire-journeyman.md)

- After the he_FreeAction at he_RunHireJourneymanAction.c:31 the function continues into the second test. If the target is missing while action_state is 0 and the command has completed, he_FreeAction runs a second time at line 65 and io_FormatTextBuffer receives a null target. The machine shows one free.
- action_state -1 is not tested: with -1 the function only reschedules itself.
- he_AllocRndGeselle sets the first wake-up to now + 6 minutes and calls cm_RequestAssignWorker(building, 0, prototype role +0x22f, 0). It frees the record when the building is missing but then continues with a null building pointer (he_AllocRndGeselle.c:22).
- he_RunHireJourneymanAction.c carries only the GOLDDETL annotation; functions.tsv lists GOLD 0x005481e0, GOLDDETL 0x005365f0, GOLDTL 0x00550150, all RELOC.

### [Raubritter (robber knight) event timer, kind 0x51 (HE_EVT_RAUBRITTER)](machines/actions/he-step-action-timer.md)

- Any other action_state value (including -1) makes the function return that value and do nothing. No code in this file writes such a value.
- Registered in he_RegisterEventHandlers.c:156 as the run handler of kind 81 with he_StartRaubritter as start handler.

### [Raubzug (robbery raid) action](machines/actions/action-raubzug.md)

- he_RunRaubzug is SIZE_MISMATCH in GOLDTL (3556 bytes), so the machine was read from the native code: dispatch at 0x56ef21 (action_state + 2, jump table at 0x56fc44 with 8 entries for -2..5), every write to +0x70 (0x56efe7, 0x56f084, 0x56f184, 0x56f236, 0x56f313, 0x56f337, 0x56f360, 0x56fb6e) and every branch that leads to he_FreeAction. The C body in he_RunRaubzug.c agrees with that control flow. The arithmetic inside the state 5 loot loop (0x56f858 to 0x56f958) was checked only at call level.
- No state tests the due time in this function; the states only write +0x52. he_RunDueActions (he_RunDueActions.c:22) calls a handler only when gm_GameTime is past +0x52, so each write sets the delay until the next tick. That gate is not modelled here.
- In state 2, when the target building is missing, the native code still runs the actor loop with a null building pointer (0x56f1bc).
- GOLD 0x00566ad0 is 12 bytes larger (3568) and also SIZE_MISMATCH; it was not disassembled. GOLDDETL 0x00554e40 has the same size as GOLDTL.
- he_InitRaubzug is the creation handler for kind 0x75 (he_RegisterActionHandlers.c:267).

### [Razzia (raid on a building) action](machines/actions/action-razzia.md)

- cm_SendSetHE(n, e) queues packet 0x1d; cm_ExSetHE (command.c:5550, GOLDTL 0x004c9340) later writes action_state = n and copies the times and the 0xa0 payload bytes. Transitions that send SetHE are drawn as immediate; in the game the new state appears when the command runs, and the pending-command test blocks calls until then.
- Cases 0 and 2 test `!e[0x78] & 2`, which is always 0, so non-driver instances also run those cases. Cases 1, 3 and -1 test `!(e[0x78] & 2)` correctly. This matches the native code (status RELOC).
- On a cancelled driver record the code overwrites -2 with 1 before the pending-command test. If a command is pending, that call returns with state 1 stored and the local n lost, so the later state 1 call sends SetHE(-1) instead of freeing directly. The sm2 self loop approximates this.
- States 4 and 5 are not guarded by the driver flag.
- he_RunDueActions (he_RunDueActions.c:22) calls a handler only when gm_GameTime is past the due time at +0x52; the +0x52 writes listed in the transitions are the delays until the next tick. That gate is not modelled here.
- he_StartRazzia (creation handler): on the driver, when the target building is missing it sends SetHE(-1) and then still sends SetHE(0); pending_command_id keeps only the second command id.
- In state 3 the target building pointer is used without a null check.
- GOLD 0x00546410 and GOLDDETL 0x00534830 have the same size (2676) and status RELOC. The C reads gm_AllEntitiesControllable in all editions.

### [Razzia: create decision (kind 0x44)](machines/actions/he-start-razzia.md)

- Create handler registered for action kind 0x44; the per-step handler is he_RunRazzia, which owns the states after this decision.
- Lines 30 to 37: the missing-building branch has no return, so both cm_SendSetHE(-1) and cm_SendSetHE(0) are sent, in that order. Which one he_RunRazzia sees last depends on command processing outside this file.
- The meaning of flags & 2 is not established in this file.

### [Rohstoffsuchen (raw material search) action](machines/actions/action-rohstoffsuchen.md)

- he_RunRohstoffsuchen is SIZE_MISMATCH in GOLDTL and GOLDDETL (0x0055f600), so the run transitions were read from the GOLDTL disassembly. Its control flow agrees with the C body.
- The yield is a float in the game. The simulator keeps it as an integer scaled by 6000 (minutes times percent).
- The return value of gm_eval_SlotVoll is used as the delivered amount. The simulator assumes it equals the yield when the store has room; a partial amount was not checked.
- The code that writes -2 into action_state is outside these functions; the cancel event stands for it. A -1 written from outside is handled like the internal -1.
- The run handler has no ADDRESS annotation for GOLD and functions.tsv lists none.

### [Sabotage action](machines/actions/action-sabotage.md)

- he_RunSabotage is NEAR_MATCHING in GOLDTL and GOLDDETL (0x00547550), so every transition was read from the GOLDTL disassembly (jump table at 0x00562158, index action_state + 2, range -2 to 8).
- Difference from the C body: in state 4 the native code jumps to the failure block when gm_HasActiveSpecialObject(owner, 0x2c0) is nonzero (0x005618d1), also after a won duel. The C body falls through to the success tail in that case. The machine follows the native code.
- In the protected case state 4 still advances to state 5, so the explosion step and the kind 0x4f event record follow. This is what the native code does (0x00561b4d); the effect of that record on a protected building was not traced.
- State 5 has a second effect branch for +0xc2 != 0 (random dummy_TUER, dummy_FAHNE or dummy_RAUCH_0 anchor). It is unreachable because the state is left as soon as +0xc2 >= 1 (0x00561c33).
- Only state 4 compares +0x52 with the game time. The other waits rely on the scheduler honoring +0x52, which is outside this function.
- States 3 (to 4), 5 and 6 do not test the saboteur's arrival before acting; state 4 uses the time at +0x52 left by state 2.
- The handler of the kind 0x4f event record (building damage) is outside this slice part.
- he_ScheduleSabotage carries only a GOLDDETL ADDRESS annotation in its file; functions.tsv lists GOLD 0x005590c0, GOLDTL 0x005612e0 and GOLDDETL 0x005474b0, all RELOC. he_RunSabotage has no GOLD entry.

### [Sabotage explosion pass counter (+0xc2)](machines/actions/action-sabotage-effect-counter.md)

- Values above 1 are never written, because state 5 is left when the counter is 1.

### [Schutzgeld (protection money) action](machines/actions/action-schutzgeld.md)

- he_RunSchutzgeld is NEAR_MATCHING in GOLDTL and GOLDDETL (0x00539840). States, state writes and guards were confirmed in the GOLDTL disassembly (jump table at 0x00553c48 for states 1 to 4) and agree with the C body.
- The run handler never compares +0x52 with the game time. It only sets it, so the waits depend on the scheduler honoring +0x52; that scheduler is outside this slice part.
- With answer 1 from the dialog, both he_RunSchutzgeldDialog (line 90) and state 3 (0x00553875) request the currency transfer and the bit change. Whether the second request has an effect was not checked.
- If the dialog expires unanswered, f_b8 stays 2 and state 3 posts text 0x1a8f.
- The meaning of record flags 2 and 4 (+0x78) is not visible in these functions.
- he_InitSchutzgeld carries only a GOLDDETL ADDRESS annotation in its file; functions.tsv lists GOLD 0x0054b3c0, GOLDTL 0x00553420 and GOLDDETL 0x005397d0, all RELOC. he_RunSchutzgeld has no GOLD entry.

### [Schutzgeld (protection money) answer dialog](machines/actions/he-run-schutzgeld-dialog.md)

- The cancel and missing-demand path at line 49 calls he_FreeAction and then falls into the switch without a return. With state -1 or -2 the switch default returns. With a missing demand and state 0 or 1 the code would continue on the freed record; the machine models the free only.
- Line 85 and 102 write action_state = 3 on the dialog record itself just before it is freed. The value has no handler.
- In single player (nt_ClientSocket == -1) the due time copied to the demand is the current game time with word +4 set to 6 and the dword at +6 cleared.
- The demanding action is modeled in action-schutzgeld and action-schutzgeld-answer.

### [Schutzgeld answer field (f_b8)](machines/actions/action-schutzgeld-answer.md)

- The dialog handler does not check the current value of f_b8 before writing it; the b2 source state reflects the only path on which the dialog is created.

### [Sensenmann (grim reaper) flight step](machines/actions/he-step-sensenmann-move.md)

- he_StepSensenmannMove is NEAR_MATCHING in all three editions. The branches and return values were read from the GOLDTL disassembly at 0x00558680; the C body shows the same control flow.
- The function keeps no state variable of its own; the states here are the four outcomes of a call. The caller EvtSensenmann (src/Develop/Units/d3/EvtSensenmann.c) owns action_state and is outside this chunk, so this machine is not linked from it.
- GOLD tests model field +0x10 instead of +0x318 (SENSEN_MODEL_READY_OFF).

### [Side change of city entities](machines/actions/he-run-side-change.md)

- The per-pass target is computed at 0x0055a977 to 0x0055a9d0 as: f_ac if ceil(f_ac + f_b0) > f_ac, otherwise ceil(f_ac + f_b0). The guard before it requires f_b0 > 0, so the target always equals f_ac and the first full pass sets f_ac to 0. The next call then frees the record. The C body at he_RunSideChange.c:46 writes the same comparison.
- The function is SIZE_MISMATCH in GOLD, GOLDTL and GOLDDETL (538 bytes each). Only the GoldTL bytes were read.
- The field delta written per entity is one byte at offset 0xc with the value 1 - f_b4.

### [Special offices daily cycle (Amt = office)](machines/actions/he-run-special-offices.md)

- The handler has no cancel case and never frees the record.
- The create handler he_InitSpecialOffices is not covered by this machine. The meaning of the sim_SetSyncParams arguments (probably hour and minute of day) was not traced.

### [Spende (donation) request, kind 0x54 (HE_EVT_SPENDE)](machines/actions/action-meisterpruefung-prompt.md)

- State 0 does not check that d2_CreateActionPopupSlot produced a slot before it reads +0x74.
- There is no deadline: the prompt waits until a button is pressed.
- The accept value is 2 in all editions of this function. GOLDDETL 0x00536bd0, same size (406 bytes); no GOLD entry in the function table.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.

### [Spionage (spy) job](machines/actions/he-run-spionage.md)

- Allowed target categories in state 1: bits of mask 0xa7fcc3a6 for categories 0 to 31, and category 0x20.
- In state 3 a missing spy record skips the arrival test and the report is still posted (line 188).
- The create handler he_InitSpionage is not covered by this machine. he_RunSpyKillerCheck (assassin action) can end this action by sending state -1.
- GOLD 0x0055a280 and GOLDDETL 0x00548670 are RELOC with the same size.

### [Stammtisch (regulars' table) campaign meeting, kind 42](machines/actions/action-election-campaign.md)

- Status of he_RunElectionCampaign is SIZE_MISMATCH in GOLD (0x00542340), GOLDTL (0x0054a210) and GOLDDETL (0x005306f0), all 897 bytes. The machine was read from the GOLDTL disassembly; the C body shows the same control flow.
- This function never writes action_state. The -1 and -2 values come from outside; the cancel event stands for that.
- With owner_valid the native code tests +0xc0 == 1 and treats every other value as the running phase. Only 0 and 1 are written by this function and he_StartElectionCampaign.
- he_StartElectionCampaign returns without initialising anything when flags & 4 is set (he_StartElectionCampaign.c:15). Otherwise it sets +0xc0 = 1 (line 24), +0x52 = now + 1 hour, +0xb0 = now + 24 hours and stores the cm_SendSetHE(0, action) command id in pending_command_id.
- The sign convention of gm_GetElapsedMinutes was not checked; deadline_open is the raw test result > 0.

### [Streife (patrol) action, kind 0x43 (HE_STREIFE)](machines/actions/he-update-robbery-action.md)

- The file and function are named he_UpdateRobberyAction, but the handler is registered for kind 67 together with he_InitStreife (he_RegisterEventHandlers.c:134) and all its strings say Streife (patrol).
- A -2 abort is handled by running state 1 with a flag that frees the record before the payment. If +0xd4 is set at that moment the abort is lost: the function overwrites action_state with 0x400 first (lines 79 to 85).
- The source of he_InitStreife carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0054d840 as RELOC.
- The sprintf calls that build GOTO_START, GOTO_TARGET and GOTO_NEXT texts have no consumer in the function.

### [Streife (patrol) selection redirect scan](machines/actions/action-streife-redirect-scan.md)

- he_RedirectStreifeSelection is SIZE_MISMATCH in all three client editions. The GOLDTL native code at 0x00531320 (757 bytes) was read in full and agrees with the C body in every branch. GOLD (0x0052bbf0) and GOLDDETL (0x00519ca0) were not read; the C source differs between editions only in the scan table addresses.
- The scan state is a local variable; nothing persists between calls except the cleared selection flags and the edited member slots of the Streife action.
- In state 0x43 a row must have the stored first group. That group is only stored by the collecting branch, where it differs from the target group, so the walk branch of state 0x43 (0x0053153a) can only run when the stored group is still 0 and he_StreifeTargetGroup is 0 too. The machine keeps the branch because the code has it.
- The Streife action itself (kind 0x43, he_InitStreife and he_UpdateRobberyAction) is documented by its own machine.

### [Streife waypoint cursor](machines/actions/he-update-robbery-action-waypoints.md)

- The cursor also advances when the waypoint building no longer exists (line 233 runs before the null test at line 234).

### [Studium (university study), kind 0x5f (HE_UNI)](machines/actions/action-ap-trait.md)

- States 0 and 1 are written directly into the record (he_RunApTraitAction.c:57); only the cancel value -1 goes through cm_SendSetHE.
- The return value of cm_SendSetHE(-1) is not stored in the run handler, so the next dispatch is not gated on that command.
- The study dialogs d2_RunStudiumDialog.c and d2_RunStudiumOfferDialog.c create the record: the student is the owner, +0xac the local player, +0xb4 the fee and +0xb8 and +0xb9 the two chosen skills.

### [Studium (university study): day counter (+0xba)](machines/actions/action-ap-trait-rounds.md)

- When the payer is missing the counter is not touched and the action cancels itself.

### [Talent gain of a player character](machines/actions/he-run-talent-boost.md)

- f_ac bytes: 0 = base gain, 1 = random range subtracted, 2 = talent index (byte at slot +0x80 + index).
- The create handler he_AllocTalentBoost is not covered by this machine.

### [Taschendieb (pickpocket) round](machines/actions/he-run-taschendieb.md)

- A cancel request (-1) has no special handling: line 92 overwrites action_state with 0 or 1 on the next call.
- In state 0 the thief acts only if the field at +0x128 of its character instance is 0 (line 103). A busy thief skips the turn; this is folded into the last transition.
- The victim search loop at lines 126 to 144 is written as one compound condition; its exact accept and reject order was taken from the C body (RELOC in GOLDTL and GOLDDETL).

### [Timed smoke or sparkle effect on a building](machines/actions/he-run-timed-effect-action.md)

- The create handler he_AllocSmokeEffect is not covered by this machine.
- Only GOLDDETL is annotated in the file; functions.tsv lists GOLD 0x0054ff30, GOLDTL 0x00557fe0 and GOLDDETL 0x0053e340 as RELOC.

### [Title grant announcement (Titel = title)](machines/actions/he-run-title-grant-event.md)

- GOLDTL 0x00554f00 and GOLDDETL 0x0053b2b0 are SIZE_MISMATCH (1335 bytes). The control flow of the GoldTL bytes was read in full for the gates, the cancel path, state 1 and the state 0 popup and state write; it agrees with he_RunTitleGrantEvent.c. The sound selection inside state 0 (0x005550a6 to 0x005553f2) was compared against the C body by string references only.
- In state 0 an existing popup (slot pointer set) is reused instead of created.
- The create handler he_InitAction0x69 is not covered by this machine.

### [Trade cart route step](machines/actions/action-trade-cart-route-step.md)

- he_ProcessTradeCartRoute is NEAR_MATCHING in GOLDTL and GOLDDETL and SIZE_MISMATCH in GOLD. The GOLDTL native code at 0x005705a0 (718 bytes) was read in full; its branches, constants and calls agree with the C body. The GOLD build (0x005681f0, 960 bytes) was not read and may differ.
- The new route index is not written locally. It is sent with cm_SendSetAttribute and applied by the command; the machine applies it at once.
- The dwell counter is incremented and stored before the comparison, and reset to 0 when it reaches the pattern value. After a reset without arrival the next visit counts from 0 again.
- The repair path runs before the route lookup, so a worn cart gets a repair request on every sweep until its condition is at or above the rolled threshold (40 to 71).

### [Trade cart route supervisor (action 0xa6)](machines/actions/action-route-supervisor.md)

- he_RunRouteSupervisor lives in he_ProcessTradeCartRoute.c and is RELOC in GOLDTL and GOLDDETL. functions.tsv has no GOLD row for it or for he_StartTradeCartRoutes.
- States below -2 and above 0 are ignored: the handler returns without freeing or sweeping.
- The create handler stores 6 in the word at +0x56 and 0 at +0x58, which are parts of the 14-byte due_time, so the first due time is not simply 'now'. The exact field meaning inside the timestamp is not established here.

### [Trainieren (skill training) job](machines/actions/he-run-trainieren-skill.md)

- The create handler he_InitTrainieren is not covered by this machine.
- GOLD 0x00558c90 and GOLDDETL 0x00547080 are RELOC with the same size.

### [Transport action (kind 0x0f)](machines/actions/he-run-transport.md)

- he_RunTransport is NEAR_MATCHING in GOLDTL. The whole control flow was compared with the native code at 0x0055ea30 (jump table at 0x0055f1c4, index action_state + 2) and agrees with the C body; transitions carry native addresses.
- No code that requests state 2 was found in he_RunTransport, the four steppers or he_AllocTransport. The steppers go from 1 straight to 3.
- s2 has no inbound transition in the code that was read. It is kept in the state list with its outbound transition and is entered in this model through the 'enter-s2' event, which stands for an unknown outside writer.
- In state -2 with +0xc4 equal to none of the three ids the function returns without a state change.
- Editions: GOLDDETL 0x00544c40 is SIZE_MISMATCH and uses fixed addresses for the same globals. GOLD has GOLD.he_RunTransport.c at 0x00556850, a STUB that was not used as evidence.
- he_AllocTransport (handler pair registered for kind 0x0f in he_RegisterActionHandlers.c:116) frees the record at once when origin, transporter or destination do not resolve. Only its seeding of +0x52, +0xd0, +0xd4 and +0xe8 was used here; its route selection logic is not modeled.

### [Transport stepper, cart (type 2)](machines/actions/he-step-transport-cart.md)

- The stepper saves d3_CurrentContextIndex and restores it with d3_SelectSceneContext on every path after the transporter lookup.

### [Transport stepper, entry into a Gebaeude (type 4)](machines/actions/he-step-transport-entry.md)

- GOLD 0x005562d0 is 3 bytes shorter than GOLDTL and GOLDDETL (1408 against 1411); the difference was not examined.

### [Transport stepper, Stadt to Stadt (type 3)](machines/actions/he-transport-stadt-stadt.md)

- SIZE_MISMATCH in all three editions (GOLD 0x00555db0, GOLDTL 0x0055df80, GOLDDETL 0x00544190). The branch structure was read from GOLDTL native code and agrees with the C body.
- While in transit, a running character action whose byte +9 is '-' copies its target position (+0x134..+0x13c) into +0xd8..+0xe0 before the busy test (0x0055e214).
- Any other value of +0xc4 makes the function return without effect (0x0055e1ba).

### [Transport tick counter, loss roll and wear roll](machines/actions/he-run-transport-wear-check.md)

- Because he_StepTransportEntry can reset +0xd4 to 0, the loss roll on tick 5 can run more than once for type 4 transports. The wear roll runs once, since +0xf1 stays nonzero.

### [Transport travel tick dispatch by type](machines/actions/he-run-transport-travel-step.md)

- Who writes +0xc8 was not traced; he_AllocTransport is the likely writer but only its field seeding was read.

### [Tutorial event action](machines/actions/he-update-tutorial-event.md)

- The handler has no case for -1 or -2; a cancelled tutorial record is not freed here.
- d2_StepTutorialStateMachine is a UI state machine outside this slice.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0055af40 as RELOC.
- Registered in he_RegisterEventHandlers.c:295.

### [Ueberfall (highway ambush) action (kind 0x48)](machines/actions/he-run-ueberfall.md)

- SIZE_MISMATCH in GOLD 0x005633d0, GOLDTL 0x0056b700 and GOLDDETL 0x00551700. The state dispatch (jump table 0x0056bf74, index action_state + 2), all state writes and all exits were read from GOLDTL native code and agree with the C body.
- The attack roll does not depend on victims being present. Victim selection only fills the packet: when all raiders are within 25000.0 of the point, transport actions (kind 0x0f) of other houses whose cargo value fits a band chosen by +0xe4 * flt_inv_42 (0: 101..499, 1: 201..749, 2: 301..999, 3: 501..1499, 4: 601..1749, 5: above 700), or that are within 1500.0 of the point, are taken, at most 3 and all from the first victim's house. The value bands were compared with the native constants at 0x0056ba20..0x0056ba94.
- A selected transport action gets byte +0xf0 = 1 so that it is not picked again (he_RunUeberfall.c:297). No reset of this flag was found in the files read.
- Without authority, state 1 skips the attack logic and only runs the deadline test.

### [Umland (countryside) patrol action (kind 101)](machines/actions/he-run-umland-patrol.md)

- SIZE_MISMATCH in GOLDTL 0x00554170 and GOLDDETL 0x0053a520; no GOLD address is recorded. All transitions were read from GOLDTL native code (jump table 0x0055474c).
- The rival search asks for actions of kind 0x48 (he_StartHandlungSearch(1, 0, 0x48), 0x005543a1), which is the kind registered for he_RunUeberfall, while this handler is registered for kind 101 (he_RegisterEventHandlers.c:219). Whether the two handler tables share kind numbers was not checked.
- Every state body first copies gm_GameTime to +0x52, so each gm_AddTime delay is relative to the current time.
- The record is allocated by he_AllocMultiActorAction, which belongs to another part of the slice.

### [Unkendunk event action (kind 119)](machines/actions/he-run-unkendunk.md)

- SIZE_MISMATCH in GOLDTL 0x00558220 and GOLDDETL 0x0053e580. The control flow was read from GOLDTL native code and agrees with the C body.
- Values below -2 and above 0 return without effect.
- Allocated by he_AllocUnkendunk (he_RegisterEventHandlers.c:256), which is not covered by this machine.

### [Upgrade dummy action (kind 2): finish a building item upgrade](machines/actions/he-run-upgrade-dummy.md)

- The function has no case for -1 or -2; a cancelled record is not freed here.
- Registered with he_StartUpgradeDummy (he_InitAction0x02.c) for kind 2 in he_RegisterActionHandlers.c:107. The starter is not covered by this machine.
- RELOC in GOLD 0x005540e0, GOLDTL 0x0055c270 and GOLDDETL 0x005424c0.

### [Upgraden action: timed skill training of a character in a Gebaeude](machines/actions/he-run-upgraden.md)

- RELOC in GOLD 0x00571f30, GOLDTL 0x0057a3d0 and GOLDDETL 0x00560230. he_StartUpgraden is RELOC in GOLDTL 0x0057a260 and GOLDDETL 0x005600c0; no GOLD address is recorded for it.
- Other state values return without effect.

### [Vorkommen suchen (search for deposits) job](machines/actions/he-run-suchen.md)

- Only GOLDDETL is annotated in the file; functions.tsv lists GOLD 0x0056a410, GOLDTL 0x005727f0 and GOLDDETL 0x00558780 as RELOC with 496 bytes each.

### [Watch for Meisterpruefung (master's exam) readiness, kind 0x7c](machines/actions/action-entity-fatigue.md)

- GOLDTL 0x0056fcb0 and GOLDDETL 0x00555c70 are RELOC. There is no GOLD row for this function in functions.tsv.
- The function is registered for kind 0x7c (he_RegisterActionHandlers.c:271). Kind 0x25 is registered to he_InitMeisterpruefungNotice / he_RunMeisterpruefungNotice (he_RegisterActionHandlers.c:179). The comment about dozing in the C file does not match the code.
- Bit 31 of slot +0x1c8 is cleared in he_RunMeisterpruefungPassed. The event bit-cleared stands for it.
- action_state values above 0 and below -2 make the handler return without doing anything. he_InitAction0x7c sets +0x52 to now + 20 minutes (he_InitAction0x7c.c:10).

### [Werbung (courtship) action 0x41](machines/actions/action-courtship.md)

- he_RunCourtship is SIZE_MISMATCH in GOLDTL and GOLDDETL. The entry checks, the jump table at 0x0054d790, every cm_SendSetHE mode and the writes to +0xb8..+0xbb were checked against the GOLDTL disassembly at 0x0054ca10. They agree with the C body in he_RunCourtship.c.
- States 2 and 3 are jump table entries that return (after pending_command_id was reset to -1). No writer of 2 or 3 was found in he_RunCourtship or he_StartCourtship.
- GOLD has its own copy, he_StepCourtshipAction (0x00544a90, 3488 bytes, status STUB, file he_StepCourtshipAction.c). Its C shows the same states and modes but was not verified against GOLD native code.
- gm_CanCourtEntity returns -0x400 (an entity is missing), -0x401 (suitor dead), -0x402 (target dead), -0x403 (target has another spouse entry), -0x404 (suitor has another spouse entry), -0x405 or -0x406 (suitor or target field +0x1b1 above 0), else 1 when the effective role levels differ by less than 6 and 0 otherwise. -0x404 is not tested by the handler and takes the same path as any other unlisted value: the step counter is compared without being advanced.
- The meaning of entity_state 5 and 6 (entity field +2) is inferred from use only: 6 receives the text messages, 5 gets the random step bonus.
- flags & 2 is tested by he_StartCourtship and by the cleanup path; its exact meaning (record created on this peer) is not established here.

### [Wirbelsturm (whirlwind) event, kind 0x50](machines/actions/he-run-weather-storm.md)

- RELOC in GOLD, GOLDTL (0x0056da20, start 0x0056d8c0) and GOLDDETL.
- he_StartWeatherStorm indexes its candidate list with gm_RandomMod(n) without testing n for 0.
- The cancel event is modeled from every state including the new record; in the code it only matters once the Run handler is called.

### [Worker quits action (kind 0x33, HE_PERSONAL_KUENDIGEN)](machines/actions/he-run-worker-quit-action.md)

- Editions: GOLD 0x0055e450 and GOLDTL 0x00566700 are 531 bytes and fall back to he_PostEntityMessage when the workplace has no primary slot. GOLDDETL 0x0054c810 is 458 bytes and always calls he_MessageBoxQuickjump with the primary slot (he_RunWorkerQuitAction.c:88).

### [Worker steals from the workplace action (kind 0x34)](machines/actions/he-run-worker-steal-action.md)

- RELOC in GOLD 0x0055e670, GOLDTL 0x00566950 and GOLDDETL 0x0054c9e0.
- The item list buffer holds 32 pointers and the fill loop has no bound (he_RunWorkerStealAction.c:60).

### [Zigeuner Betteln (begging tour), action 0xa1: travelling circus troupe](machines/actions/he-update-event0a1.md)

- The function writes action_state directly and sets the due time at +0x52 itself; it does not use cm_SendSetHE.
- Start handler he_InitEvent0a1 (he_RegisterZigeunerHandlers.c:23) belongs to another part.

### [Zigeuner effect dispatch (he_DispatchZigeunerEvent)](machines/actions/action-zigeuner-event-dispatch.md)

- The six effect functions were not read for this machine; their descriptions come from their names only.

### [Zigeuner event 0x9e: two-step transfer of action points](machines/actions/he-update-event09e.md)

- The transfer is skipped when the source field +0x194 is 0. The receiver (+0xac) is optional.
- Start handler he_InitEvent09e (he_RegisterZigeunerHandlers.c:20) belongs to another part; it sets the first due time with gm_AddTime(0x18, 0, 0) (24 hours).
- The reading of this effect as a life link between two characters is inferred from the transfer of action points and the Zigeuner handler registration. No text id or string names the effect, so its in-game name is unknown.

### [Zigeuner event 0xa0: circus theatre performance](machines/actions/he-update-event0a0.md)

- Start handler he_InitEvent0a0 (he_RegisterZigeunerHandlers.c:22) belongs to another part.

### [Zigeuner event 0xa3: recurring loss of action points](machines/actions/he-update-event0a3.md)

- The source file carries ADDRESS annotations for GOLDDETL and GOLD only; functions.tsv lists GOLDTL 0x0057d9e0 as RELOC.
- Start handler he_InitEvent0a3 (he_RegisterZigeunerHandlers.c:24) belongs to another part.
- The reading of this effect as a curse or poison is inferred from the repeated loss of action points and the Zigeuner handler registration. No text id or string names the effect, so its in-game name is unknown.

### [Zigeuner event 0xa4: random reward](machines/actions/he-update-event0a4.md)

- action_state is only tested against -1 and -2; the handler never advances it.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0057dba0 as RELOC.

### [Active method stack](machines/ai/ai-active-method-stack.md)

- Push and pop have no bounds check. Pop on an empty stack would make the count negative; the only caller pairs every push with a pop.
- The stack address differs per edition: GOLD 0xf86900, GOLDTL 0x100af80, GOLDDETL 0xfb2ac0.

### [AI card swap in the tavern card game](machines/ai/ai-card-game-turn.md)

- The variable 'move' is not reset between the two seats (ai_PlayCardGameTurn.c:35), so when the second seat decides to keep its hand, the first seat's move is applied to it again. The function is RELOC matched in all editions (GOLD 0x004a77e0, GOLDDETL 0x00495c50). The model handles one seat and does not carry the stale value.
- The suit counting loop overwrites the first four rank counts (ai_PlayCardGameTurn.c:69); the counts are not used afterwards.
- Strategy 3 reads like a deliberately weak player. Whether the strategies map to difficulty or to NPC character was not established.
- The surrounding round is documented in game-rules/card-game-round (state 6, AI turn).

### [AI decision: choose and run one method](machines/ai/ai-decision-cycle.md)

- Scheduling (ai-entity-turn-scheduler) and the rest of the turn, that is hiring masters and the feud update (ai-entity-turn), are documented separately and only named here.
- The decision has no explicit cancel step. A plan is dropped only by being overwritten in the next selection; ai_SelectEntityMethod skips the method whose id equals saved_method, so the same step is not planned twice in a row.
- ai_UpdateEntityTurn reads the byte at +0x132 as the state compared before and after selection. In ENTITY_RECORD that offset is not named consistently (one view calls +0x131 current_method and +0x132 saved_method, the other places current_method at +0x131). The guard is modeled as 'pick changed or method flag 0x200'.
- A start routine that lacks a prerequisite asks the other methods for help, see ai-sub-method-selection.

### [AI dice roll in the Wirtshaus dice game](machines/ai/ai-wirtshaus-dice.md)

- SIZE_MISMATCH in all editions (GOLD 0x00493410, GOLDTL 0x004929e0, GOLDDETL 0x00481890). The GOLDTL disassembly confirms the two seat tests, the skill tier cap at 4, the three table lookups of the opening roll, the triple test, the three bonus styles and the sum bounds 12/6, 13/5, 14/4.
- The skill thresholds (0.8888, 0.5555, 0.3333 and 0.66, 0.44) and the rare bonus odds (1 in 16, 1 in 4, 1 in 8) come from the C body; the native float compares were not decoded.
- Each die is drawn from a cumulative probability row of the table at 0x6641e8 (6 floats per skill tier). The table contents were not read.
- Which sum the dice game rewards (high or target value) is defined by game-rules/dice-game-state; the nudges aim at the middle range.
- If the player is neither seat of the game the function writes through the player pointer itself (ai_RollWirtshausDice.c:35).

### [AI Ehrerbietung (pick)](machines/ai/ai-start-ehrerbietung.md)

- The callback returns 0x45, the id of Verfluchen, while it accepts parent id 0x47 (line 36 against line 64). It is registered in ai_RegisterSocialMethods.c:155 with ai_RunEhrerbietung. With saved_method 0x45 ai_RunSelectedMethod would call the run callback of method 0x45. This is what the matched code does.
- The target search runs for the first matching building only; a failed search returns 0 without trying other buildings.

### [AI entity decision turn](machines/ai/ai-entity-turn.md)

- ai_SelectEntityMethod and ai_RunSelectedMethod form the decision loop documented by the other part of this slice (ai-decision-cycle).
- ai_IsEntityTurnActive is in gm_IsNpcEntityState.c and exists in GOLDTL and GOLDDETL.
- The scan flagged a state write in this file: g_6f0468 is set to the feud target for the duration of the turn and cleared at the end (lines 107 and 116).

### [AI entity drive selection](machines/ai/ai-entity-drives.md)

- Drive names are not in this file. The method ids 2, 3 and 8 are named DummyBeruf, DummyVergnuegen and DummyFortpflanzung, and the Buergermeister callbacks test drives 6, 7 and 9, but a full list of the 13 drives was not established here.
- The scan picks the last maximum because the comparison is >= while walking indices upward (lines 331 and 336). The guard models a tie as won by the challenger only when its index is above the current drive.
- ai_UpdateAllEntityDrives walks all 768 slots (0x65400 bytes of 0x21c) and skips slots whose id word is 0xffff. The GOLD build reads g_slot_table, GOLDTL and GOLDDETL read gm_EntitySlotTable.
- Scores are floats in the game. The machine uses integers and percent for the damping.

### [AI entity turn scheduler](machines/ai/ai-entity-turn-scheduler.md)

- The wrap test at ai_StepEntityTurns.c:224 (cursor == 0x300) can never be true because the cursor is reduced modulo 0x300 in the loop. The hour increment and carry reset behind it are dead code.
- After each visit a local entity with money, or any entity with flag bits 0x3000 at +0x1cc, gets a change request of -11% (v = -x + 0.89 x) on its field +0x24 (lines 212..218). The field is named gold in the C struct; what this deduction represents in the game is not established.
- The debug strings 'Player count: ...' and 'Next Player: %i' are formatted into a local buffer and not shown.
- ai_DifficultyFactor = gm_DifficultyLevel and ai_DifficultyRate = gm_DifficultyLevel * 0.0625 + 0.5 are written on every call, also at night.

### [AI Meister building upkeep purchases](machines/ai/ai-buy-stall-goods.md)

- The function is byte matched (RELOC) in GOLD, GOLDTL and GOLDDETL, so the C body is the evidence. The three editions differ only in the entity table base address.
- The header comment in the C file describes a trade partner pick for a market stall. The code does not do that; this machine follows the code.
- The function name says stall goods, but the purchased object comes from the building prototype's component list and the log tag is "upgrade_meister_ai". Which game objects these ids stand for was not traced.
- The second search pass also returns at line 152 when the prototype has no components.
- gm_GetEntityMood is called with the home building record. The input is named condition here because the repair message carries 100 minus the building byte +0x5c; the helper's own semantics were not checked.

### [AI Meister general trade (request type 0x116)](machines/ai/ai-meister-trade-allgemein.md)

- The control skeleton was read from GOLDTL 0x48b220 to 0x48c5a0: branches, call targets, global references and constant stores. Arithmetic between the branches was read only where a threshold is quoted.
- Differences from ai_MeisterTrade seen in the native code: the surplus step has no halving for building category 0x16 (plain store at 0x48b276), there is no store lane marking step, gm_CollectBuildingStock is called once, and the route step runs over one lane set.
- GOLD holds the function at 0x0048bc70 and GOLDDETL at 0x0047a0f0. Only the GOLDTL body was read.

### [AI Meister trade pass](machines/ai/ai-meister-trade.md)

- The control skeleton of ai_MeisterTrade was read from GOLDTL 0x489a70 to 0x48b216: every branch, call target and global reference. Float comparison senses inside the pricing pass were not decoded instruction by instruction, see ai-meister-trade-price-pass.
- ai_MeisterTrade does not call ai_DispatchMeisterAction or ai_CancelBlockedActions and uses no action context array. It sends its results directly with cm_SendSellObjekt, cm_RequestClearLagerslot, cm_RequestChangeAttribute and cm_SendCopyEntityData.
- Goods tables: ai_ResourceRequests at 0x100b0c0 (0x40 bytes per record, count ai_ResourceCount at 0x100b0a8, flags at +0x3c) and ai_ProductionGoodsPlans at 0x100d0c0 (0x58 bytes per record, count ai_ProductionGoodsCount at 0x100b0ac, flags at +0x54). The trade functions only read the flags: mask 6 (bits 2 and 4) and bit 8 in the staging and pricing steps, bit 2 of a resource request in the cart unload. They write the sell quantity fields (+0x18 and +0x44) and zero requested (+0x14). The flag writers are outside this machine (ai_CollectBuildingGoodsPlan writes 0x24, 0x204, 0x404 and 0x40).
- Native direct callers of ai_MeisterTrade in GOLDTL, found by scanning for call instructions: ai_UpdateMeisterBuilding (0x47eb2e, 0x47eba1), ai_StartMeisterProduction (0x47f672, 0x47f691), ai_RunResourceMaster (0x4802f0, 0x480316), ai_CalcMeisterWache (0x480395), ai_CalcMeisterDiebe (0x4814cb), ai_CalcMeisterRaeuber (0x48242c), ai_PlanMasterProduction (0x483ee5, 0x483f04), ai_RunWorkshopMaster (0x484974, 0x484993). ai_BuyStallGoods is called from the same eight functions. ai_MeisterTradeFernEinkauf and ai_RebalanceCityStock are called only from ai_CalcMeisterLager (0x483168, 0x483175).
- The handler of message kind 0x10 and the meaning of cart byte +0x12 are outside this assignment and were not traced.
- GOLD (0x0048a4c0) and GOLDDETL (0x00478940) carry the same function at other addresses. Only the GOLDTL body was read.

### [AI method 0x11 Wohnsitz bauen](machines/ai/ai-method-wohnsitz-bauen.md)

- ai_StartWohnsitzBauen is SIZE_MISMATCH in GOLDTL and GOLDDETL. Its transitions were read from the GOLDTL decompile at 0x00497ec0. The C body agrees except for the successor loop at ai_StartWohnsitzBauen.c:104..111, where the native is the reference: successors are 4 to 5, 5 to 6, 6 to 7.
- ai_RunWohnsitzBauen (GOLDTL 0x00498470, RELOC) was read from C.
- When the type 6 plan has a site but more than a quarter of the price is missing, the callback does not reject: it goes on to the type 4 plan.
- The upgrade branch for the actor's own decision prices the enlargement with gm_CalcBuildingCost, the requested upgrade with 0.3 * gm_GetTypeProductValue. The run callback always charges 0.3 * gm_GetTypeProductValue.
- House types 4 to 7 and the level byte at prototype +0x247 are ids from the building prototype table; their display names were not looked up.

### [AI method 0x12 Wohnsitz upgraden (Credits)](machines/ai/ai-method-wohnsitz-upgraden.md)

- ai_RunWohnsitzUpgraden (GOLDTL 0x00498660, 3 bytes) returns 0, so method 0x12 itself never executes. Only the sub-method id returned by ai_SelectBestMethod is stored and run.
- The condition (y || out1->type == 0) at line 29 is implied by the later out1->type == 0 test.
- GOLD.ai_StartWohnsitzUpgraden.c is the GOLD edition variant.

### [AI method 0x13 Betrieb bauen (pick)](machines/ai/ai-start-betrieb-bauen.md)

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. Transitions were read from the GOLDTL decompile at 0x00498670; ai_StartBetriebBauen.c agrees with it.
- The home-first branch passes two cleared records to ai_StartWohnsitzBauen. The native clears the first record twice and leaves the second as initialised earlier (type, f1 and f2 are 0).
- The guild slot comes from gm_MapBuildingCatToGuildSlot(prototype category), the skill value from gm_CheckStatLevel and gm_GetOppositeStatIndex. Which trade guild slot 7 is was not looked up.
- The run callback of method 0x13 is outside this slice part.

### [AI method 0x15 Betrieb upgraden (Credits) (pick)](machines/ai/ai-start-betrieb-upgraden.md)

- ai_StartBetriebUpgraden exists in GOLDTL and GOLDDETL only. The parent id passed to ai_SelectBestMethod is 0x15 itself, so ai_IsMethodActive blocks recursion.

### [AI method 0x17 Sabotieren (pick)](machines/ai/ai-start-sabotieren.md)

- The C file annotates GOLDTL and GOLDDETL. GOLD.ai_StartSabotieren.c is the GOLD edition variant (GOLD 0x00499650).

### [AI method 0x1a ApsSparen (pick)](machines/ai/ai-start-aps-sparen.md)

- With busy == 0 the callback never returns 0. The run callback of 0x1a is cm_RunApsSparen, outside this slice.

### [AI method 0x1b UseObject (Military) (pick)](machines/ai/ai-start-use-object-military.md)

- A top-level call replaces kind 0 by 0x1c (line 67), the id of UseObject (Ansehen), not 0x1b. The buy request therefore runs under parent id 0x1c. This is the matched code.
- With no entity attached to the building the mean divides by zero in float; the comparison then decides the branch as the FPU reports it.
- GOLD.ai_StartUseObjectMilitary.c is the GOLD edition variant (GOLD 0x0049a380).

### [AI method 0x1c UseObject (Ansehen) (pick)](machines/ai/ai-start-use-object-ansehen.md)

- ai_StartUseObjectAnsehen has addresses in GOLD, GOLDTL and GOLDDETL (functions.tsv); the C file annotates GOLDTL and GOLDDETL.
- Slot order: 0x155, 0x15d, 0x157, 0x15f, 0x159, 0x165, 0x166, 0x16b, 0x170, 0x167, 0x229, 0x2b6.

### [AI method 0x1d UseObject (APS)](machines/ai/ai-method-use-object-aps.md)

- Both functions exist in GOLDTL and GOLDDETL. ai_RunUseObjectAps lives in ai_StartEducationObject.c.
- The negative scale is read from 0x6628cc in GOLDTL and is flt_0_5 in GOLDDETL (ai_StartEducationObject.c:58..64).

### [AI method 0x1e UseObject (Bildung) (pick)](machines/ai/ai-start-education-object.md)

- ai_StartEducationObject.c also holds ai_RunUseObjectAps (GOLDTL 0x0049a7b0), modelled in ai-method-use-object-aps.
- GOLD has one function at 0x0049ae40 (505 bytes) for this file; GOLDTL and GOLDDETL have both.

### [AI method 0x1f UseObject (Unversehrtheit)](machines/ai/ai-method-use-object-unversehrtheit.md)

- The run callback only executes when the stored method id is 0x1f, which this pick callback never returns itself: it returns the id of the sub-method chosen by ai_SelectBestMethod. Method 0x1f reaches saved_method only when a nested pick callback returns 0x1f for the request built at ai_StartUseObjectUnversehrtheit.c:83.

### [AI method 0x20 UseObject (Dynastie) (pick)](machines/ai/ai-start-use-dynasty-object.md)

- The first loop at lines 71..76 tests the age word +0xa and its result is overwritten by the second loop.
- Object names are not in the code. The roles given here follow from the targets the code assigns.

### [AI method 0x21 UseObject (Gemeinheit) (pick)](machines/ai/ai-start-use-object-gemeinheit.md)

- GOLDTL status is SIZE_MISMATCH. Transitions were read from the GOLDTL decompile at 0x0049b1f0; ai_StartUseObjectGemeinheit.c agrees with it, including the parent id 0x1c passed to ai_SelectBestMethod although the method's own id is 0x21.
- Slot order: 0x169, 0x16a, 0x177, 0x178, 0x17d, 0x16d, 0x17b, 0x22c, 0x22b, 0x22d, 0x29a, 0x29c. The game names of these object ids were not looked up.
- The per-object switch that fills the victim record is a jump table at 0x0049b658 in the native; the decompiler shows it as an indirect call. Its cases were taken from the C source (lines 172..204).

### [AI method 0x22 UseObject (Sicherheit) (pick)](machines/ai/ai-start-use-object-sicherheit.md)

- The C file annotates only GOLDDETL; functions.tsv lists GOLD 0x0049bd80 and GOLDTL 0x0049b7c0 with status RELOC.
- Slot order: 0x17c, 0x171, 0x16f, 0x15c, 0x15a, 0x22e, 0x22a, 0x2b4, 0x2b5, 0x2b3. The run callback is ai_RunSecurityObject, outside this slice part.

### [AI method 0x23 Use Parfuem](machines/ai/ai-method-use-parfuem.md)

- ai_StartUseParfuem never runs at top level with success: ai_SelectEntityMethod passes request code 0.

### [AI method 0x24 Use Trank (run)](machines/ai/ai-run-use-trank.md)

- ai_RunUseTrank exists in GOLDTL and GOLDDETL only. Its body equals ai_RunUseParfuem apart from the return value and the output global.

### [AI method 0x25 Spionage (pick)](machines/ai/ai-start-spionage.md)

- ai_StartSpionage exists in GOLDTL and GOLDDETL only. The first argument is not tested.

### [AI method 0x26 Ablass Kaufen (pick)](machines/ai/ai-start-ablass-kaufen.md)

- ai_StartAblassKaufen exists in GOLDTL and GOLDDETL. The run callback ai_RunAblassKaufen is outside this slice part.

### [AI method 0x29 Pamphlete (pick)](machines/ai/ai-start-pamphlete.md)

- The residence request uses parent id 0x28 (Drohen), not 0x29 (line 46).
- functions.tsv also lists a GOLD address 0x0049d0e0; the C file annotates GOLDTL and GOLDDETL.

### [AI method 0x2c Erpressen (pick)](machines/ai/ai-start-erpressen.md)

- ai_StartErpressen has addresses in GOLD, GOLDTL and GOLDDETL; the C file annotates GOLDTL and GOLDDETL.

### [AI method 0x2d Use Privs](machines/ai/ai-method-use-privs.md)

- ai_RunUsePrivs has a native body in GOLD, GOLDTL and GOLDDETL; the C file carries only the GOLDDETL address annotation.

### [AI method 0x2e Buergermeister (pick)](machines/ai/ai-start-buergermeister.md)

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL disassembly and decompile at 0x0049d300.
- Constants 0x662a48 (2.0), 0x664360 (0.4), 0x6628d8 (0.4) and 0x664198 (1.2) carry the values named in the C file; they were not read from the data section.

### [AI method 0x2f Baumeister (pick)](machines/ai/ai-start-baumeister.md)

- ai_StartBaumeister exists in GOLDTL and GOLDDETL only.
- The build site request leaves b1.kind unwritten in the code (comment at ai_StartBaumeister.c:27).
- The building type meanings (9, 10, 8) are not named in the code.

### [AI method 0x30 Buergermeister upgrade (pick)](machines/ai/ai-start-buergermeister-upgrade.md)

- In the simulator try_ok is constant during one call, so a failing call runs all four tries. In the game each try calls ai_FindEntityInFavorRange again and can return a different building.
- The callback is registered as method 0x30 (am_RegisterGameMethods.c:1709) and never returns its own id.

### [AI method 0x31 Buergermeister Rathaus (pick)](machines/ai/ai-start-buergermeister-rathaus.md)

- ai_StartBuergermeisterRathaus exists in GOLDTL and GOLDDETL only.
- The result of gm_QueryEntities for object 0x115 is dereferenced without a null check (line 76).

### [AI method 0x32 Dunkle Ecke (pick)](machines/ai/ai-start-dunkle-ecke.md)

- The C file annotates only GOLDDETL; functions.tsv lists GOLD 0x0049ed10 and GOLDTL 0x0049e750 with status RELOC.

### [AI method 0x33 Kredit Nehmen (pick)](machines/ai/ai-start-kredit-nehmen.md)

- ai_StartKreditNehmen exists in GOLDTL and GOLDDETL only.
- On the top-level path best_offer can stay -1 when no offer scores above 0; the code then reads offer_terms[-3..-1] (lines 136..147).

### [AI method 0x34 Change Profession (pick)](machines/ai/ai-start-change-profession.md)

- The first and third arguments are only forwarded to ai_PrepareBuildSite.
- The scan flagged a state write in this file; it is the local command record, not persistent state.
- Entity kind 5 is called a dynasty in this machine because it owns a table entry with 16 profession slots and children records. The kind name itself is not in the code; gm_IsNpcEntityState lists kinds 2, 3, 4 and 5 as computer-run.

### [AI method 0x35 Stammtisch (pick)](machines/ai/ai-start-stammtisch.md)

- The code leaves a table when the mean favor is high (line 119..124) and does nothing when it is 0.666 or lower. This is the comparison as written in the matched code.
- With others == 0 and no leave roll, line 118 divides by zero in float; the result is not greater than 0.666, so the function returns 0.
- Seat membership is only visible for the up to four tables sampled in this call. The seat arrays are written by code outside this slice part; the two server events model that effect.
- Percent inputs approximate the float comparisons 0.33, 0.666, 0.166667 and 0.75.

### [AI method 0x36 Zunft Preismanipulation](machines/ai/ai-method-zunft-preismanipulation.md)

- ai_StartZunftPreismanipulation has status SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL decompile at 0x0049f6d0, which agrees with ai_StartZunftPreismanipulation.c:60..234.
- When a later trade scores below the current lowest one, the code stores index 1 in k, not the loop index (native 0x0049f6d0, C line 188). The machine treats k as given.
- Score per trade: (total + 1 - own) / total * (16 - own) / 15 * average price ratio, with total and own capped at 15.
- ai_RunZunftPreismanipulation is in ai_StartZunftAufruhr.c and has status RELOC.

### [AI method 0x37 Zunft Aufruhr](machines/ai/ai-method-zunft-aufruhr.md)

- ai_StartZunftAufruhr.c also contains ai_RunZunftPreismanipulation, modelled in ai-start-zunft-preismanipulation.
- The guards use integer arithmetic in place of the float products 0.01f and 0.22f.

### [AI method 0x39 Upgrade Zunft (pick)](machines/ai/ai-start-upgrade-zunft.md)

- GOLD status is NEAR_MATCHING; GOLDTL and GOLDDETL match the C body used here.
- The range test at line 66 (guild_type < 0x1e && guild_type > 0x21) can never be true, so any other office code falls into the 0x1a category branch.
- On the donation path reached from the repair branch the d field of order1 is 1; from the furnishing branch it is also 1 (flag).

### [AI method 0x3b Studium (pick)](machines/ai/ai-start-studium.md)

- The C file annotates only GOLDDETL; functions.tsv lists GOLD 0x004a13e0 and GOLDTL 0x004a0e20 with status RELOC.

### [AI method 0x3c Buergermeister Kerker (pick)](machines/ai/ai-start-buergermeister-kerker.md)

- ai_StartBuergermeisterKerker exists in GOLDTL and GOLDDETL only.

### [AI method 0x3d Graveyard Owner (pick)](machines/ai/ai-start-graveyard-owner.md)

- The C file annotates GOLD 0x00490680 and GOLDDETL; functions.tsv lists GOLDTL 0x0048fc30 and GOLDDETL 0x0047eb00.

### [AI method 0x3e Handle Grave (pick)](machines/ai/ai-start-handle-grave.md)

- ai_StartHandleGrave exists in GOLDTL and GOLDDETL only.
- The upgrade path tolerates a price equal to the budget less than the buy path does: <= at line 95, < at line 114.

### [AI method 0x40 Domizil (pick)](machines/ai/ai-start-domizil.md)

- Status is SIZE_MISMATCH in every edition. The transitions were read from the GOLDTL decompile at 0x0048d6c0. The C body in ai_StartDomizil.c (lines 30..90) shows the same control flow.

### [AI method 0x41 Secret Room (pick)](machines/ai/ai-start-secret-room.md)

- The run callback is ai_RunSecretRoom, registered in ai_RegisterDomizilMethods.c and outside this slice part.

### [AI method 0x42 Cannon Tower (pick)](machines/ai/ai-start-cannon-tower.md)

- The guard reads bit 0x80000000 at +0x1cc while the request names offset 0x1e8 (line 79 against line 80). Which field the server changes was not verified, so flag_31 stays an input.
- The third argument is not tested in this callback.

### [AI method 0x43 Sculpture (pick)](machines/ai/ai-start-sculpture.md)

- Status is SIZE_MISMATCH in every edition. The transitions were read from the GOLDTL decompile at 0x0048e850. The C body in ai_StartSculpture.c (lines 35..101) shows the same control flow.

### [AI method 0x44 Blutrache (pick)](machines/ai/ai-start-blutrache.md)

- Line numbers refer to the GOLDTL and GOLDDETL body (lines 136..247). The GOLD body (lines 23..127) is the same logic with g_entity_ptr, g_entity_type_table and ai_GatherEligibleEntities in place of lpGebaeudeINST, lpGebaeudePROT and ai_CollectEligibleEntities.
- Bit 8 at +0x1cc is the Blutrache counterpart of bit 0x10 used by Verfluchen. Its writer (ai_RunBlutrache) is outside this slice part.

### [AI method 0x45 Verfluchen](machines/ai/ai-method-verfluchen.md)

- The run callback has no failure path: it always returns 0x45.
- GOLD.ai_RunVerfluchen.c is the GOLD edition variant of the run callback.
- The bit is requested through cm_RequestChangeBits, so the local flag changes when the server applies the request. Where the bit is cleared was not traced in this slice part.

### [AI method 0x46 Theater (pick)](machines/ai/ai-start-theater.md)

- best is 4 or 7, so the cap of 10 at line 70 never applies and tier 4 (size >= 7) cannot occur.

### [AI method 0x48 Alchemistry Items (pick)](machines/ai/ai-start-alchemistry-items.md)

- Slot order: 0x2b8, 0x2bb, 0x2bc, 0x2bf, 0x2c2, 0x2c3 (slots 0..5, need a victim), 0x2bd (slot 6, favor target), 0x2c1 (slot 7, needs 3 action points, +0x194), 0x2c4, 0x2c5, 0x2c6, 0x2ba, 0x2c0, 0x2be, 0x2b9.
- The header comment in the C file (execution scene slot chooser) describes a different routine; the body is the alchemy pick callback registered in ai_RegisterDomizilMethods.c:188.

### [AI method 0x9 Bestechung (pick)](machines/ai/ai-start-bestechung.md)

- GOLDDETL status is NEAR_MATCHING; GOLD and GOLDTL match the C body, which is the evidence used here.

### [AI method 0xa Amtsbewerbung (pick)](machines/ai/ai-start-amtsbewerbung.md)

- The privilege fallback returns method id 0x27, not 0xa.

### [AI method 0xb Objekt kaufen (pick)](machines/ai/ai-start-buy-objekt.md)

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL decompile at 0x00497030, which agrees with the control flow of ai_StartBuyObjekt.c:28..167.

### [AI method 0xe Raum kaufen (pick)](machines/ai/ai-start-raum-kaufen.md)

- ai_StartRaumKaufen exists in GOLDTL and GOLDDETL only. The request records are not modified.

### [AI method 0xf Repair Building (pick)](machines/ai/ai-start-repair-building.md)

- The first and third arguments are unused, so the callback also answers nested calls from the Baumeister and Buergermeister callbacks, which preset the building and pass the town funds as budget.

### [AI method 4 Bildung (pick)](machines/ai/ai-start-bildung.md)

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. Transitions were read from the GOLDTL decompile at 0x00495a80; ai_StartBildung.c agrees with it.
- The point pool is the actor's action points at +0x194.
- The loop also computes talent / city average ratios (gm_GetCitySkillAverage, 0xfc when the average is 0). They are not used for the choice.

### [AI method 5 Bildung (Beruf) (pick)](machines/ai/ai-start-bildung-beruf.md)

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. Transitions were read from the GOLDTL decompile at 0x00495fe0.
- The missing-item request of this callback uses parent id 5; the missing-home request uses parent id 4.
- The point pool is the actor's action points at +0x194.
- The initial best and second indices are random (gm_RandomMod(5) twice), which matters only when the profession record has fewer than two nonzero weights.

### [AI move in the Wirtshaus dice game (ai_EvalBlackjackAction)](machines/ai/ai-blackjack-action.md)

- NEAR_MATCHING in all editions (GOLD 0x00493880, GOLDTL 0x00492e50, GOLDDETL 0x00481d00). Confirmed natively: kind test 0x0a, the two seat tests (+0x0c, +0x30), the field offsets per seat, the jump table at 0x00492ff0 (stage 0, stages 1 and 2 shared, stage 3) and the constants returned.
- The float formulas (threshold in stages 1 and 2, the stage 3 comparison with 1/17 and 3.5) were taken from the C body; the native compare senses were not decoded instruction by instruction.
- The reconstruction calls this blackjack, cards and strategy. It is the dice game: the callers d2_ShowWirtshausDialog.c:359 and 465 pass the answer to gm_ExecuteDiceStage as the next stage, and the 'strategy mode' is the stage field of the seat. See dice-game-player-stage and dice-game-state.
- What the counter byte at +0x14 and +0x38 counts was not established.
- A negative difference (total above 17) also reaches the gamble branch after a roll.

### [AI office action dispatch (ai_ExecuteAmtAction)](machines/ai/ai-amt-action-dispatch.md)

- The in game names of the office action numbers are not established here; they are the same number space as the privileges checked by gm_CheckPrivilege.
- Source header lists only GOLDDETL (0x00498400); GOLD 0x004a9fa0 and GOLDTL 0x004aa0c0 from functions.tsv. All three are RELOC.

### [AI privilege dispatch (ai_DispatchPrivilege)](machines/ai/ai-privilege-dispatch.md)

- Status NEAR_MATCHING in GOLDTL (0x004aa550) and GOLDDETL (0x00498890); no GOLD row. The model was read from the GOLDTL disassembly: kind test, blackmail flag test, action search, jump table at 0x004aa674 (9 entries) and the final 'and al, 0x60'.
- Action kind 0x45 is HE_ERPRESSUNG (blackmail), see actions/action-duell-challenge: bit 0x100 marks the blackmailer, 0x200 the victim. The entity found through field +0xb0 of that action, the victim, is stored at +0x21c of the query.
- The target id comes from field +4 of the second order and is stored at +0x214 of the query.

### [AI proposal for the tax rate laws 9 and 10](machines/ai/ai-law-rate-proposal.md)

- Both laws are tax rates in percent of field +0x19c of a person: gm_CalcEntityTaxSlots charges law 10 (gm_ApplySteuerLaw0aToSlots, Steuer = tax) when amt_CheckZunftTaxLaw accepts the person's class and law 9 (gm_CollectCityTaxOffers) otherwise, and law 10 pays into the town treasury (object 0x115). The titles of the laws in the game texts were not read.
- The class shift has opposite sign in the two functions: law 9 lowers the target by 1 for classes other than 1, 2, 3, 5; law 10 lowers it by 1 for exactly those classes.
- The random number used in the guard and in the proposal are separate draws in the code; the model uses one input.
- No direct callers were found by name search; the functions are presumably reached through a law evaluation table (see ai_CheckLawActionPredicate in the same directory, not covered by this machine).
- ai_EvaluateLaw0x09 has no GOLD address in the source header (functions.tsv: GOLD 0x004916c0).

### [Attack calculation of a guard master (ai_CalcAngriff)](machines/ai/ai-attack-calculation.md)

- ai_CalcAngriff is SIZE_MISMATCH (GOLDTL 0x00480c60, 1861 bytes). The whole native body was read and agrees with the C: scoring, report quality test (byte +0x37 below gm_RandomMod(50) + 50 means spy again), limits of 8 and 3 men, message kinds and the places that write ai_target_entity_id (0x00480f06 sets it, 0x0048134d clears it).
- When no rival building qualifies at all, the original reads the id through a null pointer at 0x00480f06 and would crash. A town normally has rival buildings, so the case stays hidden. The model shows it as 'no target'.
- After choosing a new target the function continues in the same call with the report test; the model stops at 'targeted' and needs a second event for the spy mission.
- The attack is only sent, and the target only cleared, when at least one man was found. Otherwise the function returns 1 without a message (0x00481395).
- Action 0x62, whose targets are skipped in the scan, is HE_SCHUTZGELD (protection money). he_HasNoActiveAction0x62 rejects a building while such an action names it (+0xb0) and its field +0xb8 is 1.

### [Building filter for AI searches](machines/ai/ai-building-filter.md)

- ai_MatchesBuildingFilter is SIZE_MISMATCH in all editions (GOLD 0x005c38f0, GOLDTL 0x005cfb00, GOLDDETL 0x005b1520). The whole GOLDTL body (512 bytes, jump table at 0x005cfce0) was read and agrees with the C reconstruction.
- Natively the three results (category, ownership, exclusion) are computed in that order and combined at the end; the model tests them in an order that gives the same result.
- Rule 7 compares against the owner of gm_CityEntity (the town).
- Both search helpers compare the favor against the same filter float for the lower and upper bound (ai_CollectMatchingBuildings.c:60, ai_FindEntityInFavorRange.c:48), so with a favor window active only an exact match passes. Both are RELOC matched.
- ai_CollectMatchingBuildings returns up to maxCount building ids; ai_FindEntityInFavorRange stops at the first. Seen callers: he_StartDeathPact and the secret room run routines.

### [Candidate persons for AI actions](machines/ai/ai-action-candidates.md)

- Status SIZE_MISMATCH in all editions (GOLD 0x004a3af0, GOLDTL 0x004a3530, GOLDDETL 0x00491f60). The block order, the flag constants (0x40, 0x10, 1, 0x80, 2), the level tests (3, 6, 4, 7) and the callee order were confirmed in the GOLDTL disassembly; src refs are native addresses.
- The exact group numbers used in the partner and neighbour blocks (arr[0..4], flag, grp in ai_BuildActionCandidates.c:112 to 142) were read from the C body only, not instruction by instruction.
- In the applicant block the C computes the score from a stale pointer of the previous loop (ai_BuildActionCandidates.c:305). Whether the native code does the same was not checked.
- The meaning of the flag bits is inferred from which block assigns them. Their consumers (ai_SelectRankedCandidates and the privilege target pickers) belong to part 2.
- In the no office branch the native loops have no test against 32 entries; three groups of at most 6 holders cannot overflow the table.

### [Candidate ring start and step](machines/ai/ai-candidate-ring.md)

- The three gm_RandomMod calls and the two exits were confirmed natively (0x004a4019, 0x004a4036, 0x004a4071, 0x004a40a5). The search for the largest usable table index (g_664440, 11 entries) and the divisibility test come from the C body (ai_BuildActionCandidates.c:358 to 372).

### [Computer character feud (Fehde) life cycle](machines/ai/ai-entity-feud.md)

- GOLDTL status is SIZE_MISMATCH. Transitions were read from the GOLDTL decompile at 0x0047d2a0; ai_UpdateEntityFeud.c agrees with it.
- Field writes go through the packet helpers (begin at 0x004c4510, set 0x004c4570, add 0x004c4670, commit 0x004c5360), so they replicate to network peers.
- Byte +0x218 is set to 1 on feud end, on each cool-down step and on reconciliation, and receives byte +0x217 on escalation. entity_record.h names +0x218 method_eligibility_mask; its exact meaning for method choice is unknown here.
- The candidate score is delta[self-row offset][candidate] * (10 - 0.5 * |rank difference|) * 0.1, lower is worse. The rank values come from the function at 0x00508eb0.
- The counter is not raised by this routine while the feud is active (counter above 3 and below the length). The code that advances it there was not located.

### [Computer players overview](machines/ai/ai-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Duty choice of the guard master (Wache)](machines/ai/ai-wache-duty.md)

- ai_CalcMeisterWache is SIZE_MISMATCH. The duty block 0x004803d3 to 0x00480c53 was read natively from end to end and its decisions agree with the C body.
- The inspection almost never happens. Before the worker search the code returns unless the stack slot tested at 0x00480a21 and 0x00480a38 is zero; that slot holds the last relation value stored at 0x00480924 (or the master's name pointer when none was stored). The C expresses this as 'name != 0' (ai_CalcMeisterWache.c:349). This is original behaviour, not a reconstruction error.
- A test for draw 4 exists natively too (0x00480572). gm_RandomMod(3) never yields 4, so it is dead.
- The patrol message carries gm_RandomMod(4) + 2 in byte +0x89. Its meaning was not traced.
- Patrol and inspection share the send call at 0x00480aa2, the Umland patrol sends at 0x00480c28.

### [Execute the stored method and book its effects](machines/ai/ai-run-selected-method.md)

- Run routines scale am_Methods[n].saved_effects before returning (for example ai_RunBeatUp, ai_RunSabotieren, the use object routines). ai_RunSelectedMethod applies saved_effects of the executed method and then copies effects back over saved_effects (0x20 bytes), so the scaling lasts for one run.
- The second loop tests effects[i].type < 0xe but sends saved_effects[i] (ai_RunSelectedMethod.c:38).
- What drive 0xd and attribute 0x215 are called in the game is not established from this file. The condition on ai_FeudTargetEntity suggests 0x215 reports to the feud logic what a family member of the feud target did last.
- Run routines of this part are documented in the ai-run-* machines; ai-run-unconditional-methods collects those without any branch.

### [Field planting latch](machines/ai/ai-run-resource-master-plant-latch.md)

- Bit 0x20 shares the flag word f_1b4 with bit 1 (AI evaluated), bit 0x100 (ai-plan-master-hour-latch) and bit 0x800 (ai_StartGrabpflege).

### [Goods plan class flags](machines/ai/ai-collect-building-goods-plan-class-flags.md)

- ai_ResourceRequests[i].flags (+0x3c) uses the same bit values for the same goods. The build sets them side by side (lines 132, 162, 196, 368).
- ai_StartMeisterProduction.c:246 tests plan bits 0x20 and 0x200 and ai_RunWorkshopMaster.c tests 0x400. Those files are outside this assignment and were not verified.
- ai_MeisterTrade.c:535 tests bit 2 of a record. Which table that record belongs to was not checked here.

### [Goods plan flag 0x10: fetch job](machines/ai/ai-run-resource-master-flag-fetch.md)

- ai_ResourceRequests[i].flags uses bit 0x10 as well, set by ai_PlanGoodIngredients (0x004869d8) for a short special ingredient. The graveyard pass copies it to the plan row at 0x00483c15.
- What a worker does for kinds 8 and 0x8c is defined in ai-meister-action-dispatch.
- ai_RunWorkshopMaster.c also tests plan flag 0x10 with 0x400 (C lines 390 to 396). That function is outside this assignment.

### [Goods plan flag 8: produce now](machines/ai/ai-master-production-flag-produce.md)

- The prune loops test all four ingredient slots through the stock field of ai_ResourceRequests (0x100b0e8) indexed by the slot value, without skipping unused slots that hold -1 (0x00483ba4, 0x0047fe16). The C source does the same.
- In a category 0xb building a chosen crop keeps flag 8 and also gets flag 0x10 (0x0047fdb9).
- Reader outside the two passes: ai_RequestProductionGoods.c tests flag 8 before clearing an empty storage slot. Other Meister functions (ai_StartMeisterProduction, ai_RunWorkshopMaster, ai_UpdateMeisterBuilding) are outside this assignment.

### [Goods plan sell quantity (+0x44)](machines/ai/ai-meister-trade-sell-quantity.md)

- The load loop is at GOLDTL 0x48acaa to 0x48ade1. It tests the field at 0x48acc1, sends min(sell quantity, cart capacity) and repeats over the cart lanes until the field is 0 or the lanes run out. The exact position of the subtraction inside 0x48ad83 to 0x48adc3 was not read; the amount is taken from the reconstructed C.
- Other stage sites: margin sale and Notverkauf loops of the pricing pass, and the same loops in ai_MeisterTradeAllgemein. The load step of ai_MeisterTradeAllgemein is at 0x48c039 to 0x48c164.
- ai_ResourceRequests records have a twin field at +0x18. It is set in the surplus staging step (0x489b0b, 0x489b10), reduced by the same kind of cart load loop (0x48adf8 to 0x48affa) and zeroed at 0x48aed7 when the good has no city holder and is sold directly. Its reset on table rebuild was not traced.
- ai_CollectBuildingGoodsPlan also writes 0 to the field at lines 153, 180 and 214 when it appends further records.

### [Goods plan table build](machines/ai/ai-collect-building-goods-plan.md)

- RELOC match, so the C source is the evidence.
- The rows appended for special goods (lines 143, 170, 204) are not checked against the 0x20 row limit that the first loop applies.
- Line 84 zeroes plan field +0x44 (unk_44), which ai-meister-trade-sell-quantity refers to.
- What the special goods ids are called in the game was not established here. The 0x1d group is fetched with action kind 0x8c in ai_PlanMasterProduction.
- flt_7_5 is a float constant whose value was not read. Its name suggests 7.5.
- gm_eval_SlotVoll is treated as a capacity figure because its result is stored in the capacity field. Its exact unit was not checked.

### [Graveyard Meister production pass](machines/ai/ai-plan-master-production.md)

- SIZE_MISMATCH in GOLDTL. The whole function (0x00483480 to 0x00483f16) was read natively. Branch structure, flag writes and dispatch conditions agree with the C source.
- Action context passed to ai_DispatchMeisterAction, nine ints: [0] action kind, [1] Meister entity, [2] goods plan row, [3] craft store record, [4] 0 in the graveyard pass and the third store record in the resource pass, [5] task count clamped to the worker count, [6] free worker count, [7] and [8] counters started at 0 for the dispatcher.
- ai_DispatchMeisterAction is documented as machine ai-meister-action-dispatch. The dispatch state links to it.
- Checks shared by the wish and both scans: craft store bytes +0x1c and +0x1d must reach plan fields +0x1c and +0x20 (meaning of these two levels not established), plan capacity must cover one batch (object prototype +0x36), gm_FindCityItemHolder must return a holder and gm_eval_SlotVoll for that holder must reach batch plus the plan's stock.
- ai_PlanGoodIngredients can set flag 8 on further rows (locally made ingredients), so more than one kind 4 action can be dispatched in a pass. The simulation tracks one chosen row and one special row.
- The owner wish search covers all 0x20 table rows (up to 0x100dbc0), not only ai_ProductionGoodsCount rows (0x0048362a).
- When the Meister's building is the one shown in the debug view (ai_MeisterDebugState.owner), up to 4 plan rows and their requests are copied to debug buffers (0x00483c22, 0x00483e3c). This has no effect on planning and is left out of the states.
- With f_1bc equal to 0 the native code still searches the table for goods id 0 and finds nothing. The guard f_1bc != 0 stands for that.

### [Ingredient priority rank](machines/ai/ai-plan-good-ingredients-priority-rank.md)

- The same minimum is applied to plan_index of a plan row that makes the ingredient (0x00486a2e). ai_CollectBuildingGoodsPlan.c:377 sets plan_index to the row's own rank before that.
- No reader of state_30 exists in the five functions covered here. Who consumes the rank was not traced.

### [Ingredient supply planning for one good](machines/ai/ai-plan-good-ingredients.md)

- SIZE_MISMATCH in GOLDTL. Every branch above was read from native code at 0x004868d0 and agrees with the C source.
- The supplier loop does not stop at the first usable supplier. Each one overwrites the request's supplier pointer (0x00486b5b), so the last usable supplier in ai_SupplyCandidates stays recorded.
- The special branch reads the plan row through the request's parent_index without testing for -1 (0x0048698b). It relies on ai_CollectBuildingGoodsPlan having appended a plan row for special goods.
- The needed quantity for a foreign supplier uses the product's capacity field (+0x40) halved, with a minimum of 1, as the multiplier of the recipe amount (0x00486b85).
- The GOLD build of this function is 880 bytes against 870 in GOLDTL and GOLDDETL. The GOLD difference was not examined.

### [Lager Meister city stock rebalance](machines/ai/ai-rebalance-city-stock.md)

- The control skeleton was read from GOLDTL 0x48cdb0 to 0x48d602: branches, call targets, global references and constant stores. The credit amounts (9 / 8, 1.03), the argument order of cm_RequestMoveCredits are taken from the reconstructed C.
- The more-sales step reads the first purchase slot (+0x70) at 0x48d1fa. That slot is set to -1 at the start of each cart pass (0x48cf0b to 0x48cf30) and purchase lines are written only later (from 0x48d333), so the test compares the holder id with -1. The purchase step reads the first sale slot (+0x64) at 0x48d361.
- Both line counters are zeroed once at entry (sale lines at [esp+0x1c], purchase lines at [esp+0x18], 0x48cdcd and 0x48cdd1) and never reset inside the cart loop, so they carry over from cart to cart. The first-sale step still writes a sale line for each cart.
- The debug format strings used here are the ones naming ai_MeisterTradeFernEinkauf (0x67e918 and 0x67e8c0); the function has no strings of its own.
- Every cart that passes the byte +0x12 test gets a kind 0x0b message unless the abort flag is set. There is no sent flag.
- GOLD holds the function at 0x0048d800 and GOLDDETL at 0x0047bc80. Only the GOLDTL body was read.

### [Lager Meister Fern-Einkauf (long distance purchase)](machines/ai/ai-meister-trade-fern-einkauf.md)

- The control skeleton was read from GOLDTL 0x48c5b0 to 0x48cdad: branches, call targets, global references and constant stores. The credit amounts (9 / 8, 1.03) and the argument order of cm_RequestMoveCredits are taken from the reconstructed C; natively only the calls and the two comparisons at 0x48ca7d and 0x48cadf were confirmed.
- Unlike ai_MeisterTrade this routine has no sent flag: every cart that passes the byte +0x12 test gets a kind 0x0b message unless the abort flag is set.
- The purchase line count is reset for each cart (0x48c924). The sale line count at [esp+0x14] is zeroed once at entry (0x48c5cd) and written back at 0x48ccd2, so it carries over from cart to cart and a later cart adds no sale lines once it reaches 3.
- The cart position loop also searches ai_ResourceRequests for the goods id (0x48c7c6 to 0x48c7e2) but the result is not used by any later branch.
- The meaning of the index 1..3 in the credit step is not established. It takes the argument position where the other calls pass gm_ActiveTownIndex.
- GOLDDETL holds the function at 0x0047b480. Only the GOLDTL body was read.

### [Meister action dispatch (ai_DispatchMeisterAction)](machines/ai/ai-meister-action-dispatch.md)

- ai_DispatchMeisterAction is SIZE_MISMATCH in all editions (GOLD 0x004889e0, GOLDTL 0x00487f90, GOLDDETL 0x00476e60). Confirmed in the GOLDTL disassembly: the kind tests (0x28, 0x14, 0x15, 0x8c, then 4, 8, 3), the callee order in each branch, the writes to ctx[7] (+0x1c) and ctx[8] (+0x20), and the he_AssignActionSlot loop at the end.
- Read from the C body only: the quota formula (ctx[6] / ctx[5], plus ctx[6] % ctx[5] when ctx[5] > 1 and ctx[7] == 0), the worker filter (same home building, alive byte +0x165, no current job +0x17c, located in the home building) and the message field offsets.
- In ai_CancelBlockedActions the C sets 'found' when the plan flag is NOT set (ai_CancelBlockedActions.c:38). The function is RELOC in GOLDTL and GOLDDETL. The in game meaning of plan bits 8 and 0x10 is described in the ai-master-production machines.
- The job names come from the handlers of the action kinds, documented in the actions slice.
- Callers by source search: ai_PlanMasterProduction, ai_RunResourceMaster, ai_RunWorkshopMaster, ai_StartMeisterProduction, ai_UpdateMeisterBuilding.

### [Meister grave care trigger (Grabpflege)](machines/ai/ai-meister-grabpflege-latch.md)

- GOLD, GOLDTL and GOLDDETL status is NEAR_MATCHING. The transitions were read from the GOLDTL decompile at 0x004831f0, which agrees with ai_StartGrabpflege.c:35..92.
- Despite its name this routine is not a method pick callback. Its only caller is ai_PlanMasterProduction.c:410.

### [Meister product reset latch (bit 0x100)](machines/ai/ai-meister-building-update-hour-latch.md)

- Read from the GOLDTL decompile: ai_UpdateMeisterBuilding 0x0047e270, ai_StartMeisterProduction 0x0047ebc0, ai_RunWorkshopMaster 0x00483f20. The C sources agree.
- The same bit is used by the graveyard pass, documented by the other part of this slice as ai-plan-master-hour-latch.
- Bit 0x800 of the same flag word is the grave care latch (ai-meister-grabpflege-latch).

### [Meister production pass, categories 0xe, 8 and 0x20 (ai_StartMeisterProduction)](machines/ai/ai-meister-start-production.md)

- Status is SIZE_MISMATCH in GOLD, GOLDTL and GOLDDETL. Branch structure, call order, flag masks and action kinds were read from the GOLDTL decompile at 0x0047ebc0 and agree with ai_StartMeisterProduction.c.
- Unverified remainder: the debug snapshot loops (copies to ai_TrackedMeisterGoodsPlans and ai_MeisterDebugProdRecords when the building is the one in the debug view) and the exact field offsets of the worker scan were taken from the C source and not compared instruction by instruction. They do not change the planning.
- ai_PlanGoodIngredients can mark further rows with flag 8 (locally made ingredients), so more than one production task can be dispatched. The simulation tracks one chosen row.
- The owner wish search covers all 0x20 table rows, the scans only ai_ProductionGoodsCount rows.
- The parent machine ai-master-production and the linked machines ai-collect-building-goods-plan and ai-meister-trade were written by the other part of this slice.
- Actions 0x14 (HE_KRAEUTER_SAMMELN, gather herbs) and 0x15 (HE_GETIER_FANGEN, catch animals) are handled in ai_DispatchMeisterAction.c:101 and :147.
- The hour latch works as in ai-meister-building-update-hour-latch.

### [Meister production pass, category 0x1f (ai_RunWorkshopMaster)](machines/ai/ai-run-workshop-master.md)

- Status is SIZE_MISMATCH in GOLD, GOLDTL and GOLDDETL. Branch structure, call order, flag masks and action kinds were read from the GOLDTL decompile at 0x00483f20 and agree with ai_RunWorkshopMaster.c.
- Unverified remainder: the debug snapshot loops (copies to ai_TrackedMeisterGoodsPlans and ai_MeisterDebugProdRecords when the building is the one in the debug view) and the exact field offsets of the worker scan were taken from the C source and not compared instruction by instruction. They do not change the planning.
- ai_PlanGoodIngredients can mark further rows with flag 8 (locally made ingredients), so more than one production task can be dispatched. The simulation tracks one chosen row.
- The owner wish search covers all 0x20 table rows, the scans only ai_ProductionGoodsCount rows.
- The parent machine ai-master-production and the linked machines ai-collect-building-goods-plan and ai-meister-trade were written by the other part of this slice.
- Action 0x8c is handled in ai_DispatchMeisterAction.c:206.
- The hour latch works as in ai-meister-building-update-hour-latch.

### [Meister production pass, ordinary workshop (ai_UpdateMeisterBuilding)](machines/ai/ai-meister-building-update.md)

- Status is SIZE_MISMATCH in GOLD, GOLDTL and GOLDDETL. Branch structure, call order, flag masks and action kinds were read from the GOLDTL decompile at 0x0047e270 and agree with ai_UpdateMeisterBuilding.c.
- Unverified remainder: the debug snapshot loops (copies to ai_TrackedMeisterGoodsPlans and ai_MeisterDebugProdRecords when the building is the one in the debug view) and the exact field offsets of the worker scan were taken from the C source and not compared instruction by instruction. They do not change the planning.
- ai_PlanGoodIngredients can mark further rows with flag 8 (locally made ingredients), so more than one production task can be dispatched. The simulation tracks one chosen row.
- The owner wish search covers all 0x20 table rows, the scans only ai_ProductionGoodsCount rows.
- The parent machine ai-master-production and the linked machines ai-collect-building-goods-plan and ai-meister-trade were written by the other part of this slice.
- This variant has no prune step: flag 8 is not removed when ingredients are short in the store.
- The hour latch is documented as ai-meister-building-update-hour-latch.

### [Meister production planning pass](machines/ai/ai-master-production.md)

- Goods plan flags (ai_ProductionGoodsPlans[i].flags, +0x54) written by this pass: 8 produce now, 0x10 fetch job, 2 wanted as ingredient, 4 not a direct product, class bits 0x20, 0x40, 0x200, 0x400. Counters: ai_ProductionGoodsCount (0x100b0ac), ai_ResourceCount (0x100b0a8).
- Actions dispatched: graveyard pass 4 and 0x8c. Resource pass 8, 3, 4 and 0x28. Kinds 0x14 and 0x15 are not dispatched by the five functions covered here. ai_CollectBuildingGoodsPlan only counts running actions of kinds 0x14, 0x15 and 0x8c.
- Action context passed to ai_DispatchMeisterAction, nine ints: [0] action kind, [1] Meister entity, [2] goods plan row, [3] craft store record, [4] 0 in the graveyard pass and the third store record in the resource pass, [5] task count clamped to the worker count, [6] free worker count, [7] and [8] counters started at 0 for the dispatcher.
- ai_DispatchMeisterAction is documented as machine ai-meister-action-dispatch. The dispatch state links to it.
- ai_PlanMasterProduction, ai_RunResourceMaster and ai_PlanGoodIngredients are SIZE_MISMATCH. Their control flow was read from GOLDTL native code and agrees with the C source except for one jump in ai_RunResourceMaster (see ai-run-resource-master).
- The trade state links to ai-meister-trade. ai_CancelBlockedActions is listed in calls only.
- The resource pass can leave without trading when the scene record of a category 0xb building is missing (0x00480024). The top machine does not model that exit, ai-run-resource-master does.
- ai_CollectBuildingGoodsPlan is also called by ai_StartMeisterProduction, ai_RunWorkshopMaster and ai_UpdateMeisterBuilding (C call sites, not covered here).
- The call from ai_CalcMeisterWache was confirmed natively at 0x00480370. The calls from ai_CalcMeisterDiebe (0x0048144b) and ai_CalcMeisterRaeuber (0x00482407) are documented in ai-collect-goods-resources.

### [Meister promotes and hires workers](machines/ai/ai-meister-worker-hiring.md)

- GOLD 0x00487b30 is NEAR_MATCHING; GOLDTL 0x00487000 and GOLDDETL 0x00475fb0 are RELOC, so the C is the evidence for the TL clients.
- The random test 'roll < (0x12 - staff) * 2' returns early, so with few workers the master skips more often, not less. The transition doc states the test as coded; the direction looks inverted but is in the matched code.
- An empty workshop (staff == 0) skips the budget and random tests and hires at once.

### [Meister requests a capacity upgrade (Ausbau)](machines/ai/ai-ausbau-upgrade-request.md)

- f_1c8 bit 8 is cleared by gm_RunRoundUpdate at each round change (see round-entity-flag-reset).
- The random test skips when roll < chance, so a higher 'chance' argument makes the upgrade less likely.

### [Meister sends workers to training](machines/ai/ai-worker-training.md)

- That the bytes are talents follows from the handler of kind 0x16 (actions/he-run-trainieren-skill): it raises the byte at +0x80 plus the requested index, capped at 252. The names of talents 1 to 4 were not established.
- When no weak worker was found the code tests the talent bytes of table index 768, one past the last slot (ai_FlagIdleWorkersForRecovery.c:50, ai_FlagWorkerTrainingNeeded.c:54), and may return 0 after a random test. Both functions are RELOC matched, so the out of range read is original. The model leaves this branch out.
- ai_FlagIdleWorkersForRecovery tests +0x82 and +0x83; ai_FlagWorkerTrainingNeeded tests +0x81, +0x82 and +0x84. Workers chosen by the second routine are sent by ai_SendAction0x8f with action 0x8f, not by ai_DispatchWorkerRecovery.
- The mark is removed when the worker is next seen with a running action 0x16. The model removes it when the request is sent, and treats one marked worker as if two had been sent.
- ai_DispatchWorkerRecovery also sets bit 4 of f_1c8 on each worker it sends (ai_DispatchWorkerRecovery.c:160), which keeps the worker from being chosen again in the same round.
- The thief master calls ai_FlagIdleWorkersForRecovery only when its building holds object 0x60 (ai_CalcMeisterDiebe.c:166).

### [Meister trade pricing latch (f_1b4 bit 0x200)](machines/ai/ai-meister-trade-price-latch.md)

- ai_MeisterTradeAllgemein has the same logic: hour test at 0x48b2a8, bit test at 0x48b2b7, set at 0x48b5d2, clear at 0x48b5e6.
- No other reader or writer of bit 0x200 of +0x1b4 was found in the reconstructed sources. ai_BuyStallGoods uses bit 0x400 of the same field, see ai-buy-stall-goods-hour-latch.

### [Meister trade pricing pass](machines/ai/ai-meister-trade-price-pass.md)

- Branch structure, loop bounds, integer thresholds (3, 0xc80, 0x1f40, 0x7d00, 5, capacity * 3 / 4) and call targets were read from GOLDTL 0x489b4e to 0x489ea6. The senses of the float comparisons in the margin sale loop (0x489bd0 to 0x489bdb and 0x489c41 to 0x489c62) and the random test formula (random * 1.25 + 0.25 >= ratio) are taken from the reconstructed C and were not decoded from the flag tests.
- ai_MeisterTradeAllgemein runs the same three loops at 0x48b2c0 to 0x48b5c7 with two differences: the margin sale has no owner byte 6 branch, and the bit 8 skip compares stock with gm_GetStorageSlotCapacity / 3 (0x48b2f1 to 0x48b30d) instead of the constant 3. Its overfull threshold is also capacity * 3 / 4 (0x48b541), where the reconstructed C has capacity / 4.
- The debug lines built with sprintf ("Verkauf wegen guter Gewinnspanne", "Notverkauf von %li Einheiten %s") are only formatted when the Meister equals ai_CurrentMeisterBuilding (0x100e748). They are not sent anywhere in these functions.

### [Meister trade: unload one cart position](machines/ai/ai-meister-trade-cart-unload.md)

- Read from GOLDTL 0x48a218 to 0x48a835 (ai_MeisterTrade). ai_MeisterTradeAllgemein holds the same block at 0x48b7e1 to 0x48be07 with the same branch layout; its lane search, capacity and sale calls were matched by the filtered skeleton, not instruction by instruction.
- The budget credit is the season price of one unit, not price times quantity: the result of gm_GetSeasonPrice is added to +0x1b8 at 0x48a62e and 0x48a7f9.
- The store lane arrays are the local copy filled by gm_CollectBuildingStock, so the choices follow the amounts already planned in this call, not the live store.

### [Method selection for one entity](machines/ai/ai-method-selection.md)

- The stored goal is the method kind byte, the model uses the table index; both are equal for registered methods as far as the registration code shows (am_Methods[type]).
- ai_ComputeBaseActionScore: a method whose flags match the character's eligibility mask divides its effects by 40 (effect on the current drive) or 50 (other drives); other methods use 50 and 100 and must have a positive effect on the current drive to be rated at all.
- Line 91 adds the zero result to the index, which changes nothing. ai_SelectEntityMethod has no GOLD address in the source header.
- Start routines may call ai_SelectBestMethod to plan a prerequisite; see ai-sub-method-selection.

### [Prerequisite method selection (ai_SelectBestMethod)](machines/ai/ai-sub-method-selection.md)

- If a method has no score routine, s1 and s2 keep the values of the previous iteration (ai_SelectBestMethod.c:58); the model treats them as inputs.
- The source header lists only the GOLDDETL address; functions.tsv gives GOLDTL 0x00495400.
- The file also contains ai_StartBeatUp and ai_StartAnschwaerzen, which belong to part 2 machines.

### [Privilege action selection](machines/ai/ai-select-privilege-action.md)

- The id table has 19 entries (GOLDTL 0x67fa58..0x67faa4, GOLD 0x600df0..0x600e3c, GOLDDETL 0x62a0a8..0x62a0f4).
- GOLDDETL calls CheckGameDisc for id 0x21 where GOLD and GOLDTL call ai_PrivilegeAction33AlwaysAllowed (ai_SelectPrivilegeAction.c:159).

### [Privilege target selection](machines/ai/ai-select-priv-target.md)

- The id table has 3 entries (GOLDTL 0x67faa4..0x67fab0, GOLD 0x600e3c..0x600e48, GOLDDETL 0x62a0f4..0x62a100). The switch has cases 0, 3, 4, 7 and 8; which three ids the table holds was not read from the data section.
- In the list path r is preset to 0 (line 108), so an id without a case returns 0. In the preset path r is uninitialised in C when no case matches; the machine shows 0.

### [Product reset latch at hours 8 and 13](machines/ai/ai-plan-master-hour-latch.md)

- ai_StartGrabpflege uses a separate latch of the same kind, bit 0x800 of f_1b4, for hours 7, 12 and 18. It is not part of this machine.
- The effect of the latch is that a graveyard changes product at most at two fixed times a day unless the product stops being producible.

### [Raw material Meister production pass](machines/ai/ai-run-resource-master.md)

- SIZE_MISMATCH in GOLDTL. The whole function (0x0047f6b0 to 0x00480328) was read natively.
- Action context passed to ai_DispatchMeisterAction, nine ints: [0] action kind, [1] Meister entity, [2] goods plan row, [3] craft store record, [4] 0 in the graveyard pass and the third store record in the resource pass, [5] task count clamped to the worker count, [6] free worker count, [7] and [8] counters started at 0 for the dispatcher.
- ai_DispatchMeisterAction is documented as machine ai-meister-action-dispatch. The dispatch state links to it.
- Checks shared by the wish and the scans: craft store bytes +0x1c and +0x1d must reach plan fields +0x1c and +0x20 (meaning of these two levels not established), plan capacity must cover one batch (object prototype +0x36), gm_FindCityItemHolder must return a holder and gm_eval_SlotVoll for that holder must reach batch plus the plan's stock.
- Action kind 9 is HE_NEUE_VORKOMMEN_SUCHEN (search for new deposits), see the actions slice. The setup message has type byte 9 and byte +0x36 set to 1.
- The planting loop chooses the crop with up to 4 * ai_ProductionGoodsCount random draws and stops at the first row of object kind 0x17 (0x0048008f). The zone index is the last of 8 zone names that contains PFLANZBAR. If none matches, the index variable is used uninitialised (0x00480058 is the only write).
- ai_PlanGoodIngredients can set flag 8 on further rows, so several kind 4 actions can be dispatched in one pass. The simulation tracks one chosen row.
- When the Meister's building is the one shown in the debug view (ai_MeisterDebugState.owner), the worker count and up to 4 dispatched plan rows are copied to debug buffers (0x0047ff05, 0x004802b9). Left out of the states.
- The action kinds are 3 HE_ABBAU (mining), 4 HE_PRODUKTION, 8 HE_VORKOMMEN_SUCHEN (search a deposit) and 0x28 HE_ERNTEN (harvest a plant), see ai-meister-action-dispatch.

### [Resource Meister setup latch](machines/ai/ai-run-resource-master-setup-latch.md)

- The skipped wish is a side effect of register reuse: the query result stays in esi and the wish check at 0x0047f9cb tests esi for zero. An empty query result (0x0047f874) also leaves esi at zero.
- gm_RunRoundUpdate clears bit 0x10 of f_1c8 at each round change (see round-entity-flag-reset), so the setup runs once per round.
- What the entry of class 4 and type 0x17 stands for was not established.

### [Run routines without branches](machines/ai/ai-run-unconditional-methods.md)

- ai_RunBetriebUpgraden and ai_RunBetriebUpgradenAP are EXACT matches of a 3 byte 'return 0' in GOLDTL (0x00498f40, 0x00498e10). ai_RunDummyVergnuegen is an EXACT 6 byte 'return 3'.
- ai_RunBildung and ai_RunBildungBeruf do not clear the message buffer before sending.
- ai_RunVerfluchen and its GOLD variant are documented in ai-method-verfluchen (part 2).

### [Run: Ablass kaufen (buy indulgence, confess)](machines/ai/ai-run-ablass-kaufen.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Attribute 0x1ac of the character is set to the paid amount before the transfer (ai_RunAblassKaufen.c:55); its meaning is not established.
- No GOLD address in the source header; functions.tsv lists GOLDTL and GOLDDETL only.

### [Run: alchemy items (buy or use)](machines/ai/ai-run-alchemistry-items.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- On a backfire the stored effect becomes minus half the normal value (ai_RunAlchemistryItems.c:76).
- Bit 0x40000000 of flags_1cc is set here. gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset). Its reader was not traced.

### [Run: Amtsbewerbung (apply for office)](machines/ai/ai-run-amtsbewerbung.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.

### [Run: Baumeister (city builder office)](machines/ai/ai-run-baumeister.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- When the first order's field +0x10 is 1..3 the method's stored effect for that slot is doubled (ai_RunBaumeister.c:55).
- Source header lists only GOLDDETL; GOLD 0x0049ea90 and GOLDTL 0x0049e4d0 come from functions.tsv.

### [Run: Berufsausbildung (vocational training)](machines/ai/ai-run-berufsausbildung.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.

### [Run: Bestechung (bribe)](machines/ai/ai-run-bestechung.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Bits of the word at +0x1e8 are collected in ai-social-cooldown-flags.

### [Run: Betrieb bauen (acquire a business)](machines/ai/ai-run-betrieb-bauen.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- f_1c8 bit 0x1000000 is also set by ai_RunChangeProfession; it appears to mark a character who has built this round. gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset).

### [Run: Blutrache (blood feud)](machines/ai/ai-run-blutrache.md)

- The participant counting in the C looks inverted (the count grows when a lookup returns no record, ai_RunBlutrache.c:35 to 47). The function is RELOC matched in the TL clients, so this is what the game does.
- No GOLD address in the source header; functions.tsv lists GOLD 0x004ab6b0.

### [Run: Buergermeister upgrades Kerker or Rathaus](machines/ai/ai-run-buergermeister-upgrade.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- The comment block above ai_RunBuergermeisterRathaus in the source describes a dialog record; the code is the same treasury funded upgrade as the Kerker routine.
- Editions: Kerker GOLD 0x0049e680, GOLDDETL 0x0048caf0; Rathaus GOLDDETL 0x0048c6a0 (no GOLD row).

### [Run: Buergerrecht (buy citizenship)](machines/ai/ai-run-buergerrecht.md)

- The source header has no GOLDTL address; functions.tsv lists GOLDTL 0x00499ad0 as RELOC.
- f_1c8 bit 0x4000 is cleared here. It is presumably the 'wants citizenship' marker set by a start routine; that was not traced.

### [Run: build or upgrade Domizil and Sculpture](machines/ai/ai-run-domizil-sculpture.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Source headers list only GOLDDETL; GOLDTL and GOLD addresses come from functions.tsv (Domizil GOLD 0x0048e360, Sculpture GOLD 0x0048f4f0).

### [Run: Dunkle Ecke (shady corner dealings)](machines/ai/ai-run-dunkle-ecke.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- ai_DispatchDunkleEcke always returns 1 (ai_DispatchDunkleEcke.c:77).
- Bit 0x2000000 of flags_1cc limits the visit to once per round: ai_StartDunkleEcke reads it and gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset).

### [Run: graveyard owner powers](machines/ai/ai-run-graveyard-owner.md)

- The return values of the three send routines are passed through unchanged; they are assumed to be 0x3d or 0 like ai_RunDeathPact. They are not covered by this machine.
- ai_RunDeathPact (GOLDTL 0x0048fba0) has no branch and is documented here.

### [Run: handle a family grave](machines/ai/ai-run-handle-grave.md)

- The meaning of the constant 10 passed to gv_RequestRentGrave (duration or price class) is not established.

### [Run: Kanonenturm (fire cannon tower)](machines/ai/ai-run-cannon-tower.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- ai_FireCannonVolley is called with the tower only; the resolved target is not passed on (ai_RunCannonTower.c:24).

### [Run: Kredit nehmen (take a loan)](machines/ai/ai-run-kredit-nehmen.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Returning 0 on success is in the matched code (RELOC in all three editions; GOLD 0x0049f370, GOLDDETL 0x0048d7e0).
- Field +0x39 of the second building is increased by the principal (ai_RunKreditNehmen.c:66); the field's name is not established.

### [Run: Objekt kaufen (buy an item for someone)](machines/ai/ai-run-buy-object.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- TL clients only (GOLDTL 0x004973a0, GOLDDETL 0x00485e40); functions.tsv also lists GOLD 0x004979c0.

### [Run: Objekt kaufen (market) and Raum kaufen](machines/ai/ai-run-market-purchase.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.

### [Run: Sabotieren (sabotage a building)](machines/ai/ai-run-sabotieren.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Source header lists only GOLDDETL; GOLD 0x00499a80, GOLDTL 0x004994c0 from functions.tsv.

### [Run: secret room actions](machines/ai/ai-run-secret-room.md)

- The four sub routines return 1; ai_RunSecretRoom converts that to 0x41.
- The meaning of the modes comes from the handler of action kind 0x99 (Assassin), documented in the actions slice.
- The random building search uses category mask 0x7b4c4a0 and favor range 0..100 (ai_RunSecretRoomDomizilAttack.c:71).
- ai_FindEntityInFavorRange is called through a cast with a different argument layout than its definition; the argument mapping was not checked natively.

### [Run: social attacks and office powers (thin wrappers)](machines/ai/ai-run-social-methods.md)

- Beleidigen and Erpressen go through ai-privilege-dispatch, Use Amt through ai-amt-action-dispatch.
- aip_ExecDrohen, aip_ExecPamphlet and aip_ExecAnschwaerzen are not covered by this machine.

### [Run: Spionage (spy on a person)](machines/ai/ai-run-spionage.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- The message buffer is not cleared before use in this routine (ai_RunSpionage.c:13).

### [Run: Stammtisch (regulars' table)](machines/ai/ai-run-stammtisch.md)

- Source header lists only GOLDDETL; GOLD 0x0049fb80 and GOLDTL 0x0049f5c0 from functions.tsv.
- f_1c8 bit 0x2000000 lasts for one round: gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset).

### [Run: Studium (university study)](machines/ai/ai-run-studium.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- The routine looks the student up with id 0, not with the id in the order (ai_RunStudium.c:22). Whether this is a reconstruction artefact or original behavior was not checked against the native code.

### [Run: upgrade the Zunft (guild house)](machines/ai/ai-run-upgrade-zunft.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Source header lists only GOLDDETL; GOLD 0x004a0e60 and GOLDTL 0x004a08a0 from functions.tsv.

### [Run: use a special object (six methods)](machines/ai/ai-run-use-special-object.md)

- Method ids: 0x1e education, 0x22 security, 0x20 dynasty, 0x1c Ansehen, 0x21 Gemeinheit, 0x1b military.
- Targets: education and security pass no target (-1, -1); dynasty and military pass the id from the second order; Ansehen and Gemeinheit pass two ids from the second order.
- ai_RunUseDynastyObject and ai_RunUseObjectGemeinheit do not clear effect_direction before the call (ai_RunUseDynastyObject.c:32, ai_RunUseObjectGemeinheit.c:31); the other four do.
- ai_RunUseObjectGemeinheit scales four effect slots, the others one.
- ai_RunAlchemistryItems contains a seventh copy of this body; see ai-run-alchemistry-items.
- ai_RunUseObjectGemeinheit has no GOLD address in the source header (functions.tsv: GOLD 0x0049bc40).

### [Run: Verpruegeln (beat up)](machines/ai/ai-run-beat-up.md)

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Exists only in the TL clients (GOLDTL 0x00499950, GOLDDETL 0x00488390).

### [Search for eligible target persons](machines/ai/ai-target-search.md)

- The favor window is only applied when it is narrower than 0..100 and min < max (ai_CollectEligibleEntities.c:55).
- Only the most recently found person and the searcher are written into the exclusion slots as coded (ai_CollectEligibleEntities.c:62 to 67); earlier entries stay from previous iterations.
- No GOLD address in the source header; functions.tsv lists GOLD 0x004a61d0.

### [Secret room mode setup (modes 1 to 3)](machines/ai/ai-secret-room-mode-setup.md)

- Mode 2 also writes a wealth share (1%, 1.5% or 2% of the combined wealth) to second+8 and the target entity id to second+0xc. Mode 1 writes the target entity id to second+0xc.
- Mode 0 is ai_PrepareSecretRoomAction0, outside this slice part.
- Float thresholds are shown with integer arithmetic.

### [Social deed cooldown bits (+0x1e8)](machines/ai/ai-social-cooldown-flags.md)

- No code that clears these bits was found. The round change (gm_RunRoundUpdate) resets the words at +0x1c8 and +0x1cc but not +0x1e8, and no cm_RequestChangeBits call clears bits there, so the bits appear to last for the rest of the character's life. A write through another view of the record was not ruled out.
- ai_StartCannonTower sets bit 0x80000000 of the same word (ai_StartCannonTower.c:80).

### [Task and worker count for dispatch](machines/ai/ai-master-production-task-count.md)

- Addresses in the transitions are from ai_PlanMasterProduction. The same steps in ai_RunResourceMaster: count 0x0047ff26, clamp 0x0047ff64, gate 0x0047ff6e, counters 0x0047ffa3, trade only 0x00480303.
- Worker rule in the graveyard pass: entity of this building with a worker role, idle or on a kind 4 action (0x00483d50). In the resource pass: not on a kind 0x28 action, and not the Meister himself when he holds a kind 9 action (0x0047feb4, 0x0047fec4).
- How [7] and [8] advance is part of ai-meister-action-dispatch.

### [Trade message gate and per tick counter](machines/ai/ai-meister-trade-dispatch-counter.md)

- Gate and increment sites in GOLDTL: ai_MeisterTrade 0x48b190 and 0x48b1b1, ai_MeisterTradeAllgemein 0x48c51a and 0x48c53b, ai_MeisterTradeFernEinkauf 0x48cd49 and 0x48cd74, ai_RebalanceCityStock 0x48d59e and 0x48d5c9. The skip byte is written at 0x48a17b, 0x48b75f, 0x48c707 and 0x48ceff, before the cart is unloaded.
- A byte scan of the GOLDTL image for the address 0x100b0a4 finds only these four reads. No instruction writes ai_MeisterTradeAbortFlag through an absolute address, and the address lies in the zero filled part of .data, so the flag starts at 0. A write through a computed pointer cannot be ruled out and was not searched for.
- The other absolute references to ai_DispatchedTradeCount are the read in he_CountActiveTradeActions (0x47d212) and the reset in cm_ExAdvanceGameTick (0x4c94dd).
- The skip formula comes from he_CountActiveTradeActions.c:22 and ai_GetMaxActiveTradeActions.c, both byte matched. The simulator uses integer arithmetic for the float product population * 0.006.
- What the receiver does with byte +0x9d was not traced.

### [Upkeep pass of a service master (Wache, Diebe, Raeuber)](machines/ai/ai-meister-upkeep.md)

- ai_CalcMeisterWache is SIZE_MISMATCH in GOLDTL (0x00480330). The call order 0x00480354 to 0x004803c5 was confirmed in the disassembly.
- ai_CalcMeisterDiebe (GOLDTL 0x004813b0, SIZE_MISMATCH) and ai_CalcMeisterRaeuber (0x004823c0, NEAR_MATCHING) show the same chain in their C bodies (ai_CalcMeisterDiebe.c:139 to 169, ai_CalcMeisterRaeuber.c:93 to 104). Their native bodies were only checked for the ai_CollectGoodsResources call site (see ai-collect-goods-resources). The thief master calls ai_FlagIdleWorkersForRecovery only when its building holds object 0x60 (ai_CalcMeisterDiebe.c:166).
- Workshop masters of producing trades use ai-master-production instead; the warehouse master (Lager) uses the choice described in ai-meister-trade.

### [Upkeep purchase done bit (f_1c8 bit 8)](machines/ai/ai-buy-stall-goods-done-flag.md)

- The same bit is set by ai_CalcMeisterBank.c:178, ai_MeisterCollectTrans.c:188, 221 and 277, ai_RequestAusbauUpgrade.c:62 and gm_TryAutoUpgradeBuildingSlots.c:138, and tested by ai_CalcMeisterBank.c:48. Those functions are not sources of this machine.
- gm_RunRoundUpdate clears bit 8 of +0x1c8 at each round change (see round-entity-flag-reset), so the purchase happens at most once per round.

### [Upkeep purchase hour latch (f_1b4 bit 0x400)](machines/ai/ai-buy-stall-goods-hour-latch.md)

- The bit is set before the owner state and bit 8 checks at lines 80 and 83, so a call that fails those checks still uses up the hour.

### [Weapon and armor request list](machines/ai/ai-collect-goods-resources.md)

- RELOC match, so the C source is the evidence. The file's ADDRESS comments name GOLD and GOLDDETL only. The GOLDTL address 0x00485650 comes from the function list.
- Line 94 prices an armor request with ai_WeaponGoodsIds[j], the weapon id at the same index, not with the armor id.
- The function does not reset ai_ResourceCount and does not check the 0x80 row limit of ai_ResourceRequests.
- Callers confirmed natively: ai_CalcMeisterWache 0x00480370 (after zeroing both counters at 0x00480364 and 0x0048036a, followed by ai_PlanMeisterSupplies, ai_ArmMeisterWorkers, ai_MeisterCollectTrans and ai_MeisterTrade at 0x00480395), ai_CalcMeisterDiebe 0x0048144b and ai_CalcMeisterRaeuber 0x00482407. Only these call sites were read in the three callers. The rest of those functions is not covered here.
- ai_PlanMeisterSupplies rewrites entries of ai_WeaponGoodsIds (ai_PlanMeisterSupplies.c:46), so the lists are not constant. That function is outside this assignment.

### [All systems of the game](machines/app/game-systems.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Client program flow (WinMain)](machines/app/app-winmain-program-flow.md)

- WinMain is SIZE_MISMATCH in GoldTL and GoldDETL and a stub in Gold, so every transition was read from the GoldTL bytes at 0x544c50.
- The C source sets main_QuitAppFlag to 1 only inside the session condition. The native code stores 1 at 0x5452ff before testing gm_ClientModeFlags, which is what the session-gate entry models.
- GoldDETL (0x52b320) uses different addresses for two setup record bytes (0x64e85c and 0x78a76e), as recorded in WinMain.c.
- The meaning of global 0x7747ec has no name in the code. Its effect, skipping the menu with a fixed dynasty and mode 9, is verified.
- main_InitComMovieState is reached through main_PlayIntroMovies and main_PlayOutroMovie. No reader of the 0x29a movie state word was found in the reconstructed sources.

### [Client program overview](machines/app/app-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Deferred save requests in the frame loop](machines/app/app-pending-save.md)

- Who writes g_774988, cm_SaveRequestSlot and main_FrameCountdownTicks is outside this slice (command handlers).
- cm_SaveGameAndWait(flags, g_14ac5e8) is called on every counted frame, not only when the countdown ends.

### [Dialog text directives (io_AppendText)](machines/app/app-io-append-text-directives.md)

- The directive set and the handler addresses were decoded from the native jump table (index bytes at 0x51aea4, targets at 0x51ae3c, letters 0x25 to 0x77). The meaning of each handler is taken from the C source, which is SIZE_MISMATCH: the handler bodies were not compared with the native code instruction by instruction, so details inside a handler are unverified.
- Returns -1 when no text engine is loaded (0x1052de0), when the window has no text buffer, or when the text entry is missing or too long.
- The C handler for C also clears the window's parameter list and child controls.
- After the loop the expanded text is appended to the window text, the window is marked for redraw (value 2 at +0x10161b8) and d2_DrawWindow is called; with an X directive the frame is presented at once. This tail is described from the C source only.
- The article states used by u, U, b, B, e and E follow the same scheme as app-io-format-text-article; io_AppendText keeps its own local copy of that state.
- GoldDETL 0x503c00 has the same size (7527 bytes); Gold 0x515990 is 9 bytes longer.

### [DirectInput device setup and acquisition](machines/app/app-io-directinput-devices.md)

- The file's ADDRESS comments list GoldDETL 0x410480 and Gold 0x410770. functions.tsv lists GoldTL 0x411820 as RELOC with the same size as GoldDETL.
- In the reconstructed helpers the names are crossed: io_AcquireKeyboard acquires or unacquires the object stored in io_MouseDevice and io_AcquireMouse the one in io_KeyboardDevice. Both are always called as a pair, so the effect is the same.
- No release of the DirectInput objects is part of these files; shutdown is outside this slice.
- The cooperative level constants are passed as numbers. In the DirectInput headers 5 is exclusive foreground, 0xa is non-exclusive background and 0x15 adds the no-Windows-key bit to exclusive foreground.

### [DirectInput mouse event dispatch](machines/app/app-io-mouse-event-dispatch.md)

- RELOC in all three client editions (GoldTL 0x411fe0, GoldDETL 0x410c40, Gold 0x410f20). Gold uses its own globals and a mouse sensitivity level instead of the scale at 0x6772b8.
- The function returns at once when io_MouseDevice is null.
- Field indices refer to the 19-int state at io_ActiveInputState (0x14ce920): 3 left released, 4 left held, 6 left pressed, 8 right released, 9 right held, 11 right pressed, 12 middle released, 13 middle held, 15 middle pressed, 16 and 17 wheel.
- io_SwapMouseButtons exchanges fields 3 with 8 and 6 with 11 when io_SwapMouseButtonsFlag is set. The held fields 4 and 9 are not exchanged in that function.

### [Engine open sequence (main_OpenEngine)](machines/app/app-engine-open.md)

- Gold (0x5321c0) runs the same phases with older helper names (txt_CompileTextResources, nt_ConnectToHost, main_InitFrameRateTimer, d3_InitSnowMipMaps, evt_InitScriptEngine, main_DrainWindowMessages).
- GoldDETL (0x520500) prints the literal "$ADie Gilde - Gold Edition - Version 2.05$X" on the loading form instead of text 0x73.
- The function always returns 1, so the engine_ok failure branch in WinMain is not reachable from this body.

### [Fast-forward dialog (main_RunAdvanceGameDialog)](machines/app/app-advance-game-dialog.md)

- The file's ADDRESS comments list Gold (0x530820) and GoldDETL (0x51ebc0). functions.tsv also lists GoldTL 0x537210 as RELOC.

### [Frame handler stack and loop unwinding](machines/app/app-frame-handler-stack.md)

- The stack has room for 0x400 bytes, 128 entries of 8 bytes. Only the first 4 bytes of an entry (the handler address) are used in these functions.
- main_RunFrameLoop sets d2_DialogCloseRequested itself in three places: line 240 (dead local player during a kind 8 cutscene, value depth - base depth), line 301 (a cutscene started while the fast-forward dialog is open) and line 590 (round end requested while d2_RunWorldHudLoop is on top).
- WinMain zeroes both the depth and the close request after every session (0x545349).
- The exit-to-game-loop guard assumes main_RunGameLoop is at level 1, which holds when the session was started from WinMain with an empty stack.

### [Frame loop body (main_RunFrameLoop)](machines/app/app-frame-loop.md)

- Gold (0x5309d0) is a stub in the source tree. GoldTL (0x5373e0) and GoldDETL (0x51ed60) are RELOC and share this body.
- hotkeys_ran also needs d2_HudThemeResourceId != -1 and main_FrameLoopDepth == main_BaseFrameLoopDepth (line 526); the simulator output shows the flag part only.
- The mission overlay check at line 592 runs d2_HandleMissionTurnEnd(0x65fff) once per frame while gm_ActiveMissionEntityId != -1 in the world HUD, guarded against re-entry by main_HudOverlayTriggered.

### [Frame loop key dispatch](machines/app/app-frame-hotkeys.md)

- Key names follow the DirectInput keyboard scan code table (DIK_ESCAPE 0x01, DIK_Q 0x10, DIK_RETURN 0x1c, DIK_S 0x1f, DIK_SPACE 0x39, DIK_SUBTRACT 0x4a, DIK_ADD 0x4e, DIK_F12 0x58, DIK_END 0xcf). The code compares raw numbers only.
- In the code a bookmark scan also runs after key 0x58 and for the keys handled elsewhere; the dispatcher shows only the first match.
- main_ProcessGameHotkeys and main_HandleHotkeyAction carry only a GoldDETL ADDRESS comment. functions.tsv lists both in GoldTL as RELOC (0x592470, 0x5924d0).

### [Frame rate sampling timer](machines/app/app-frame-rate-timer.md)

- Gold calls the open function main_InitFrameRateTimer (0x520f10); it clears the same two tables at Gold addresses 0x75e920 and 0x935c00.
- The unit of the 0x47 argument of tb_OpenFunction is defined in the timer module, outside this slice.

### [Game session lifecycle (main_RunGameLoop)](machines/app/app-game-session.md)

- main_RunGameLoop is SIZE_MISMATCH in GoldTL and GoldDETL. All transitions were read from the GoldTL bytes at 0x5438c0.
- The disc prompt loop only repeats the message box. CheckGameDisc is called once before the loop, so answering with retry never continues the session.
- The test at 0x543bd1 uses mask 0x41, which already contains bit 0x40, so the separate bit 0x40 branch at 0x543cc0 cannot be reached.
- Which menu choice sets mode bit 0x08 is outside this slice. WinMain sets it in the auto start mode (value 9).
- gm_InitGameSession clears main_ExitGameLoopFlag and main_QuitAppFlag (gm_InitGameSession.c:43), which is why an ended session returns to the menu unless the pause menu sets main_QuitAppFlag again.

### [Game speed level keys (main_HandleHotkeyAction)](machines/app/app-game-speed-hotkeys.md)

- The level is not stored. Each call computes it as io_OptGameSpeed / 40 + 0.5 truncated, so the states mirror io_OptGameSpeed, which the options menu can also change.
- A network guest (bit 0x04 without 0x10) gets d2_ShowStatusBanner(g_14a5538) for either key and no state change (line 55). The simulator has no transition for that case, so the state stays.
- The file's ADDRESS comment lists GoldDETL 0x578180 only. functions.tsv lists GoldTL 0x5924d0 and Gold 0x589fc0 as RELOC.
- Nothing happens while d2_InsideBuildingActive == 1 or without a key (line 21).

### [Host server DLL handle](machines/app/app-server-dll.md)

- Read from the GoldTL bytes of main_RunGameLoop (SIZE_MISMATCH).
- No FreeLibrary call for a running server exists in main_RunGameLoop after the lobby. Where the handle is released at session end is outside this function.

### [Interior scene loading per building and Objekt type](machines/app/app-init-scene-context.md)

- init_LoadGebaeudeScene is RELOC in GoldTL and GoldDETL; neither function is listed for Gold. init_LoadObjektScene is NEAR_MATCHING, so its branch structure was read from the GoldTL bytes at 0x510c90; it agrees with the C source.
- Both functions pause the game clock callback (gm_AdvanceGameClock) around the load when mode bit 0x08 is set and it was not already paused, and resume it on every exit path.
- Differences of init_LoadObjektScene: it fades before the cache check with loop flags | 0x100080 (the Gebaeude version uses | 0x80 and, for a first load, also fades when d2_InsideBuildingActive is set), traverses with mask 0x1e0 instead of 0x160, and calls ch_PlaceOnGround for characters that keep their position.
- When no free context exists the code reports "init_LoadGebaeudeScene:Could not find a free universe..." and still continues with index -1.
- No transition back to unloaded exists in these two functions. d3_ResetSceneContextIndices, called from main_OpenEngine, is outside this slice.

### [Keyboard poll and key repeat](machines/app/app-io-keyboard-repeat.md)

- RELOC in GoldTL (0x4124b0); NEAR_MATCHING in Gold (0x4112e0) and GoldDETL (0x411000). Gold reads DirectInput 7 event records of 0x10 bytes, the others 0x14 bytes.
- Key-up events clear the key-down table entry and set the matching entry of a key-up table (0x14cf960 in GoldTL). Nothing in this function clears the key-up table.
- While io_InputSuspended is set a key that is already repeating keeps repeating, because the repeat part of the function does not test the flag. The machine shows the suspended case only for the idle state.
- The length of one tb_TimerTicks tick is not defined in this file.

### [Left button click, double click and drag detector](machines/app/app-io-mouse-left-click.md)

- Read from the GoldTL bytes at 0x411b80 (the function is SIZE_MISMATCH in all three client editions).
- The repository symbol names for indices 5 and 7 are io_LeftButtonDoubleClicked and io_LeftButtonDragLock. By behaviour index 5 is the drag latch and index 7 the double click; sv_UpdateObjectSelection starts the selection box from index 5.
- The press point (0x6b5ca4, 0x6b5ca8) is shared with the right and middle button detectors, so pressing another button moves the reference point.
- The function does nothing while io_InputSuspended (0x6b5c90) is set.
- A release of the right button after a right drag also clears the left held and left drag fields (0x411d97).

### [Main window message dispatch (main_WindowProc)](machines/app/app-window-messages.md)

- GoldTL 0x538250 and GoldDETL 0x51fb20 are RELOC. The file has no Gold address.
- Message names for 0x14 and 0x20a follow the standard Windows headers; the source macros use other names and the binary compares the numbers only.

### [math64.dll copy protection probe](machines/app/app-rainier-protection-check.md)

- The function is compiled without optimisation (#pragma optimize off), which is why the arithmetic is kept as written: j ends as 0x3e7 + 10 * 100 + 0xf9e + 0x10 = 0x177d.
- The default of the value input (0x7d0) fails the check; 0x7d1 passes.
- Only GoldTL has this function (0x544a90). Where main_VerifyMath64Protection is called from was not searched.

### [Pending article for the next noun](machines/app/app-io-format-text-article.md)

- The six stores of the state value (1 to 6) and the comparisons against 2, 4 and 6 were confirmed in the GoldTL bytes (state at [esp+0x1c]). The rest of the noun handlers is taken from the C source of this SIZE_MISMATCH function and is unverified in detail.
- The store for U at 0x51bdef is written as [esp+0x28] because three arguments are already pushed; it is the same variable as [esp+0x1c] in the other five handlers.
- In the C source the G handler clears the article state but not the plural flag; the S and s handlers clear both. The machine clears the flag for every article noun.
- If digits stand directly before the article position they are moved between article and noun (io_CopyTrailingDigits).
- In the S and s handlers the noun and the article are picked with io_SelectDelimitedString(text, digit, 4 or 8): 4 for s without the plural flag, 8 otherwise. That 4 means singular forms and 8 includes plural forms is inferred, not read from the text data. The G handler always uses 4.

### [Per-frame input polling order](machines/app/app-io-input-frame-poll.md)

- io_UpdateMouseClickState is SIZE_MISMATCH; its part was read from the GoldTL bytes at 0x411b80. The other functions are RELOC in GoldTL.
- Gold names the pop function io_PollInputSnapshots (0x411440, io_PollInputSnapshots.c). It does the same work on Gold addresses.
- io_SetMouseCursorPos writes one position into the polled state, the device state and the published state and, unless CursorOsBypass is set, moves the Windows cursor too.
- io_PollDirectInputMouse exists only in GoldTL (0x4123a0). It reports DirectInput errors as text ("Access to Input Device Lost", "Device not aquired" and others) and sets g_6772c4 (CursorOsBypass) to 1.

### [Person name layouts (io_FormatEntityNameMarkup)](machines/app/app-io-entity-name-format.md)

- RELOC in GoldTL (0x5186c0), GoldDETL (0x503130) and Gold (0x514ec0).
- The range test rejects index 0xfffe first, so the placeholder branch for 0xfffe that follows it cannot be reached.
- No C source calls this function by name. Its callers were not searched in the binary.
- The text bank base numbers come in pairs selected by byte +9 of the slot (sex). Which value means which sex is not stated in this file.

### [Queued mouse snapshots](machines/app/app-io-input-snapshot-queue.md)

- The append logic was read from the GoldTL bytes of io_UpdateMouseClickState (SIZE_MISMATCH), 0x411e7e to 0x411f80. It scans pending flags from slot 31 down, stores into the slot after the first pending one found, and into slot 1 when none is pending.
- The compared fields are state indices 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16 and 17 (left released, held, drag, double click; right released, held, drag; middle released, held, drag; wheel up and down). Cursor movement alone queues nothing.
- io_PopQueuedInputState copies indices 3 to 17 and the three shorts at +6, +8 and +10 (movement deltas). The cursor position is taken from the polled state only when CursorOsBypass is set.
- Gold's io_PollInputSnapshots (0x411440) is the same pop on Gold addresses (table at 0x1467440).
- If io_InputSuspended (0x6b5c90) is nonzero io_UpdateMouseClickState returns at once and nothing is queued or published.

### [Registry key handle for display settings](machines/app/app-io-registry-key.md)

- io_CloseRegistryKey forwards its argument to the import table slot (0x662010 in GoldTL, 0x615010 in GoldDETL, 0x5eb008 in Gold). The slot is taken to be RegCloseKey from the function's use; the import name was not read from the binary.
- io_OpenRegistryKey.c carries only a GoldDETL ADDRESS comment; functions.tsv lists it as RELOC in all three client editions.
- Callers are the d3 and dd display configuration functions (d3_ReadRegistryConfig, d3_WriteRegistrySettings, dd_ShowDeviceSelectionDialog and others), outside this slice.

### [Right and middle button click or drag detector](machines/app/app-io-mouse-secondary-button.md)

- Read from the GoldTL bytes at 0x411cd0 to 0x411da9 (right) and 0x411da9 to 0x411e7e (middle).
- Middle button differences: fields 12 (released), 13 (held), 14 (drag), timer 0x6b5ca0. Its release field is always cleared by this function (0x411e61), with or without a drag, so the game never sees a middle click edge from here.
- While the latch is set and the button stays down the timer restarts on each update without further effect.
- The repository symbol for index 10 is io_MiddleButtonHeld although the field is written from the right button. main_RunFrameLoop tests it to skip hover handling.
- The press point globals are shared with the left button detector.

### [Round end request flag](machines/app/app-round-end-request.md)

- The reset is read from the GoldTL bytes of main_RunGameLoop (SIZE_MISMATCH). The setters are in main_RunFrameLoop, which is RELOC.
- Other writers of main_RoundEndRequested outside this slice were not searched.
- The clock is resumed by main_RunGameLoop in its round end (tb_SetCallbackPaused(gm_AdvanceGameClock, 0) at 0x5445b1), only on the offline path.

### [Round loop of a session](machines/app/app-round-loop.md)

- Read from the GoldTL bytes of main_RunGameLoop (SIZE_MISMATCH) between 0x544048 and 0x5446e9.
- The wait after cm_EnqueueStagedPacket is a full loop on cm_GetCommandStatus in native code (0x54468c). The C source leaves it after one step.
- The loop that advances the clock to hour 0x17 has no bound in the code other than the hour field of the local time copy.
- The units of gm_AddTime arguments are not named in this file. The values 0x1e and 0x18 are copied from the code.
- main_RundenBeginn skips entities that are not locally simulated in a network game, and kind 7 slots in any network game.

### [Scene click handling (sv_HandleObjects)](machines/app/app-sv-click-target.md)

- Read from the GoldTL bytes at 0x5305d0 (SIZE_MISMATCH in all three client editions). The native control flow agrees with the C source.
- One click can combine several reactions in the code (for example camera flight plus building focus); the dispatcher shows the main one per target.
- sv_ClearObjectSelection clears d2_SelectedPerson, the selected flag of all 0x300 entity slots and sv_SelectedPersonCount.
- The purpose of sv_SelectionGuardFlag is not visible in this function.
- Every handled click on a scene object stores the hovered Gebaeude and the hovered Objekt (either may be null) into the two selection globals at 0x7e2aa0 and 0x7e2a9c, so clicking something else drops the previous building or item selection.
- GoldDETL 0x518f50 and Gold 0x52aea0 have the same size (1069 bytes) and were not compared.
- The building-entry path (d2_InsideBuildingActive with d2_EnteredBuildingEntity, d2_EnteredBuildingObjekt and its name) looks up the entrance object by name with d3_FindSceneObject(0, 0x60, 0, name) and clears the flag.

### [Scene hover target and cursor (sv_UpdateSceneHover)](machines/app/app-sv-scene-hover.md)

- Read from the GoldTL bytes at 0x52fde0 (SIZE_MISMATCH in all three client editions). The native control flow agrees with the C source.
- The pick tries object class mask 0x20 first and 0x40 second (d3_FindSceneObjectAtScreenPoint).
- Inside a building a contact_gate_ object is matched by name against the building's fittings (gm_QueryEntities with class 6 inside, 2 when visiting); fitting type 0xfd is the fallback exit.
- With picking switched off the function returns after the pick, so d2_HoveredSceneObject is updated but the typed hover pointers keep their old values. The simulator keeps the state in that case.
- Cursor ids are passed to the cursor code as numbers; their pictures are not defined in this function.
- The door and gate checks run after the kind switch for every hovered object, so they can also change the cursor of an Objekt, Gebaeude or character hover. The gate branch sets cursor 0x0b at 0x530327.
- GoldDETL 0x518760 has the same size (1830 bytes); Gold 0x52a6b0 is 3 bytes longer. Neither was compared.

### [Scene overlay modal counter](machines/app/app-modal-overlay-counter.md)

- A minimized window sets the counter to 1 at the start of every frame, so nothing is drawn while minimized.
- init_LoadGebaeudeScene and init_LoadObjektScene read the counter to decide whether to fade the screen; other writers outside this slice were not searched.

### [Selected people, selection box and move orders](machines/app/app-sv-person-selection.md)

- Read from the GoldTL bytes at 0x531620 (sv_UpdateObjectSelection) and 0x5305d0 (sv_HandleObjects); both are SIZE_MISMATCH in all three client editions. The native control flow agrees with the C source.
- The left drag latch is state index 5 of the mouse state (symbol io_LeftButtonDoubleClicked); see app-io-mouse-left-click.
- GoldDETL 0x519fa0 and Gold 0x52bef0 have the same size (1363 bytes) and were not compared.
- Which characters a selection box marks is decided in d3_UpdateCharacterBoxSelection and d3_UpdateSelectionBoxCharacters, called from main_RunFrameLoop, outside this slice.
- The gate order loop walks the 32 entries of ch_ContextCharacters and uses each entry with byte +0x188 set, not only entities whose slot flag is selected.
- A display counter is added for a selected person only while its action record matches its owner (+0x2c) and the player is inside a building or has a building other than type 0x120 selected.

### [Text formatting directives (io_FormatTextBuffer)](machines/app/app-io-format-text-directives.md)

- The directive set and the handler addresses were decoded from the native jump table (index bytes at 0x51c7e4, targets at 0x51c78c, letters 0x25 to 0x77). The meaning of each handler is taken from the C source, which is SIZE_MISMATCH: the handler bodies were not compared with the native code instruction by instruction, so details inside a handler are unverified.
- The function does nothing when hst_CommandlineErrorFlag is 0, when the text entry is missing or longer than 0x17c0 characters. Several handlers return early when the result would exceed 0x17cb characters.
- The article handling is detailed in app-io-format-text-article.
- The same function exists at GoldDETL 0x505970 and Gold 0x517700 with the same size (6455 bytes).

### [The game from start to exit](machines/app/game-client.md)

- This machine joins the main steps of WinMain, main_RunGameLoop and the round loop and leaves out the error paths between them. The linked machines contain every branch.

### [Window focus and device recovery](machines/app/app-window-activation.md)

- The source macro D3DERR_DEVICELOST_VALUE is 0x88760869. In the Direct3D 8 headers that value is D3DERR_DEVICENOTRESET, which matches the behaviour (wait until the device can be reset).
- The wait loop runs inside the window procedure, so no frames are drawn and no messages are pumped while it waits.
- In the code the reset and the resume happen in the same call as the activation; the poll event on reset-device only lets the simulator show the step.
- main_RunFrameLoop sets d2_SceneOverlayModalCount to 1 on every frame while main_WindowMinimized is set, so nothing is drawn in the background.

### [World HUD button dispatch](machines/app/app-hud-button-dispatch.md)

- The block runs only with flag 0x2000, without flag 0x100000, with a HUD theme loaded and at the base frame loop depth (line 526).

### [Background music scheduler](machines/audio/music-scheduler.md)

- The two start functions can return without starting a track (no group for the key, no table row, empty name). tp_msx_CurrentTrack then keeps its old value. The simulator does not model that.
- After an interrupt the old track is not stopped here. msx_StartTrack queues the new track behind it and fades the old one out (see music-track-channel).
- On a season change with a running track that is not the outdoor track the code only logs "Track still running after seasonchange is %s".
- msx_PauseStartTime = 1 after a season stop makes the pause test compare 1 + msx_PauseLengthMs with the current time, so the old pause length still applies from time 1.
- The interrupt score is read from msx_LocationTrackGroups[msx_FindActiveGroup()] without a check for -1.

### [Location track start](machines/audio/music-location-track-start.md)

- The meaning of the entity search (2, 4, gm_LocalPlayerSlot, 5, id) is not named in the code. The model calls its result owned.
- Both start paths set tp_msx_CurrentTrack and tp_msx_BackgroundTrack to the started track.

### [Miles Sound System startup flag](machines/audio/msx-ail-lifecycle.md)

- msx_CloseAllWaveDrivers walks all 4 entries of msx_WaveDrivers and returns -1 when any msx_ReleaseWaveDriver fails. msx_CloseAllStreams closes every nonzero entry of msx_StreamHandles for every open driver.

### [Music drivers and update thread](machines/audio/music-driver-lifecycle.md)

- msx_ShutdownDrivers calls msx_CloseAllStreams only when the track driver is open.
- msx_ShutdownDrivers does not wait for the thread. The thread may still be inside msx_UpdateTracks while the drivers are released; msx_UpdateTracks returns at once when msx_TrackDriver is 0.
- After a failed init no thread exists, so nothing deletes the critical section.

### [Music master volume fade](machines/audio/music-master-fade.md)

- The tick transitions come from GOLDTL 0x00420491 to 0x00420519 because msx_UpdateTracks is SIZE_MISMATCH. The tick does nothing when msx_TrackDriver is 0.
- SetMasterVolume clamps msx_MasterFadeScale to 0.0 and 1.0 and sends vol * scale to the track driver. The ambient driver is not scaled.
- msx_FadeMasterVolumeIfTrackActive forwards to FadeMasterVolume only when tp_msx_CurrentTrack is not null.
- Time is gm_GameTicks * 13, the same millisecond clock the voice code uses.

### [Music override for cutscenes](machines/audio/music-override.md)

- msx_RestoreMusicVolume tests only msx_MusicEnabled, not the frequency.
- msx_PlayOrFadeTrack is the same body without the override flag and the ambient switch.
- msx_StartMusicIfAllowed (d2.v1) also calls msx_OverrideMusicTrack. Its condition was not read.
- The scheduler skips its location check while tp_msx_CurrentTrack == tp_msx_MusicTrack.

### [Music track channel (msx_Tracks slot)](machines/audio/music-track-channel.md)

- msx_UpdateTracks has status SIZE_MISMATCH. Its transitions were read from GOLDTL 0x00420210 and agree branch for branch with the C body.
- An active slot whose handle is 0 is deactivated by the update (0x00420239), and its queued successor is started if that successor has a handle.
- Ambient tracks (is_ambient) are started on msx_AmbientDriver, always loop (loop count 0), close an existing handle before each start and are skipped by the fade and end-of-stream logic at 0x0042028c.
- stop-fade and stop-now do nothing while the track is only queued, because msx_StopTrack tests track->active.
- msx_StartTrack passes restart 0, which sets loop count 1. msx_StartAmbientTrack passes 1, which sets loop count 0.
- When no free slot exists msx_StartTrack writes is_ambient through a null pointer. The code has no check.
- GOLD 0x00423a90 and GOLDDETL 0x0041cd80 carry the same functions.

### [Music track fade ramp](machines/audio/music-track-fade.md)

- Read from GOLDTL 0x00420210 (msx_UpdateTracks is SIZE_MISMATCH). The native code uses unsigned division.
- A fade in that starts from a nonzero volume shortens the duration to start_vol * D / target, but the ramp still computes elapsed * target / dur, so the volume restarts from 0.
- A fade out from volume 0 has dur 0 and closes the stream on the first update.
- msx_StartTrackFade ignores a null track, an inactive track and mode 0.

### [Outdoor track selection by season](machines/audio/music-outdoor-track-select.md)

- A season value outside 0 to 3 leaves the name unchanged (default case). The simulator limits season to 0..3.
- The special track limit is 4 of 11 in spring and winter and 3 of 11 in summer and autumn.
- The GOLD and GOLDDETL twins were not compared.

### [Sample handle slot](machines/audio/msx-sample-handle.md)

- The playing and stopped states are AIL's. The game keeps only the handle table.
- msx_StartSamplePlayback is the GOLD build's twin of msx_StartSample (it calls msx_FindSampleIndex). GOLD 0x0042bd30. It has no GOLDTL address.
- msx_ReleaseWaveDriverSamples and msx_ReleaseAllWaveSamples release every handle of one or all drivers. They were not read line by line.

### [Sample voice playback](machines/audio/voice-playback.md)

- Every function returns early when sb_WaveDriver is 0. sb_AllocVoice then returns the shared sb_DummyVoice and sb_CheckVoicePlaying returns 1.
- sb_UpdateVoices returns before the per voice loop when sb_SampleFadeDuration is 0, so repeats and end callbacks also stop in that case.
- No writer of flag bit 0x10 was found under src/Develop. sb_PreparePrioritizedVoice and sb_PlayPrioritizedVoice set bit 4.
- playing_query is declared for sb_CheckVoicePlaying, which only reads the AIL status. The simulator does not update it.
- sb_SetVoiceLoopCount stores loop_count and forwards it to msx_SetSampleLoopCount without a range check.
- sb_StopAllVoices with a nonzero duration is modelled in voice-stop-all-fade.

### [sb_StartVoice start sequence](machines/audio/voice-start.md)

- sb_InitializeVoicePlayback is the GOLD build's copy of this function (GOLD 0x00427110, status SIZE_MISMATCH). Its C body has the same steps with goto exits. The GOLD native code was not disassembled; the machine is sourced from the RELOC matched GOLDTL sb_StartVoice.

### [Sound and music overview](machines/audio/audio-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Stop all voices with fade](machines/audio/voice-stop-all-fade.md)

- During the fade the code sets the volume to elapsed / sb_StopAllFadeDuration * vol, which rises from 0 to vol. The body is RELOC matched, so this is what the game does.
- sb_UpdateVoices checks sb_VoicesFadingOut before sb_SampleFadeDuration, so this mode also runs when the normal fade duration is 0.

### [Stream handle slot](machines/audio/msx-stream-handle.md)

- msx_CloseWaveStreams closes every stream of one driver and msx_CloseAllStreams every stream of every driver. Both return -1 when any close fails.

### [Track group active flag and score](machines/audio/music-group-score.md)

- msx_FindActiveGroup returns the first group whose active byte is nonzero, so at most one group is treated as active.
- A group started while it is already active gets the start bonus again.

### [Voice timed repeat](machines/audio/voice-repeat-timer.md)

- loop_count counts down to 1, at which point the repeat stops. A loop_count of 0 is never decremented and repeats forever.
- A voice with flag bit 4 gets repeat_interval 0 from sb_StartVoice, so it never repeats this way.
- The comparison is unsigned in the code.

### [Wave driver slot](machines/audio/msx-wave-driver.md)

- msx_OpenDigOutput has status NEAR_MATCHING, so the open path was read from GOLDTL 0x0042a120. The C body follows the same branches.
- Release does not close streams or samples still registered for the driver. Their table blocks are freed.
- msx_SetSampleHandleLimit refuses a change when more than one driver is open.
- msx_OpenDigOutput is NEAR_MATCHING. Checked in the native code: init test 0x0042a134, free index test 0x0042a13c and 0x0042a145, record allocation 0x0042a14e, AIL_waveOutOpen 0x0042a1a7, failure free 0x0042a1b4 with return -1 at 0x0042a1c9, the first driver test 0x0042a1ca to 0x0042a1e6, the two table allocations 0x0042a207 and 0x0042a22b and the return at 0x0042a2c6.
- The record is a PCM wave format: tag 1, channels, rate, bytes per second, block align, bits per sample (msx_OpenDigOutput.c:31 to msx_OpenDigOutput.c:38).
- The two table allocations are not checked for failure.
- Preference number 1 is DIG_MIXER_CHANNELS in the public Miles headers. The binary itself does not name it.

### [Action completion callback latch](machines/characters/ch-action-completion-latch.md)

- ch_CheckAniMorph is RELOC for GOLD and GOLDDETL and SIZE_MISMATCH for GOLDTL with the same 1085 byte size as GOLDDETL. The GOLDDETL body is used as evidence.

### [Action queue entry lifecycle](machines/characters/ch-action-entry-lifecycle.md)

- ch_ClearActionQueue frees the waypoint buffer (+0xf4) of kind 0x2d entries before removing them (character.c:122).
- For kind 0x2d with a supermap on the owner's scene, a target cell beyond the universe size removes the entry passed as insert position, not the new entry (character.c:198).

### [Animation pause toggle](machines/characters/ch-animation-pause.md)

- ch_GetCameraView in the same file maps a view index 0 to 3 to a fixed camera offset and rotation, lowered by 15 units for a sitting character. It is a lookup and not part of this machine.
- GOLD has ch_GetCameraView (0x00404c80) but no ch_SetAnimationPaused row.

### [Animation slots and morph transitions](machines/characters/ch-ani-morph.md)

- ch_CheckAniMorph is RELOC for GOLD (1082 bytes) and GOLDDETL (1085 bytes) and SIZE_MISMATCH for GOLDTL (1085 bytes). The GOLDDETL body is the evidence.
- The morph clip is named morph_<character pointer>. ch_FinishAni does nothing when a clip of that name already exists (ch_character_motions.c:36).
- The pending stream layer depends on byte +0x84: 1 selects layer 0x18, anything else 0x08; values of 1 or more are also used as attach mode (ch_CheckAniMorph.c:144).
- ch_StartLoopingAnimation attaches a clip into the seat slot (+0x74) and clears +0x70 (ch_StartLoopingAnimation.c:10). The seat slot is not part of this machine.
- ch_AttachAni loads walking and cart pulling streams as looping; GOLD reads the attach frame from 0x5f12a0.
- No reconstructed file in this slice writes +0x80. The queue-anim event stands for that writer.

### [Attached model follow (cart)](machines/characters/ch-attached-model-follow.md)

- The model is turned to face the character.
- On an overlay scene the floor height replaces the grid height unless it is more than 5 units lower; scenes with context index 0 add 3 units (ch_UpdateAttachedModelPosition.c:153).
- The floor height variable is read uninitialized when the scene has no floor object and the cell type is neither 0 nor 13 (ch_UpdateAttachedModelPosition.c:153); the code is modeled as written.

### [Bepflanzung (planting) placement loop](machines/characters/ob-bepflanzung-dialog.md)

- Native evidence: GOLDTL 0x005c5310, 1664 bytes, decompiler output and call list. The C body agrees on every branch.
- The loop only ends when main_RunFrameLoop returns 0. That d2_DialogCloseRequested makes it return 0 is handled inside main_RunFrameLoop and was not traced here; the frame-end guard models it.
- A failed preview load reports "ob_HandleBepflanzung(): Could not load 3D-Objekt-roup" and requests the close (0x005c58e3).
- The preview path is <groups>vegetation/*pfl_<name>_04.ogr.
- The plant command wait runs main_RunFrameLoop(0, 0x677c7) until cm_GetCommandStatus is nonzero; there is no timeout.
- GOLD has no row for this function. GOLDDETL 0x005a7590 has the same size and status and was not read separately.

### [Character action dispatch](machines/characters/ch-action-queue.md)

- ch_DeclareAction accepts kinds 0 to 63 and refuses a slot that already has a handler.
- ch_InsertAction replaces a kind without a registered handler by kind 0 and stores the original kind in the first parameter (character.c:147, character.c:203).
- Handlers without a child machine here (kinds 7, 0, 23, 46, 49 to 55, 52) live in files outside this slice's candidate list.
- The third ch_DeclareAction argument is the parameter count copied by ch_InsertAction: 3 for the walk kinds and ch_Move2Universe, 5 for UsingGate, 2 for the turn, 1 or 0 for the rest.

### [Character flag word (+0x8c)](machines/characters/ch-character-flags.md)

- Bit 0x0200 forces the low poly model (ch_Updatelowpoly.c:271) and bit 0x8000 blocks the idle avoidance walk (ch_Update.c:86). cut_SpawnCombatActor.c:51 sets 0x8000; no writer of 0x0200 was found in the reconstructed C.
- Bit 0x0002 is also set and cleared by ch_ExecPlayAnimation.c:19 and :25 and set by ch_ExecuteAttachAnimation.c:30, bit 0x0004 by ch_SetObjectAnimationPaused.c:19. Those files are outside this slice's candidate list.
- Bit 0x0008 is set at every walk removal path while ch_SceneDebugSwitch is nonzero: ch_WalkOnPath.c:91, :160, :189, ch_UpdateWalkOnPath.c:121, :201, ch_StartWalkAnimation.c:70, ch_BuildWalkPath.c:99, :166.
- ch_ApplyCharacterSeparation is SIZE_MISMATCH; the set (0x00402f62) and clear (0x00402fcd) of bit 0x0001 were read from the disassembly.
- GOLD ch_SetVisible also refreshes object lighting when showing.

### [Character update pass (ch_Update)](machines/characters/ch-update-frame.md)

- GOLD reads the model flag byte at +0x96d and the model scene at +0x208; GOLDTL and GOLDDETL use +0x163d and +0x20c.
- The idle avoidance walk uses action kind 0x2d (45, ch_WalkOnPath) with the current context index.

### [Characters overview](machines/characters/characters-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Connect building to the city path map](machines/characters/rd-connect-building-to-supermap.md)

- Native evidence: GOLDTL 0x004bd4e0, 1792 bytes, decompiler output and call list. The C body agrees on every branch.
- The door object is the child named dummy_TUER; the building object itself is used when it is missing.
- ai_FindPathFromNearestWalkable (0x004bdbe0) is SIZE_MISMATCH and was treated as a black box.
- Both the merged output path and the last scratch path (the door path) are painted.
- GOLD has no row for this function. GOLDDETL 0x004ab060 has the same size and status and was not read separately.

### [Context character counter (+8)](machines/characters/ch-context-counter-e8.md)

- The request amount is (rand(spec[6] - spec[5]) + spec[5]) * float at +0x1c of the character * the constant at 0x005ece60, with spec = gm_LookupWeaponSpec(0x16e). The third argument is the new counter value.
- What the counter stands for is not named in the code. Weapon spec 0x16e and the lifespan request suggest a damage over time effect; this reading is unverified.
- The writer of the start value was not found; the set event takes any value from the set_value input.

### [Context character update (Gold combat scene)](machines/characters/ch-context-characters-update.md)

- Native evidence: Europa1400Gold.exe 0x004cf000, 877 bytes, decompiler output plus the call list of the disassembly. The function has no row in the other editions; GOLDTL has a different function at this address.
- The table spans 0x007603a0 to 0x00760420 in GOLD, 32 pointers.

### [Create character at scene object](machines/characters/ch-create-at-scene-object.md)

- GOLD stores the owner pointer at model +0x200, GOLDTL and GOLDDETL at +0x204.
- ch_PreloadCharacterMotions loads each named motion that is not loaded yet, attaches it once and removes it again; walking and cart pulling are loaded as looping (ch_character_motions.c:104).

### [Fade action (kind 56)](machines/characters/ch-fade-action.md)

- Alpha is progress for a fade in and 1 - progress for a fade out, clamped to 0..1 and scaled to 255.
- The end test is alpha == 0 or alpha == 255, so a fade in whose computed alpha is exactly 0 would also end and hide the character (ch_UpdateFade.c:118). The start offset of one tick avoids that on the first call.

### [Finish animation helper](machines/characters/ch-finish-animation.md)

- Also used by ch_RunStandUpAnimation (ch-stand-up-animation).
- ch_AttachMotion builds the clip name from the kind's name in ch_ActionDefinitions and the character's model name (+0x130), and loads the stream as looping when it is not loaded yet.

### [Footstep sound latch](machines/characters/ch-footstep-sound.md)

- The voice counter only grows when sb_PrepareVoice returned a voice (ch_PlayFootstepSound.c:80).
- The sound plays at volume 0x28 with range 500.0.
- ch_WalkOnPath58 contains an inlined copy of this logic (0x0040ae09 onward).

### [Gear 0x172 visibility](machines/characters/ch-context-stealth-visibility.md)

- In the two visible states bit 2 of the node byte +0x212 is cleared before the transparency call and set again after it (0x004cf141, 0x004cf22b, 0x004cf258).
- The meaning of gear kind 0x172 is not named in the code.

### [Global fade slots](machines/characters/ch-fade-slots.md)

- ch_StartFade exists as a separate function only in GOLDTL (0x00402950).
- The intermediate alpha of an attached model is written with the main model's material pointer (ch_UpdateFades.c:74); the final reset uses the attached model's own pointer (ch_UpdateFades.c:86).
- Unlike the fade action, the slots do not touch the low poly model.

### [Held object attachment](machines/characters/ch-held-object-attachment.md)

- The object name comes from lpObjektePROT, record size 0x41, name at +1.

### [Idle noise animation](machines/characters/ch-idle-noise-animation.md)

- The attached clip gets started = 0 at +0x6c and its bit 0x10 at +0x6d cleared (ch_Update.c:113).
- Flag 0x2000 is only cleared on the path that removes the clip before an action runs (ch_Update.c:80).

### [Low poly model switch](machines/characters/ch-lowpoly-switch.md)

- Visibility is only switched when the node's field +0x218 shows that a change is needed (1 means currently hidden).
- GOLD (0x00402ba0, lines 28 to 178 of the file) also calls d3_UpdateObjectLighting after showing a model and uses model offsets +0x200, +0x84, +0x1c and +0x7c where GOLDTL uses +0x204, +0x390, +0x328 and +0x388.
- ch_LeaveLowPolyUnchanged (GOLDTL 0x00403870) is a three byte function that returns 0.
- ch_SetVisible calls ch_Updatelowpoly after changing flag 0x20 (ch_SetVisible.c:65).

### [Low poly walk clip](machines/characters/ch-lowpoly-walk-anim.md)

- Flag 0x80 is never cleared in the reconstructed C, so failed is modeled as final.

### [Pending separation offset](machines/characters/ch-pending-position.md)

- ch_ApplyCharacterSeparation (GOLDTL 0x00402d00, 744 bytes) is SIZE_MISMATCH. Only its flag writes and the three early exits were checked against the disassembly: flag test 0x18 at 0x00402d17 and 0x00402d8c, set at 0x00402f62, clear at 0x00402fcd. The offset computation follows the C body and is unverified natively.
- Offset per neighbor: direction away from it, length 3 * (limit - 2 * distance) / limit, y = 0. The last neighbor in the list wins.
- Both loops visit all 768 character slots.

### [Replan around blocking walkers](machines/characters/ch-replan-blocked-path.md)

- Native evidence: GOLDTL 0x00408540, 2776 bytes, read from the decompiler output. The C body matches it on all return paths.
- Search radius: 50 / cell size + 0.5, capped at 10. The goal search uses radius * 5 in the city or with a current floor, radius * 2 otherwise.
- The scan stops looking at further blockers once flags bit 1 is set (0x0040869c).
- A blocker whose own cache lists this character with flag 2 counts as blocking (flags 1), which stops two walkers from both slowing down for each other.
- GOLD uses a scene stride of 0x3e0 instead of 0x3dc and its own grid globals.
- Unverified remainder: the per cell flag tests of the scan loop (0x004086d7 to 0x00408905) were read from the decompiler only and are summarized in the scan_flags input, not modeled cell by cell.

### [Scene object record reader (rd_object)](machines/characters/rd-object-reader.md)

- GOLD rd_object (0x0044abb0, 3432 bytes) is a STUB in C and was not reversed here; this machine describes GOLDTL 0x00447110 and GOLDDETL 0x0043e890, both RELOC. Unverified remainder: the whole GOLD variant.
- A hidden marker makes the object invisible and prefixes its name with '!'.
- Kind numbers: d3_OBJECT_HIDDEN 1, d3_OBJECT_CAMERA 3, d3_OBJECT_MODEL 4 (object_kinds.h).
- The model block has two formats: from version 0x3a6c00a4 one optional LOD name, before that a list of model names plus a shadow model.

### [Sit down animation event (kind 47)](machines/characters/ch-animation-event.md)

- The name sit down is inferred from the flag 0x10 written at the end and from ch_RunStandUpAnimation, which requires that flag.

### [Stand up animation (kind 48)](machines/characters/ch-stand-up-animation.md)

- ch_QueueStandUpAnimation returns 0 without queueing when the character is not sitting.

### [Start movement request (packet 0x35)](machines/characters/ch-start-movement-request.md)

- Packet layout (0x99 bytes): type 0x35, who, key, target, mode, name[0x20], text[0x20].
- The server side handling of packet 0x35 is outside this slice.

### [Step to target position counter](machines/characters/ch-step-to-target.md)

- ch_StepToTargetPosition exists as a separate function only in GOLDTL. No caller was found in the reconstructed C, and gm_EquipDuelist.c:20 writes an int to +0x110 of a different object type.

### [Turn 90 start (direction choice)](machines/characters/ch-turn90-start.md)

- Native evidence: GOLDTL 0x004092d0, 485 bytes, full disassembly read. The thresholds are the doubles 0.2 at 0x006628f0 and -0.2 at 0x006628e8, read from the image.
- With a clip the second key's time is the last clip frame's time minus 30 and its rotation is the angle minus the rotation stored in that frame; without a clip the key time is 8 and the rotation is the angle.
- The function exists as a separate symbol only in GOLDTL. ch_ExecuteTurn90 (action kind 7, NEAR_MATCHING) is outside this slice's candidate list.

### [Wait action (kind 59)](machines/characters/ch-wait-action.md)

- The comparison is unsigned and strict, so a duration of 0 still waits one tick.
- ch_UpdateFade inserts this action with a duration of 0x4b (75) ticks.

### [Walk on path action (kind 45)](machines/characters/ch-walk-on-path.md)

- No reconstructed C file sets flags 0x20 or 0x40 of +0x160. They are modeled as external events.
- ch_WalkOnPath.c:157 to 174 handle +0x104 == 0 after the start attempt: without an animation the entry is removed, with a foreign animation the call returns. ch_BuildWalkPath zeroes +0x70, so this was not reached in the paths traced here.
- Walk animation speed (+0x60) per call: speed_scale * +0x1a0 * +0x1a4 * factor, factor 1.7 or 1.9 for slow walkers (flag 0x8 at +4) and the two constants g_6629b4 or 2.5 otherwise; the larger factor applies on cell types 6 and 0xb. Cell types 0 and 0xd leave the speed unchanged.
- The speed ramp +0x1a4 grows by 0.01 per call up to 1.0. ch_ReplanBlockedPath lowers it near blockers.
- ch_SceneDebugSwitch makes every removal path set flag 0x8 on the character.
- GOLD reads the model field at +0x200 where GOLDTL and GOLDDETL read +0x204.

### [Walk on path action, variant 58](machines/characters/ch-walk-on-path-58.md)

- Native evidence: GOLDTL 0x0040aa00, 3370 bytes, read from the decompiler output and the disassembly. The C body in ch_WalkOnPath58.c agrees with it on every branch used here.
- Nothing in this function writes a non-zero waypoint into the buffer at +0xf4, and no other writer was found in the reconstructed C. With an all-zero buffer the entry goes from walking to holding and stays there until it is cancelled. Whether another function fills the buffer is unverified.
- No writer of the block time stamp (+0x154) for kind 58 was found. ch_ReplanBlockedPath only accepts kind 0x2d.
- The missed waypoint check uses 1.2 times the segment length here, 1.4 in ch_WalkOnPathRotation.
- Unverified remainder: the float constants of the inlined turn and speed code (0x0040b241 to 0x0040b6ff) were compared structurally with the C body, not value by value.
- GOLD (0x00409bd0) and GOLDDETL (0x00409900) have the same 3370 byte size; only the GOLDTL body was read.

### [Walk rotation (ch_WalkOnPathRotation)](machines/characters/ch-walk-rotation.md)

- Turn step per call: elapsed ticks * 0.909, times 0.4 for slow walkers (flag 0x8 at +4), times 1.4 (negative turn) or 0.8 (positive turn) for flag 0x10, times 0.2, 0.14, 0.06 or 0.04 for yaw above 90, 60, 30 degrees or less.
- The 0.4 speed ramp is skipped for slow walkers (flag 0x8 at +4).
- The slow_ramp action also runs on the clamped path in the code, as modeled.

### [Walk to random dummy (kind 57)](machines/characters/ch-walk-to-random-dummy.md)

- A call with a call counter other than 0 returns at once (ch_RunWalkToRandomDummy.c:33). Every path of the first call removes the entry, so that case was not reached in the traced code.

### [Waypoint advance (ch_UpdateWalkOnPath)](machines/characters/ch-walk-waypoint-advance.md)

- With flag 0x8 of +0x160 (follow a named character) the path is rebuilt by ch_BuildWalkPathBuffer every fourth waypoint when the followed character moved more than 70 units (ch_UpdateWalkOnPath.c:135). ch_BuildWalkPathBuffer is SIZE_MISMATCH and was not traced.
- When the cooldown byte reaches 0 the blocker cache (+0x90, 0x80 bytes) is cleared (ch_UpdateWalkOnPath.c:149).
- In the city (scene d3_Universes) more than 4 retargets clear flag 0x10 (ch_UpdateWalkOnPath.c:159).
- Target speed (+0x5c) per waypoint: 45 or 75 or 15 by walker class, and for the last waypoint 24 or 64 or g_662924; tripled when the scene has a floor object (+0xac).
- ch_DownsamplePath keeps every n-th grid point, n = 2 for cart pullers (flag 0x10 at +4), otherwise 12 / cell size rounded, and always appends the last point.

### [Action point change with clamp (command 0x5a)](machines/commands/cm-health-clamp.md)

- An unknown entity id returns 1 without a change (command.c:7439).
- Server 0x5b (cm_ExModifyStamina, command.c:7455): byte +0x1b1 plus delta, clamped to 0..0xff, then amt_ReleaseEntityOffices. Server 0x5d (cm_ExModifyStat, command.c:7515): stat index 0..4 at +0x80, clamped to 0..gm_CharacterStatScale.
- The client handlers in those slots are cm_ExBlockCharacter (0x5b) and cm_ExModifyEntityLevel (0x5d). Their names differ from the server names; whether the server names are right was not checked.
- Reading +0x194 as action points follows from main_RundenBeginn.c:144 to 146, which adds 4 plus a bonus plus the event values each round, and from d2_CheckActionBlocker, which compares the same field with the cost of an action.

### [Alchemist action dispatch (command 0x64)](machines/commands/cm-sim-special-action-dispatch.md)

- Codes are shown as the characters of the 32 bit constant from high byte to low byte.
- All callees receive the packet tail at +0x10 and the pointer at +0x65 of the record's building (record + 0x16c). Three also get the building itself.
- Client slot 0x64 is ahm_DispatchCommand (GOLDTL 0x004cdb90), which lives in the game directory and has its own machine, alchemy-command-dispatch. command.c also holds a client build of cm_ExSimSpecialAction (command.c:7839) that adds a status 2 preset; it has no address in the client inventories.
- The meanings were read from the function bodies in alchemistry_logic.c. The callee names are inherited labels and partly mislead: ahm_ApplyColorComponent sets an essence value and ahm_AllocateEntitySlot adds a recipe.

### [Apply attribute descriptors](machines/commands/cm-apply-field-delta.md)

- Line references follow the client handler of command 0x16. The other three functions have the same structure: cm_ExSetAttribute client at command.c:4927, server cm_ExChangeAttribute at command.c:4745 and server cm_ExSetAttribute at command.c:4840.
- The id is first passed through cm_ResolveSpecialEntityId (client) or gm_GetFieldByType (server), so -2, -3 and -4 refer to the record created earlier in the same batch.

### [Attribute packet builder](machines/commands/cm-attribute-delta-packet.md)

- Three append functions share the same size test and header. cm_AppendPacketFieldDelta stores current minus previous value, reading the previous value at cm_PacketDeltaBase + offset. cm_AppendPacketFieldValue and cm_AppendCommandSyncField store the given values.
- cm_BeginPacketFieldDelta only updates cm_PacketDeltaBase when the entity id resolves (cm_BeginPacketFieldDelta.c:23). With an unknown id the previous base stays in use.
- Nothing stops an append or a send without a begin. The states describe the intended call order.

### [Batch completion window](machines/commands/cm-command-sync-window.md)

- The scan returns 0 at the first pending slot it meets, so a failed slot before a pending one is not reported until everything has finished.
- Replies can also arrive while the window is still open. The simulator only counts them after the seal.

### [Building upgrade step (command 0x3a)](machines/commands/cm-building-upgrade-level.md)

- gv_UpgradeField runs only when the type's class byte is 0x1d (command.c:6520).
- On success the result record gets status 2 (command.c:6527), the value other handlers use for failure. The server passes no result record, so this only matters for a caller with one.
- The condition byte is read through a 16 bit pointer at index 0x2e, byte offset 0x5c.
- Client handler: cm_ExGebUpgrade.c (GOLDTL 0x004cb7f0), not a candidate of this slice.

### [Cart dispatch](machines/commands/cm-cart-transfer.md)

- For the local player the function also calls d2_DispatchTutorialInput(0x24, dest, 0, 0) (cm_DispatchCartTransfer.c:75-77).
- The escort count is also stored in cm_LastCartEscortCount.
- cm_SendCopyEntityData is an inherited name. Here it sends an action message.

### [CHANGE_BITS check and apply](machines/commands/cm-modify-entity-field-bits.md)

- Server twins: cm_ChkChangeBits at command.c:2696 and cm_ExChangeBits at command.c:5133.

### [Client command pipeline](machines/commands/cm-client-command-pipeline.md)

- Two queues exist. cm_ClientPacketQueueHead holds outgoing packets in a ring of 0x8000 slots indexed by command tick. cm_CommandQueueHead holds packets ready to execute, taken from a pool of 0x2000 nodes.
- Without a server connection (nt_ClientSocket == -1) the flush step moves outgoing packets straight into the execute queue, so the same handlers run locally.

### [Command group hold and all-or-nothing check](machines/commands/cm-command-group-check.md)

- cm_CheckCommandGroup returns 1 on both paths, so the 'returned 0' branch of the callers never runs.
- If a check fails, the loop in cm_CheckCommandGroup exits through its condition and jumps to the error path without visiting the remaining members.
- The checks run before any member executes, so a later member is validated against the state before the earlier members changed it.

### [Command id dispatch (client and server tables)](machines/commands/cm-command-dispatch.md)

- Client table addresses: GOLDTL 0x0068a9e0, GOLD 0x0060bd78, GOLDDETL 0x00635030 (cm_IsQueuedCommandComplete.c:57-66). The GOLDTL table was read from the binary; every slot resolves to a named function.
- The GOLD and GOLDDETL tables were also read. Every slot that resolves to a named function has the same name as GOLDTL except: GOLD 0x1f cm_ExExitToFrameLoop, GOLD 0x3a cm_ExUpgradeBuilding, GOLD 0x3e cm_ExReplaceCharacterModel, and slot 0x02, which resolves to a 'return 1' stub listed under another name in each edition. 13 GOLD slots point at functions without an inventory name.
- The server table in command.c matches the SERVER binary table at 0x1002c3f8 slot for slot.
- command.c:2083 selects cm_ExKillSpieler for slot 0x21 in SERVER and GOLD builds and cm_ExRemoveSpieler otherwise.
- Handlers take (packet, result). The client passes the status slot of the request (or 0 when the packet carries handle -1). The server always passes 0.

### [Command ids 0x00 to 0x1f](machines/commands/cm-command-dispatch-00-1f.md)

- Client transitions cite the address of the table slot in the GOLDTL binary. Server transitions cite the table row in command.c.
- State labels use the names from command_ids.h where one exists, otherwise the client handler name. The names in command_ids.h are inferred, not original.
- cm_ChainNoop (server) and cm_ExNoop (client) return 0 and change nothing.

### [Command ids 0x20 to 0x3f](machines/commands/cm-command-dispatch-20-3f.md)

- Client transitions cite the address of the table slot in the GOLDTL binary. Server transitions cite the table row in command.c.
- State labels use the names from command_ids.h where one exists, otherwise the client handler name. The names in command_ids.h are inferred, not original.
- cm_ChainNoop (server) and cm_ExNoop (client) return 0 and change nothing.
- Oddity: cm_SetCharacterPosition returns 0 (success) after it moved the character, but writes 2, the failure mark, as the command status. A caller that polls the status would see a failed command although the character was moved.

### [Command ids 0x40 to 0x5f](machines/commands/cm-command-dispatch-40-5f.md)

- Client transitions cite the address of the table slot in the GOLDTL binary. Server transitions cite the table row in command.c.
- State labels use the names from command_ids.h where one exists, otherwise the client handler name. The names in command_ids.h are inferred, not original.
- cm_ChainNoop (server) and cm_ExNoop (client) return 0 and change nothing.

### [Command ids 0x60 to 0x69](machines/commands/cm-command-dispatch-60-69.md)

- Client transitions cite the address of the table slot in the GOLDTL binary. Server transitions cite the table row in command.c.
- State labels use the names from command_ids.h where one exists, otherwise the client handler name. The names in command_ids.h are inferred, not original.
- cm_ChainNoop (server) and cm_ExNoop (client) return 0 and change nothing.

### [Command queue setup and handshake](machines/commands/cm-command-queue-lifecycle.md)

- cm_ResetCommandQueue also sets cm_SessionQuitEntityId to -1 (cm_ResetCommandQueue.c:33).
- cm_WaitForQueuedCommand only flushes and polls while it waits. It scans the execute queue for the first node of the wanted type and does not run handlers.
- The server answers a type 3 packet by filling +0x14 with the connection id and +0x18 with 1 for the host or 2 for a guest (server.c:1325-1341).

### [Command status slot](machines/commands/cm-command-status-slot.md)

- cm_GetCommandStatus returns the status byte, or -1 for a handle outside 0 to 0x7fff. cm_GetCommandResult returns the pointer at +6, or 0.
- Result kinds were collected from the handlers in command.c and the client handler files. Kind 7 was not seen.
- Status 2 is ambiguous for a reader: it is written before the handler runs and stays when the handler fails.

### [Command system overview](machines/commands/commands-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Cutscene action dispatch (command 0x55)](machines/commands/cm-ex-dispatch-cutscene-action.md)

- Kinds 2, 3 and 6 first move the actor to the position and rotation carried in the packet (cut_SyncEntityTransform).
- The enum names in cutscene_action_ids.h are inferred from the callees.
- The actor record is looked up before the switch and dereferenced without a null test (cm_ExDispatchCutsceneAction.c:23-26).
- The server relays command 0x55 through cm_InitDefaultResponse without looking at it.

### [Cutscene participant reservation (command 0x59)](machines/commands/cm-cutscene-entity-lock.md)

- The release back to -1 is not in the command files. It was not located for this slice.
- The handler calls the check itself (command.c:7406), so the test also runs outside a group.
- Client handler: cm_ExCutsceneReady.c (GOLDTL 0x004cd590), not a candidate of this slice.

### [Desire packet builder](machines/commands/cm-desire-delta-packet.md)

- The handler cm_ExChangeDesire adds each value to the float at entity + 0x90 + index * 12 and clamps the result to 0..1000 (command.c:5102-5108).

### [Election candidate list (command 0x54)](machines/commands/cm-election-join-leave.md)

- Check twins: client cm_ChkJoinLeaveElection at command.c:2950, server at command.c:2864. They return the same verdicts without writing.
- The client handler for slot 0x54 is cm_ClientExJoinLeaveElection in cm_election_trade_commands.c (GOLDTL 0x004cd090). That file was not a candidate of this slice; the transitions cite the server handler.
- The handler presets status 2 and writes status 1 on the accepting paths.
- For 'cler' the check returns 1 when the election object is missing, the handler likewise (command.c:3029, command.c:7329).

### [Employ worker (command 0x3d)](machines/commands/cm-employ-worker.md)

- Server twin cm_ExEmployWorker: command.c:6642-6748. It writes gm_NextObjectId and rand() into the packet first and has no scene work.
- Client only: when the worker has no character instance yet, one is spawned at the residence or at the employer building (cm_ClientExEmployWorker.c:86-110).
- The packet field names in cm_employ_worker_cmd.h are partly misleading: 'player_id' is the employer building id and 'residence_id' the worker's home building.
- Without a residence id the worker's current building is used as its home (cm_ClientExEmployWorker.c:52).

### [Execute ready commands (client)](machines/commands/cm-exec-command.md)

- The three log strings are built with sprintf into local buffers and are not passed to a log call in this build.
- cm_ExecCommand always returns 0.

### [Flush outgoing packets](machines/commands/cm-flush-command-queue.md)

- The online loop sends the list head and unlinks it before the send completes. The ring slot stays referenced by nt_SendBuffer, which is why cm_EnqueueClientPacket refuses to reuse that slot.

### [Fragment chain completion and reassembly](machines/commands/cm-fragment-reassembly.md)

- Fragments are matched by sender connection slot and command tick, not by queue position.

### [Game speed index](machines/commands/cm-game-speed.md)

- Initial values: cm_GameSpeedIndex = 2 and cm_SimulationTickIntervalMs = 770 (command.c:1812-1814).
- The interval comes from cm_GameSpeedTickMs[index]. The table contents were not read.
- cm_SetGameSpeedSetting clamps to 4 and sends nothing when the index is unchanged (cm_client_request_packets.c:79-85). The index only changes when message 0x12 executes (command.c:5596-5602 on the server, GOLDTL 0x004c989a on the client).
- The transitions show the request and its effect as one step.

### [Graveyard sub command dispatch (command 0x60)](machines/commands/cm-graveyard-command-dispatch.md)

- The server names for sub commands 0 and 1 (AssignProductionSlot, gv_HireProductionWorker) and the function name cm_DispatchProduction are inherited labels for the same slots.
- Client: online it copies the id at +0x27 into gm_NextEntityId, offline it writes rand() to +0x2b (cm_graveyard_war_commands.c:85-90). Server: writes gm_NextObjectId to +0x27 and rand() to +0x2b (command.c:7647-7649).
- cm_DispatchGraveyardCommand does not exist in GOLD (cm_graveyard_war_commands.c:72). GOLD slot 0x60 points at a function without an inventory name.
- The graveyard callees themselves belong to another slice.

### [Group check for CHANGE_ATTRIBUTE](machines/commands/cm-validate-attribute-delta.md)

- Server twin cm_ChkChangeAttribute: command.c:2593-2692, same tests with log lines at 0x243d, 0x2479, 0x249b and 0x24a5.
- The check only runs for members of a 5..6 group. A lone command 0x16 goes straight to the handler.

### [Group check handler dispatch](machines/commands/cm-chain-check-dispatch.md)

- The client table address 0x0068ab88 comes from the call at GOLDTL 0x004c4d4e inside cm_CheckCommandGroup. Its ten non-default slots are the same ids as the server table.
- cm_ChkOfficeCandidate (0x44) and cm_ValidateGeneric (0x45) return 1 when the amt_ validator returns 0.

### [Object 0x12c slot commands (command 0x53)](machines/commands/cm-election-or-trade.md)

- The group check cm_ChkElectionOrTrade (command.c:2823) rejects 'cler' when years <= 1, rejects 'buy ' when no slot matches, and rejects every other code. It reads the object's year at a different offset expression than the handler (command.c:2833 against command.c:7188); both are quoted as written.
- The check queries prototype 300 and the handler 0x12c, the same number.
- The names 'election' and 'trade' are inherited. What object 0x12c represents in the game was not traced, so states are labelled by their effect.
- Client handler: cm_ClientExElectionOrTrade in cm_election_trade_commands.c (GOLDTL 0x004ccf10), not read for this slice.

### [Object sale and transfer (command 0x11)](machines/commands/cm-sell-objekt.md)

- The transitions follow the server body, which is EXACT in SERVER. The client twin in the same function (command.c:3982-4320) is NEAR_MATCHING in GOLDTL, GOLD and GOLDDETL and was not verified against the binary. Its C has the same tests without log calls and adds a status banner and a voice line for the local seller (command.c:4297-4312). Treat that client branch as unverified.
- Rejections 10 to 13 happen after the source was already decremented or credited. The command is not atomic at that point.
- Storage types are object prototypes 0x2a, 0x1db, 0x1dc, 0x116 and 0x1dd. For a source of these types the sale limit test compares the stock minus a reserve from compute_size with the amount (command.c:3797-3813). The reserve formula was not decoded.
- The group check cm_ChkSellObjekt (command.c:2477) repeats the source, storage and credit tests so that a group fails before any member runs. Client check: cm_ChkClientSellObjekt.c.
- Sales into or out of the market types 0x1db and 0x1dc update separate statistics; those lines were not modelled.

### [Placeholder ids for records created in the same batch](machines/commands/cm-last-created-id-slots.md)

- The server indexes the slot by packet byte 3, the sender's connection slot (command.c:1989-1996).
- The client twin uses three globals instead (cm_free_entity.c:12-24).
- cm_DistributeStartingWares relies on this: it sends the credit transfer for a new figure with target -2 right after the allocation request.
- The slots are never cleared. Before the first allocation they hold whatever the slot memory holds, 0 after a connection reset.

### [Production step (command 0x12)](machines/commands/cm-prod-objekt.md)

- The recipe is the item definition of the product: up to four material prototypes with per unit amounts, and an output count per unit at +0x36 (command.c:4431-4458).
- An allocation failure happens after the materials were consumed.
- Client handler: cm_ExProdObjekt.c (GOLDTL 0x004c8460), not a candidate of this slice.

### [Queue an outgoing command packet](machines/commands/cm-enqueue-client-packet.md)

- The same file holds cm_RequestAssignWorker (builds command 0x3d) and cm_SendCutCommand55 (builds command 0x55). Both only fill a packet and call cm_EnqueueClientPacket.

### [Raw payload staging buffer](machines/commands/cm-raw-payload-staging.md)

- Each fragment also gets its own status slot set to pending (cm_FlushPendingDataPackets.c:53).

### [Relation matrix update (command 0x1b)](machines/commands/cm-relation-matrix-update.md)

- The client function is NEAR_MATCHING in GOLDTL and SIZE_MISMATCH in GOLDDETL. The kind tests, the two slot lookups, the reject path and the common exit were read from the GOLDTL binary at the cited addresses.
- The decay constants were not decoded from the client bytes. They come from the server twin cm_ExCopyEntityData, which is EXACT in SERVER, and the client C body lists the same values.
- The server function name cm_ExCopyEntityData is inherited. Its body is this relation update.
- Matrix names in the client C are gm_EntityRelationMatrix and gm_RelationDeltaMatrix. Rows are source slots, columns are target slots.

### [Residence occupant counter (command 0x39)](machines/commands/cm-residence-occupancy.md)

- The old residence loses one occupant only if it is also class 1 and its count is above 0 (command.c:6466-6469).
- The handler dereferences the resident record even when the id was -1 and no record was found (command.c:6441 and command.c:6466).
- Client handler: cm_ExAssignResidence.c (GOLDTL 0x004cb6f0), not a candidate of this slice.

### [Server assigned ids for created records](machines/commands/cm-server-id-assignment.md)

- Handlers that need randomness do the same with a seed: the server stores rand() in the packet and seeds itself, the client seeds from the packet (for example command.c:3225-3227 and cm_ClientExEmployWorker.c:33-39).
- The offline path for the crime id increments first and uses the new value (command.c:5938). Other record types let their allocator advance the counter.
- Offline there is no server step: cm_FlushCommandQueue moves the request straight into the execute queue.

### [Server command queue processing](machines/commands/cm-server-process-command-queue.md)

- A failed srv_PutConnSCommand makes the function return -1 at once (server.c:1709, 1718, 1735).
- SERVERDE indexes the per slot queue tables by slot number instead of walking a pointer (server.c:1636-1644). The logic is the same.
- The server passes a null result pointer, so handlers never write a status record there. The client that issued the command runs the same command again when it comes back and fills its own status slot.
- Unlike the client walker, the server does not test fragment chains here.
- The dispatch table cm_CommandDispatchTable has 106 entries (types 0 to 0x69). The handlers belong to the command slice.
- held is a local that starts at 0 for every slot and every call, so a group whose end marker has not arrived is examined again on the next call.
- A failed srv_PutConnSCommand during the broadcast to the other slots also returns -1 (server.c:1717). The model folds it into put_ok.
- SERVERDE indexes the per slot queue tables by slot number (server.c:1638).

### [Starting figures and bonus distribution](machines/commands/cm-distribute-starting-wares.md)

- The wait loops call cm_FlushCommandQueue, cm_PollCommandQueue and ls_ID2Ptr but not cm_ExecCommand. ls_ID2Ptr was not read for this slice, so which call runs the handlers during the wait is open.
- The loop treats -1 (a failed command) the same as 1 and moves on.

### [Straftat (crime) record state](machines/commands/cm-straftat-record-state.md)

- cm_ExRemoveStraftat passes results 1, 2 and 3 of gs_RemoveStraftat through unchanged and writes status 1 only for result 0 (cm_ExRemoveStraftat.c:8-19).
- cm_ExUpdateStraftatState reports status 1 when at least one record changed, else 2 (cm_ExUpdateStraftatState.c:11-13).
- gs_RemoveStraftat decrements count first when it is positive, so the simulator's 'count > 1' guard stands for 'count is still nonzero after the decrement'. The initial count of a new record comes from the packet and was not traced; the simulator starts it at 1.
- cm_PruneCompletedStraftaten requests removal of every open record without force and of every claimed record whose action no longer exists with force. After 0x20 requests it steps the command queue until the last one has a status.
- On an offline client cm_ExAddStraftat numbers the record with its own counter. Online it takes the id the server wrote into the packet (command.c:5934-5938).
- Removing a record also clears its evidence links in cm_CrimeEvidenceLinks (gs_RemoveStraftat.c:44-58).
- Callers of the claim: he_StartCourtTrial passes its action id. cut_NotifyProzess and he_ClearEntityActions send the release. Those files belong to other slices.

### [System message dispatch (command 0x20)](machines/commands/cm-ex-sysmessage.md)

- The client function is SIZE_MISMATCH in GOLDTL, so the dispatch was read from the binary: the bounds check at 0x004c9586, the 21 entry jump table at 0x004c9920 and each case target. The calls and global stores of every case were compared with the C body and agree.
- Global addresses are GOLDTL addresses. Most have no name in the inventory; state labels use the address.
- The handler copies the 0x99 byte packet to the stack first and formats 'cm_ExSysMessage() type: %i' into that copy before writing the result.
- The client always returns 0. The result record gets kind 0 and a null pointer.
- GOLD and GOLDDETL twins (0x004c89b0, 0x004b6d30) were not disassembled. The C body gives them the same switch with other global addresses.

### [War event record create or update (command 0x5e)](machines/commands/cm-war-event-upsert.md)

- Server twin cm_ExAllocWarEvent: command.c:7576-7629, same steps. It also writes gm_NextObjectId into the packet at +0x10 so that clients allocate the same id.
- The level byte is added as an unsigned 8 bit value and then capped, so a sum above 255 wraps before the cap.
- What the level byte and the other fields mean in game terms was not traced.

### [Alchemist candidate draw](machines/crafts/alchemy-candidate-deal.md)

- d2_DispatchAlchemyOrder was read only at the call site: it clears the draw slot after ahm_DispatchAlchemistCommand. The exact success condition it tests was not read.
- The shuffle swaps two random list positions 2 * count times.
- ahm_PickRandomUnknownRecipe (same file) picks a recipe the alchemist does not know yet by walking the recipe table with a random step. It keeps no state.

### [Alchemist laboratory lifecycle](machines/crafts/alchemy-lab-lifecycle.md)

- ahm_ExAllocAlchemist is EXACT in the SERVER build (0x1000bdf0) and NEAR_MATCHING in GOLDTL (0x004ee290) and GOLDDETL (0x004da6d0). The model follows the shared C body verified by the SERVER match. The client only parts (copying first and last name from the name tables, spawning the 3D character, assigning the head icon) were not verified against client native code.
- The simulator sets recipes to 1 after a load because the saved slot contents are not modelled.
- ahm_HandleFireCommand returns 0 and changes nothing when the alchemist character named in the record no longer exists.

### [Alchemy command dispatcher](machines/crafts/alchemy-command-dispatch.md)

- The tag names are inferred (alchemy_command_tags.h). Read as text the values are 'cRSa', 'SsCa', 'EriF', 'SmSa', 'Rdsa', 'Rdaa'.
- Request side: ahm_RequestSetMatchingSlotValue, ahm_RequestApplyColorComponent, ahm_SendFireCommand, ahm_SendSetFloatValue, ahm_RequestSlotClearMatch and ahm_UnlockSlotRecipe build the command and pass it to cm_RequestAhmCommand. Each returns -1 without sending when ahm_CheckFlag fails, and the recipe requests also when the recipe is unknown or no slot is free.
- The SERVER build has the fire handler as ahm_FireEntityAndCleanup and the set value handler as ahm_SearchAndSet in alchemistry_logic.c.

### [Alchemy essence setter](machines/crafts/alchemy-essence-component.md)

- ahm_RequestApplyColorComponent clamps the fraction to 0.0..1.0 before sending.
- Readers divide the byte by 252 (ahm_GetRecipeQuality, 1/252 = 0.003968254).
- The code calls these values colour components; the load and score code calls them essences.

### [Alchemy recipe slot](machines/crafts/alchemy-recipe-slot.md)

- Research time: ahm_CalcResearchDuration gives 0x3840 (14400) minus a recipe dependent part, reduced by up to half through essence 0. ahm_CalcResearchStep scales it by (1 - essence2 * 0.5) and by the remaining progress and returns the progress gained for the time available.
- The unit of the 14400 base is not stated in the code.
- The percent variables stand for floats. The game stores 0.0 to 1.0.

### [Building site vegetation visibility](machines/crafts/bauplatz-vegetation-visibility.md)

- The state is recomputed on every call; the persistent part is the visible flag of each vegetation object in the scene.
- lc_SetVegetationVisible shows object i when i is less than the detail byte or the detail byte is 2.

### [Command packet length by command id](machines/crafts/command-payload-size.md)

- The command names are the inferred names from command_ids.h; ids without an entry there are documented with their length only.
- Edition difference: command 0x32 is 0x30 bytes in the client builds (GOLD 0x004c3180, GOLDTL 0x004c3a50, GOLDDETL 0x004b1500) and 0x34 bytes in both server variants in alchemistry_logic.c (SERVER 0x1000c710, SERVERDE 0x1000b9d0). All other cases are equal in the three source variants.
- The 0x20 rule is written as ((byte 0x10 != 0xe ? -1 : 0) & 0x7c) + 0x11.
- Cases 0x16 and 0x17 share one body. Its test for id 0x16 selects between two identical branches.
- The simulator starts the list at 0x15 on the first entry event because the header length is added when the walk begins.

### [Crafts overview](machines/crafts/crafts-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Game pause](machines/crafts/game-pause-loop.md)

- gm_InWorldHud is set to 1 on exit whatever its value was before the pause.
- The meaning of loop flags 0x2000 and 0x100000 is not visible in this file.
- This function lives in lc_location.c, which is why it is filed with this slice.

### [Grave plot tenancy and condition](machines/crafts/graveyard-plot-lifecycle.md)

- Failed checks return -1 (no graveyard or city owned), -2 (not category 0x1d), -3 (no record), -4 (section inactive), -6 (entity in the command not found) or -7 (no such plot) and change nothing. The simulator ignores commands with valid == 0.
- friedhof_logic.c holds a SERVER and a client copy of gv_SetGraveHolder. The line references point to the client copy (GOLDTL 0x004f2a80).
- How a plot is first rented (gv_RentGravePlot in spiel_client_004f.c) and how bodies are placed (gv_BuryInGrave, SIZE_MISMATCH) were not read.

### [Grave plot upkeep decision](machines/crafts/graveyard-plot-round-update.md)

- Read from GOLDTL 0x004f3ef0 (NEAR_MATCHING C). The native branch order equals the C body.
- The unit of the paid-until word and of the duration 10 is the unit of gm_GameTime (game rounds, inferred).
- gv_SendExtendProductionTime and gv_RequestUpdateProductionProgress have production names, but here they act on grave plots: the handlers are gv_ExtendProductionTime and gv_UpdateGraveCondition in friedhof_logic.c.

### [Graveyard (Friedhof) plot upkeep pass](machines/crafts/graveyard-round-update.md)

- gv_UpdateGraveyardPlots is NEAR_MATCHING, so the flow was read from GOLDTL 0x004f3ef0. Every branch and call of the native code has a counterpart in the C body. GOLD 0x004f1de0 and GOLDDETL 0x004dffb0 were not disassembled.
- The meaning of entity state 6 and 7 as human player is inferred from he_NotifyContractDefault, which only posts its message for those states.

### [Graveyard section activation](machines/crafts/graveyard-section-flags.md)

- The handler never clears a flag. Repeated activation of an open section writes the same bytes again; those self loops are omitted.
- A type other than 1, 2 or 3 returns -8. The other error codes are those of graveyard-plot-lifecycle.
- Who sets the section 0 byte (+0x18) was not read (gv_AllocGraveyardField is the likely place).
- Line references point to the client copy of gv_ActivateSection (GOLDTL 0x004f2c00); the SERVER copy precedes it in the file.

### [Graveyard upkeep command throttle](machines/crafts/graveyard-command-batch.md)

- Read from GOLDTL 0x004f3f6b to 0x004f3fa0.
- Not every send increments n in the C body (the free extension for the owner's own plot and the paid extension count differently). The simulator counts every send.

### [Hire alchemist command (ahm_ExAllocAlchemist)](machines/crafts/alchemy-alloc-alchemist.md)

- Evidence is the C body that matches the SERVER build byte for byte (0x1000bdf0, EXACT). GOLDTL 0x004ee290 and GOLDDETL 0x004da6d0 are NEAR_MATCHING and SERVERDE 0x1000b0d0 is RELOC. Unverified remainder: the client only blocks under #if !defined(REBREW_SERVER) (name copy from the tables at 0x14b5908 and 0x14b596c, init_SpawnBuildingCharacter, ch_AssignHeadIcon) were not checked against client disassembly.
- The SERVERDE build returns 0xffff for a wrong building type without the log call.
- The skill factor is ((essence3 / 252) + 1) * 0.5.

### [Kerkerplan (dungeon plan) hotspot loop](machines/crafts/kerkerplan-hotspot-loop.md)

- Kerker is German for dungeon or jail. The dialog itself (d2_RunKerkerplanDialog) belongs to the UI code.
- This function lives in lc_location.c, which is why it is filed with this slice.

### [Action of one duellist](machines/cutscenes/cut-duel-move.md)

- The chance to hit is 80 percent of skill 3. Special object 0x16f multiplies it by 1.5 and a taunt by 0.66. Special object 0x2b5 cuts the damage by a quarter (cut_ResolveDuelShot.c:49 to 67).
- A dodge reduces the random damage to 5 to 19 instead of 15 to 44; the model halves the roll to show this.

### [Auction of a lease (Auktion)](machines/cutscenes/cut-auction.md)

- The reduced price is 90 percent of the full one (constant 0.9 at 0x00664090). The other tenth goes to the office holder.
- If nobody bids in a later round, the stored bid of the former leader becomes -1 while he stays the winner (0x004e3a19, 0x004e3b24). He would then be charged -1. This follows from reading the code and was not tested in the game.

### [Battle arena setup](machines/cutscenes/cut-battle-arena-setup.md)

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- GOLDTL status is NEAR_MATCHING. Every branch, call and string reference of 0x004d1ff0 was compared with the C body and agrees. Not checked instruction by instruction: the loop bounds of the table resets (0x4d2170 to 0x4d21f0), the float constants of the scale and damage factors, and the index arithmetic of the border loop (0x4d2988 to 0x4d2a1a). Those details follow cut_SetupBattleArena.c:201 to 226 and 442 to 461.
- Cart entity types 0x134, 0x135 and 0x136 select the small, medium and large cart model.
- The sample bank globals are named Attacker* for the building at +0x10c and Defender* for the building at +0x14.

### [Battle screen loop](machines/cutscenes/cut-combat-tactical-loop.md)

- The movement and attack steps of a single fighter are described in combat-unit-task, the frame update in ui-d2-combat-turn-frame.

### [Bid of a computer character](machines/cutscenes/cut-auction-ai-bid.md)

- The result is raised by its remainder modulo 32 (line 53); the model leaves this out.
- The wealth share is rolled twice (lines 38 and 39), once for the comparison and once for the value, so the final limit can differ a little from the compared one.

### [Carrying out a sentence](machines/cutscenes/cut-prozess-punishment.md)

- The execution time is set near line 140 (one day later, at 10:00). The method is random among five (line 145).

### [Combat cutscene (Kampf) main sequence](machines/cutscenes/cut-combat-cutscene.md)

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- GOLDTL is the documented edition. GOLD and GOLDDETL use other offsets for the arena timer, team dummy tables and the night flag (CUT_*_OFS macros) but the same sequence.
- In skip mode the second gear wear loop looks up list_a[i] while testing list_b[i] (cut_RunCombatCutscene.c:243). The function is RELOC in GOLDTL, so this is the shipped behavior.
- The outro script name and the exact text of ids 0x1144 to 0x1146 were not read from the string tables.
- cut_NotifyCombatCutscene (the type 3 check callback that mails both parties, NEAR_MATCHING in GOLDTL) is not modelled here.

### [Combat intro flight and battle music](machines/cutscenes/cut-gfx-combat-intro.md)

- The matching outro (cut_RunCombatFlightOutro) is a transition of cut-combat-cutscene.
- Track names are the mp3 symbol names; the files were not opened.

### [Combat start dialog and ransom offer](machines/cutscenes/cut-combat-start-dialog.md)

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- The ransom page prints 10, 50 and 80 percent of the goods value (cut_RunCombatStartDialog.c:242) but the third line hands over 90 percent (line 281). Acceptance chances are 1 in 90, 41 in 90 and 81 in 90.
- After a right click on the ransom page the function returns 0 without setting cut_CombatResolved, so the caller still runs the battle round. The state name bought_off is kept only for the return value.
- The return value is ignored by cut_RunCombatCutscene; only cut_CombatResolved and cut_PlunderedAmount are read.
- Text ids 0x112e to 0x1143 were not read from the string table; meanings come from their arguments.
- GOLD uses button action 0 for accept, GOLDTL and GOLDDETL use 2.

### [Court trial (Prozess)](machines/cutscenes/cut-prozess-trial.md)

- The reduction for a guilty plea is severity * sympathy * 0.002 (0x004dd875 to 0x004dd893); the model uses a fixed 10 points instead.
- When a human accuser gets an office holder sentenced to level 4 or more, his mission counter 0x13 goes up (0x004debf1). Sentences 4, 6 and 8 against an office holder also raise a counter in the accuser table (0x004ded07); its meaning is unknown.
- If the defendant carries special object 0x22e, the relation between him and each of the three judges drops by 26 points, while that between the accuser and each judge rises by 26 (0x004df01b to 0x004df093), and the base sentence is one level lower (gm_CalcProzessBasePenalty.c:75). Which item it is was not looked up.
- The votes of the assessors are read from the two answer slots directly after the judge (0x004de998, 0x004dea60), so the parties must stay in their usual order.
- The final cleanup releases one sample bank twice and another one never (0x004df19a, cut_RunProzess.c:908). Native code and C agree.

### [Cutscene queue scheduler](machines/cutscenes/cut-cutscene-scheduler.md)

- The model shows one entry. The real function handles all 96 entries in one call.
- An entry with field +4 (done) already set starts 60 minutes early, because line 113 compares with the shifted time. This field can also be set over the network; that path is not modelled.
- Who sets field +0x28 was not traced. The model sets it directly after a successful check.

### [Cutscenes overview](machines/cutscenes/cutscenes-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Death of a family head (Tod)](machines/cutscenes/cut-death-cutscene.md)

- Calls and branches of the native code agree with the C body. Register moves and constants were not compared one by one.
- What gives a character the second chance (entity flag bit 1) was not traced.
- Whether the network player leaves the session after the liquidation is decided elsewhere and was not read.

### [Deciding a battle](machines/cutscenes/cut-combat-winner.md)

- The symbol names are reversed: cut_CombatDefenderEntity is the party that started the fight and cut_CombatAttackerEntity is the attacked one. The roles come from the combat start dialog and the arena setup.

### [Duel (Duell)](machines/cutscenes/cut-duel.md)

- Computer duellists cheat in one of five cases. In later rounds they shoot in about half of the cases, taunt in about a third and dodge otherwise (cut_SelectDuellResponse.c:11 to 27).
- The early shot of a cheater can already end the duel. The flag for a finished duel is cleared after the paces (0x004e0d04), so the first round is still played in that case.
- That the health added after the duel stands for medical treatment is inferred from the value (points * 5) and from the fact that cheaters do not get it; the texts 0x111e to 0x1121 were not read.

### [Execution (Hinrichtung)](machines/cutscenes/cut-hinrichtung.md)

- The order of the actors comes from the trial code, which puts the Catholic and the Protestant judge (gm_RichterKatholisch, gm_RichterEvangelisch) at places two and three. Their parts in this scene are inferred from the script arguments.
- Rain is created only for weather 1 but removed for weather 1 and 2 (line 132).

### [Give up, attack or flee (turn-based party AI)](machines/cutscenes/cut-combat-team-ai.md)

- The escape order is skipped when d3sm_3D2SuperMap succeeds (0x004d81a7, and 0x004d4579 in cut_UpdateCombatTeamOrders). Success is the normal case, so wounded fighters practically never flee through this code. Native code and C agree here.
- No caller of cut_UpdateCombatTeamAI or cut_UpdateCombatTeamOrders exists in the recovered C; native callers were not searched. The battle screen uses cut-combat-team-mode-assignment instead, so this AI may be unused.
- cut_UpdateCombatTeamOrders (0x004d4430) applies the same attack or flee rule directly to the order slots. After the first round it keeps running escape and conquest orders and attacks on living targets (0x004d4458 to 0x004d4482).

### [Hidden fighter](machines/cutscenes/cut-combat-cloak-visibility.md)

- The code never makes a fighter visible again who loses the item during the fight; the last rule only means that he is left as he is.

### [Lingering damage of a fighter](machines/cutscenes/cut-combat-poison-countdown.md)

- Damage can kill the fighter at any time; that end is handled in duel-hit-resolution and the battle winner check.

### [Mouse pointer on the battle map](machines/cutscenes/cut-combat-hover-cursor.md)

- Item ids are given where the weapon name is not known from the code read here.
- Line 144 would show the weapon pointer over own men with the right shift key, but line 88 counts no selected fighter while the key is held, so that case cannot occur.
- The GOLDDETL build of this function is NEAR_MATCHING; the GOLDTL build used here matches.

### [One attack of a fighter](machines/cutscenes/cut-combat-attack.md)

- Line 135 reads the weapon record without the null check of line 74, so a fighter without any weapon record would crash the game; whether that can happen is unknown.

### [Order of one fighter](machines/cutscenes/cut-combat-unit-order.md)

- The meaning of task 3 and order 8 is not certain. The function name says that the fighter leaves his order slot.
- That gm_FindBestCombatCell prefers places with many enemies is inferred from its name; the function was not read.
- The test at line 30 is wide: a fighter without a character object also passes it and would be read through a null pointer at line 40.

### [Playing one cutscene](machines/cutscenes/cut-execute-cutscene.md)

- The shipped code at 0x004e5b86 (cut_ExecuteCutscene.c:269) tests (flags == 0) & 2, which is never true, so the early return for events without a human player cannot happen. Such an event without flag 2 is therefore shown.
- The handler table is filled in src/Develop/DieGildeAddOn/game/he_consolidated.c:58 to 107.
- cut_SkipMode and the turn counter are reset at 0x004e5a84 to 0x004e5abc, before the decision.

### [Questions to a human in court](machines/cutscenes/cut-prozess-prompt.md)

- In the GOLD edition the second button has the number 0 instead of 2 (cut_PromptProzessChoice.c:26).
- The offered instruments are a shuffled list; the model continues from the first one instead.
- The plea also stores the health of the defendant for the torture that may follow (line 64).

### [Selecting fighters with the mouse](machines/cutscenes/cut-combat-selection-box.md)

- Which fighters the frame catches is decided in the frame drawing code, not here; the count is an input of the model.
- The recovered name io_LeftButtonDoubleClicked is misleading: the code uses the flag as the held button.

### [Summons to court](machines/cutscenes/cut-prozess-notify.md)

- The check of the defendant looks at the blocked byte of the accuser by mistake (cut_NotifyProzess.c:59). A blocked defendant is therefore not noticed. The shipped code does the same.
- The text 0x11d7 is appended to every summons.

### [Task mix of a computer-led party](machines/cutscenes/cut-combat-team-mode-assignment.md)

- Suitability (cut_ScoreCombatUnitMode.c): strong men attack, weak men and men without ammunition loot, men already conquering keep conquering, and wounded men guard or escape.

### [Thrown weapon leaves the hand](machines/cutscenes/cut-combat-thrown-weapon.md)

- What a bomb does afterwards is described in cut-active-bombs.

### [Toby test cutscene](machines/cutscenes/cut-toby-cutscene.md)

- The registration in he_consolidated.c:58 passes cut_NoopTobyCutsceneStep (a single ret) as the human step and no AI step, no event handler and no check callback.
- Who Toby is and whether the scene is reachable in a normal game is unknown.

### [Torture during a trial (Folter)](machines/cutscenes/cut-prozess-torture.md)

- In the game all rounds are computed in one call; the player sees one scene. The model steps through the rounds.
- The reply to the instrument question is cut to its low four bits and at most 6 (0x004de13e to 0x004de15a).
- Severity changes and the return to the court are described in cut-prozess-trial.

### [Turn round of a cutscene](machines/cutscenes/cut-combat-turn-round.md)

- After his own turn in the one-by-one mode the host keeps answering for computer characters; the model folds this into the wait-all state.
- The random seed is saved at the start and restored at the end (0x004e595e), so thinking time does not change the story.

### [Vote of one council member](machines/cutscenes/cut-office-session-turn.md)

- The whole session is described in ui-cut-office-sessions. That request 1 is a removal is confirmed by its native caller, which plays the _ABSETZEN voices and counts votes 0, 1 and 2 as yes, no and abstention (0x004db0e0 to 0x004db2e2).

### [Waiting for battle effects](machines/cutscenes/cut-combat-busy-loops.md)

- No caller of either loop exists in the recovered C; native callers were not searched.

### [3D engine initialized flag](machines/engine3d/d3-engine-init.md)

- Only the head of d3_Shutdown (lines 170-190) was read for this machine; the rest of its teardown is not described here.
- GOLD reads the flag under the name d3_GoldInitialized (d3_RenderDefaultFrame.c:15). No GOLD address is recorded for d3_Init.

### [3D engine overview](machines/engine3d/engine3d-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Ambient voice slot choice](machines/engine3d/d3snd-ambient-voice-slot.md)

- Slot records: GoldTL 0x6b5d20 (A) and 0x6b5d74 (B), Gold 0x631148 and 0x63119c, GOLDDETL 0x65f040 and 0x65f094. The first 0x32 bytes hold the sample name, the voice pointer sits at +0x34.
- The B branch reached from hint -1 is a separate copy in the C text (lines 79 to 98) with the same behaviour as the hint 0 branch.

### [Ambient water sound sources](machines/engine3d/d3snd-ambient-water-sources.md)

- Read from GoldTL 0x00419990 (2307 bytes, C status SIZE_MISMATCH). The gates, the scene test, the slot state writes, the splash timer constants and the final dispatch were checked against the C text and agree.
- When the camera is off the terrain grid the function returns without changing the voices (0x00419a4f). In the simulator that is an update with gate set and on_floor clear: nothing fires.
- Camera standing in water of id 1 to 3: that water becomes source 1 at pan 63 (centre) with zero distance, and all probe slots start in state 3.
- Two sources with the same id whose pans differ by less than 31 are merged into one (0x0041a115).
- With one source the native code runs the single voice block and then also the loop for count entries, so the voice is acquired twice in that call (fallthrough at 0x0041a1e7).
- Volume = (base[id] - base[id] * ring * ring / (range[id] * range[id])) * (2000 - height) * 0.0005. Pan = (mean of the probe sines + 1) * 63. Tables: range at 0x677684, base volume at 0x67769c, sample names at 0x6776b8 (25 byte records).
- Gold has the body at 0x004183d0 with its own addresses (C status SIZE_MISMATCH there as well, not read). GOLDDETL 0x004176d0 not read.
- Not verified: the float constants (39.37, 0.0005, 63) were taken from the C text.

### [Animation slot blend weight fade](machines/engine3d/d3-anim-slot-weight-fade.md)

- The weight is a float in the game. Thousandths are used here to keep integer math.

### [Animation stream preload and attach](machines/engine3d/d3-anim-stream-preload.md)

- PreloadAnim and d3_AttachMatchingAnimation do not check the result of d3_LoadAnimStream; only d3_PreloadLowPolyAnims does (native 0x00404c23). The load_ok branch therefore describes the low poly variant.
- d3_PreloadLowPolyAnims (NEAR_MATCHING in all editions) was read from GOLDTL 0x00404b60: per name it builds 'lowpolycharacter/<model>/<name>_<model>_LOW.baf', skips empty names and attaches to the low poly object's first mesh group.
- d3_AttachMatchingAnimation only acts when the motion record's name is a substring of the object name (line 26).

### [Animation weight blend start](machines/engine3d/d3-anim-weight-blend-start.md)

- The fields are +0x34 start tick, +0x38 end tick, +0x40 current weight, +0x44 from, +0x48 to. The code that advances the weight on later frames is not covered by this machine.
- Only a GOLDTL address is listed in functions.tsv; the file carries no ADDRESS annotation.

### [Apply graphics options to the engine](machines/engine3d/d3-graphics-options-apply.md)

- No GOLD address is recorded for this function.

### [Attach point binding and child pose](machines/engine3d/d3-child-anim-pose.md)

- d3_UpdateObjectAnimPose is SIZE_MISMATCH (1697 bytes). Verified from GOLDTL bytes: the early exits on a missing object, model data or attach list (+0x40c), the test of byte +0x594, the two child loops over +0x200 / +0x1f4 and their d3_SetNodePosition and d3_SetObjectRotation calls. The track blending arithmetic between 0x00431700 and 0x00431b90 (up to four attach points, three track slots of 0x7c bytes, four lanes each, averaged rotation matrices) was taken from the C and not checked instruction by instruction.
- GOLD d3_UpdateObjectTrackPose (0x00431ae0 in functions.tsv, SIZE_MISMATCH, no ADDRESS annotation in the file) is the same algorithm with the GOLD offsets (+0x104, +0x288, child list +0x1fc / +0x1f0). Its bytes were not read; it is listed as a native source without transitions of its own.
- GOLD 0x0043d6c0 and GOLDDETL 0x004334e0 are RELOC twins of d3_StartChildAnimByName. The attach list holds 4 entries in GOLD and 6 in GOLDTL.

### [Battle flag point marker](machines/engine3d/d3-conquer-flag.md)

- C status SIZE_MISMATCH in all editions (GOLD 0x004d7190, GOLDDETL 0x004c54e0). Read from GOLDTL bytes: the point lookup at 0x004d8815, the unit lookup at 0x004d8827, the banner calls at 0x004d884c and 0x004d8856, the owner compare at 0x004d885e, the old flag destroy at 0x004d8875, both object creations at 0x004d88c7 and 0x004d88df, the animation at 0x004d88f9, the texture set at 0x004d8940 and the owner and flag writes at 0x004d8986, 0x004d898c, 0x004d899c and 0x004d89a6.
- The function also sets bit 4 of byte +0x8d of the holder's character instance and stores a second, unnamed helper object in d3_CombatFlagObjects[cut_CombatUnitCount] (0x004d88df). The purpose of both was not traced.
- The reading of the record as a flag point held by a unit comes from the names CONQUER_FLAG and FLUCHTFLAGGE and the banner; which battle rule fills the record is not covered by this machine.
- The animation file is sonstiges/anim_FLUCHTFLAGGE.baf.

### [Binary model chunk dispatcher](machines/engine3d/d3-binary-chunk-dispatch.md)

- The handler roles for token 0x28 come from the table bytes embedded in d3_ClearSceneState.c:146-173, which pair 0x28 with 0x0044d8d0 (d3_AdvanceMatSlot) and 0x0044df20 (d3_FinalizeBinMeshSection).
- The value 0x27 doubles as the end token and as the not-found result of FindTableEntryIndex.
- The caller must raise d3_BinaryChunkDepth before the outermost call; that code is not covered by this machine.

### [Blood spray burst](machines/engine3d/d3-blood-spray-particles.md)

- GOLDDETL twin at 0x00415670. No GOLD address is listed.
- A drop is killed when its next y is below -10.0 (line 62).

### [Bouncing particle system](machines/engine3d/d3-bounce-particle-system.md)

- C status NEAR_MATCHING in all three editions (GOLD 0x004156a0, GOLDDETL 0x00415150). Read from GOLDTL bytes: bit 1 cleared at 0x00416d7c, bit 0 test at 0x00416d99, spawn cap compare at 0x00416dae, bit 0 cleared and bit 1 set in the tail at 0x00417159 to 0x0041716e.
- Unverified remainder: the bounce arithmetic between 0x00416e00 and 0x00417130 (reflection about the terrain normal, damping factors) was not checked instruction by instruction.
- The function returns 1 on every path, so this callback never ends its effect by itself. Which effects install it was not traced.

### [Building furniture slot visibility](machines/engine3d/d3-building-slot-visibility.md)

- After the slot decision, an item whose flag byte f_13 has bit 0x80 or 0x20 plays the effect script Effekte/upgrade2.esc around its bounding sphere once and the bits are cleared (lines 195 to 219). This is the sparkle the player sees on newly bought or upgraded equipment.
- The name rules run for tagged nodes as well, after the slot rules; the simulator shows them only for untagged nodes.
- The no_ rule hides or shows by the inverse of ownership: lines 224 to 239 hide the placeholder when the item is found.
- Not modelled: the parent and child stacking rules for raw items in lines 66 to 143 (which of several goods stacks is visible, compared through recipe components).
- GOLDDETL twin at 0x00500110. No GOLD address is listed.

### [Building interior room switch](machines/engine3d/d3-building-interior-room-switch.md)

- The three checks are separate if statements, so more than one can run in the same call; the simulator takes the first.
- d2_OpenContactEinkaufPanel runs for building types 0x1e, 0x1f, 0x20 and categories 0x1d and 0x1f (line 70).
- GOLD 0x005913a0 and GOLDDETL 0x0057f400 are RELOC twins.

### [Camera and view](machines/engine3d/map-engine3d-camera.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Camera animation ownership](machines/engine3d/d3-camera-control.md)

- d3_AnimateObjectTransform and d3_AnimateCameraToStoredTransform both forward to d3_AnimateObjectToTransform, which was not read. That it ends in StartObjectTransformAnimation and so sets the two flags is assumed from the shared flag names.
- The normal end of a flight (track finished) clears the flags somewhere outside the files of this part; only the two exits in d3_EndCameraAndUiMode are shown.
- main_RunFrameLoop.c:431 and :464 also test d3_ActiveCameraAnimation before handling world clicks (seen by grep only).

### [Camera edge scrolling and scroll cursor](machines/engine3d/d3-camera-edge-pan.md)

- The cursor id is reset at 0x0052b742 only when it is 1 to 8, so other cursor shapes survive. The simulator treats every other id as state 0.
- After the speed update the camera moves by speed * step * 1.1 in its own ground plane, scaled by 0.6 + 1.5 * height fraction, halved inside a building interior and quartered in a visited building, and clamped 20 cells inside the terrain border. That float part was read in C only (lines 221 to 290) and is not natively verified.
- The simulator uses integer speeds; the game uses floats and a float step.

### [Cannon aiming view recoil](machines/engine3d/d3-cannon-aim-recoil.md)

- C status SIZE_MISMATCH in all editions (GOLD 0x0057f3a0, GOLDDETL 0x0056d710). Read from GOLDTL bytes: the recoil flag at +0x7c, start tick +0x78, current tick +0x6c and the end test (start + 0x54 <= now) with the flag clear at 0x00587db4.
- Unverified remainder: the exact addresses of the four tick ramp test and of the decay curve were not noted, so those transitions cite the function entry; the curve shape comes from the C text.
- d3_UpdateCannonAimMatrices (RELOC, 73 bytes) rebuilds the two aim matrices from the state and keeps no state of its own.

### [Cannon tower volley slots](machines/engine3d/d3-cannon-projectile-slots.md)

- Slots with id -1 are unused and skipped (line 83). The function switches to scene context 0 (the town map) for the update and restores the previous context after.
- The three floats x, y, z of a slot rise by elapsed minutes / 60 * 0.1 per call and are capped at 1.0 (lines 85 to 90). Their reader is not covered by this machine, so the reload reading is an inference.
- GOLD 0x004edf80 and GOLDDETL 0x004dc150 are RELOC twins. GOLD sets different object flag bytes on the ball model (lines 123 to 131).

### [Cannonball flight state](machines/engine3d/d3-projectile-flight.md)

- All four step functions are SIZE_MISMATCH or NEAR_MATCHING in C. Read from GOLDTL bytes, the state writes only: d3_StepBallisticProjectile 3 at 0x005e98ea and 2 at 0x005e9d64; d3_StepProjectileHeun 0x005e9e1a and 0x005ea294; d3_StepProjectile 0x005e9511 and 0x005e983f; d3_StepProjectilePhysics 0x005e9141 and 0x005e946f. All four share the same rule (off map gives 3, terrain hit after more than 0x32 steps gives 2).
- Unverified remainder: the integration arithmetic of the four steppers (drag, gravity, the Heun predictor and corrector) was not checked against the bytes. d3_StepProjectile and d3_StepProjectilePhysics have no caller described here; d3_UpdateCannonProjectiles uses only the other two.
- d3_TraceTerrainSegment (RELOC) walks the grid cells between two points and reports the first cell whose height lies above the segment. It keeps no state.
- GOLD and GOLDDETL have twins of d3_StepBallisticProjectile (0x005dc5f0, 0x005ca390) and d3_StepProjectileHeun (0x005dcb20, 0x005ca8c0); they were not read.

### [Character work animation scripts in buildings](machines/engine3d/d3-building-scene-scripts.md)

- Job name selection (lines 88 to 166): he_FindActionMetaName gives the name of the current action; without one, category 0x16 buildings use besucher for the selected visitor, category 1 buildings use bewohner for residents, and employees of the building without a script use meister, faulenzen or pause. A character with action 0x1c and bit 0 of +0x1b4 always gets faulenzen.
- The scene name is Training_Allgemein for character type 0x16, else the building scene name or the selected object's name (lines 198 to 208). The script path root is x:\engine\gfx\scripts\.
- Every 500 game ticks the function also notifies the scene hook with code 6 (lines 73 to 80).
- A stored script id whose script no longer exists is neither restarted nor cleared by this function (lines 169 to 172).
- GOLD 0x0052b530 and GOLDDETL 0x005195e0 are RELOC twins.

### [Construction site stage meshes](machines/engine3d/d3-build-stage-meshes.md)

- Name rule (lines 127 to 164): up to two trailing _NN groups are parsed. With one number N the part is visible when stage >= N. With two numbers the part is visible when the last number >= stage >= the one before it.
- The function switches to scene context 0 (town map) and restores the previous context at the end (lines 61 and 181). Parts also get their pick mask cleared so the site cannot be clicked part by part (line 116).
- GOLD 0x0056ba20 and GOLDDETL 0x00559d90 are RELOC twins; the flag byte and mask differ per edition (BUILD_MESH_FLAG_OFFSET).

### [Continuous spark particle respawn](machines/engine3d/d3-spark-particle-respawn.md)

- Only a GOLDTL address is listed. Which effect installs this callback was not traced, so the description as sparks is an inference from the rise and decay arithmetic.

### [d3_SelectSceneContext call phases](machines/engine3d/d3-select-scene-context-steps.md)

- Line numbers refer to the GOLDTL and GOLDDETL body. The GOLD body is a STUB and was not read.

### [Daily lamp fade stage](machines/engine3d/d3-daylight-lamp-stage.md)

- The visit uses mask 6, the same mask d3_SetHighlightMode uses for kind 5 and 6 nodes (see d3-object-highlight-mode).
- The reader of the float at +0x1a4 of the extension block is not covered by this machine. d3_SpawnObject initialises that neighbourhood (+0x1a0 = 1.0 in GOLDTL).
- d3_ToggleSceneObjFlag has only a GOLDDETL address annotation in its file.

### [Daylight phase and scene lighting](machines/engine3d/d3-daylight-phase.md)

- Timeline thresholds are the six second-of-day globals g_6a2902, g_6a290c, g_6a2916, g_6a2920, g_6a292a and d3_DaylightNightStartSec (lines 78 to 98). Their values come from game data and were not read, so the clock times of dawn and dusk are not stated here.
- The blend is flagged as a hard change when the cloud factor moved by more than 0.2, the timeline jumped by 100 or more, or the scene context changed (lines 118 to 123).
- The cloud cover value is the current alpha of d3_CloudSkyLayer divided by 255 (line 100); see d3-sky-layer-alpha-fade.
- gm_UpdateWeatherAndSky sets d3_LastDaylightTimelinePos to -100 before calling, which forces a full update (line 242).
- GOLD 0x00525b10 and GOLDDETL 0x00513b70 are RELOC twins; GOLD uses its own scene visit helper.

### [Debug object mouse drag](machines/engine3d/d3-debug-object-drag.md)

- Read from GoldTL 0x00449630 (C status SIZE_MISMATCH). The four flag writes and both UpdateSceneLighting(1) calls were checked. The float math of the transform was not compared with the C text.
- A drag flag is cleared only by the release event of its button, not by the button no longer being held.
- Modifier keys choose the axes: for most nodes Shift maps horizontal rotation to the Y axis and Control to the X axis, both with the vertical move on Z. The camera d3_MegaCamera uses its own mapping (C lines 171 to 198).
- d3_DebugMouseAxisXEnabled and d3_DebugMouseAxisYEnabled can lock one cursor axis.
- d3_SelectDebugLightAxis maps mode 1, 2, 3 to the top, front and side view cameras and anything else to d3_MegaCamera.
- Without a selected node the function returns 0 before any of this and also skips the camera hotkeys.
- No Gold or GOLDDETL address is annotated for these two functions.

### [Debug render hotkeys](machines/engine3d/d3-debug-camera-hotkeys.md)

- Read from GOLDTL 0x00448b10 (SIZE_MISMATCH). Only GOLDTL has an address for this function.
- The key letters are the standard PC set 1 scancodes; the game does not name them.
- Who calls this function, and whether release builds reach it, was not checked.

### [Debug shadow switch cycle](machines/engine3d/d3-debug-shadow-toggle.md)

- The three branches lie between 0x00448c04 and 0x00448c4e; their individual addresses were not recorded, so all transitions cite the case entry.
- The start combination depends on d3_ConfigureSceneRenderQuality and on the initial value of d3_ShadowRenderEnabled, neither of which was read.

### [Direct3D device creation with fallbacks](machines/engine3d/d3-graphics-device-create.md)

- Read from GOLDTL 0x0041a970 (SIZE_MISMATCH in GOLDTL and GOLDDETL). CreateDevice is vtable slot 0x3c, device type 1 (HAL). The flag names (0x10 pure device, 0x40 hardware and 0x20 software vertex processing) are the Direct3D 8 D3DCREATE values.
- The return value is 'device pointer != 0', so the early exits return 1 if a device already existed. The windowed callback failure returns 0 directly.
- The mode distance is |format difference| + 4 * (|height difference| + |width difference|); an exact match stops the search.
- The retry calls pass the same arguments; nothing in this function changes the present parameters between the first call and its repeat.
- No GOLD address is recorded for this function.

### [Direct3D scene pass bracket](machines/engine3d/d3-scene-pass.md)

- Neither function checks the current state; calling begin twice or end without begin is passed straight to Direct3D.
- In the Direct3D 8 enumeration render state 7 is ZENABLE, 0xe ZWRITEENABLE, 0x1c FOGENABLE, 0x22 FOGCOLOR and 0x2f ZBIAS. Those names are not in the source.
- GOLD has no address for these two functions; its counterpart d3d_BeginScene is modelled in d3d-begin-scene-flags.

### [DirectDraw driver enumeration limit (Gold)](machines/engine3d/dd-driver-enumeration.md)

- Read from Europa1400Gold.exe 0x0041bf80 (C status SIZE_MISMATCH). The increment and the return value count != 8 at 0x0041c063 agree with the C text line 139.
- Each record is 0x214 bytes: GUID pointer, 16 GUID bytes, 256 bytes description, 256 bytes name.
- Where dd_DriverCount is reset before an enumeration was not looked up.
- dd_ExtractDeviceCaps in the same file (Gold 0x0041c080, SIZE_MISMATCH) copies capability bits into a device record. It is a pure mapping, was not read natively and is not modeled.

### [Display device and options](machines/engine3d/map-engine3d-device.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Display device selection dialog (Gold)](machines/engine3d/dd-select-device-dialog.md)

- The device preselection picks the last listed device whose flag byte has bit 4 clear (line 161). What the bit means comes from dd_ExtractDeviceCaps and was not traced.
- A driver change to the already listed driver returns at once (line 106).
- Error strings name the original file D:\develop\Units\dd_vesa\Dd_vesa.c, lines 889 to 947.
- The TL builds use Direct3D 8 and have no such dialog. See d3-display-adapter-enumeration.
- The driver list comes from dd-driver-enumeration.

### [Display mode filter per adapter](machines/engine3d/d3-display-adapter-enumeration.md)

- Read from GoldTL 0x0041a380 (C status SIZE_MISMATCH). The 0x47 and 0x4d branches agree with the C text.
- Format names follow the Direct3D 8 enum: 0x47 D3DFMT_D24X8, 0x4d D3DFMT_D24S8, 0x50 D3DFMT_D16.
- After all modes of an adapter are filtered the list is sorted with d3_CompareDisplayModes.
- Adapter removal (0x0041a895): windowed play wanted and caps bit 0x80000 at +0x438 clear (D3DCAPS2_CANRENDERWINDOWED), or no modes left.
- The function creates the Direct3D 8 object on first use and returns the adapter count, 0 when creation fails.
- GOLDDETL 0x004180c0 has the same C status and was not read. Gold uses DirectDraw, see dd-select-device-dialog.

### [Display mode setup (GOLD)](machines/engine3d/dd-gold-display-mode-setup.md)

- This function writes the mode values that dd-display-mode-release lists as unknown.
- The caller is GOLD 0x0043bc20 at 0x0043bd60. It forces software drawing for modes 0, 2 and 4 by clearing the word at 0x00fe73f0.
- Failures of EnumDisplayModes, SetHWnd, SetClipper and GetPixelFormat are only logged. step_ok does not cover them.
- The flag names come from the failing call texts stored in the program (Dd_vesa.c lines 0x503 to 0x5b7). Surface caps: 0x2218 fullscreen chain, 0x200 window screen, 0x2040 hidden surface.
- In mode 0 with a depth other than 16, 24 or 32 no colour layout is stored.
- The argument at position 6 is not read in this function.

### [Display mode teardown (Gold)](machines/engine3d/dd-display-mode-release.md)

- Every release also clears the int at 0x1463590 and the bytes 0x631222 and 0x631223 (lines 28 to 30).
- The C comment says the native diagnostic names the original file Dd_vesa.c.
- dd_RestoreAllSurfacesIfActive (line 9) returns 1 when the mode is 0 or no object exists at 0x631204. Otherwise it calls method 0x64 / 4 = 25 of that object and returns whether it succeeded. It does not change the mode.
- Unknown: the writers of modes 0, 2 and 4, and the official meaning of each number. The state docs give what the released objects suggest.

### [Display setup dialog procedure](machines/engine3d/d3-display-setup-dialog.md)

- Read from GOLDTL 0x0041adc0 (NEAR_MATCHING in GOLDTL and GOLDDETL). The message dispatch is the subtract chain at 0x0041adca-0x0041adfb.
- The initial value of d3_DisplaySetupLastAdapter (0x6777a8) was not read; the simulator starts it at -1.
- Combo box messages used: 0x147 get selection, 0x14b reset, 0x143 add string, 0x151 set item data, 0x150 get item data, 0x14e set selection.

### [Drag selection box](machines/engine3d/d3-selection-box.md)

- d3_ClearSelectionBox has GOLDTL and GOLDDETL addresses; GOLD has the identical d3_ResetSelectionBox (d3_ResetSelectionBox.c:8).
- The update and draw functions cited are the GOLD ones in d3_ResetSelectionBox.c. d3_UpdateSelectionBoxHighlights and d3_UpdateControllableBoxHighlights are NEAR_MATCHING; their bodies were read in C only and the per-character test is not natively verified.
- The code that applies the selection when the drag ends is not covered by this machine (cut_UpdateCombatSelectionBox.c and sv_UpdateObjectSelection.c read the flag).

### [Drawing buffer lock (GOLD)](machines/engine3d/dd-gold-drawing-buffer.md)

- dd_UnlockDrawingBuffer does not clear the pixel pointer in the C text, so 'unlocked' after a successful lock is a calling convention and not a stored value.
- A second lock call while locked is not guarded by these functions.
- All four functions are RELOC in GOLD; no GoldTL or GOLDDETL address is recorded for them.

### [Effects and battle objects](machines/engine3d/map-engine3d-effects.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Emitter particle life phases](machines/engine3d/d3-emitter-particle-life.md)

- If more than 150 ticks passed since the particle's last update, birthTick is pushed forward by the gap and the elapsed time is treated as 0, so the particle does not age across the pause (d3_particle_emitters.c:233).
- When positionLimitZ is nonzero and the rendered z crosses it (below a negative limit, above a positive one), z is clamped to the limit and the velocity is multiplied by limitVelocityScale (lines 270 to 276).
- Bits 0x1f of +0xd4 give an animation frame period: frame = (age / period) % frameCount.
- The drift variant runs the same phases at d3_particle_emitters.c:561 to 583.
- Gold only: d3_UpdateParticleTimeAndAlpha is a script call that writes three ints at emitter+0xbc, +0xc0, +0xc4 and a float at +0xb8. Gold's emitter layout is 8 bytes shorter before these fields, so they are the fade ages and the base opacity. That mapping is inferred from the offset shift, not from a Gold struct definition.

### [Emitter particle phase oscillators](machines/engine3d/d3-emitter-particle-phase.md)

- fmod keeps the sign of the dividend, so a negative rate leaves a negative phase. The integer % used here behaves the same way.
- The same statements appear for the drift emitter at d3_particle_emitters.c:493 to 513.

### [Emitter particle slot life](machines/engine3d/d3-emitter-particle-slot.md)

- Return value: 0 when the emitter is one-shot (bit 0 of f_d5) and f_20 reached the spawn limit, otherwise 1. A return of 0 ends the whole effect through d3-particle-effect-lifecycle.
- After the slot loop the call clears bit 0x20 of f_d4 and the burst bit 2 of f_d5 (lines 185 to 190), so a burst request lasts one step.
- Bit 0x40 of f_d4 gives new particles a random age so a fresh emitter does not start with all particles in phase (line 86). The low five bits of f_d4 select a texture frame from the particle age (line 111).
- A particle that leaves the position limit box of the emitter is handled at line 156; the exact effect of that branch was not traced.
- GOLDDETL twin at 0x00449630. No GOLD address is listed.
- This is the stepped callback (settings word 2) of d3-particle-emitter-lifecycle; the directed and drift callbacks are in d3-emitter-particle-life.

### [Explosion fragment track](machines/engine3d/d3-explosion-particles.md)

- GOLD 0x00415f30 and GOLDDETL 0x004159f0 are RELOC twins; the GOLD struct has a different field order (see the #if at line 26).
- Positions are only written while progress lies in 0..1 (line 48); how progress is eased is in lines 36 to 47.

### [Flickering lights](machines/engine3d/d3-light-flicker.md)

- GOLDTL only stores the brightness in the light data (+0x1a4). GOLD has no such field write: it changes the corner colours of the lit objects at once, after d3_RestoreItemStates put the plain colours back.
- The roll is 2 * rand * swing - swing, added to 1.0.
- The program works with floating point values. The percentages here are rounded.

### [Floor chunk LOD step with hysteresis](machines/engine3d/d3-floor-chunk-lod.md)

- Distance bands: t = chunk distance / floor cell size; far when t > coarseLodDistance + chunk radius + s, medium when t > mediumLodDistance + chunk radius + s, with s = (40 - n) * 0.4 and n the fourth argument.
- GOLD keeps the same fields in D3_FLOOR_CHUNK_GOLD (previousLodStep, pendingLodStep, lodChangeFrames).
- The caller stores the returned step; in GOLD that is d3_UpdateFloorChunkLods (see d3-floor-chunk-lod-smoothing).

### [Floor tile texture build (GOLD)](machines/engine3d/d3-gold-floor-tile-texture-build.md)

- Read from Europa1400Gold.exe 0x00446180; the C body is a STUB. The detail step comes from tile +0x5e, or when that is 0 from bits 0x1c of the floor render flags (shifted right by 2), else 1.
- What clears the built flag again (for example a floor texture reload) is outside this function.
- The blit loop itself and the surface creation arguments were not read in detail.

### [Frame and scene rendering](machines/engine3d/map-engine3d-frame.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Frame clear and present cycle (GOLD)](machines/engine3d/dd-gold-frame-present.md)

- Both functions were read from Europa1400Gold.exe (d3_ClearSoftwareViewport 0x0041e100 is a STUB in C, dd_PresentDrawingBuffer 0x0041e390 is SIZE_MISMATCH). No C text was used.
- The fill loops per pixel format inside the three clear branches were not read in detail.
- The purpose of the second flag at 0x00631223 is not established.

### [Frame start render switches (Gold)](machines/engine3d/d3d-begin-scene-flags.md)

- Every call also clears texture stage 0 and sets the alpha test: reference 0xbf (state 0x18) and function 5, greater (state 0x19). Pixels with alpha of 191 or less are discarded where alpha testing is enabled.
- Render state numbers follow the DirectX 6 enum: 7 ZENABLE, 0xe ZWRITEENABLE, 0x18 ALPHAREF, 0x19 ALPHAFUNC, 0x1c FOGENABLE, 0x22 FOGCOLOR. The vtable slots (9, 38, 22) are read as BeginScene, SetTexture, SetRenderState of IDirect3DDevice3. The interface was not confirmed from a type definition.
- Each failing call is logged through d3d_LogResultError with original line numbers 0x4cb to 0x4d5.
- Readers of g_633432 and g_5f9448 are not covered by this machine.

### [GOLD floor chunk visibility and LOD pass](machines/engine3d/d3-floor-chunk-lod-smoothing.md)

- GOLD only; the C body is a STUB, so everything here was read from Europa1400Gold.exe 0x004437f0 to 0x004439dd.
- Pass one also stores the frustum mask at +0x12, the averaged chunk centre and its squared distance, and counts visible chunks; the sum of squared distances and the count are passed to d3_SelectFloorChunkLod as its third and fourth arguments.
- GOLDTL splits this work between d3_UpdateFloorVisibility (visible byte, centre, distance) and code not covered by this machine.

### [GOLD floor render mode switch](machines/engine3d/d3-floor-render-mode.md)

- d3_UpdateSceneDetailLevel calls it with the detail setting shifted right by one. The mode also sets the minimum chunk LOD step (1 << mode) in d3-floor-chunk-lod-smoothing.
- Only a GOLD address is listed.

### [GOLD floor texture mode switch](machines/engine3d/d3-floor-texture-mode.md)

- Callers: d3_SetTextureQuality and d2_RunIntroCutsceneGate (d3_OptFloorMipmapping). Only a GOLD address is listed.

### [GOLD model object creation](machines/engine3d/d3-spawn-model-object.md)

- Only a GOLD address is listed. GOLDTL uses d3_CreateSceneModelObject (not covered by this machine) for the same job.
- The LOD count is the byte at +0x96c of the model data; each LOD record is 0x198 bytes.

### [GOLD per object vertex relighting](machines/engine3d/d3-object-lighting-update.md)

- GOLD only (Europa1400Gold.exe). The C body has status STUB in functions.tsv, so the stage order and guards were read from the bytes at 0x00453270; they agree with the C text.
- The hardware and software colour loops were identified by their branch at 0x004533a3 and not checked instruction by instruction.

### [Hourly weather and sky blend](machines/engine3d/d3-weather-sky-blend.md)

- Evidence is the C body, which is RELOC for Gold 0x005301d0. The same text is NEAR_MATCHING for GoldTL 0x00536bb0 and GOLDDETL 0x0051e570, so small differences there are possible.
- Scroll speed f = sqrt(c*c + d*d) * (lim + 150) / 8: base layer 0.75 * f, weather layer f, cloud layer 1.5 * f.
- The meaning of the two float tables gm_WeatherState.c and .d (wind components per hour) is inferred from their use as rain and snow drift.

### [Interior supermap presence](machines/engine3d/d3-interior-supermap.md)

- GOLD keeps the same test in d3_RefreshSceneForFlags with g_633df8 and d3sm_Build (d3_RefreshSceneForFlags.c:38).

### [Lightning flash and thunder](machines/engine3d/d3-lightning-flash.md)

- The real length is gm_RandomMod(8) + 8; the simulator uses 8.
- The thunder volume is 127 times d3snd_AmbientVolumeScale (line 47).
- GOLD 0x005306a0 and GOLDDETL 0x0051ea40 are RELOC twins.

### [Lobby scene table updates](machines/engine3d/d3-lobby-scene-update.md)

- The reader that clears d3_LobbySceneDirty is not covered by this machine; d3_LobbySceneDirty, d3_LobbySceneState and g_9baa08 are written only in these two files among the C sources searched.
- The entry field meanings (21 ints, a short and a byte) are not named in the source.

### [Low poly character mode](machines/engine3d/ch-low-poly-mode.md)

- The function loops over all 0x300 character slots, selects each character's scene context quietly and restores the previous context at the end.
- The value before the first call was not established; the simulator starts at 0.
- For an argument above 2 no stand-in work is done but 2 - mode is still stored.

### [Middle button camera drag](machines/engine3d/d3-camera-mouse-drag.md)

- C status SIZE_MISMATCH in all editions (GOLD 0x00526d30, GOLDDETL 0x00514d80). Read from GOLDTL bytes: the early return at 0x0052c07f, pan flag 0x00774774 set at 0x0052c0ec with CursorOsBypass cleared at 0x0052c0f6, orbit flag 0x0077475c set at 0x0052c154 and cleared at 0x0052c211, pan end at 0x0052c2b3 to 0x0052c2de, the height call at 0x0052c55f and the moved flag at 0x0052c976.
- Unverified remainder: the motion arithmetic between 0x0052c308 and 0x0052c970 (drag scaling, yaw wrap, clamping against the scene bounds at +0xb0 of the scene) was read from the C text only. Which of the two drags slides and which turns is taken from the calls each branch makes (d3_SetNodePosition against d3_SetObjectRotation).
- The return value is moved flag - wheel up + wheel down + orbit flag (C line 355).

### [Middle button drag latch of d3_UpdateMouseDragCamera](machines/engine3d/d3-camera-debug-drag.md)

- C status SIZE_MISMATCH; only a GOLDTL address is listed. Read from bytes: the latch 0x00774740 set at 0x0052b262 and cleared at 0x0052b3ee.
- Unverified remainder: the two motion branches (left held with Tab, and middle only, C lines 44 to 150) including the save of the pose to the player entity were read from the C text only.
- Its relation to d3-camera-mouse-drag is open: both read the middle button, and no call site of this function was found, so it may be an older variant kept in the binary.

### [Mine slot fuse and explosion](machines/engine3d/d3-mine-explosion.md)

- C status NEAR_MATCHING in all editions (GOLD 0x004ce830, GOLDDETL 0x004bcb90). Read from GOLDTL bytes: the weapon spec lookup at 0x004cf6d1, the fuse test at 0x004cf6f9, the three effect calls at 0x004cf79b, 0x004cf7d4 and 0x004cf7fa, the floor rebuild and relight at 0x004cf842 and 0x004cf84e, the sound at 0x004cf86a, the victim loop with cut_RandMod, d3_ScheduleActionTimer, cut_HandleUnitDefeat and ch_QueuePlayAnimation from 0x004cf917 to 0x004cf9a8, and d3_DestroyObject at 0x004cf9c3.
- Unverified remainder: how the damage amount is computed from the weapon spec and the random draw (0x004cf8c0 to 0x004cf970) was not worked out, and the number of slots was not confirmed from the loop bound.
- The rock debris effect it spawns is the creation path of d3-particle-effect-lifecycle.

### [Model animation slot playback](machines/engine3d/d3-anim-slot-playback.md)

- The callback transitions were read from GoldTL 0x00432480 (4850 bytes, C status SIZE_MISMATCH). The slot half (0x00432517 to 0x00432cba) was checked branch by branch against the C text and agrees with it.
- Reverse play in a slot has no stop test for bit 0x10: at the lower bound it either turns around (ping-pong) or wraps to the upper bound. The path playback half of the same function does test it.
- The upper bound is chosen once per update from bit 0x10 as it was on entry. A loop counter that reaches 1 during the update sets bit 0x10 but the new bound applies from the next update.
- When the loop counter byte at slot+0x6c reaches 1 the slot gets bit 0x10, so the following pass is the last one.
- Bit 0x20 of slot+0x6d is cleared at the start of every processed update (0x004325b6) and at attach.
- Not verified: what restarts a held or paused slot (writers of bit 0x02 of slot+0x74 are not covered by this machine), and the float math of d3_EvalAnimSlotPosition, d3_AccumulateAnimDelta and d3_ApplyAnimDelta.
- Gold stores the slots at context+0x1c instead of context+0x328 and has no blended mesh step in d3_AttachAnimationToContext. GOLDDETL matches GoldTL.

### [Model LOD mode](machines/engine3d/d3-lod-mode.md)

- The start value 2 comes from main_CreateGameWindowAndDevice.c:148 (seen by grep only; that file is not part of this slice part).
- A missing or unrecognized registry string leaves the mode unchanged. The registry values are only read when 'd3_registry_version' is 3.
- Bit 0x80 of the mode is tested by d3_FormatModelVariantName.c:18; no writer of that bit was found in the files read here.
- d3_ReadRegistryConfig has only a GOLDTL address.

### [Model, scene and texture files](machines/engine3d/map-engine3d-loading.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Node kind 5 and 6 switch](machines/engine3d/d3-object-highlight-mode.md)

- The function name comes from the reconstruction. The callers pass a graphics option (d3_ApplyGraphicsOptions, d2_RunIntroCutsceneGate), so the two kinds are probably two render variants of the same r object; the code here does not show which.
- GOLD 0x0043e180 and GOLDDETL 0x00433aa0 are RELOC twins of d3_SetHighlightMode.

### [Object LOD and bounds refresh](machines/engine3d/d3-object-lod-bounds-refresh.md)

- Read from GoldTL 0x00438450 (C status SIZE_MISMATCH). The branch structure matches the C text.
- Each visit with a draw part also adds its face and vertex counts to d3_FrameFaceCount and d3_FrameVertexCount and increments d3_FrameUpdatedObjectCount.

### [Object LOD page selection](machines/engine3d/d3-object-lod-select.md)

- The simulator fires select and update-mesh separately; in GOLD d3_UpdateObjectLodMesh calls d3_SelectObjectLod itself.
- GOLD (0x0043a000) has no shortcut for a single LOD and also raises the flag when d3_LightingUpdatePending is set, even for an unchanged page (line 67). GOLD LOD records are 0x198 bytes, GOLDTL 0x4a4.
- GOLD d3_UpdateObjectLodAndLighting and d3_UpdateObjectLighting store the selected page only when none is stored yet.
- The GOLDTL code that stores the page after the flag was raised is not covered by this machine and was not read.

### [Object path animation playback](machines/engine3d/d3-path-anim-playback.md)

- Read from GoldTL 0x00432cc8 to 0x00433771 (second half of the callback, C status SIZE_MISMATCH).
- The callback returns before this half when object+0x1d0 is null or bit 0x02 of state+0x34 is clear (0x00432cd8, 0x00432ce0).
- Once per path, with bits 0x04 and 0x10 set, bit 0x01 clear and cur < count - 1, bit 0x20 of state+0x34 is set and the tangent fields of the last records are zeroed (0x0043310d to 0x004331ff). The exact record offsets written there were not re-derived from the native code.
- Rotation is only written for objects whose kind at object+0x218 is below 5.
- The creator of the path state and a path that starts in reverse are not covered by this machine. The machine starts at forward play.
- The loop counter at state+0x2c works like the slot counter: reaching 1 sets bit 0x10.

### [Object world and camera matrix cache](machines/engine3d/d3-object-view-matrix-cache.md)

- The bits are cleared by scene graph code not covered by this machine (not read here), which returns an object to the not cached state.
- GOLD (0x00439870) keeps the bits at 0x80 of +0x212 and 1 of +0x213 and uses d3_BuildViewMatrix and d3_MultiplyAffineMatrices. GOLDDETL twin at 0x00431350.
- d3_UpdateCharacterBoxSelection calls it for every candidate character before projecting its bounds.

### [Particle effect object lifecycle](machines/engine3d/d3-particle-effect-lifecycle.md)

- C status SIZE_MISMATCH in GOLDTL and GOLDDETL (0x00447ff0), STUB in GOLD (0x00455a80, 2239 bytes). Read from GOLDTL bytes: the callback load at 0x0045274b and call at 0x00452761, the alive and alpha tests at 0x004527b5 and 0x004527bb, the material state call at 0x004528a4 and the free call at 0x00452ba5.
- Unverified remainder: the vertex fill loops between 0x004528b0 and 0x00452b10 (quad corners, colour packing) were not checked instruction by instruction, and the GOLD body was not read at all.
- Callbacks documented as child machines: d3-emitter-particle-slot, d3-blood-spray-particles, d3-bounce-particle-system, d3-lens-flare-particles, d3-explosion-particles, d3-spark-particle-respawn. d3_UpdateRockDebrisParticles is not covered by this machine (see d3-rock-debris-particles).
- d3_SpawnRockDebrisEffect creates the system named Erdbrocken_an0 (earth clods) and sets effectState[8] = 1, the burst request that its callback consumes.
- d3_UpdateRain (SIZE_MISMATCH, 1627 bytes) is a callback of the same family. Its C text recycles every drop that falls below the ground to the top of the rain volume around the camera and keeps no per call state; its bytes were not read.

### [Particle emitter lifecycle](machines/engine3d/d3-particle-emitter-lifecycle.md)

- Both callbacks return 1 without any work when the tick equals the stored last update tick (+0x24).
- The expired counter is only reset at creation, so a retriggered finite emitter ends as soon as the old count still meets the limit.
- d3_UpdateDriftEmitter (d3_particle_emitters.c:314) has the same flag handling as the directed variant (lines 331, 367, 586 to 596). It differs only in spawn geometry.
- d3_StepParticleEmitter (mode 2) lives in another file and is not modeled here.
- Not verified: who sets the trigger bit after creation and who destroys the system after a 0 return.

### [Per-frame clip plane object (GOLD)](machines/engine3d/d3-gold-material-clip-plane.md)

- What material flag 0x20 stands for (a mirror or water surface would fit the clip plane and the condition at d3_RenderScene.c:112) is not established in the source.
- The function is declared to return an object but falls off its end on the non-claiming paths; callers must not use the result there.
- d3_AllocMaterialClipBuffer may return 0; the simulator assumes it succeeds.

### [Player camera controller](machines/engine3d/d3-camera-controller.md)

- d3_UpdateCameraFromMouse is skipped while bit 0x8000 of main_LoopFlags is set (line 48), and d3_AdjustCameraHeight runs only when cut_CameraUpdateEnabled is set and Tab is not held (line 51).
- The camera pose is saved to the player's entity only in the outermost frame loop and outside buildings (line 54).
- CursorOsBypass is the shared cursor capture flag. Inside this part it is cleared by d3-camera-mouse-drag (0x0052c0f6) and d3-free-camera-input (0x0044923f, 0x00449311) and set again when those drags end and by the suspended branch here.
- GOLD (0x00527680) uses its own viewport size globals and cursor variable in the suspended branch (lines 80 to 92). GOLDDETL twin at 0x005156d0.

### [Positional sound source voice](machines/engine3d/d3snd-positional-source-voice.md)

- Volume: distance is scaled by 0.0254. Inside the range the result is the mean of a linear and a quadratic falloff of source->volume, otherwise 0.
- Pan = sin(angle between camera forward and direction to the object) * 63.5 + 63.
- Leaving the scene also sets bit 8 in the voice field +0x14 (line 42). The replay path clears the same bit.
- The keep flag blocks the idle release in line 55. In the transition list the guard is simplified: a kept voice stays in the sounding state.
- The else branch at line 59 (idle above 500 with playbackControl 0) can only be reached if the idle counter survives the reset in d3_UpdateSoundSourceVolume line 46. That was not shown to happen.
- d3_UpdateSoundSourceVolume carries only a GOLDDETL address annotation in its file. functions.tsv lists it as RELOC for all three client builds.
- The object scene pointer is read at object+0x20c (Gold: +0x208).

### [Present by display mode (GOLD)](machines/engine3d/dd-gold-present-dispatch.md)

- Read from Europa1400Gold.exe 0x0041e390 (SIZE_MISMATCH). The Flip flags argument is 1, or 9 when the byte at 0x00631221 is 0. In the DirectDraw headers 1 is DDFLIP_WAIT and 8 is DDFLIP_NOVSYNC; the binary does not name them.
- The GDI branch (0x0041e5e9 to 0x0041e651) and the row copy loops were not read call by call.

### [Queued animal models](machines/engine3d/anm-queued-animal-models.md)

- No C file resets gm_QueuedAnimalModelCount (grep), so each call of anm_QueueDefaultAnimalModels appends 7 more entries behind the zeroed ones. The size of gm_QueuedAnimalModels was not checked.
- The three functions have GOLDTL addresses only.

### [Queued voice playback](machines/engine3d/d3snd-voice-queue.md)

- While d3snd_VoiceQueuePaused is set the function returns at once (line 34). It is written by d3snd_SetVoiceQueuePaused, not covered by this machine.
- d3snd_FanfareActive is also cleared by d3snd_StopTrackedVoices (found by grep, not modeled).
- The queue clock is gm_GameTicks * 13 (line 37).
- The role of the MausclickLinks entry as an end marker for the fanfare is read from the code path. Why a click sample is used for it is unknown.
- Gold 0x004c02e0 and GOLDDETL 0x004ae660 share the body.

### [Rain effect option list](machines/engine3d/d3-rain-effect-options.md)

- GOLD.d3_SetRainEffectOptions.c is the same body with an int* first parameter.
- Field names in the Rain struct of the C file are inferred. Offsets are given where the names could mislead.

### [Rain sound intensity tiers](machines/engine3d/d3snd-rain-sound-tier.md)

- Sample names: LeichtNah_l_01, LeichtFern_l_01, MittelNah_l_01, MittelFern_l_01, StarkNah_l_01, StarkFern_l_01, Tropfen_s. Nah means near, Fern means far.
- In the light to medium tier a new drip voice is created with loop argument 1, in all other tiers with 0 (line 287). The meaning of that argument of sb_PlayVoice was not checked.
- In the light to medium tier the volume variable used for an existing drip voice is the medium near volume, in the other tiers it is the dominant near volume.
- After the tier work the same call runs the wind gust check, see d3snd-wind-gust-timer.
- The function also copies the current game time into four d3snd_RainLastUpdate fields on every enabled call (lines 71 to 74). No reader was looked up.

### [Render material state cache](machines/engine3d/d3-render-material-state.md)

- The material colour and alpha are cached too (d3_CachedMaterialAlpha, d3_CachedMaterialColor) and d3_SetScaledMaterial runs only when either changes (d3_SetRenderMaterialState.c:71).
- With alpha test on, the alpha reference is 0 while blending and 0xbf while opaque (line 84).
- With culling enabled the cull mode is 2 during the reflection pass and 3 otherwise (line 88).
- d3_ResetRenderStates does not write d3_CullDisabled; d3_RenderScene re-applies the cull mode after the alpha list.
- GOLDDETL twin at 0x004307d0. GOLD has no function of this name in functions.tsv.

### [Rock debris particles](machines/engine3d/d3-rock-debris-particles.md)

- The function returns 0 when every particle is inactive and bit 0x02 of emitter+0x20 is clear, otherwise 1 (line 160).
- dt is (now - particle+0x30) / 3.
- Gold reads the particle capacity at emitter+0xd0 and the texture info at +0xd4. GoldTL and GOLDDETL use +0xd8 and +0xdc. Same logic.

### [Rubber band character selection mark](machines/engine3d/d3-character-box-selection.md)

- The box end corner is the cursor position clamped to the viewport (lines 58 and 59).
- d3_SelectionBoxActive also pauses camera control in d3-camera-controller.
- GOLDDETL twin at 0x0051cea0. No GOLD address is listed. The code that starts the box and applies the marks is not covered by this machine.

### [Scene cell tree frustum walk](machines/engine3d/d3-frustum-cell-visibility.md)

- main_RunFrameLoop calls it with d3_SceneCellTree, the active camera and d3_CurrentTick.
- d3_UpdateFloorVisibility treats bit 0x40 of the same test as not visible, so the stamp most likely records the tick at which an object was culled. The reader of +0xb0 is not covered by this machine and was not checked.
- GOLD 0x00458640 and GOLDDETL 0x0044a830 are RELOC twins.

### [Scene context (universe) slot lifecycle](machines/engine3d/d3-scene-context.md)

- GOLD uses a 0x3e0 byte slot, GOLDTL and GOLDDETL 0x3dc. The GOLD body of d3_SelectSceneContext (0x004478e0) is a STUB in the reconstruction and was not read natively. GOLD d3_DisposeSceneContext is the same code with d3_ClearScene, d3_DestroyEffect, d3_DestroyFloor and d3_DestroySky as callees.
- The bytes at +0x3d4 and +0x3d5 that d3_FindFreeSceneContext tests are written by callers outside this slice part (for example the init_ scene loaders). Only their reset in d3_ClearSceneState is covered here.
- d3_Shutdown walks all 64 slots and disposes their objects as well; it is listed with d3-engine-init.

### [Scene cutscene start sequence](machines/engine3d/cut-start-scene-cutscene.md)

- cut_SceneCutsceneDepth is decremented in cut_CleanupCutscene.c:69, outside this slice part.

### [Scene editor free camera input](machines/engine3d/d3-free-camera-input.md)

- C status NEAR_MATCHING; only a GOLDTL address is listed. Read from bytes: the selected node test, CursorOsBypass cleared at 0x0044923f (left drag) and 0x00449311 (right drag) and set at 0x00449455.
- Unverified remainder: the wheel branch and the delta scaling were read from the C text only. d3_StepObjectBasisTransform (SIZE_MISMATCH, 1111 bytes) applies one rotation or translation step along the node's basis vectors and keeps no state; its bytes were not read.
- The three fixed cameras are the top, front and side views of the four pane layout in d3-render-scene-cameras.

### [Scene frame rate counters](machines/engine3d/d3-scene-frame-rate-counters.md)

- The stored last tick of a window is set to the current tick when it closes. In the simulator the elapsed inputs stand for that difference and must be reset by hand.

### [Scene frame render pass order](machines/engine3d/d3-render-scene-frame.md)

- GOLDTL and GOLDDETL share this order (GOLDDETL 0x00433ae0). The C body is SIZE_MISMATCH, so the order was read from the GOLDTL bytes; the call sequence matches the C.
- GOLD (software and Direct3D 7 path, 0x0043e200, RELOC) uses a different order read from its C body: clear, floor fog and d3_RenderFloor, d3_CollectFlaggedObjects, scene objects through d3_VisitSceneObjectsUntilStopped, the effect list through d3_UpdateAndRenderEffect, d3_RenderSky, overlay objects, mirrored objects when bit 0x40 of the quality flags and a mirror target are set, then d3_FlushRenderQueues. Its lock is the same counter (0x633b04).
- GOLD d3_RenderFloor (0x004439e0, 10143 bytes) is a STUB in C and was not reversed here. Verified from the C prefix only: it returns 0 without hardware rendering or without a camera and picks full bright or scene ambient colours from bit 1 of the floor render flags. The rasteriser body after the camera transform setup is unverified.
- d3_UpdateFloorVisibility (NEAR_MATCHING): checked in the GOLDTL bytes are the two per cell writes, the frustum test byte at +0x11 and the visible byte at +0xe (0 when bit 0x40 is set, otherwise 1). The centre and distance arithmetic of the body was not read.

### [Scene object binding to a game entity](machines/engine3d/d3-bind-entity-scene-object.md)

- Every path stores the entity pointer at object +0x204 and, when the +0x1ec block exists, installs d3_DetachEntitySceneSubtree as its first callback. d3_DisposeObject calls that slot.
- No GOLD address is recorded for this function.

### [Scene object dispose sequence](machines/engine3d/d3-object-dispose.md)

- GOLD (0x0043c7a0) differs: slot stride 0x3e0, effects are freed with d3_DestroyEffect by owner at +0x2e0, the global slot at 0xfb9900 is cleared when it names the object, the +0x960 and +0x964 blocks of the +0x1ec extension are freed, and light nodes are freed (scene kind 6, or kind 5 whose name starts with 'r', plus a visit of mask 0x87) before the kind 8 visit.
- d3_CleanupObjectDrawData releases every draw part and part 3: GOLD calls d3_ClearObjectDrawRecord, the other editions d3_ReleaseObjectResources (d3_object.c:214-224).
- GOLD d3_ClearObjectDrawRecord resets transparency when alpha (+0x190) is below 0xff or bit 1 of +0x192 is set, frees the two tracked buffers, releases each material reference and the list, calls the model's release callback at +0x1e8 and releases up to three animations at +0x84 with stride 0x7c.

### [Scene object spawn and node kind](machines/engine3d/d3-object-spawn.md)

- After the kind is set the name is copied (0x40 bytes) and the node records d3_ActiveScene at +0x20c (GOLD +0x208).
- GOLDTL and GOLDDETL (0x00432660) additionally store 1.0 at +0x1a0 of the extension block. GOLD (0x0043c570) does not.
- The debug status line in d3-render-scene-cameras prints Radius, Intensity and FallOff for kinds 5 and 6 and angles plus intensity for 7 and 8; what each kind draws is decided not covered by this machine.

### [Scene object unlink and teardown](machines/engine3d/d3-object-teardown.md)

- d3_DestroyObject on a null pointer returns 0 and does nothing (line 272).
- d3_UnlinkObject on an object with no siblings reads object->eltern (parent). Calling it on a detached object therefore dereferences a null parent. Whether callers avoid that was not checked.
- d3_ReleaseObjectResources (TL builds) per model part: if the part's alpha byte +0x49c is below 0xff or bit 0 of +0x49e is set, transparency is reset to opaque first. Then the per-material texture array, the model (through its function pointer at +0x1ec) and three animation slots at +0x390 are released.
- d3_CleanupObjectDrawData releases teile_anzahl parts and then always the part at index 3. Gold calls d3_ClearObjectDrawRecord instead.
- d3_CleanupObjectAuxSlots releases the four zusatz (extra) slots when zusatz_flag is set. It does not change the link state.
- d3_DisposeObject (GoldTL 0x004398d0) is not covered by this machine.
- The Gold only function d3_ClipVertexList in this file (status STUB) is a polygon clipper and has no state. It was not modeled and its native body was not read.
- The addresses in the file are annotated for GOLDDETL only. The GoldTL addresses come from functions.tsv.

### [Scene objects](machines/engine3d/map-engine3d-objects.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Scene relight request (GOLD)](machines/engine3d/d3-gold-scene-lighting-update.md)

- No C file that clears d3_LightingUpdatePending was found by grep, so the machine has no way back to clean. Where the flag is reset is unknown.
- The whole call runs with d3_SceneRenderLock raised by one (see d3-scene-render-lock).
- d3_RebuildFloorLightMask (GOLD 0x00441860, SIZE_MISMATCH) was read in C only: it returns early when bit 2 of the floor render flags is set or the floor has no light mask, otherwise it invalidates the floor chunks, clears the mask and rebuilds it from the first light found by d3_CollectFloorLightCallback. Its arithmetic is not natively verified.
- The Direct3D 8 editions have a separate UpdateSceneLighting (DieGildeAddOn/game/UpdateSceneLighting.c) not covered by this machine.

### [Scene render lock counter](machines/engine3d/d3-scene-render-lock.md)

- Other files not covered by this machine also change the counter (d3_UpdateScene, d3_LoadScene, d3_LoadSceneStream, d3_SelectSceneContext, d3_RenderDefaultFrame, d3_CreateSceneResource, d3_SaveSceneFile, UpdateSceneLighting, d3_InitLightBuffers, d3_ResetLightBuffers). They are not modelled here.
- The relight transitions exist only in GOLD (Europa1400Gold.exe 0x00453270, C status STUB, read from bytes).

### [Scene scan for an active light slot](machines/engine3d/d3-scene-slot-scan.md)

- Slot record: 0x38 bytes with floats a to e at +0x18 to +0x28. The table pointer is at object +0x1e8 and the kind at +0x218.
- What the slots are (they match the seven sub records that d3_WriteSceneNodeTree writes for kinds 5 to 8) and who asks this question was not traced. The names shaped and strength in the docs describe the tests, not known field names.
- No Gold or GOLDDETL address is annotated for these functions.

### [Scene tree writer record types](machines/engine3d/d3-scene-node-tree-writer.md)

- Kinds 5 to 8 are treated as lights elsewhere in the engine (d3_scene_slot_scan.c reads the same seven slot table). The exact names of kinds 0, 2, 5, 6, 7 and 8 are not defined in d3_object.h.
- wr_object (Gold 0x0044a2c0) is the Gold writer with the same switch on kind (wr_object.c line 119). Its field lists were not compared field by field with the TL writer.
- has_child and has_next are shown as variables for the reader. They only decide the two link bytes and the recursion, not the state path.
- GOLDDETL 0x0043dfa0 shares the C text.

### [Scene update cycle (d3_UpdateScene)](machines/engine3d/d3-scene-update-cycle.md)

- The Gold build (0x0043e4d0) is a stub in C and was not read.
- GOLDDETL uses the context table at 0xfe8240 and its own counter addresses. Same flow.

### [Screen edge preset camera views](machines/engine3d/d3-camera-edge-preset-view.md)

- C status SIZE_MISMATCH in all editions (GOLD 0x00526030, GOLDDETL 0x00514090). Read from GOLDTL bytes: cooldown test at 0x0052aea7 and clear at 0x0052af01, horizontal index 0x00774688 read at 0x0052af2f and 0x0052af48 and written at 0x0052af5a, vertical step 0x0077468c zeroed at 0x0052af5f, read at 0x0052afda and written at 0x0052affb, horizontal index zeroed at 0x0052b002, the four empty view tests (CompareVector3WithinTolerance against zero with tolerance 0.2) and the tail from d3_FreeObjectAnimation at 0x0052b1e3 to the cooldown write at 0x0052b214.
- A horizontal step clears the vertical step and a vertical step clears the horizontal index, so only the five states shown exist.
- When the cursor y equals exactly the top or bottom limit the vertical branch runs without changing the step and replays the glide to the current vertical view (C lines 127 to 129). This case is not modelled.
- d2_DrawCameraPanArrows and d2_DrawCameraScrollArrows read both indices to draw the edge arrows.
- d2_EnterObjektInterior saves both indices, sets them to 0 for the visit and restores them afterwards (lines 92 to 184).

### [Scripted camera animation](machines/engine3d/d3-camera-animation.md)

- d3_StartCameraFlight is SIZE_MISMATCH (GOLDDETL twin 0x004132d0). Read from GOLDTL bytes: the already animating return at 0x00414d41, the waypoint lookup failure return at 0x00414e38 and the two writes that register the animation and set the flag at 0x00414f86 and 0x00414f93. The spline setup between them was not checked.
- d3_StopCameraFlight is the GOLD name (0x0040eea0) and d3_RemoveCameraAnim the GOLDTL and GOLDDETL name (0x0040fdb0, 0x0040ebb0) of the same 27 byte function.
- d3_UpdateCameraAnimAndSunRays also updates the sun ray object (SonnenstrahlenObjekt) when it belongs to the active scene (line 28); see d3-sun-rays-window.

### [Selection box character flag](machines/engine3d/d3-selection-box-character-flag.md)

- The rectangle end point follows the cursor, clamped to the viewport (lines 61, 62).
- The box centre is computed by adding the first corner eight times and dividing by 8, so the first corner is used, not the true centre (comment at line 97).
- Without an open rectangle the flags keep their last values (line 58).
- Who reads +0x188 to build the selection is not covered by this machine.
- GOLDDETL 0x0051d190 shares the C text.

### [Sensenmann (grim reaper) event](machines/engine3d/evt-sensenmann.md)

- Every run first makes sure the music 'cd2\DerSeuchenzug.mp3' plays (he_SensenmannMusicActive) and stamps the record's next run time (+0x52) with the current game time before adding the delay.
- The initial visit count and the code that sets action_state to -2 are outside this file; the simulator starts with 3 visits.
- Lines 112 and 137 both end the event without a delay; they are one transition here.
- Same code in GOLD (0x00550db0), GOLDTL (0x00558e80) and GOLDDETL (0x0053f1e0), all RELOC.

### [Shadow map slot per object and light](machines/engine3d/d3-shadow-map-slot.md)

- A slot is free when its texture pointer is 0. The release of slots is not in this file; the cached texture entry carries a last used tick (+8) for the cache owner.
- Direction tolerance is 0.01 for directional lights (bit 2 of the light byte +0x215) and 1.0 for point lights.
- The function always returns 0. GOLDDETL twin at 0x0044ca50; GOLD 0x0045c610 is SIZE_MISMATCH and was not compared.
- GOLD d3_UpdateObjectShadowMaps calls it for each of the lights listed at 0x00fb91e0 when bit 2 of the object byte +0x211 is set.

### [Shadow system start and stop (Gold)](machines/engine3d/d3-shadow-system-lifecycle.md)

- Both functions were read from Europa1400Gold.exe and agree with the C text in d3_shadow_textures.c lines 134 and 189.
- Not verified: the Gold functions d3_BuildShadowLodMesh, d3_BuildShadowGridMesh and d3_SubmitShadowDecal in the same file (C status SIZE_MISMATCH) were not read natively and are not modeled. They build geometry per call and no state variable was seen in their C text.
- Who creates the mesh at 0x633df8 was not looked up.
- The TL builds have no functions with these names in this file.

### [Shadow texture cache slot](machines/engine3d/d3-shadow-texture-cache-slot.md)

- Binding (line 47) clears the previous owner's pointer (*t->owner = 0), so the shadow that lost its texture sees an empty record and has to ask again.
- If nothing can be taken the function returns 0 and the shadow gets no texture in this frame (line 126).
- The owner field index differs: owner[3] in the TL builds, owner[2] in Gold.
- The texture is recreated only when size or flag differ (line 61). Gold calls d3_CreateSceneTexture and d3_ReleaseSceneResourceRef.
- The parent machine d3-shadow-map-slot belongs to another part. It has no state link to this machine. The caller is d3_UpdateNodeShadowMap.c line 194.
- max_age has a placeholder initial value. The real one is set by d3s_CreateCache.

### [Sky dome update and draw](machines/engine3d/d3-sky-dome-update.md)

- GOLD d3_RenderSky (0x0045d4f0, RELOC) has the same stages but additionally requires the device (0x00633418) and hardware flag (0x00633450), wraps the layers in d3d_BeginScene and d3d_EndScene and increments d3_SceneRenderLock while drawing.
- The invalidate event was read from GOLD bytes (d3_ResetSkyDomeVertices is NEAR_MATCHING): it writes -1 to the vertex count at +0xaa8 and, when its flag argument is nonzero, refills the 6 by 8 grid of screen positions and yaw angles. No GOLDTL address is listed for that function; the GOLDTL dome keeps its count at +0xc.
- d3_RenderSkyLayer (SIZE_MISMATCH in all editions) was not reversed in full. Checked in the GOLDTL bytes: the argument validity checks at entry and the skip of a layer with alpha 0 at 0x00458e4b. From the C text only: flag bit 0 selects additive colour scaled by the dome shade byte, otherwise the layer alpha goes into the vertex colour.
- d3_RebuildSkyDomeMesh is SIZE_MISMATCH and not covered by this machine.

### [Sky layer alpha fade](machines/engine3d/d3-sky-layer-alpha-fade.md)

- The same frame step also scrolls the layer: U offset at +4 advances by the scroll rate at +8 times elapsed ticks, modulo 1.
- GOLD stores the same fields three or four bytes lower (start 0x24, target 0x25, alpha 0x26, flags 0x22); see the struct in d3_RenderSky.c.
- d3_UpdateDaylightPhase reads the current alpha of d3_CloudSkyLayer as the cloud cover factor.

### [Smoke puff activity window](machines/engine3d/d3-smoke-particle-window.md)

- The function returns 1 while at least one record is active and 0 when all are inactive (line 67).
- Gold stores the keyframe count at track+0xd0, the add-ons at +0xd8.

### [Snow effect lifecycle](machines/engine3d/d3-snow-effect.md)

- d3_UpdateSnowFlakes was read from GoldTL 0x00416540 (C status SIZE_MISMATCH). Loop bounds, the three wrap loops and the single call were checked. The float factors (0.0025 camera move scale, 1.9 rotation scale, 13.5 streak length) are taken from the C text and were not re-read from the constant pool.
- The effect is destroyed not covered by this machine.
- The record layout in d3_CreateSnowEffect.c (0x94 bytes) and the view in d3_SetSnowEffectOptions.c (0x70 bytes) name the same leading fields differently. Both keep the flake list pointer at +0x38.

### [Snow effect option list](machines/engine3d/d3-snow-effect-options.md)

- GOLD.d3_SetSnowEffectOptions.c is the same body with an int* first parameter.
- GOLDDETL is NEAR_MATCHING for this function. GoldTL and Gold are RELOC and were used.
- The code that steps the count and wind transitions between their start and end ticks is not covered by this machine.

### [Software height viewport: mesh and triangle gates](machines/engine3d/d3sm-mesh-draw-gate.md)

- Read from GoldTL 0x0045a9d0 (C status SIZE_MISMATCH). Checked natively: the null returns at 0x0045a9e6 and 0x0045a9f4, the exclusion test, the steep test with constant 0.05 and flag 0x10, the back face test and the twelve corner tests ending at 0x0045adf7. The vertex transform and the widening arithmetic were taken from the C text.
- Both image axes are tested against viewport.width, also in the C text (lines 185 to 216).
- The flag byte passed to the rasterizer packs: not excluded, object flag 8, object flag 4.
- steps = clamp((int)(50 / viewport.ext[0] + 0.5) / 4, 1, 4) is passed to the rasterizer. Its use there was not read.
- GOLDDETL 0x0044fa90 has the same C status and was not read.

### [Sounds in the 3D world](machines/engine3d/map-engine3d-sound.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Spark burst particles](machines/engine3d/d3-lens-flare-particles.md)

- C status NEAR_MATCHING; only a GOLDTL address is listed. The request test at 0x004172f1, its clear at 0x00417305, the alive bit set at 0x0041741a and the clear at 0x00417509 were read from bytes. The eight random draws (calls to 0x0064d3f8) feed the seed values.
- The function returns 1 on every path. The name says lens flare, but the behaviour is a bouncing spark burst; which effect uses it was not traced.

### [Sun rays after rain](machines/engine3d/d3-sun-rays-window.md)

- The table is named gm_SnowProbability in the reconstruction but is read here for any season, so it is described as precipitation.
- While the object exists and belongs to the active scene, d3_UpdateCameraAnimAndSunRays calls d3_UpdateSunRays for it every frame (line 28).
- CreateSonnenstrahlen and StopSonnenstrahlen are not covered by this machine.

### [Sun rays fade in and out](machines/engine3d/d3-sun-rays-fade.md)

- Read from GoldTL 0x00418860 (626 bytes, C status SIZE_MISMATCH). The three way test on SonnenstrahlenAktiv, both fade limits, the destroy call and the alpha product were checked and agree with the C text.
- Final alpha byte = fade * smoothstep(-1.178, 0, camera pitch) * smoothstep(1.0996, pi, angle between rays and camera heading) * 128. The rays are invisible when the camera looks along them or down.
- CreateSonnenstrahlen and StopSonnenstrahlen are called from d3_UpdateLightningAndThunder.c lines 58 and 65 (not in this part). The weather condition that triggers them was not read.
- A stop without a ray object leaves SonnenstrahlenAktiv at -1 because the update returns early. The model does not show that case.
- SonnenstrahlenPhase is written by start (0) and stop (the argument) and has no reader in the files of this part.
- Gold has d3_UpdateSunRays at 0x004172e0 as STUB. The Gold body was not read. GOLDDETL 0x00416660 not read.
- d3_UpdateSunRays is SIZE_MISMATCH in GoldTL and GOLDDETL and a STUB in Gold. The state part of the GoldTL code (0x00418a02 to 0x00418ac4) was read natively and agrees with the C body: SonnenstrahlenAktiv at 0x006b5cfc, object pointer at 0x006b5cf8, start tick at 0x0067754c.
- The part before 0x00418a02 was read natively too and agrees: the model follows the camera, turns toward pLicht by 0.0002 per frame while the angles differ by 0.01 or more, and two smoothstep factors are computed, from 1.0995574 to pi for the angle to the sun and from -1.1780972 to 0 for the camera pitch.
- Final alpha byte = fade * smoothstep(camera pitch) * smoothstep(angle to sun) * 128.
- Gold names the destroy function d3_DestroySonnenstrahlen; GoldTL and GOLDDETL name it d3_DestroySunRayObject. Both clear SonnenstrahlenAktiv.
- The value 0 of SonnenstrahlenAktiv is also the idle value when no object exists; the object pointer tells the two apart.

### [Surface lock with lost surface recovery (GOLD)](machines/engine3d/dd-gold-surface-lock-retry.md)

- In the DirectDraw headers 0x887601c2 is DDERR_SURFACELOST, and flags 0x801 are DDLOCK_WAIT with DDLOCK_NOSYSLOCK. The source does not name them.
- dd_FillSurfaceRect in the same file uses the same loop around Blt (flags 0x1000400) but ignores the Restore result.

### [Terrain mesh detail step](machines/engine3d/d3-floor-detail-level.md)

- Which option label (low, medium, high) the player sees for setting 0, 1, 2 is not in this file. The code makes 0 the coarsest and 2 the finest mesh.
- Gold 0x005135c0 has the same decisions and also sets the floor tile texture resolution: 0x80 at step 4, else 0x40 (d3_SetFloorTextureResolution), and calls d3_SetFloorRenderMode instead.
- The initial state step-1 is a placeholder. The real initial mode comes from the loaded floor.

### [Terrain textures by season](machines/engine3d/d3-terrain-season-textures.md)

- The state is not stored in a variable. The function finds it by searching the slot names for a suffix (lines 39, 82, 125, 168), stopping at the first match.
- The meaning of the season numbers is taken from the suffixes: FRUEHLING is German for spring, HERBST for autumn. Summer as the unsuffixed season 1 follows from that.
- If a suffixed file is missing the slot gets the plain name, so the next call sees no suffix and reloads all slots again. The model shows the intended state.
- d3_UpdateSeasonTextures first walks the scene objects twice (mask 0xc0) with d3_ApplyVegetationTextureSet and d3_ApplySeasonTextureSet. Those callbacks are not covered by this machine.
- The initial state summer is a placeholder. The real one comes from the texture names in the loaded floor.
- Gold 0x00512900 and GOLDDETL 0x00500ab0 share the C text.

### [Terrain, sky and light](machines/engine3d/map-engine3d-terrain.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Text model block parser](machines/engine3d/d3-text-block-parser.md)

- The skip loop does not test for the end of the file: a null line is dereferenced at d3_ParseTextBlock.c:57. A truncated file inside an unknown block therefore crashes instead of ending the parse.
- d3_FinalizeMeshSection (0x0044d550) has the same body as d3_FinalizeBinMeshSection and is assumed to be the block end handler of the text mesh table. No table that references it was found in the files of this part, so that role is not verified.
- d3_ParseTextBlock has only a GOLDTL address.

### [Texture bank reload and shutdown](machines/engine3d/d3-texture-bank-reload.md)

- d3_TextureReloadResetState is only ever written 0 in the reconstructed sources (these three functions); no writer of a nonzero value was found, so its meaning is open.
- GOLD d3_ReloadAllTextures (0x00461080) is the same loop with an extra selector argument passed to d3_LoadTextureSurface. Slot size is 0x80 in GOLD and 0x70 in GOLDTL.
- d3_ShutdownTextures is SIZE_MISMATCH in C; the release loop (while reference count at +0x40 > 0) and the nine global resets were read from GOLDTL bytes 0x0045c127 to 0x0045c1c8.
- The last transition out of empty is listed second for that event on purpose: the simulator takes the first enabled transition, so with slots = 0 the bank stays empty.

### [Texture mip chain build (GOLD)](machines/engine3d/d3-gold-mip-chain-build.md)

- Read from Europa1400Gold.exe 0x004371d0 (SIZE_MISMATCH). Lock and Unlock failures are only written to the log; the sequence continues.
- Unverified remainder: the other functions in d3_BuildTextureMipMaps.c, d3d_LoadTextureResources (0x00437390), d3d_SetTexturePaletteAndColorKey (0x00438180) and d3d_CreateSquareTexture (0x004383d0), all SIZE_MISMATCH, were not read natively and are not modelled.
- In the DirectDraw headers caps 0x401000 are DDSCAPS_TEXTURE with DDSCAPS_MIPMAP.

### [Texture scroll offsets](machines/engine3d/d3-texture-scroll-offsets.md)

- The wrap is one subtraction or addition, not a modulo. A step larger than 1.0 leaves the offset outside the range.
- With dt == 0 the function returns at line 17 and the tick is not rewritten.

### [Textured face batches (GOLD)](machines/engine3d/d3-gold-face-batch-render.md)

- Software drawing takes GOLD 0x0043b080 instead. It walks the same list from the end, calls a rasteriser per face through the table at 0x00fe75e0 and keeps no batch.
- Single triangles of a clipped face are dropped again when they face away from the camera (0x0043afce).
- Bit 0 of the texture flags at +0x68 makes the renderer take texture positions from the vertex (+0x20) instead of the face.
- Texture scrolling adds table values from 0x00fb9120 and 0x00fb90a0, indexed by the texture bytes +0x69 and +0x6a, to the positions.

### [Thrown bomb slot](machines/engine3d/cut-active-bombs.md)

- cut_UpdateActiveBombs is RELOC in GOLDTL and NEAR_MATCHING in GOLD and GOLDDETL; the GOLDTL C text was used.
- d3_SpawnBombObject returns 0 when all 32 slots are used. The slot table is zeroed in main_InitFrameProfile.c:15 (seen by grep only).
- The damage timer argument is 1 when the fighter belongs to the defender's side and 2 otherwise.

### [Universe state flags (released scene buffers)](machines/engine3d/d3-universe-state-flags.md)

- The value is saved per context at slot +0x3d8 and restored by d3_SelectSceneContext (d3_SelectSceneContext.c:97 and :175).
- Both calls format a debug line ('du ...' and 'iu ...') into a local buffer that is never printed.
- d3_InflateObject (GOLD 0x0043dbc0, NEAR_MATCHING) is only referenced as a callee. Its body was not used as evidence.

### [Viewport and debug camera dispatch](machines/engine3d/d3-render-scene-cameras.md)

- C status NEAR_MATCHING; the branch structure and the jump table at 0x004446d8 were read from the GOLDTL bytes and agree with the C.
- The formatted text is written to a stack buffer and not used further inside this function.
- The quad view and the debug node selection belong to the built-in scene editor. No GOLD or GOLDDETL address is listed for this function in functions.tsv.

### [Water probe direction state](machines/engine3d/d3snd-water-probe-slot.md)

- States live in the int array d3sndw_SlotStates, the water ids in d3sndw_SlotWaterIds.
- When a shore direction becomes a source, every other direction with the same water id has its id cleared and its sine added to the pan average (0x00419ecc).
- The ring loop ends after the ring count reaches the float at 0x677688 or after two sources were found.

### [Water splash one-shot timer](machines/engine3d/d3snd-water-splash-timer.md)

- 0xea60 is 60000 and 0x1d4c0 is 120000. An elapsed value of exactly 120000 does nothing.
- Which waters have ids of 4 and above (for example wells or fountains) is not known from this code.
- The C text computes the pan from the volume variable in this branch. The native operand order was not re-derived.

### [Weather sky layer crossfade](machines/engine3d/d3-weather-sky-layer-crossfade.md)

- The table index is gm_RandomMod(n). If the picked name equals the layer's current texture name the index is incremented without a range check, so the last entry can step one record past its table.
- Table bases (0x4c byte records): GoldTL 0x6a2600, 0x6a2730, 0x6a2818. Gold 0x6238b0, 0x6239e0, 0x623ac8. GOLDDETL 0x64cb38, 0x64cc68, 0x64cd50.
- The alpha byte offset is 0x2a in GoldTL and GOLDDETL and 0x26 in Gold.
- Same evidence limits as d3-weather-sky-blend: RELOC for Gold, NEAR_MATCHING for the add-on builds.

### [Wind gust timer](machines/engine3d/d3snd-wind-gust-timer.md)

- Volume = volume[season] * 127. Probability, volume and interval are three consecutive words per season around the symbol d3snd_WindSoundVol.
- The three sample names are 50 byte slots in d3snd_WindNames. Boehe is the German word for gust.

### [World and building view setup](machines/engine3d/d3-scene-view-context.md)

- d3_UpdateBuildingView also sets ch_RenderSceneId and evt_ActiveContextId to the building (lines 86 to 92), limits lighting updates to 0x800 vertices (line 107), shows the Pflanzen (plant) map entries for building type 0x1e (line 113) and updates the owner decoration of residences (line 119).
- The scene object named by s_6a1fdc is shown or hidden by the d3_GfxDetails option (line 77); its name string was not read.
- d3_ResetWorldSceneState notifies the scene hook with code 4 (line 139) and precaches textures in mode 0 after a context switch, otherwise mode 1 (line 147).
- GOLD (0x00513770, 0x00513080) and GOLDDETL (0x005019d0, 0x00501230) are RELOC twins. GOLD does not call d3_SetExteriorLightingDefaults in the world reset (line 133).

### [World scene and terrain load sequence](machines/engine3d/d3-load-scene-and-terrain.md)

- GOLD (0x0051d300) has the same order with d3_LoadSceneStream and d3sm_Create, adds d3_SetFloorTextureResolution(0x80) and uses d3_ApplyMatchingSceneBindings plus the callback at 0x51d560 for the two visits.

### [Chronicle command line](machines/events/history-command-dispatch.md)

- The handler table (GOLDTL 0x00680798, 27 pointers) was read from the binary and matched to function names.
- Names are compared by prefix in table order. VERMOEGEN_STEUER stands before VERMOEGEN, so it is found. GESETZ stands before GESETZ_REL, so the word GESETZ_REL-... matches GESETZ first, whose handler rejects it because the next character is not a dash. STRAFE_KERKER and AMTSTRAEGER_INVENTAR_PLUS are not affected.
- The numeric event kinds 0x7d, 0x7f, 0x80 and 0x81 lie outside the 115 entry name table he_ActionNames, so their names are unknown.
- hst_HandleStadtkasse is not this command: it fills the STADTKASSE placeholder in texts (see history-context-dispatch).
- This machine has 30 states because the table has 27 handlers.

### [Chronicle date label](machines/events/history-date-parse.md)

- Month names are text ids month + 0x4f.
- Labels with ids of 0x4800 and above are treated as direct string pointers.

### [Chronicle demand change](machines/events/history-demand-command.md)

- The price is always calculated from the base price, so repeated commands do not add up.
- What later brings the price back to normal is not part of this function.

### [Chronicle execution](machines/events/history-execution-command.md)

- SHAUFEN is the spelling in the program (short for Scheiterhaufen).
- The unit of the 0x18 passed to gm_AddTime was not established here.

### [Chronicle gain or loss of a person](machines/events/history-signed-person-command.md)

- The direction of cm_RequestTransferCurrencyNoKill (first argument receives) is inferred from the PLUS and MINUS words; the wealth tax command passes the treasury first in the same way.
- The cash is gm_AccumulateTyped2: the sum of the money objects the person holds.
- Office holders are people with a nonzero byte at +0x166 (office) or +0x169 (guild office).

### [Chronicle law change](machines/events/history-law-command.md)

- The GESETZ_REL defect is in the original program, not in the reconstruction: native 0x004b0d8c to 0x004b0d9f computes the name table address (index * 32) before the strlen. For MINUS it skips 21 characters, for PLUS 15; both positions lie inside the two possible law names.
- GESETZ_REL is also hidden by the prefix match of GESETZ in the command table (see history-command-dispatch).

### [Chronicle text placeholder](machines/events/history-context-dispatch.md)

- The handler table (GOLDTL 0x00680758, 15 pointers) and the prefix table (0x00680738: _NEW, _USE, _REL) were read from the binary.
- GELD only works with _REL; RND_AMTSPERSON, RND_SPIELER, REICHSTER_EINWOHNER, RND_REICH, RND_HANDELSHERR and BESTES_WIRTSHAUS refuse _REL. STADTKASSE ignores the prefix. The remaining handlers treat _REL like a pick that is not remembered.
- REICHSTER_EINWOHNER and RND_NPC_EINWOHNER need an option digit: 0 any, 1 and 2 select the value 0 or 1 of the gender byte.
- RND_AMTSTRAEGER and RND_AMTSTRAEGERIN share one code; RND_AMTSTRAEGERIN stands first in the table, so the longer name is found.
- The BISCHOF search accepts a person with office 0x15 without testing that he is active, because the active test only belongs to office 0x1a. With _USE only office 0x15 is accepted.
- hst_ResetHistoryGroup clears only the first four of the eight slots, while hst_IsCandidateUnlisted checks all eight. Slots 4 to 7 can keep people from an earlier entry.
- hst_SplitFormatPrefix takes the text between the dashes as format string; one character after the second dash is the handler's option digit.

### [Event script slot lifecycle](machines/events/script-slot-lifecycle.md)

- Native check of evt_AllocScriptEngineBuffers (GOLDTL 0x00429920, SIZE_MISMATCH in C): it allocates 0x64c00 bytes of slots and writes -1 at offset 0x100 of each 0xc98 byte slot (0x00429991 to 0x004299ac). The rest of the function has no branches; it copies the keyword and delimiter spellings into fixed tables.
- evt_RunGfxScript only steps a script when its context id at +0x104 is -1 or equals evt_ActiveContextId, or +0xc8c is set, or the exit flag is set, or the text pointer is 0.
- ecmd_ExitScript is the script command that raises exit_request for a script handle. It exists as a separate function in GOLD (0x0040b6f0).
- evt_LoadScript, evt_LoadGfxScript, evt_ParseScript and evt_FreeScript were not read; load and free are shown as single steps.

### [Event scripts overview](machines/events/events-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [One of the five richest](machines/events/history-top-five-pick.md)

- The draw always uses five places. With fewer than five candidates an empty place (index 0xffff) can be drawn, which addresses a record far outside the people table. The code has no check for it.
- hst_HandleRndReich has the option digit 0 any, 1 computer characters, 2 players. hst_HandleRndHandelsherr only accepts professions 0x13 to 0x45 without 0x1f to 0x21, 0x28 to 0x2d and 0x34 to 0x39.

### [Random office holder or cleric](machines/events/history-random-person.md)

- Line references point at hst_HandleRndGildenmeister; the other four handlers repeat the same search with another test.
- Tests: guild master office field +0x169 in 0x1e to 0x21; office holders field +0x166 above 0 and not 0xf, 0x15 or 0x1a, plus sex 1 (Amtstraegerin) or 0 (Amtstraeger); church professions class 0xd to 0x12.
- hst_HandleRndGildenmeister does not test whether the person is already in a group; the other four handlers do.
- hst_HandleRndAmtsperson returns 0 for mode 2.

### [Script call frame stack](machines/events/script-call-frame-stack.md)

- evt_EnterFunction ends by setting the script position (+0x118) and the frame position to the function's start offset (+0x20 of the descriptor) and clearing the frame flags.
- evt_ReturnFromFunction evaluates the return expression first, then pops the frame and stores the value in evt_ReturnValue.
- GOLD compiles the same routine as evt_BindScriptCallArguments (0x004293b0); it differs only in calling evt_EvaluateScriptExpression, the GOLD name of the expression evaluator.
- evt_PopCallFrame finds the top frame by scanning from slot 15 down for a non null function pointer.

### [Script engine command call](machines/events/script-command-call.md)

- During a repeat call evt_WaitingScriptTask points at the command descriptor. Commands test it to tell the repeat call from the first call (see ecmd_Sleep and PlayAnimation).
- ecmd_Sleep: the first call records gm_GameTicks at +0xc88 and sets the wait field. Repeat calls keep waiting until the tick counter reaches the recorded value plus ticks / 14; a tick count of -1 waits forever.
- The line counter of the script (+0x118) is advanced once on entry and once more for commands without parameters.
- The descriptor layout used here: name 0x20 bytes, parameter count at +0x20, parameter types at +0x24, function at +0x44, return type after it.

### [Script expression evaluator](machines/events/script-expression-eval.md)

- Evaluation is strictly left to right: 2 + 3 * 4 gives 20.
- The division branch has no zero check in the code; n == 0 with a pending slash divides by zero natively. The model leaves that case to the last transition instead.
- Float literals (token kind 6) are read but not evaluated, and float, void and unknown typed variables keep the previous operand value.
- Before each token the evaluator searches ahead (evt_FindLogicalOp) for && or || up to the next parenthesis, brace or semicolon and first evaluates the part before it by recursion. In a < b && c < d both comparisons are therefore made before they are combined.
- String operands are copied to the shared buffer evt_StringResult; the integer value is the buffer or element address.
- An opening parenthesis (delimiter 12) is treated as an operand: the recursive result is combined by the pending operator at once (case 0xc of the first switch).
- Delimiter ids are the positions in the 5 byte delimiter table filled by evt_AllocScriptEngineBuffers (order taken from the slot constants in the C file).
- GOLD compiles the same routine as evt_EvaluateScriptExpression (0x00429f30), marked SIZE_MISMATCH. It was not disassembled; this machine describes the GOLDTL function, which is matched.

### [Script keyword dispatch](machines/events/script-keyword-dispatch.md)

- The keyword order comes from the table slots written by evt_AllocScriptEngineBuffers: do at the table base, then while, if, return, else, #include, #singlestep, #normalstep, #multistep at 0x10 byte steps (GOLDTL 0x014cb3a0 onward). The function is SIZE_MISMATCH in C; its native body is a straight copy sequence without branches after the slot loop, and the last part (0x00429b82 to 0x00429cd3) was read in full.
- The keyword spellings were read from the binary (0x006796e8 to 0x00679735).
- evt_ParseIfHead lives in evt_ReadToken.c and was not read.

### [Script start line](machines/events/script-run-line.md)

- Native check of evt_CallScriptFunction (GOLDTL 0x00428340, SIZE_MISMATCH in C): the branch order is null script, parse failure, missing main, count mismatch, argument copy loop with type tests 6, 1 and 2, evt_EnterFunction, or al,1 on the flags. It agrees with the C body.
- evt_RunScript (no arguments) does not compare a parameter count; the guard argc > 0 on the rejected branch reflects that. evt_RunScript also resets the step mode at +0xc84 to 0, evt_CallScriptFunction does not.
- The script log is a ring of 31 entries (evt_ScriptErrorCount wraps to 0 above 0x1e).
- GOLD uses the twins evt_RunScriptCommandLine (same body) and ecmd_RunScriptWithArgument (same body as ecmd_RunScriptInt). They were compared in C only.
- ecmd_RunScriptInt is the script command that loads another script, copies the caller's context fields +0x104, +0xc8c and +0xc90 into it and starts it with one integer argument. evt_StartGfxScript loads a script and runs it through this line parser unless cutscene skip mode is on.

### [Script statement interpreter](machines/events/script-statement-dispatch.md)

- After every handler the loop continues only while the running flag is set. The model returns to fetch unconditionally; a handler that stops the script ends the loop in the real code.
- After an unknown symbol the real loop keeps going if an exit function was entered, because the running flag stays set. The model shows that case as yield.
- Token kinds come from script_token_kinds.h. Integer, float and string tokens (5, 6, 7) at statement level fall into the unknown symbol branch.
- Delimiter ids are positions in the 5 byte delimiter table filled by evt_AllocScriptEngineBuffers: 8 is the opening brace, 9 the closing brace, 10 the semicolon.

### [Script step mode](machines/events/script-step-mode.md)

- Without an exit function an exit request frees the script and the mode no longer matters; that case has no transition here.
- The single step test (+0xc84 == 1) appears in PlayAnimation, AttachAnim, AttachAnimLooped, DropObject, DropObjectLeft, GetUp, ObjectFlight, SitDown, SitDownAtOnce, TakeObject, TakeObjectLeft, the WalkToDummy family, WaitForSample, ecmd_ZoomOnObject, play_character.c, ch_script.c and character_c/TakeObjectScript.c. Only PlayAnimation and WaitForSample were read.
- evt_ExecuteCommand saves the command arguments for the later repeat call only when the mode is 1 and a wait was set, or when the waiting command is ecmd_Sleep.
- evt_CallScriptFunction (start with arguments) does not reset the mode.

### [Script variable statement](machines/events/script-variable-assignment.md)

- String elements are 0x60 bytes apart; the index is not range checked in this function.
- The function always returns 0.

### [Shop greeting script start](machines/events/shop-intro-script-start.md)

- The path format string is %slocations\%s\Einkauf_%s.esc, read from the binary. The name passed twice is the prototype address plus 1, the name field of the prototype record.
- The script's field +0xc94 is set to the owner's scene record; evt_RequestScriptExit later resets that record's script id (+0x28) to -1.
- In the non building branch a null object prototype pointer falls back to a zero local; that path formats from address 1 and looks like dead code.

### [Town chronicle reader](machines/events/history-text-reader.md)

- After results 0, 5 and 6 the native function loops and examines the next entry at once; in the simulator fire read again.
- hst_ReadDueText (0x004b33c0) has the same flow but builds the text with hst_ParseText_Real, never runs command lines and has no result 5.
- hst_ParseText_Fake_2nd_Pass (NEAR_MATCHING, 0x004b2a10) was not read in full.
- GOLD compiles the flag setter as hst_SetHistoryScrollMode in hst_ParseCommandline_1st_Pass.c (0x004b1f90).

### [Building filter search iterator](machines/game-core/gm-gebaeude-filter-search.md)

- A next call in the no-match state is not guarded: the cursor is 0, the function adds 0xa9 and reads that address. Every caller in spiel.c stops at the first null result, so the path is not taken there. No transition is modelled for it.
- The same applies to next in the idle state with tables loaded, which the model leaves out.
- count is incremented once per record tested, the model counts once per call.
- Match rule per record: allow-any flag, prototype index (0xff = off), building id (-1 = off), owner slot +0x25 (0x7fff = off), slot +0x27 (0x7fff = off). A failed test ends the record. The category test (0xff = off) overwrites the match flag.

### [Building filter tag dispatcher](machines/game-core/gm-gebaeude-filter-args.md)

- Tag 2 would copy through a null pointer as written. No caller in spiel.c or sim.c passes tag 2.

### [Character home building link](machines/game-core/gm-spieler-residence-link.md)

- gm_ChangePlayerIdentityImpl copies the old head's +0x170 into the heir's record (spiel.c:5329).
- gm_CleanupBuildingEntity clears the pointer through g_entity_records (spiel.c:2965). That this is the same field is inferred from the stride and use, not checked against the binary.

### [Character name table lifecycle](machines/game-core/gm-head-icon-table.md)

- With a missing file the first pass leaves the count at 0 and m_alloc(0) is still called.
- GOLD frees through a raw address (0x6f1b94) instead of the named global (sim.c:1021).
- sim_CountBmpFiles (sim.c:933) only increments gm_HeadIconCount for .BMP/.bmp paths. Its caller is outside this file.

### [Citizen creation by flags](machines/game-core/sim-create-citizen.md)

- The server version ignores its workplace argument and bit 2 (sim.c:741).
- Clients allocate through gm_AllocClientSpieler, GOLD through gm_CreateCharacterEntity (sim_CreateCitizenFromFlags.c). The flag handling is the same in all three bodies.

### [Citizen reserved for hiring flag](machines/game-core/gm-spieler-reserved-flag.md)

- The client employ command clears the bit at cm_ClientExEmployWorker.c:133. That file belongs to the commands slice and was only searched, not read in full.
- No path that releases a reservation when the hire does not happen was found in spiel.c or sim.c.
- sim_ClaimResident (sim.c:498) is the server shaped twin without a row in functions.tsv.

### [Component walk room flag](machines/game-core/gm-alloc-gebaeude-room-mode.md)

- Client lines: spiel_c/gm_AllocGebaeude.c:190..211 (room_mode). Native GOLDTL: the loop is at 0x005046db..0x00504735.

### [Fallback public building cursor](machines/game-core/sim-service-building-cursor.md)

- The stored cursor is idx + 1 without a wrap, so it can be 0x100. The next call then reads record 0x100, one past the table, before the index wraps. The model masks the start index instead.
- The symbol gm_HeadIconAllocCursor is a shared name for this cursor on the clients. The server side twin sim_NextServiceBuilding (sim.c:653) keeps it in the last dword of the unnamed block g_gap_10035410 and has no row in functions.tsv.
- sim_StartEntityQueryByType maps the building category to the main object: 1 to 0x12, 2 to 0x13, 0x1d to 0xfd, 0x16 to 0x120 (sim.c:635).

### [Family number counters](machines/game-core/gm-family-id-counters.md)

- Preset citizens (role 0x10) also draw from the common counter (spiel.c:5597). Children take the family word of a parent and do not touch the counters (spiel.c:5975).

### [Game clock and season](machines/game-core/gm-game-clock.md)

- The clients use gm_AddTime with two while loops (sim.c:1181..1188). SERVER divides once and loops over the carry (sim.c:1144..1157), SERVERDE uses a loop for the carry and one division for the borrow (sim.c:1126..1135). All three give the same result.
- Seconds and minutes are assumed non-negative by the code: the C remainder of a negative sum stays negative.
- gm_GetSeason and gm_PackGameTime in spiel.c are compiled for the servers only. The clients link their own copies from gm_GetSeason.c (GOLDTL 0x00500e20) and gm_PackGameTime.c (GOLDTL 0x00500d60), which were not read here.
- gm_DaytimeMinutesBetween (spiel.c:6626) counts only the minutes between 06:00 and 23:00 of each round: 360 and 1380 are the clamps and 1020 is one full day. This is the working day used for durations.
- Buildings of prototype 4 to 7 store a copy of the clock block when they are created (spiel.c:3221).

### [Game world tables lifecycle](machines/game-core/gm-world-tables-lifecycle.md)

- gm_Open has rows only for the two servers in functions.tsv (SERVER EXACT, SERVERDE RELOC). The client copy of this function is not part of this source file.
- Pure lookup switches in spiel.c that hold no state and are not modelled: gm_GetBuildingTypeCategory (spiel.c:3354), gm_EntityClassCheck (4207), gm_GetGuildBuildingKind (4317), gm_GetStatBuildingKind (4358), gm_GetRangeBuildingKind (4400), gm_GetRangeStatId (4492), gm_GetKindStatRange (4559), gm_MapEntityStatRange (4627), gm_MapItemPairRange (4747), gm_GetBuildingLevel (6507), gm_GetTypeGuild (7729). gm_GetGuildHall (7697) maps a guild number to a building filter search by prototype category.

### [Gebaeude (building) record lifecycle](machines/game-core/gm-gebaeude-lifecycle.md)

- gm_CleanupBuildingEntity has rows only for the servers in functions.tsv. gm_CleanupAllEntities and gm_ResetAllEntities call it on the clients as well, so a client body exists outside this file.
- gm_ChangePlayerIdentityImpl hands every residence of the old character to the town entity through gm_AssignBuildingOwner (spiel.c:5304).
- gm_CreateBuildingEntity was read from Gold 0x00501580 (C status SIZE_MISMATCH). GoldTL 0x005043d0 and GoldDETL 0x004ef750 hold the same function as gm_AllocGebaeude (SIZE_MISMATCH) and were not read.
- Type specific init, Gold jump table at 0x00501ad8 indexed by type - 4: 4..7 store the game time in +0x69 and the owner's entity id (or -1) in +0x65; 0x0b..0x0d set +0x65 to -1; 0x0e..0x10 set +0x65, +0x69, +0x6d to 10, 3, 5; 0x14..0x16 add object 0x1b5; 0x1e allocates a 0x600 byte plant map and falls into 0x1f, 0x20 (+0x30 = 100, price factor 0.8); 0x35..0x37 clear +0x65..+0x6d; 0x47 sets +0x30 to 80000; 0x48..0x4a allocate the graveyard field and assign 3 residents; 0x4b..0x4d allocate AHM_INFO.
- gm_BindBuildingSceneObjects was read from GoldTL 0x005109f0 (NEAR_MATCHING). A scene object with +0x218 == 0 and a parent in +0x1fc copies the parent's building pointer (0x00510af4).
- gm_FreeGebaeude returns -1 for a null pointer and -2 for a record that is already free (lines 27 to 31). It frees the plant map of type 0x1e, the graveyard fields of 0x48..0x4a and AHM_INFO of 0x4b..0x4d, and clears home and work pointers of all 768 entities.
- The construction transitions cite gm_HandleHausbau in GoldTL. The server side handlers behind cm_RequestAllocRaum and cm_RequestDestroyBuilding were not read.

### [gm_AllocGebaeude per type init](machines/game-core/gm-alloc-gebaeude-type-init.md)

- Native check on GOLDTL: the switch subtracts 4, tests against 0x49 at 0x005047b5 and uses the byte map at 0x00504954 with the jump table at 0x00504928. The ten case groups and their stores equal the C switch. The 0x26 patch is at 0x005048f8.
- 0x3f4ccccd is 0.8f. The 14-byte clock block is gm_CurrentYear on the servers and gm_GameTime (0x007f4c00) on GOLDTL.
- The cleanup switch in gm-cleanup-gebaeude-type frees the data of cases 0x1e, 0x48..0x4a and 0x4b..0x4d.

### [gm_AllocGebaeude setup sequence](machines/game-core/gm-alloc-gebaeude-sequence.md)

- The client body in spiel_c/gm_AllocGebaeude.c is SIZE_MISMATCH. The GOLDTL bytes at 0x005043d0 were read: the call order (gm_SearchStruct, hp_AddProdSetting, gm_RandomMod, gm_AllocObjekt, gm_AllocRaum, gm_QueryEntities, gm_NextEntityQueryMatch, gm_SetupEntityQuery, gm_CheckEntityType, the switch, gm_SetBuildingWorkerLimits, gm_GetBuildingTypeCategory, gm_InitBuildingStartingGoods) and the field stores agree with the C body. The name loop between 0x005044fb and 0x0050469b was checked only for its calls and strings, not instruction by instruction.
- GOLD compiles the spiel.c body (REBREW_GOLD) and has no row for gm_AllocGebaeude in functions.tsv.
- gm_SetupEntityQuery returns object 0xfd for indoor types, object 0x54 for prototype category 4, else the first kind 2 object that is not 0xfd (spiel.c:3325).

### [gm_AllocObjekt type specific init](machines/game-core/gm-alloc-objekt-type-init.md)

- Native check on GOLDTL: type 0x160 is tested directly at 0x00503183. Types 0xb8..0x15e go through the byte map at 0x0050360c and the jump table at 0x005035f4, types 0x174..0x266 through the byte map at 0x005036c0 and the jump table at 0x005036b4. The case sets and stores equal the C switch. The kind fix-up is at 0x005035c1.
- The meaning of the individual type ids other than the carts is not visible in this file, so states are labelled by value.

### [gm_AllocRaum room setup](machines/game-core/gm-alloc-raum-sequence.md)

- The result of the first gm_AllocObjekt is used without a null test (spiel.c:3830).

### [gm_AllocSpieler creation sequence](machines/game-core/gm-alloc-spieler-sequence.md)

- The model's parents_found input stands for 'mother != 0 && father != 0' at spiel.c:5689.
- gm_AllocSpieler exists only in the servers. The client twin gm_AllocClientSpieler (GOLDTL 0x0050a7e0, 3872 bytes) is SIZE_MISMATCH. Verified from its bytes: the two slot searches (0x0050a7f5, 0x0050a820), the population counter at 0x00773d70, the role 0x10 path through gm_PickUnusedPresetCharacter (0x0050a99f), the role 0x15/0x16 path ending in amt_InitRulerEntity (0x0050b6e9), both parent lookups (0x0050ac9d, 0x0050acb0), the family counters 0x00773d68 and 0x00773d6c with the limit 0x10 (0x0050b4a6), ahm_ResetEntityState (0x0050b674) and the final log string.
- Unverified remainder for the client: the float arithmetic of the ability, talent and health rolls between 0x0050acb0 and 0x0050b650 was not compared instruction by instruction, and the client only head icon calls (gm_FindHeadIconIndex at 0x0050aa69, ch_AssignHeadIcon at 0x0050b65b) and the gm_GetEntityTableEntry call in the dynasty branch (0x0050b4c2) have no counterpart in the server body and are not modelled.
- SERVERDE increments the population counter one statement earlier (spiel.c:5521) and clamps with a negated compare. The behavior is the same.

### [gm_AssignBuildingOwner steps](machines/game-core/gm-assign-building-owner.md)

- Server body: spiel.c:3521..3571. Client body: spiel.c:3683..3772. The server has no production setting, texture or pennant step.

### [gm_CleanupBuildingEntity type dispatcher](machines/game-core/gm-cleanup-gebaeude-type.md)

- The two slot fields compared in the unlink loop are g_entity_records[0] and [1] with a stride of 0x21c. They are taken to be the workplace pointer (+0x16c) and the home pointer (+0x170) of each slot. The base offset of g_entity_records inside the slot was not checked against the binary.
- Object records unlinked here keep their type word, see the orphaned state of gm-objekt-lifecycle.

### [gm_ff_Objekt filter tag dispatcher](machines/game-core/gm-objekt-query-filter-args.md)

- Tags 6 and 7 together make gm_ff_Objekt log 'Invalid Combination of Flags' and return 0 (spiel.c:1936).

### [gm_ff_Objekt object query iterator](machines/game-core/gm-objekt-query-iterator.md)

- Filter order in gm_NextEntityQueryMatch: allow-any flag, type id (0x7fff = off), instance id (-1 = off), owner slot via gm_GetEntityType (0xffff = off), prototype kind byte (0xff = off). The kind test overwrites the match flag, the other tests can only clear it or set it.
- The visited count is incremented only in array mode. In list mode the walk ends on a null sibling pointer with an empty traversal stack.
- gm_NextQueryItemMatch (spiel.c:1722) is a second iterator over the same globals that returns on the first match without advancing past it. It has no row in functions.tsv and its comment marks it as discarded by the linker, so it is not modelled as separate transitions.
- The client twin of gm_ff_Objekt is gm_QueryEntities (gm_QueryEntities.c, GOLDTL 0x00502cd0). It was not compared line by line here.

### [gm_KillSpieler steps](machines/game-core/gm-kill-spieler.md)

- Server body: spiel.c:3953..4011. Client body: spiel.c:4032..4144. GOLD compiles the server shaped body and has no row in functions.tsv.
- The 'permanently' and 'holding data' messages are formatted into a local buffer and never output.

### [gm_Open load sequence](machines/game-core/gm-open-load-sequence.md)

- SERVERDE differs only in loop form (for loops instead of do/while) and in the order of the header stores of the market seed loop.

### [Heir takes over (gm_ChangePlayerIdentityImpl)](machines/game-core/gm-change-player-identity.md)

- Only the servers have rows for this function in functions.tsv. spiel_c/gm_ChangePlayerIdentityImpl.c is a second copy of the same body that addresses the tables through raw server addresses (0x100358a0 and neighbours). It has no row of its own.
- Field +0x194 = 4 gives the continuing character 4 action points.

### [Karren (cart) object setup](machines/game-core/gm-alloc-karren-spawn.md)

- The client steps were read from the GOLDTL bytes (0x005032db..0x00503583). Call order and string arguments match the C body at spiel.c:2344..2436. The exact flag bits set on the cart model (spiel.c:2399..2405, different for GOLD) were not rechecked against the bytes.
- GOLD uses d3_FindSceneObjectGold and d3_SpawnModelObject and binds through a raw function address (spiel.c:2122..2129). GOLD is SIZE_MISMATCH for this function.

### [Market availability refresh (gm_ObjectsAvailble)](machines/game-core/gm-market-availability-refresh.md)

- Only GOLD and the servers have a row for this function in functions.tsv.
- The per slot flag at +4 is also read by gm_AllocRaum when it fills a new market stall (spiel.c:3885).

### [Object query traversal stack](machines/game-core/gm-objekt-query-traversal.md)

- Push writes gm_ObjectQueryTraversalStack[depth] and then increments. Pop reads gm_ObjectQueryTraversalStackPopBase[depth] and then decrements. The two symbols are declared separately (spiel.c:161, 164). Their relative placement was not checked, so whether the pop reads the slot pushed last is taken from the code's intent, not proven here.
- No bound check on the depth is present in the code.

### [Objekt (object) record lifecycle](machines/game-core/gm-objekt-lifecycle.md)

- gm_AllocObjekt is EXACT on SERVER and NEAR_MATCHING on GOLDTL. The GOLDTL bytes at 0x00502fe0 were read: early exits, list append, field stores and both jump tables agree with the C body. The client only cart spawn block is covered in gm-alloc-karren-spawn.
- gm_ClearObjektResources frees the route points at +0x29 of kind 0x1d objects on the clients (rt_FreeRoutePoints). On the servers the body is empty.
- gm_SubObjekt exists only in the servers in functions.tsv. Clients use gm_SubObjectNoKill.
- gm_RemoveObjectByType matches on the type word, gm_RemoveLinkedNodeById on the object id at +2. Both set the type to 0 and decrement gm_ActiveObjectCount.

### [Random parent pair search](machines/game-core/sim-find-and-match-parents.md)

- Nothing prevents both picks from being the same slot, and gender is not tested.
- Line numbers refer to the client body (sim.c:268..361). The server body is sim.c:171..259 and differs only in calling gm_AllocSpieler.

### [Spieler (character) slot lifecycle](machines/game-core/gm-spieler-slot-lifecycle.md)

- Role byte values seen in this file: 5, 6 and 7 are dynasty members that own a dynasty record (6 is the role the client treats as the local player for production settings, 7 is paired with it in ownership tests), 9 is the temporary role during the identity swap, 0xf is dead, 0x10, 0x15 and 0x16 are creation requests that are rewritten during allocation. Names for the remaining values are not visible here.
- gm_KillSpieler mode 1 and mode 0 only differ from mode 2 by a formatted log line that is never printed in the shipped code.
- The clients allocate through gm_AllocClientSpieler (SIZE_MISMATCH). Its GOLDTL bytes show the same slot search, reuse of role 0xf slots and counter handling (0x0050a7f5..0x0050a89c).

### [World records overview](machines/game-core/game-core-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Abbitte action](machines/game-rules/abbitte-action.md)

- OK with a failing d2_CheckActionBlocker leaves the dialog open (gm_HandleAbbitte.c:61).
- How many Straftaten one point clears is decided inside gs_ClearTargetStraftaten, which was not read.

### [AI building slot upgrade](machines/game-rules/ai-slot-upgrade.md)

- The latch bit 8 of +0x1c8 is cleared by the round change mask; see round-entity-flag-reset.
- cm_RequestMoveCredits moves 8000 once even when two directions are bought, while the internal budget is reduced by 8000 per direction.
- Texts 0x1bbc (one direction) and 0x1bbd (several) are used for both language cases of the switch.
- dx != 0 is also true for a negative remainder; the guard before only excludes the case where both are zero or negative.

### [Alliance command dispatch](machines/game-rules/alliance-command-dispatch.md)

- The function does not change the member list (four ids at +0x1c of the third argument). It only announces changes and applies the 'exec' effects.
- The in-game name of the group was not established: the texts 0x1893 to 0x189d were not read. All messages use kind 0x5ec and a quickjump to the building.
- The owner is the entity whose slot index is in +0x27 of the building.
- The function exists in GoldTL (0x00549c50) and GoldDETL (0x00530130) only.

### [Ambient animal slot](machines/game-rules/ambient-animal-slot.md)

- Kind 5 has no spawn case. gm_AllocAmbientAnimalSlot has already counted the slot by then, so the active count goes up by one without an animal (the slot itself stays free because objekt is still 0).
- Kind 2 (birds) is never produced by the spawn roll in this function; the update switch handles it, so birds are created elsewhere.
- The retirement test is rand01 > (created + 0x834) / (now - (created + 0x834)) in unsigned integer division.
- The render flag byte is at node +0x163d in GoldTL and GOLDDETL and +0x096d in Gold.
- The scene context is switched to the city (context 0) for the call and restored afterwards.

### [Becircen action](machines/game-rules/becircen-action.md)

- d2_ShowBecircenDialog (the player side dialog and favor change) was not read.

### [Bekehren action](machines/game-rules/bekehren-action.md)

- The player path does not exclude kinds 6 and 7 from conversion (gm_HandleBekehren.c:118), the NPC path does (line 68).
- Both paths loop over all 768 entity slots and only touch kinds below 10.

### [Buildings, goods and the market](machines/game-rules/map-game-rules-economy.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Cannon aim input](machines/game-rules/cannon-aim-input.md)

- The state is the key itself: the function keeps nothing between frames except the cursor id and the cleared selection.

### [Cannon shot solution cache](machines/game-rules/cannon-shot-solution.md)

- Lines 102 and 103 reset both ids before any check.
- ai_FireCannonVolley is SIZE_MISMATCH in C. Only its entry test was read from GoldTL 0x004a6550: it compares 0x00772848 with the gunner id (0x004a6569) and 0x0077284c with the building id (0x004a657e) and jumps to the exit at 0x004a6ba0 on a mismatch. The remaining 1500 bytes (spread, projectile spawn, cost) were not read.
- The cannon type and the ammunition kind are rolled with gm_RandomMod within the limits from gm_GetArtilleryLimits (lines 112 and 118).
- The shot power is the solved speed as a percentage of the allowed speed range (line 144).
- GoldDETL stores the results in separate globals, GoldTL and Gold in the struct at g_77284c (lines 169 to 187).

### [Card deck slot owner](machines/game-rules/card-deck-slot.md)

- gm_DrawCard returns -1 without drawing when the deck counter is 0.
- The source uses three names for the same 0x10 byte slot record: fields rank, suit, count (+8) and owner (+0xc) in gm_DrawCard, a to d in gm_ResetCardGameRound, state and flag in gm_ReplaceCardSlot.
- gm_DealFourthCard and gm_DealFifthCard set the face up flag the same way; they are outside this file set.

### [Card game AI fold decision](machines/game-rules/card-game-ai-fold.md)

- Read from GoldTL 0x004a7d40 (C status NEAR_MATCHING). The C body in gm_FindCardRankGroup.c uses offsets 4 bytes lower (+0x1c, +0x24, +0x28) than the listing (+0x20, +0x28, +0x2c).
- The inner loop covers players 0 and 1 only and skips the player itself, so player 1 compares against player 0 and player 2 against players 0 and 1.
- The function does not test the player's own marker. A folded player that meets a guard again gets the marker rewritten with the current round state.
- card-game-round calls this function in states 3, 5 and 9. That file belongs to another author and does not link here.
- gm_FindCardRankGroup returns the slot count of the first group other than skip in which the count for holder 2 exceeds 1 (the loop over k leaves the counts of k = 2), and stores the group index.
- The switch on the rating uses the jump table at 0x004a7f80.

### [Card game AI hand rating](machines/game-rules/card-game-ai-hand-rating.md)

- Read from GoldTL 0x004a7be0 (C status SIZE_MISMATCH in all three editions). The card table is at 0x01007ce0, 16 bytes per slot, holder index at +8.
- The meaning of groups and columns as rank and suit is not confirmed by this function. The words pair and strong in the docs follow from how ai_EvaluateCardGameFold treats each rating.
- card-game-round calls this function in states 1, 3, 4 and 8. That file belongs to another author and does not link here.

### [Card game round sequencer](machines/game-rules/card-game-round.md)

- The meaning of the returned flag bits (0x01, 0x08, 0x10, 0x20) is inferred from how d2_RunCardGameDialog uses them and is not yet verified bit by bit.

### [Character entity creation](machines/game-rules/character-entity-create.md)

- Read from Gold 0x00507690 (3872 bytes, C status SIZE_MISMATCH). The function has no GoldTL or GoldDETL address in the repository.
- Verified in the listing: the two slot searches, the -1 returns at 0x0050770c and 0x0050835e, the kind 0x10 and 0x15/0x16 branches, both parent lookups at 0x00507b4d and 0x00507b60, the family id branches at 0x00508321..0x0050836a and the call to ahm_ResetEntityState at 0x00508524.
- Not verified: the attribute, relation, age and name computations between 0x00507b83 and 0x00508072 (child path) and between 0x00508072 and 0x00508321 (founder path), the home or work building assignment at 0x00507a58..0x00507ab7, and where the child path joins the tail. The player_families increment was not located.
- The reading of kinds 5, 6 and 7 as dynasties and of 0x0f as dead follows their use in this function and in the privilege handlers. Other kind values were not named.

### [Character kind changes](machines/game-rules/entity-kind-lifecycle.md)

- Native checks (GoldTL): gm_UpdateActiveEntities 0x004ff0f0 (NEAR_MATCHING) writes kind 8 over 0x12 through a field delta and ages records with kind below 10 or equal to 0x14 whose alive byte is set. gm_TransferEntityBuildings 0x005099e0 (SIZE_MISMATCH) computes the new kind as 4 + (kind of deceased == 5) at 0x00509c49 and applies it only if buildings were transferred and the heir kind is 3, 8 or 9. gm_TransferDynastyEstate 0x00509620 (NEAR_MATCHING) writes kind 9 into the copy at 0x00509891, sets the action points (+0x194) to 4 and +0x1c8 to 0 at 0x005099b0 and calls gm_KillSpieler at 0x005099c4.
- The create event relies on the Gold edition body of gm_CreateCharacterEntity (SIZE_MISMATCH, 0x00507690): at 0x00507772 the kind argument is written to byte +2 of the new record. The rest of that function is documented in character-entity-create and was not re-read here. GoldTL allocates through cm_RequestAllocSpieler with the kind as first argument.
- Kind names: 6 and 7 as human player and 5 as computer dynasty agree with the ai and actions slices; 0x0f marks a dead record (character-entity-create). The names used here for 4, 8, 3 and 9 are inferred from this code and gm_IsNpcEntityState, which counts 2, 3, 4 and 5 as AI driven.
- gm_TransferEntityBuildings also returns category 2 buildings to the city, moves the treasury, and writes the news texts 0x1c4a to 0x1c4e. When the city inherits a workshop, action 0x1b (HE_GEB_VERKAUFEN) offers it for sale and employees get action 0x31 (HE_ENTLASSEN).
- In gm_ResetDynastySlot the second inner loop compares against the kill list instead of the keep list (kill[i] == u->kind under the keep loop bound), so action_state = -1 is applied to kinds 0x5d (HE_NACHWUCHS) and 0x11 (HE_MESSAGEBOX) only if they survived the first loop, which they do not. This is as written in the source.

### [City population drift](machines/game-rules/city-population.md)

- gm_UpdateEconomyStats (GoldTL 0x004fb390, NEAR_MATCHING) and gm_UpdateCityEconomyStats (GoldTL 0x004fb4e0, SIZE_MISMATCH) were checked against native code: with population 0 they set target = stat and population = stat * 0.95, otherwise target += (stat - target) * 0.5. They write the same globals (GoldTL 0x00773d4c and 0x00773d50). The 0.95 start factor differs from the 0.75 in gm_UpdateCityStats.
- The constant 0.0007336182331406322 is the slope factor per game minute.
- Integer arithmetic stands in for the floats of the game.

### [Combat hit resolution](machines/game-rules/duel-hit-resolution.md)

- The damage value comes from the attack task: combat-unit-task writes the rolled damage into task +0x24 and the hit flag into +0x20 before it sends cut command 2.
- Weapon type names are inferred from the sample banks used (cut_SwordSampleBank for 0x156 and 0x158, cut_DaggerSampleBank for 0x154, 0x16e and 0x172, cut_PistolSampleBank for 0x15e). Type 0x160 plays "Treffer" only on a hit; unarmed (type 0) always plays it.
- The damage itself is applied by the timer scheduled with d3_ScheduleActionTimer, outside this function.

### [Crime report attempt](machines/game-rules/crime-report-attempt.md)

- gm_SubmitCrimeReport is the Gold edition body of the same function (GOLD 0x004f2e30, name inferred). It differs only in how the time stamp is copied and in reading the 0.5 from a global double.
- The Straftat record itself and its later states are documented in gs-straftat-record-state (offices slice). The record is created with field h = 1, which that machine treats as active.
- Callers pass the deed kind as law index, for example 4 insult (action 0x47, HE_BELEIDIGUNG), 0x16 blackmail (action 0x45, HE_ERPRESSUNG), 0x14 duel (cut_NotifyDuell), 0xe loan (param is a loan figure), 0x13 threat (action 0x2e, HE_DROHEN) and 0x1c from action 0x9d.
- The name of special object 0x22a is not established here.
- The function name gm_CalcCrimeReportChance suggests a report chance, but a higher value makes the drop more likely; it is modelled as the chance to stay unnoticed.

### [Crimes, privileges and laws](machines/game-rules/map-game-rules-law.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Daily weather roll](machines/game-rules/weather-day.md)

- Hourly strength: each hour has the weather chance (in percent) to get rand(chance * 10); values above 700 become 999 or 1000, above 500 become 499 or 500, above 250 become 149 or 150, the rest 0. The effect objects are created with the maximum of the 24 values.
- Every call also rebuilds the sky: layers Sky_Schoen_01, Sky_Schoen_02 and sky_dunkel_01, lightning timers cleared, daylight phase recomputed.
- gm_InitWeatherWave fills a 24 hour table of wind like parameters (amplitude, frequency, shift) with ranges per season, and gm_UpdateWeatherWave reads the row of the current hour each frame into three particle globals. Both are table fills and reads without a state variable, so they are covered here.
- The rolled day is sent by the day change command (command.c), so all machines of a network game share it.

### [Debug action test keys](machines/game-rules/debug-action-keys.md)

- Key letters are the US layout names of the scancodes.
- The three functions behind keys B, C and E are all named after Blutrache (blood feud), but none of them starts one. See ui-d2-blutrache-curse-dialog, ui-d2-show-blutrache-dialog and ui-d2-blutrache-order-dialog.

### [Debug key mode](machines/game-rules/debug-key-mode.md)

- The comment in the C file names the keys O, P and R. The values 0x4f, 0x50 and 0x52 are read here as keyboard scancodes (numpad 1, 2, 0) because the two key handlers it calls switch on scancodes of the same variable (0x23 H for the he toggle, 0x1e A for the ai toggle).
- The function exists only in GoldTL (0x005365d0). Where it is called from, and whether a release build reaches it, was not checked.

### [Debug subsystem toggles](machines/game-rules/debug-subsystem-toggles.md)

- The initial value 1 of the flags is an assumption for the simulation. Their start values were not read.
- Key letters are the US layout names of the scancodes.

### [Dice game player stage](machines/game-rules/dice-game-player-stage.md)

- The edge table was read from GoldTL 0x006641a0 as nine pairs of dwords: (0,1) (1,2) (1,3) (1,4) (2,2) (2,3) (2,4) (3,3) (3,4). gm_ValidDiceStages is declared 4 bytes into it.
- When the player's kind byte +2 is 6 the stake is transferred with cm_RequestTransferCurrencyNoKill(-1, player id, 0, stake).
- The readings of stage 3 as standing and stage 4 as giving up come from gm_UpdateDiceGameState (part 2 of this slice): stage 4 on one side ends the game for the other side, and stage 3 on both sides compares the dice sums. The dialog texts were not read.
- gm_AdvanceDiceStage and gm_ExecuteDiceStage return 0 when the entity is neither of the two players.

### [Drain target points action](machines/game-rules/drain-target-ap-action.md)

- Return code 0x81 marks the used case for the local player. Its bit meanings were not established.

### [Entity defect levels](machines/game-rules/entity-defect-flags.md)

- The kind is chosen with gm_RandomMod(4) and then the next free one in the order 2, 3, 4, 5 with wrap around (lines 58 to 69).
- The game names of the four defects were not established. gm_GetEntitySkill uses bits 4..7 and 8..11 with factor 1/30 per level, bits 12..13 with factor 1/6 and bits 20..22 with factor 0.0555 (lines 72 to 88). The last range is not one written by this function.
- Nothing in this file clears a field. Healing was not looked for.
- The file lists only GoldTL and GoldDETL addresses; functions.tsv also has Gold 0x005054f0.

### [Faith law tick](machines/game-rules/faith-law-tick.md)

- Human players (kinds 6 and 7) and kind 8 are never touched by either branch.
- Gold calls gm_SubmitCrimeReport where GoldTL and GoldDETL call gm_TryRecordCrime.
- The command queue is flushed whenever more than 64 commands are queued (lines 78 and 114).
- The comment above the function in the C file describes an object animation tick and does not match the code.
- Which faith is Catholic and which Protestant was not established here.

### [Fights and movement](machines/game-rules/map-game-rules-combat.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Foreign town goods availability](machines/game-rules/market-foreign-slot.md)

- gm_UpdateMarketStockSlots is SIZE_MISMATCH (GoldTL 0x005017a0). The foreign town branch (0x00501bbc to 0x00501cfd) was read natively and agrees with the C body: seed with rand(0xff) when the counter is 0, else add (byte) rand(8) + 0x18, active = value <= 0x80.
- A wrap that lands exactly on 0 makes the slot look unseeded again and it is seeded anew on the next update.
- With a mean step of 27.5 a full cycle takes about nine updates, a little more than half of them on offer.
- The branch for the active town (0x00501835 to 0x00501bba) was read natively too and agrees with C: it marks a slot active when some production building of the town holds the good or a good made from it, creates or removes the matching sale objects at the market building, and trims the counters of the market stands 0x92 to 0x97 and 0x2db.
- Changed slots are sent with cm_SendUpdateSlot80 inside a command sync block.

### [Frieden stiften action](machines/game-rules/frieden-stiften-action.md)

- The favor gain is rand(40) + 15 per direction.

### [Game clock advance](machines/game-rules/game-clock-advance.md)

- The function has no state of its own. The two states are the two outcomes of its test on the hour globals.
- The file lists only the GoldDETL address; functions.tsv has GoldTL 0x00538060 and Gold 0x005315f0 with status RELOC.
- Who updates gm_LastGameTimeHour was not read.

### [Game rules overview](machines/game-rules/game-rules-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Gebaeude (building) visit](machines/game-rules/gebaeude-visit.md)

- The scene load is also forced when the context byte is 0xff or the per context flag at VISIT_FLAGS is set.
- VISIT_MSG, VISIT_FLAGS and VISIT_STRIDE differ per edition (GoldTL 0x7746d0, 0x1043695, 0x3dc; GOLDDETL 0x71d7ec, 0xfe8595, 0x3dc; GOLD 0x6f2314, 0xfd7f75, 0x3e0).
- gm_ChangeBuildingRoom is called while the menu runs, by d2_UpdateBuildingCameraAndUi and by the ground plan (d2_UpdateBuildingGroundplan). It takes either a room type or the number of a state 2 room object, and leaves the menu by setting d2_DialogCloseRequested to the current frame loop depth.
- Called from d2_RunWorldHudLoop.

### [Gegenspionage action](machines/game-rules/gegenspionage-action.md)

- The player path always returns 2 (gm_HandleGegenspionage.c:156).

### [Grid path search](machines/game-rules/grid-path-search.md)

- Node flags: 1 marks the start node together with side bit 4, 8 marks nodes of the goal side. A node with both 4 and 8 set was reached by both fronts.
- ch_PathHeuristicScale is summed from the cost table and then overwritten with 7.0 (lines 102 to 108).
- RunForwardPathSearch (lines 56 to 128 of its file) uses the same setup and only the forward state: it loops on ExpandPathNode from the start side until the goal or a marked node is reached.
- The Gold twins SearchGridPathBidirectionally (0x004250a0) and SearchGridPathForward (0x00425470) are SIZE_MISMATCH in C and were not compared with their listings.
- ExpandPathNode (the open list handling) was not read.

### [Hausbau construction action](machines/game-rules/hausbau-action.md)

- Read from GoldTL 0x005744c0 (C status NEAR_MATCHING). The switch is on action_state + 2 with a 10 entry jump table at 0x00575420: cases 0 and 1 (states -2, -1) go to 0x0057536b, cases 2..9 (states 0..7) to 0x0057451b, 0x005745be, 0x00574619, 0x0057465e, 0x005746fe, 0x0057481d, 0x00574ac0, 0x00574c39. Larger states return.
- cm_SendSetHE(mode, action) sends packet 0x1d with the new state. The model applies it at once. In the game the tick returns until that command is processed (pending_busy).
- In state 0 a tick before the due time or on the non authoritative side does nothing.
- The stage period is prototype period * 0x3fc / stage count.
- The Gold function at 0x0056c0d0 (4000 bytes, SIZE_MISMATCH) and GoldDETL 0x0055a440 were not compared instruction by instruction.

### [Historical entry cursor](machines/game-rules/historical-entry-cursor.md)

- gm_AdvanceRulerHistoricalEntry is the same code on hst_HistoricalRulerEntries, gm_CurrentHistoricalRulerId and gm_NextHistoricalRulerId (lines 17 to 26 of its file).
- In Gold the two functions are named gm_AdvancePrimaryQueryCursor (0x004adec0) and gm_AdvanceSecondaryQueryCursor (0x004ade60). The pairing with the GoldTL names follows the address order and was not checked against the globals.
- Who writes the first pending id was not read.

### [Information only privilege handler](machines/game-rules/privilege-info-handler.md)

- Transitions cite gm_HandleRank8Privilege.c as the representative body. The other handlers differ only in the requirement and text ids listed below.
- Requirement per table index (entity byte +0xd is the title rank, +0x166 the primary office class, +0x169 a second office class, +0x1cc a flag word): 1 rank below 3 (text 0x1d34, label 0x1d33); 9 rank equals 4 (0x1d85, 0x1d84); 10 rank equals 4 (0x1d87, 0x1d86); 12 rank at least 5 (0x1d8b, 0x1d8a); 13 rank at least 5 (0x1d8d, 0x1d8c); 17 any of +0x166, +0x169 or flags 0xe00 of +0x1cc (income list 0x1d96, 0x1d97 through amt_ProcessPrivilegeIncome); 21 +0x166 equals 0x0b (0x1da0, 0x1d9f); 22 +0x166 in 0x0d, 0x0f, 0x15, 0x1b (0x1da2, 0x1da1); 23 +0x169 equals 0x1c (0x1da4, 0x1da3); 24 +0x169 equals 0x1d (0x1da6, 0x1da5); 25 +0x169 equals 0x22 (0x1da8, 0x1da7); 27 +0x166 in 0x14, 0x18, 0x19 (0x1dac, 0x1dab); 32 +0x166 in 0x0a, 0x0e (0x1dc0, 0x1dbf); 38 +0x166 in 0x13, 0x17 (0x1dd5, 0x1dd4); 47 rank equals 8 (0x1e04, 0x1e03); 48 rank at least 9 (0x1e06, 0x1e05); 51 flag 0x800 of +0x1cc (0x1e12, 0x1e11); 52 flag 0x800 of +0x1cc (0x1e14, 0x1e13); 56 flag 0x400 of +0x1cc (0x1e22, 0x1e21).
- The handler names come from the reconstruction; the wording of the text ids was not read, so what each passive privilege grants in play is unknown here.
- gm_HandleRankBelow3Privilege is SIZE_MISMATCH in every edition. Its flow was read from GoldTL 0x004f7310: mode not 1 or 3 returns 1, rank 3 or more returns 4, otherwise 2 with the same label and description steps.
- The dispatcher and its 58 entry table are documented in privilege-dispatch.

### [Insult action (Beleidigung, may lead to a duel)](machines/game-rules/duel-challenge-action.md)

- NEAR_MATCHING in GOLD and GOLDDETL, RELOC in GoldTL; the GoldTL body is the evidence.
- That flag 0x400 of +0x1c8 is set by the challenge dialog is inferred from this test; the dialog was not read.

### [Interior ambience track](machines/game-rules/interior-ambient-track.md)

- The track is not swapped when the place changes while one plays; the first track keeps running until a frame with no ambience stops it.
- Room ids 0x120 and 0xf7 are the same room object types as in gebaeude-visit-room-dispatch (0x120 tavern host, 0xf7 Schreibstube).
- Reading +0x95 as "working" is an inference from gm_UpdateBuildingSmokeEffect, which stores the smoke script id there.

### [Loesegeld ransom action](machines/game-rules/loesegeld-action.md)

- For an NPC victim in state 0 or 2 the call returns without change until the due time (line 54).
- The C names the +0xac entity hostage and the +0xb0 entity ransom_payer. cm_RequestTransferCurrencyNoKill takes the destination first, so the +0xac entity pays and the +0xb0 entity receives.
- Gold (0x00561760, SIZE_MISMATCH) uses button value 0 for pay (LOESEGELD_PAY_ACTION). Its body was not checked beyond that define.
- A state outside -2..3 returns without freeing (line 251).

### [Loot carry phases](machines/game-rules/loot-carry-phase.md)

- Phase changes are sent with cm_SendCutCommand51 (the whole task record with the new phase byte), not written locally.
- gm_StartGroundCollectAction (EXACT or RELOC) queues the character action cut_CollectGroundItem with the pickup animation and writes the home building id of the unit into the item. gm_StartGroundPickupAnimation makes the carried object (unit field +0x1ac) visible at the position of the unit and clears the field. Both are reached through the cut command dispatcher cm_ExDispatchCutsceneAction, codes 4 and 5.
- The marker choice reads inverted (OFF marker for the defender entity); it is as written in the native code at 0x004d99fc and its meaning was not resolved further.
- The native call order of this case and the tolerance of 50.0 were verified in GoldTL (0x004d987c to 0x004d9b11).

### [Meisterpruefung (master exam) trigger](machines/game-rules/meisterpruefung-trigger.md)

- The call named gm_ModifyHealth(id, -4) takes 4 action points (+0x194).
- The exam itself is an action of kind 0x24 in the actions slice.
- Field +0x174 is set to 1 for player characters, and for other characters when they have a workplace or are of kind 1, 2, 4 or 5.

### [Mission condition check](machines/game-rules/mission-condition-check.md)

- The test functions themselves were not read. Their docs are derived from the function names in the repository and are marked where the name does not say enough.
- gm_MissionCheckTriggerFlag is only read and cleared here (lines 53 to 55). No C file in the repository sets it.
- Condition numbers without a case (0, 33, 38, 39, 41, 42 and above 49) return 0.

### [Mission deed counter](machines/game-rules/mission-action-counter.md)

- Callers: he_StartDuellChallenge (0xb; despite its name it starts kind 0x45, HE_ERPRESSUNG (blackmail), and counts only a real blackmail of the local player, with +0xb4 = 0, not an interrogation), cut_RunProzess (0x13), d2_ShowCombatEndCutscene for the defender (0x1c), cut_PlayHochzeitCutscene for both partners (0x28). No caller for 0x17 was found.
- Named non counting kinds in the source: HAS_THREE_FULLY_EQUIPPED_BUILDINGS, CHECK_SECONDARY_AMOUNT_THRESHOLD, HAS_MIN_ENTITY_GOLD, HAS_THREE_TYPE7_ENTITIES, HAS_THREE_ENTITY_HOLDINGS, HAS_ENTITY_TYPES13_AND_OPTIONAL_OWNERSHIP.

### [Missions, scripts and debug keys](machines/game-rules/map-game-rules-missions.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Object query filter setup](machines/game-rules/object-query-setup.md)

- Callers in this file set use opcode 0 with a type id (market goods), 5 alone (timed objects in use), 7 with 4 and state 0x1d (graves), 4 with state 0x11 and 0 with 0xff.
- The opcode glosses for 5 and 7 are inferred from those callers; 6 is not used by any caller read here.
- This is the T&L build of gm_ff_Objekt (server 0x10016460).

### [Office privilege handler with per round use flag](machines/game-rules/privilege-action-handler.md)

- Transitions cite gm_HandleUnterschlagungPrivilege.c (merged result) and gm_HandleWunderPrivilege.c (fixed answer) as representative bodies.
- Per handler: 19 gm_HandlePrimaryLawPrivilege needs office class +0x166 nonzero and gm_FindLawByKindAndSub(entity, 1); use flag 0x80000 of +0x1c8; stores the law id in request[1], sets request + 0x214 to 1 and runs d2_ShowGesetzDialog (Gesetz: law). 20 gm_HandleSecondaryLawPrivilege is the same with law kind 2, use flag 0x100000 and request + 0x214 set to 2. 33 gm_HandleUnterschlagungPrivilege needs +0x166 equal to 0x0e; use flag 0x400000 of +0x1c8; runs d2_RunUnterschlagungDialog. 36 gm_HandleSeniorGegenspionagePrivilege needs +0x166 in 0x0f, 0x15, 0x1b; no use flag; runs d2_RunGegenspionageDialog; fixed answers 2 and 10. 45 gm_HandleWunderPrivilege needs +0x166 equal to 0x1a; no use flag; runs gm_HandleWunder; fixed answers. 49 gm_HandleOfficeSupportPrivilege needs flag 0x800 of +0x1cc; use flag 0x80000 of +0x1cc; runs amt_HandleOfficeSupport.
- 53 gm_HandleVerhoerPrivilege and 55 gm_HandleVerhoerMode2Privilege accept only modes 1 and 3. They return 1 when flag 0x100 of +0x1c8 is set, need flag 0x200 (53) or 0x400 (55) of +0x1cc, use flag 0x40000 of +0x1c8, and run d2_OpenVerhoerDialog (53) or gm_HandleVerhoerMode2 (55).
- The order of the label write and the requirement test differs: the law handlers write the label after the requirement, the others before it. The machine writes it on entry to the own office branch.
- The use flags 0x80000, 0x100000 and 0x400000 of +0x1c8 and 0x80000 of +0x1cc are cleared for every entity by gm_RunRoundUpdate (see round-entity-flag-reset). Where they are set was not read here.
- The generic flow of the other office privilege handlers is documented in privilege-request; the meaning of flag 0x200 and of the proxy is taken from there.

### [Outdoor ambient sound](machines/game-rules/ambient-audio.md)

- One shot sounds, each with its own timer and probability in the season row: Voegel_s (birds, only when rain is below 350, sometimes doubled), Bellt_s (dog bark), Wiehern_s or Schnauben_s (horse), Gackern_s (chickens). They have no state besides the timer.
- Season rows of the table (GoldTL 0x00681820): bird probability 0.9, 0.7, 0.3, 0.15 and cricket probability 0.45, 0.9, 0.2, 0.0 for seasons 0 to 3. The numbers fit 0 spring, 1 summer, 2 autumn, 3 winter; the names are inferred from them.
- The market crowd voice volume is set from the number of characters near the market (20 per character, capped at 127).
- In the branch that drops the base loop the original code clears the pointer first and then writes through it (kept in the source with a comment).
- Height factor: (2000 - camera height - average terrain height) * 0.0005.

### [People and dynasties](machines/game-rules/map-game-rules-people.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Per round character flag reset](machines/game-rules/round-entity-flag-reset.md)

- Bits of +0x1c8 cleared by the mask: 0x1f78b8fc. Bits of +0x1cc cleared: 0xc2ce0038.
- Cleared bits with a known reader or writer in this file set. +0x1c8: 0x8 AI slot upgrade done (gm_TryAutoUpgradeBuildingSlots), 0x80000 tested by gm_HandlePrimaryLawPrivilege, 0x100000 tested by gm_HandleSecondaryLawPrivilege, 0x400000 tested by gm_HandleUnterschlagungPrivilege. +0x1cc: 0x40000 Verhoer ordered (gm_HandleVerhoer), 0x80000 tested by gm_HandleOfficeSupportPrivilege. The writers of the four tested bits and the meaning of the other cleared bits are not established in this file set.
- Bits 0x100 (blackmails somebody) and 0x200 (is being blackmailed) of +0x1c8, tested by the action privileges, and 0x40000 of +0x1c8 survive the mask.

### [Player turn begin sequence](machines/game-rules/player-turn-begin.md)

- Read from GoldTL 0x00540020 (4393 bytes, C status NEAR_MATCHING). The call order above follows the listing.
- Standing actions: one action each of type 0x66 (HE_SIM_UNFALL), 0x70 (HE_SIM_KRANKHEITEN) and 0x68 (HE_SIM_WIRTSHAUS) unless flag80 is set, 0x85 when ev85 is set, 0x7c, 0x93, and 0x84 when hints is set. Each is created with cm_SendCopyEntityData only if he_StartHandlungSearch(1, 0, type) finds none (0x0054021e to 0x005405c9). The other types lie beyond the end of he_ActionNames and have no name there.
- With flag8 set the turn also sets visibility of the characters in building category 0x44 (0x00540a6e) and kills kind 0x0d entities without field +0x17c (0x005410e6).
- The upkeep loops (0x00540b2c to 0x005410e6) were read from the C reconstruction and checked against the native call order only. The numeric caps, the 0.005 and 0.75 factors, the level weights 2, 4, 8 of the budget split and the cleared flag bits 0x1800 of +0x1c8 were not checked against the listing.
- Gold 0x00538740 (SIZE_MISMATCH) uses other d2 helper names and accepts button value 0; it was not read.

### [Pregnancy and birth](machines/game-rules/pregnancy-cycle.md)

- The name of the table says "age weights" but it is indexed by the number of living children (0 to 4).
- For a couple with a human player the limit is checked a second time on the husband with slots 3 to 7 and a limit of five.
- What byte +0x1b1 and flag 0x40000 of +0x1c8 stand for is not established here; both block the whole function.
- The last argument of cm_RequestAllocSpieler is 2, or the gender byte of the player parent when that parent has no children yet. Its meaning in the allocator was not read.
- Kind of the new record: see entity-kind-lifecycle.

### [Privileg handler dispatch](machines/game-rules/privilege-dispatch.md)

- The handler table was read from the GoldTL image at 0x00690478 (58 dword entries). The C file only declares it as char[].
- Slot 37 holds a function the repository names lb_ExPlayerRecordBroadcast (lobbycommands.c). The name looks wrong for a privilege handler; its body was not checked here.
- The request argument starts with the mode: 1 query own privilege, 3 execute own privilege, 2 query through a blackmailed person, 4 execute through a blackmailed person.
- The handler state links to privilege-request. Two more children of this machine by another author, privilege-action-handler and privilege-info-handler, describe the remaining handler families.

### [Privileg request protocol](machines/game-rules/privilege-request.md)

- Line references use gm_HandleAbbittePrivilege.c (table slot 43, office 0x18, tooltip 0x1de9, action gm_HandleAbbitte). The handlers below share this flow with other tests, texts and actions.
- Slot 28 gm_HandleBecircenPrivilege: office 0x16, 0x19 or 0x12, tooltip 0x1dad, action gm_HandleBecircen.
- Slot 29 gm_HandleGegenspionagePrivilege: office 0x13, 0x14, 0x18 or 0x1a, tooltip 0x1db6, action gm_HandleGegenspionage.
- Slot 39 gm_HandleDrainTargetApPrivilege: office 0x17, 0x13, 0x14 or 0x0d, tooltip 0x1dd6, action gm_HandleDrainTargetAP.
- Slot 41 gm_DispatchBekehrenAction: office 0x15 or 0x1a, tooltip 0x1de0, action gm_HandleBekehren.
- Slot 42 gm_HandleFriedenStiftenPrivilege: office 0x1b, tooltip 0x1de3, action gm_HandleFriedenStiften.
- Slot 44 gm_DispatchCourtTrialAction: office 0x12 or 0x16, tooltip 0x1dec, action d2_RunBeweiseSichtenAltDialog.
- Slot 18 gm_HandleAbsetzenPrivilege: any office (+0x166 != 0), tooltip 0x1d98, action d2_ShowAbsetzenDialog. Bit 0x200000 of +0x1c8 on the entity or proxy returns 1. The action result is ORed into the code (r | 2, r | 10). The office test comes before the tooltip.
- Slot 50 gm_DispatchVerhoerAction: needs bit 0x800 of +0x1cc and not bit 0x40000, tooltip 0x1e0d, action gm_HandleVerhoer. The action result is ORed into the code (res | 2, res | 0xa).
- Own office only (modes 1 and 3, no used or proxy checks, every other mode returns 1): slot 34 gm_HandleBaumeisterPrivilege (office 0x0a), slot 35 gm_HandleBuergermeisterPrivilege (office 0x0f), slot 30 and 31 Kerkermeister (office 0x11), slot 26 gm_HandleImperialRankPrivilege (+0x169 in 0x1e..0x21), slot 15 gm_HandleLoanCapRank6Privilege (title byte +0x0d >= 6), slot 54 gm_HandleHighRolePrivilege (bit 0x200 of +0x1cc). In mode 3 they show d2_ShowPrivilegMessage to the local player and return 2.
- Slot 7 gm_HandleIntimidationPrivilege (title +0x0d >= 3) runs gm_RunIntimidationAction in mode 3. Slot 8 gm_HandleDuelChallengeCommand (title >= 3 and bit 0x400 of +0x1c8 clear) runs gm_RunDuelChallengeAction. Slot 6 gm_HandleChooseProfessionCommand (kind 6 or 5) returns d2_RunProfessionSelectDialog() | 2 in mode 3 for the local player.
- Slot 0 gm_HandleCourtshipCommand is SIZE_MISMATCH in C and was read from GoldTL 0x004f7210: modes 1 and 3 only. If spouse id +0x5c is set, the spouse record must exist and either have byte +8 equal to 0 or kind 0x0f, otherwise 1. Mode 3 returns d2_RunCourtshipDialog() | 2. Mode 1 writes tooltip 0x1ce2 with the courted person if an action of type 0x41 belongs to the local player, else tooltip 0x1ce1, and returns 2.
- The office numbers are values of the Amt byte +0x166. Their names were not resolved here.

### [Production share adjust](machines/game-rules/production-share-adjust.md)

- The loop at lines 49 to 59 has no exit other than delta reaching 0. If no slot can take a point it does not terminate; the checks at line 36 make that unlikely but do not exclude it.
- Callers are d2_RunProdSettingsDialog.c lines 140 and 217.
- The file lists only GoldTL and GoldDETL addresses; functions.tsv also has Gold 0x005a8860.

### [Random disaster scheduler](machines/game-rules/disaster-scheduler.md)

- gm_UpdateDisasterState is SIZE_MISMATCH in every edition. The GoldTL native code at 0x004fb7a0 (1253 bytes) was read in full and agrees with the C body on every branch used here.
- The state is nine ints at gm_DisasterState (GoldTL 0x0099f5a0): [0] enabled, [1] count, [2] time of last start, [3] base step, [4] random scale, [5] meter, [6] threshold, [7] phase, [8] last kind. It is never written directly on the host: every change goes out through cm_SendRandomEventState and comes back through gm_DispatchDisasterCommand, which copies 0x24 bytes for tags "init" and "set " and sets [0] for "enbl" and "dsbl".
- Weight table (index from gm_RandomMod(16)): entries 0 and 1 plague; 2 to 6 fire after a plague, else plague; 7 and 8 fire; 9 to 13 storm after a plague or fire, else fire; 14 and 15 storm.
- The kind names come from the action machines action-plague-event (0x59), action-fire-event (0x4e) and he-run-weather-storm (0x50) of the actions slice.
- Disabling while a disaster runs is possible; the diagram shows it from the charging state only. enable and disable have no caller in this file set.
- The meter and threshold are floats in the game; they are scaled by 100 in this model.

### [Random turn event dispatcher](machines/game-rules/entity-turn-event-dispatch.md)

- Handler table read from the GoldTL image at 0x006811b8 (69 pointers): 0x00 gm_HandleMsg00DebitWealth, 0x01 gm_HandleMsg01DebitWealth, 0x02 gm_HandleMsg02PayOfficeHolder, 0x03 gm_HandleMsg03DebitWealth, 0x04 gm_HandleMsg04DebitWealth, 0x05 gm_ApplyEntityPercentDebit, 0x06 gm_HandleEntityMsg06, 0x07 gm_ApplyType16PercentDebit, 0x08 gm_HandleEntityMsg08, 0x09 gm_HandleDebitPercentMsg, 0x0a gm_HandleMsg0aGrantBonus, 0x0b gm_HandleMsg0bGrantBonus, 0x0c gm_HandleEntityMsg0c, 0x0d gm_HandleMsg0dGrantBonus, 0x0e gm_HandleMsg0eGrantBonus, 0x0f gm_ApplyEntityPercentCredit, 0x10 gm_ApplyOfficePercentCredit, 0x11 gm_HandleMsg11GrantBonus, 0x12 gm_ApplyWealthPercentCredit, 0x13 gm_ApplyWealthPercentDebit, 0x14 gm_HandleMsg14FineEntity, 0x15 gm_HandleMsg15BoostFavor, 0x16 gm_HandleMsg16BoostFavor, 0x17 gm_HandleEntityMsg17, 0x18 gm_HandleEntityMsg18, 0x19 gm_HandleMsg19GrantBonusAndFavor, 0x1a gm_HandleMsg1aDropFavor, 0x1b gm_HandleMsg1bDropFavor, 0x1c gm_HandleStenchFavorLoss, 0x1d gm_HandleDrainWorkerHealthMsg, 0x1e gm_HandleMsg1eDamageWorker, 0x1f gm_HandleMsg1fDrainHealth, 0x20 gm_HandleMsg20SpendActionPts, 0x21 gm_HandleMsg21ModifyHealth, 0x22 gm_SabotageHandlungItem, 0x23 gm_SabotageHandlungShipment, 0x24 gm_HandleMsg24PostHandlungNews, 0x25 gm_HandleMsg24FineWorkshop, 0x26 gm_HandleEntityMsg26, 0x27 gm_HandleMsg27PostTradeNews, 0x28 gm_HandleLocalTransportTheft, 0x29 gm_HandleLostLongDistanceTransport, 0x2a gm_PostRepairBuildingMessage, 0x2b gm_HandleMsg2aSendAction31, 0x2c gm_HandleMsg2cPostWorkerNews, 0x2d gm_HandleStaffRiot, 0x2e gm_HandleMsg2eSendAction4a, 0x2f gm_BoostRandomBuildingLevel, 0x30 gm_HandleMsg30DamageWorker, 0x31 gm_DamageRandomBuilding, 0x32 gm_HandleMsg32DeductGood, 0x33 gm_HandleMsg33DeductBuildingGood, 0x34 gm_NotifyEntityEventTarget, 0x35 gm_HandleMsgReturnUnsupported, 0x36 gm_HandleLeisureBuildingStockEvent, 0x37 gm_HandleBuildingFireEvent, 0x38 gm_HandleEntityMsg38, 0x39 gm_HandleMsg39DebitWealth, 0x3a gm_HandleMsg3aBoostSkill, 0x3b gm_HandleMsg3bReduceSkill, 0x3c gm_HandleMsgGrantPercentWealth, 0x3d gm_HandlePostSpouseSeasonMsg, 0x3e gm_HandleMsg3eGrantBonus, 0x3f gm_HandleMsg3fCheckState, 0x40 gm_HandleMsg40ConsumeSlotBit, 0x41 gm_HandleMsg41ClearSickness, 0x42 gm_HandleMsg42PostNews, 0x43 gm_HandleMsg43PostNews, 0x44 gm_HandleMsg44PostNews.
- The code makes one indexed call. The three handler states exist only so that each opcode range links the machine that documents it.
- gm_NextRandMod is a linear congruential generator on gm_LocalPrngState: state = state * 0x41c64e6d + 0x3039, result = (high word % 0x7fff) % n, and 0 when n is 0.
- The meaning of entity byte +0x1b1 is not named in the source. The dispatcher only tests it for being above 0.
- gm_HandleMsg42PostNews has no GOLDDETL address in its source file; the GOLDDETL table was not dumped.

### [Random turn event handlers 0x00 to 0x1b](machines/game-rules/entity-turn-event-handlers-00-1b.md)

- Routing transitions cite the slot of the handler table at GoldTL 0x006811b8. The handler bodies are byte matched (RELOC or EXACT) in GoldTL.
- All handlers format their text with id request.f4 + 0x12e7. The message kind is 0x603 unless a transition names another. The texts were not read, so the story of each event is inferred from its effect and its handler name.
- cm_RequestTransferCurrencyNoKill takes (destination, source, town, amount). The docs state the direction from that argument order. Several function names in the repository (DebitWealth, GrantBonus) read the other way round. Only handlers that take money or favor from the entity test the protective object 0x290, which supports this reading.
- Where a handler has several decline tests they are folded into cond; the transition cites the first one.
- Building categories 1 and 2 are read as workshops because their residents are treated as workers. The category names were not resolved.
- Percentages given as a random percentage use a double constant or a local whose value was not resolved.

### [Random turn event handlers 0x1c and 0x2d to 0x44](machines/game-rules/entity-turn-event-handlers-2d-44.md)

- Routing transitions cite the handler table at GoldTL 0x006811b8. Every handler body is byte matched (RELOC or EXACT) in GoldTL.
- All handlers format their text with id request.f4 + 0x12e7 and post it with message kind 0x603.
- In handler 0x2e a worker with favor below the limit or a full building aborts with 0x400 before the count test; the machine folds these into cond.
- In handler 0x39 the percentage base is the double dbl_1_0_alt, whose value was not read here.
- gm_HandleMsg30DamageWorker, gm_HandleMsg33DeductBuildingGood, gm_HandleMsg39DebitWealth, gm_HandleMsg3eGrantBonus and gm_HandleMsg43PostNews, gm_HandleMsg44PostNews carry no GOLD address comment in their source file.

### [Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](machines/game-rules/entity-turn-event-handlers-1d-38.md)

- Routing transitions cite the slot of the handler table at GoldTL 0x006811b8. The handler bodies are byte matched (RELOC or EXACT) in GoldTL.
- All handlers format their text with id request.f4 + 0x12e7. The message kind is 0x603 unless a transition names another. The texts were not read, so the story of each event is inferred from its effect and its handler name.
- cm_RequestTransferCurrencyNoKill takes (destination, source, town, amount). The docs state the direction from that argument order. Several function names in the repository (DebitWealth, GrantBonus) read the other way round. Only handlers that take money or favor from the entity test the protective object 0x290, which supports this reading.
- Where a handler has several decline tests they are folded into cond; the transition cites the first one.
- Building categories 1 and 2 are read as workshops because their residents are treated as workers. The category names were not resolved.
- gm_DamageRandomBuilding has a separate Gold body in the same file (lines 18 to 110) with the same tests; line numbers cite the GoldTL body.
- The file gm_HandleMsg24FineWorkshop.c holds the handler of opcode 0x25, and gm_HandleMsg2aSendAction31.c the handler of opcode 0x2b. The names carry the wrong opcode.
- Opcode 0x1c and the remaining opcodes from 0x2d are in entity-turn-event-handlers-2d-44.

### [Room menu dispatcher](machines/game-rules/gebaeude-visit-room-dispatch.md)

- The switch is one C statement; it is split into two child machines only to keep each under 40 states.

### [Room menus, room types 0x100 and above](machines/game-rules/gebaeude-room-menus-high.md)

- The glosses of the room menus come from the callee names; the menus themselves belong to the UI slice.

### [Room menus, room types below 0x100](machines/game-rules/gebaeude-room-menus-low.md)

- The glosses of the room menus come from the callee names; the menus themselves belong to the UI slice.

### [Round change update](machines/game-rules/round-update.md)

- Sleep(100) and cm_StepCommandQueue run between the host passes so queued commands reach the clients in order.
- gm_UpdateOwnerBuildings runs for every character slot with a valid id and a nonzero alive byte. Its body was checked against native code; see owner-building-round-pass.
- gm_UpdateActiveEntities (NEAR_MATCHING, GoldTL 0x004ff0f0) was checked against native code: it turns newborn state 0x12 into 8 and ages active characters. See entity-kind-lifecycle.
- gm_UpdateEconomyStats (NEAR_MATCHING, GoldTL 0x004fb390) was checked against native code; see city-population.
- gm_UpdateAllTownSeasonPrices calls gm_UpdateTownSeasonPrices per town; see town-season-price-update.
- The Gold edition closes the final scroll on dialog button 0, GoldTL and GOLDDETL on button 2.
- gm_RunRoundPostActionsNoop is an empty function called after he_RunDailyActionMaintenance.

### [Round counters advance](machines/game-rules/round-counters-advance.md)

- The meaning of the five history arrays and of the building counter +0x4d was not established here.
- The building scan at lines 77 to 93 fills two local arrays that are never read.

### [Round pass over the buildings of one owner](machines/game-rules/owner-building-round-pass.md)

- gm_UpdateOwnerBuildings is SIZE_MISMATCH in every edition. The GoldTL native code (0x005422c0, 3510 bytes) was read in full and agrees with the C body. The skill limit 42 is the float at 0x00665368.
- Quirk in native and C: the intensity term divides the gap by 5 with the sign reversed, so the limit to at least 1 always applies and the term is never larger than one point.
- Quirk in native and C: the quit test is -rand(74) < relation, so the chance to quit or steal falls as the relation gets worse and is zero at -73 or below.
- An ownerless building of the city can get both steps of the ownership test; the machine shows the stronger one.
- Workers of kind 0x14 in the first two slot groups are not paid, but their wage is still stored at +0x19c and their mood still changes.
- The meaning of the third slot group and of the roles at +0x165 is not established. The command queue is stepped with a 20 ms pause whenever more than 32 commands have piled up.

### [Rounds, time and weather](machines/game-rules/map-game-rules-time.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Script command AttachAnim wait](machines/game-rules/script-attach-anim-wait.md)

- AttachAnim sets layer bit 0x10, plus 0x08 when kind is 0, with queue 1 and loop 1. AttachAnimLooped sets layer 0x10 only when kind is 1, passes kind as mode, and logs 'AttachAnimLooped(): Could not find animation-file...' when the attach fails (AttachAnimLooped.c:72).
- The poll branch is taken when evt_WaitingScriptTask is set and its field +0x44 equals the function itself (AttachAnim.c:28).
- AttachAnimLooped also tests the draw data pointer for null in the poll loop (AttachAnimLooped.c:42).

### [Shift hour latch](machines/game-rules/worker-hour-latch.md)

- The function name is inferred. Role 0x1c with kind 0x14 is read as a household servant because kind 0x14 records are aged like people but take no AI turns; this is an inference.

### [Tactical combat unit task](machines/game-rules/combat-unit-task.md)

- gm_UpdateTaskProgress is SIZE_MISMATCH in GoldTL (0x004d8d00, 4600 bytes) and GOLDDETL. Verified against the GoldTL native code: the record loop, the dead unit release, the jump table at 0x004d9ef8 (case 1 0x4d8e10, 2 0x4d8ef8, 3 0x4d9771, 4 0x4d9b1e, 5 0x4d8dbb, 6 0x4d987c, 7 0x4d9d85, 8 0x4d9e7e), the command wait at the head of every case, and the bodies of all eight cases with their tolerances, hit roll, damage roll and the 1.25 bonus for special object 0x2b9.
- Completion is not a local write: the unit id and state 0 are sent with cm_SendUpdateCutsceneEntitySlot and the record changes when that command is applied. The command id is kept in the timer field so the next tick waits for it.
- The record of state 5 holds an entity id and is resolved with gm_LookupEntityRecordById; all other states use the 32 slot battle table.
- cm_SendCutCommand55 codes are named in cutscene_action_ids.h: 1 QUEUE_HIDE_CHARACTER, 2 START_COMBAT_ATTACK, 3 UPDATE_CONQUER_FLAG, 4 START_GROUND_COLLECT_ACTION, 5 START_GROUND_PICKUP_ANIMATION, 6 CANCEL_ENTITY_ACTION_QUEUE, 7 CANCEL_ACTOR_ACTIONS.
- A flag object that is missing from the scene is not handled in state 4: native and C both go on to read it. The machine has no transition for that case.
- Quirk in native and C: the first distance test of state 3 reads the goal vector before d3_GridPointToWorld has filled it (0x004d97b3).
- In state 6 a missing loot object makes the code send the finish command and still run the phase code of that frame.
- If cut_CombatCancelledEntity is set the whole update returns before touching any record.
- The order event is modelled from the idle and halt states. Orders can overwrite any state; the writers are outside this file set.

### [Tavern card game session](machines/game-rules/card-game-session.md)

- The step sequence between ante and showdown is documented in card-game-round.
- gm_ResolveCardGameWinner is SIZE_MISMATCH in every edition. The GoldTL native code (0x004a82b0, 908 bytes) was read in full and agrees with the C body on every branch.
- Winner rule: seats that folded (field +0x2c not negative) are skipped, the higher hand rank of gm_EvaluateCardHand wins, equal ranks are decided by pair rank, kicker or gm_GetHighestCard, and a full tie goes to the later seat.
- Quirk present in both native and C (gm_ResolveCardGameWinner.c line 112): when the provisional winner and guest 2 both hold rank 0, the cards of guest 1 are compared instead of those of guest 2, so guest 2 cannot win a pure high card showdown on his own cards.
- gm_SettleCardGameRound credits only field +0xa0. Later bets are added to it by gm_CollectCardGameBets, which is outside this file set, so pot here is the ante part only.
- The deck has 6 ranks times 4 suits (gm_InitCardGame fills gm_CardGameSlots).

### [Tavern dice game state](machines/game-rules/dice-game-state.md)

- Which side is the player is not visible in this function; left and right follow the field order (+0x10 block, then +0x34 block).
- The status fields are the player stages written by gm_ExecuteDiceStage (see dice-game-player-stage). The names stands and gave up follow from how stages 3 and 4 end the game; no string confirms them.
- Other writers of game + 8, such as gm_AdvanceDiceStage and gm_ExecuteDiceStage, are covered by dice-game-player-stage or lie outside this file set.

### [Tavern games](machines/game-rules/map-game-rules-games.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Timed special object expiry](machines/game-rules/timed-object-expiry.md)

- The sweep cursor g_6f2f78 advances by 33 slots per call modulo 768, so each character is visited about every 23 calls.
- The whole function is skipped while the word at g_6f25b8 is 0x300 or more.
- Which objects are timed is decided by the special object table (gm_LookupSpecialObject); the list was not read here.
- Object 0x178 clears flag 0x20 of building byte +0x5a on expiry. The name of that object and flag is not established here.

### [Title rank advance](machines/game-rules/title-rank-advance.md)

- After a promotion of a dynasty member (kinds 5, 6, 7) every other human player also gets an action 0x69 naming the promoted person (lines 140 to 192). For kind 5 its time is delayed by a random amount.
- How a person of title 1 moves to title 2 after the invitation is outside this function and was not read.
- The threshold values in gm_TitleWealthThresholds were not read.
- The comment above the function in the C file (theft counter) does not match the code.
- The caller gm_UpdateAllTitles lives in gm_UpdateAllBuildingLevels.c.

### [Verhoer (interrogation) action](machines/game-rules/verhoer-action.md)

- The caller is the wrapper gm_DispatchVerhoerAction (privilege table index 50), which is documented with privilege-dispatch.
- The player branch looks the office up from the picked person without testing that the person holds an office.
- The source names the cost call gm_ModifyHealth, but the command changes the action points at +0x194, the field the AI branch tests against 8 first.
- gm_HandleVerhoerPrivilege tests flag 0x40000 at +0x1c8, while this function sets 0x40000 at +0x1cc. Both offsets are as written in the source.
- What the interrogation does to the target is decided by the office command handler, which was not read here.

### [Workshop chimney smoke](machines/game-rules/building-smoke-effect.md)

- Buildings of category 7 and buildings without a scene object (+0x61 is null) are skipped.
- The same field +0x95 gates the workshop ambience track in interior-ambient-track.
- The opening hours are only checked when starting. Smoke that is running at closing time stops when the worker leaves work state 4.

### [Wunder (miracle) action](machines/game-rules/wunder-action.md)

- The file holds two bodies. GOLD confirms on d2_DialogButtonAction 0, GoldTL and GOLDDETL on 2. Line references point at the non GOLD body.
- The source names the cost call cm_RequestModifyHealth, but the command changes the action points at +0x194, the same field the AI branch tests against 4.
- What the six miracle effects are is decided in gm_ApplyMiracleEffect, which was not read here.

### [Yearly town price update](machines/game-rules/town-season-price-update.md)

- gm_UpdateTownSeasonPrices is SIZE_MISMATCH in GoldTL and GOLDDETL. The GoldTL native code (0x005020e0, 866 bytes) was read in full and agrees with the C body.
- Reading row field +0 as the town size comes from gm_CalcTownSlotTargetStock, which uses it where town 0 uses gm_CityPopulation. What the second curve (row field +8) stands for was not established.
- The price is computed before the basis stock is replaced by the supply, so a new basis affects the price one round later.
- How the offer of a foreign town changes is in market-foreign-slot. For the active town gm_UpdateMarketStockSlots marks a good when a building of the town holds it or a good made from it, then adds or removes it at the market stands.
- The Gold edition has the same function under the name gm_UpdateCityMarketAndPrices.

### [Client network sync flags (nt_NetSyncFlags)](machines/loadsave/ls-net-sync-flags.md)

- Bit 8 is read as a gate in gm_RunRoundUpdate.c:196, main_RunGameLoop.c:571, cut_UpdateCutscenes.c:59 and hst_ShowDueHistoryScroll.c:16, always together with the single player test nt_ClientSocket == -1. The code suggests that the client with bit 8 does work that must happen once per session. The exact duties were not traced.
- That the server's type 4 command is dispatched to cm_OrCommandFlags was not checked in the client dispatch table. It follows from the payload values 9, 2 and 4 the server sends (server.c:418, server.c:646) and the bit tests in ls_StartNetworkGame.
- The round end message is sent by the server at hour 23 (server.c:761). See server-game-loop-tick.

### [ls_LoadNetworkGame: client continues a saved network game](machines/loadsave/ls-load-network-game.md)

- The .SRV and .SAV files are written as a pair by ls_SaveNetworkGame with flags 6 and 5 (ls-save-network-game). Flag 4 in the uploaded header is what makes the server skip the relay (server.c:490).
- GOLD 0x00511300 and GOLDDETL 0x004ff4c0 build the same body, status RELOC.

### [ls_LoadNetworkSaveHeader: host picks a saved network game](machines/loadsave/ls-load-network-save-header.md)

- The result of ls_LoadSavegameHeader is not checked.
- lb_NetSessionFlags, lb_NetSessionDifficulty, lb_NetSessionMapOrSpeed and lb_NetSessionStartYear are named as in the source. What each setting controls in the lobby was not traced.
- GOLD 0x00532ae0 and GOLDDETL 0x00520e00 build the same body, status RELOC.

### [ls_LoadSavegame read sequence](machines/loadsave/ls-load-savegame.md)

- The source of ls_LoadSavegame uses address named globals. g_623658 is read as the save format version in every gate, g_76f920 is the header buffer and g_76f924 its flag byte. ls_WaitAndLoadNetSave uses ls_SaveVersion in the same gates.
- The loaders are opaque steps here. ls_LoadCharacter and ls_LoadActionsAndEvents (SIZE_MISMATCH), ls_LoadCommandQueue (NEAR_MATCHING) and ls_LoadRenderSlots (SIZE_MISMATCH, reached through ls_LoadTabAndWeatherState) were not used as evidence beyond their call sites.
- On the short save path the file is closed twice when gm_RebuildLoadedReferences fails (ls_LoadSavegame.c:156, ls_LoadSavegame.c:160).
- ls_LoadNetworkGame calls this function with a second argument 5 through a cast (ls_LoadNetworkGame.c:56). The function takes one parameter.
- GOLD 0x0051c980 and GOLDDETL 0x0050abf0 build the same body, status RELOC.

### [ls_LoadSavegameHeader](machines/loadsave/ls-load-savegame-header.md)

- Field meanings named here come from users of the header: ls_LoadNetworkSaveHeader reads +0x31 as player count, +0x40 and +0x50 as first and last name, +0x60, +0x63, +0x64 and +0x6c as session settings. The flag byte at +4 is tested with 2 and 4 by srv_RecvGame, ls_WaitAndLoadNetSave and ServerMainThread. Other fields are not named.
- Every early return 0 before loadsave.c:1464 leaves the 0xe100 byte scratch buffer allocated.
- The server build allocates with the tag "ls:tmp" and has no pixel conversion (loadsave.c:1360). SERVERDE 0x100111a0, GOLD 0x0051cf10 and GOLDDETL 0x0050b180 build the same function.

### [ls_SaveGame write sequence](machines/loadsave/ls-save-game.md)

- The counters written after the header are, in order: gm_NextEntityId, he_NextEventSerial, gm_GameTime (14 bytes), gm_ActiveTownIndex, the id of gm_CityEntity, gm_DynastySequenceCounter, gm_CurrentHumanFamilyCount, gm_ActiveCharacterCount, g_773d7c, ai_NextTurnEntityIndex (24 bytes), cut_NextCutsceneId, cm_LastCrimeId (ls_SaveGame.c:47). Their vfs_fwrite results are not checked.
- Only the call order in ls_SaveGame is modelled. The writers are opaque steps. ls_SaveEntities, ls_WriteSaveHeader, ls_SaveFiguresAndAnimQueue and ls_SaveRenderSlots have status SIZE_MISMATCH in GOLDTL and their bodies were not used as evidence.
- The block meanings are taken from the writer names and from the log texts of srv_RecvGame for the matching loaders.
- GOLD 0x005190e0 and GOLDDETL 0x00507350 build the same body, status RELOC.

### [ls_SaveNetworkGame: saving a network game](machines/loadsave/ls-save-network-game.md)

- The handler of system message 0x10 fills ls_NetSavePeerChecksums (command.c, case 16). What the other clients do with the checksum and whether they write their own files in that handler was not traced. It belongs to the command slice.
- The results of both ls_SaveGame calls and of the header probe are not checked.
- The answer wait loop has no timeout and does not pump window messages (ls_SaveNetworkGame.c:86).
- GOLD 0x005d7680 and GOLDDETL 0x005c55c0 build the same body, status RELOC.

### [ls_SendGame: host uploads the savegame](machines/loadsave/ls-send-game.md)

- The last pass that queues chunk 16, 32 and so on also sleeps. The model leaves that sleep out on the final chunk for brevity (ls_SendGame.c:60).
- The bytes between the file size and the rounded size are whatever m_alloc returned. They are sent as part of the last chunk.
- The server stores the chunks in server-save-upload (server slice). GOLD 0x00520a60 and GOLDDETL 0x0050ecc0 build the same body, status RELOC.

### [ls_StartNetworkGame: client start of a new network game](machines/loadsave/ls-start-network-game.md)

- Evidence: the C body is byte verified for GOLD (0x00510e80, RELOC). For GOLDTL (0x005145a0, SIZE_MISMATCH) the order of all calls and the sequence of conditional branches were compared in the disassembly and agree with the C body. Operand level details of GOLDTL (argument values of the calls) were not compared. GOLDDETL 0x004ff040 (SIZE_MISMATCH) was not disassembled.
- The server side of these waits: command 4 with payload 9 or 2 (server.c:418) sets the role bits, command 4 with payload 4 (server.c:646) sets the go bit. See server-main-thread-phases.
- System message meanings read in the client handler: 6 stores one byte in a global (command.c:5728), 9 stores the mission index byte and a dword (command.c:5741). That the byte of message 6 is the player count follows from the sender (ls_StartNetworkGame.c:124).
- Status text ids 7348 to 7352 index txt_TextEntries. Their wording was not read.

### [Preset character slot state on load](machines/loadsave/ls-avatar-slot-restore.md)

- The meaning of the individual state values is not established here. The loader only copies them.
- A saved record whose key matches no slot only produces a formatted text (ls_LoadAvatarStates.c:54). A count other than 32 does the same (ls_LoadAvatarStates.c:30). Both texts are built with sprintf and not passed on.
- A read failure in the middle returns 0 and leaves the remaining slots at 0xff (ls_LoadAvatarStates.c:36).

### [Saving and loading overview](machines/loadsave/loadsave-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [srv_RecvGame: server loads the uploaded savegame](machines/loadsave/ls-server-recv-game.md)

- The failure paths free g_recv_game_buffer (0x101de560), not srv_DownloadState.buffer. ServerMainThread frees the download buffer later (server.c:579).
- ls_ID2Ptr logs "ls_ID2Ptr(): Houston, wir haben ein Problem..." for an object whose owner id cannot be resolved and continues (loadsave.c:2731).
- SERVERDE 0x10012f20 has no log calls (loadsave.c:2809). Its status is RELOC.
- The client counterpart for a joining player is ls_WaitAndLoadNetSave (src/Develop/Units/vfs/ls_WaitAndLoadNetSave.c), which reads the same blocks from cm_LoadBuf and belongs to the runtime slice.

### [Client function at the lb_ExPlayerRecordBroadcast address](machines/lobby/lb-client-hatred-reply-check.md)

- Addresses: GOLD 0x004f6f10, GOLDTL 0x004f9300, GOLDDETL 0x004e50e0, all RELOC. The name comes from the server function compiled from the same source position (lobbycommands.c:377-422, the #else branch) and is misleading.
- When the first character's byte +2 is 6, modes 1 and 3 and mode 2 also format the text at +0x14 of the second argument with text id 0x1dce (lobbycommands.c:387-389 and 413-415). The text was not looked up.
- Unverified: the caller, the meaning of the modes, of byte +0x166 == 0x18, of flags 0x100 and 0x200 and of the return codes. The machine records the branch structure only.
- The machine sits in the lobby slice because its source file is a lobby candidate. It likely belongs to the actions slice.

### [Client lobby update dispatch (command 0x5f)](machines/lobby/lb-client-lobby-update-dispatch.md)

- lb_DispatchLobbyCommand only forwards its two arguments (lb_DispatchLobbyCommand.c:8).
- Types 4 and 5 run identical code (d3_ApplyLobbySceneUpdate.c:70-83).
- A refusal from the server arrives as packet type 2, not 0x5f, and is handled by the command table's reject slot, so this function never sees it.
- The function is listed for GOLD, GOLDTL and GOLDDETL with status RELOC. The file carries address comments for GOLDTL and GOLDDETL only.

### [Connection slot: from connect to game start](machines/lobby/lb-connection-lobby-state.md)

- Other flag bits in the same word are transport state and are not modelled: 0x80 packet ready, 0x20 and 0x40 set by system messages 1 and 0xe during the game.
- The start condition reads the slot count, not the joined count: connected_players counts every slot whose flag word is nonzero (server.c:310-316), and each of them must have 0x800 (server.c:321-333). A connection that has not joined therefore blocks the start.
- While waiting, the server broadcasts its announce packet every 3000 ms with the current player count (server.c:341-345).
- The start transition sets (flags & ~0x200) | 0x4004 on every slot with bit 1, including one that never set ready, although the condition before it excludes that case.
- What notifies the other players when a connection drops without a leave request was not traced. cm_ClosePlayerConnection itself was only read for its effect on the slot.
- The code after the lobby loop (map transfer and game loop) belongs to the server slice.

### [Join request handling](machines/lobby/lb-player-has-joined.md)

- The record is 0x57 bytes at connection offset 0x26420c. The ready field inside it is at +0x264210 and the slot index at +0x264218.
- The ready field of the incoming record is cleared before it is stored (lobbycommands.c:160), so a new player always starts as not ready.
- The free slot search is written out as eight separate loops over all connections (lobbycommands.c:157-235). The case that no slot is free cannot occur while joined_count < 8.
- The 'reassigned' step is modelled with the return event only to give the simulator a visible stop. In the code it falls through.

### [Leave request handling](machines/lobby/lb-leave-lobby.md)

- The function name lb_BroadcastStateChange is inherited. The declared signature has three parameters but the dispatcher calls it with two (lobbycommands.c:265 and lobbycommands.c:539).
- On the client, d3_ApplyLobbySceneUpdate case 3 removes the entry and sets g_9baa08 when the host left (d3_ApplyLobbySceneUpdate.c:60-68). What the client does with g_9baa08 was not traced.
- Setting flag 0x2000 also makes any later lobby request from this slot fail the state test.

### [Lobby chat routing](machines/lobby/lb-route-command.md)

- The function is named cm_RouteCommand but lives in lobbycommands.c and only serves lobby request 6. It is not the game command dispatcher; that is documented in the commands slice (cm-command-dispatch).
- That the payload is chat text follows from the client side: d3_ApplyLobbySceneUpdate case 6 passes it to lb_AppendChatLog (d3_ApplyLobbySceneUpdate.c:84-86). The server does not look at the text.
- A player who whispers to itself receives the line once (lobbycommands.c:491-493).

### [Lobby entry query](machines/lobby/lb-entity-sync.md)

- The name lb_HandleEntitySync is inherited. The function deals with lobby player records, not game entities.

### [Multiplayer lobby overview](machines/lobby/lobby-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Player record change handling](machines/lobby/lb-player-record-broadcast.md)

- The ready value of the stored record is copied back from the old record before the memcpy (lobbycommands.c:355-356), so a record change cannot set or clear ready.
- The 'keep-slot' step is modelled with the return event only to give the simulator a visible stop. In the code it falls through.
- The file also holds a client function with the same name, see lb-client-hatred-reply-check.

### [Ready and game start protocol](machines/lobby/lb-ready-protocol.md)

- The client code that calls lb_RequestToggleReady (the lobby screen) belongs to the ui slice and was not read.
- The simulator toggles shown_ready on each accepted round trip. The real value is the one carried in the packet.
- The reject handler cited for the refusal is the client build of cm_RejectCommand in command.c.

### [Ready request handling](machines/lobby/lb-player-ready-status.md)

- The broadcast loop covers every slot with flags 0x1 and 0x200, the sender included (lobbycommands.c:86-98).
- The source comment above the function describes it as sending the lobby configuration. The body does not do that.

### [Server lobby request dispatch (command 0x5f)](machines/lobby/lb-server-lobby-command-dispatch.md)

- The caller only dispatches when the connection has flag 0x200 and the packet type is 0x5f (server.c:1352-1355). A return of -1 means a send failed and ends srv_LoadBuf with -1.
- Every request is logged as 'lb_ExLobbyServerCommand: <n>' (lobbycommands.c:527-530, not in SERVERDE).
- Clients receive the answers as command 0x5f and apply them in d3_ApplyLobbySceneUpdate, see lb-client-lobby-update-dispatch.
- During the game the server's command table maps 0x5f to a no-op, so lobby requests have no effect after the start.

### [Client command receive (nt_Recv)](machines/network/net-client-recv.md)

- Read from the disassembly of Europa1400Gold_TL.exe at 0x004210a0 (488 bytes). The C body in nt_Recv.c is NEAR_MATCHING and shows the same control flow.
- The three sequence messages are built with sprintf into a stack buffer and not passed to a logger in the client (0x004211f5, 0x0042121e, 0x0042123c).
- Unlike the server, the client has no idle deadline. recv returning 0 closes the connection at once.
- nt_ReceivedBytes grows by every recv result (0x00421112, 0x004211ac).
- GOLDDETL nt_Recv (0x0041df70, NEAR_MATCHING) and GOLD nt_ReceivePacketFragments (0x00424c80, SIZE_MISMATCH) were not disassembled. Their C bodies show the same flow, with nt_ReportWinsockError as the logger in GOLD.

### [Client command send (nt_FlushSend)](machines/network/net-client-send.md)

- cm_FlushCommandQueue (cm_client_request_packets.c:37) first finishes a partly sent command, then hands over queued commands one by one until the queue is empty or a send stays incomplete.
- nt_SentBytes grows by every send result (nt_FlushSend.c:37).
- The server build's nt_Send (net.c:548) has the same flow and is discarded at link time.

### [Client packet statistics counters](machines/network/net-packet-stats.md)

- The guard compares the length with the type byte (packetLength > *packetData). Commands that fail it are not counted. Why the length is compared with the type is unknown.
- The model shows one row. The real table has 106 rows, one per command type.
- nt_ReceivedPacketCount and nt_SentPacketCount are cleared and printed but no reviewed function increments them, so nt_FormatPacketStats divides by them as they are (nt_FormatPacketStats.c:31).
- nt_FormatPacketStats builds its lines with sprintf into a local buffer and does not pass them on in the client.

### [Client TCP connection to the server](machines/network/net-client-connection.md)

- nt_ConnectTcp overwrites nt_ClientSocket with -1 at its start without closing an open socket (nt_ConnectTcp.c:77).
- Readers of nt_ConnectionClosed outside this unit: cm_IsQueuedCommandComplete.c:86, cm_EnqueueClientPacket.c:32, cm_FlushPendingDataPackets.c:34, hst_ShowDueHistoryScroll.c:20.
- GOLD builds the connect function as nt_ConnectToHost (nt_ConnectToHost.c, 0x00424990, RELOC) and the receive function as nt_ReceivePacketFragments. GOLDDETL nt_ConnectTcp at 0x0041dc80 is NEAR_MATCHING and was not disassembled.
- net.c holds the server build's copies (nt_Connect, nt_Disconnect, nt_Recv, nt_Send). The linker discards them from server.dll because nothing calls them (net.c:1).

### [Client UDP broadcast socket](machines/network/net-broadcast-socket.md)

- The server does not keep a socket. SendBroadcastPacket (broadcast.c:13) creates a UDP socket, sends 0x6a bytes to 255.255.255.255 and closes it on every call. broadcast.c also defines CloseBroadcastSocket for the same global, which is the server build's copy of nt_CloseBroadcastSocket.
- nt_InitBroadcastSocket does not check setsockopt or bind.
- The meaning of the records sent by he_BroadcastLeaderboard was not analysed here. It belongs to another slice.

### [LAN server discovery](machines/network/net-server-discovery.md)

- The length test casts the recvfrom result to unsigned (nt_ListenForServerAnnouncements.c:105). A result of -1 (no datagram on the non blocking socket) is therefore not below 6 and the buffer is examined again with its previous contents. Before the first datagram these are uninitialized stack bytes. After one, the duplicate address test stops a second entry.
- On the failure paths after socket() the socket is not closed, only WSACleanup runs (nt_ListenForServerAnnouncements.c:94).
- Server side: ServerMainThread writes the connected player count into byte 0x27 of the record and calls SendBroadcastPacket(0x3039, record) when more than 3000 ms passed (server.c:341). See server-lobby-announce-timer. The record is the one the host game passed to Init. Its type word 1 or 4 also selects where the server reads the player limit (server.c:288).
- The meaning of the two stored size values 0x3f and 0x7f is not established. ls_LoadNetworkSaveHeader stores 0x7f in the same field of the published session slot (ls_LoadNetworkSaveHeader.c:85).
- GOLD (0x00401ea0) and GOLDDETL (0x00401ce0) build the same body, status RELOC.

### [Network overview](machines/network/network-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [nt_ConnectTcp connect sequence](machines/network/net-connect-tcp.md)

- The write set is rebuilt before every select call and the same 500000 microsecond timeout structure is reused (nt_ConnectTcp.c:130).
- GOLD: nt_ConnectToHost.c has the same steps and calls nt_ReportWinsockError. It was read as source only.
- The server build's nt_Connect (net.c:310) writes the wait as a for loop with the same 16 rounds and logs each failed step through NT_LAYOUT_LOG. That code is discarded at link time.

### [Server download state (DOWNLOAD_STATE)](machines/network/net-download-state.md)

- received is not reset by the free at server.c:584. Only total_size and buffer are written there. The model clears it for readability. The next command 8 sets it to 0.
- The failure paths of srv_RecvGame free g_recv_game_buffer (0x101de560), which is a different global from srv_DownloadState.buffer (0x101deac0 + 0x28) (loadsave.c:2816).
- src/Develop/download_state.h defines the struct. Its users are server.c and loadsave.c. spiel.c includes the header and does not use the fields.
- Per packet detail of the upload is in server-save-upload and of the relay in server-save-relay (server slice).

### [AI resolution of one office group](machines/offices/amt-office-application-resolve.md)

- The C body is SIZE_MISMATCH. All transitions were read from GoldTL 0x004e99e0 to 0x004e9eda. The C body agrees with the native control flow.
- The slot list is the snapshot taken by the caller. A seat vacated in pass 1 still has status 2 in the snapshot and is not filled in pass 2 of the same call.
- Each pass ends early once its counter reaches 0. In pass 2 the counter is only lowered for status 3 slots with a nonzero applicant count (0x004e9c9e to 0x004e9caf), so the early exit only triggers when every vacant seat had applicants.
- Every command is followed by a loop on cm_GetCommandStatus and cm_StepCommandQueue unless amt_SendOfficeCommand returned -1.

### [AI vote among applicants for a vacant seat](machines/offices/amt-office-applicant-vote.md)

- Read from GoldTL 0x004e9c64 to 0x004e9eb3.
- amt_IsNextOfficeStep(voter, role) is true for a role 1 to 0x1b in the voter's own office group when, with level meaning template rank modulo 3: the seat is a top seat (0) and the voter is not, or the seat is a middle seat (2) and the voter holds the top seat, or the seat is a bottom seat (1) and the voter holds a middle seat.
- With no qualified voter all counts are 0, the maximum is 0 and shared, and the pick is random.
- Unused applicant entries are filled with id -1 and pointer 0 before ai_SelectOfficeCandidate is called (0x004e9d2d to 0x004e9d57).

### [AI vote on a dismissal motion](machines/offices/amt-office-dismissal-vote.md)

- Read from GoldTL 0x004e9a31 to 0x004e9c05. The comparison is unsigned (jbe at 0x004e9ade). A tie keeps the holder.
- In the dismissed branch the test for score 1 is not chained with else to the test for score 0 (0x004e9b04 to 0x004e9b28), so a score 0 voter gets two relation requests, -10 and -4.
- The relation requests are cm_RequestCopyEntityData(voter id, holder id, delta, 1). They are skipped for the holder himself, for empty slots and for score 3.
- The meaning of the three vote indices comes from ai_CompareOfficeCandidates in the ai slice. Here only the counts of index 0 and 1 matter.

### [Alternating spawn argument of office candidates](machines/offices/amt-office-candidate-spawn-toggle.md)

- The meaning of the last argument of cm_RequestAllocSpieler is not established in this slice. amt_InitOfficeHolders passes 0, 1 and 2 in the same position. Alternating gender is the likely purpose.
- The value is not saved. It restarts at 2 with each program start.
- When amt_GetRankLimits fails the function returns before touching the value.

### [Applicant counter of an office seat](machines/offices/amt-office-applicant-count.md)

- The election code collects at most min(pcount, 4) applicants by scanning all characters for a matching +0x168 byte.
- The decrement on the twin seat only happens while that seat has status 3 and a nonzero count (aemter.c:1103).

### [Apply office assignment](machines/offices/amt-office-assignment-apply.md)

- The server body (SERVER 0x1000b4d0, aemter.c:755) performs the same updates and never calls he_NotifyOfficeAction.
- The old holder is found through the slot before the new holder is written. If the old holder's id equals the first id of the request, nothing is stripped.
- The emptied old city slot gets status 4, not 3, so it does not accept applications until the next daily synchronisation.
- Ruler flags 0x1000 and 0x2000 are set by amt_InitRulerEntity, not here.

### [Charge text by crime kind](machines/offices/gs-straftat-text-format.md)

- gs_FormatStraftatTextHigh returns 0 on every path, also after writing a text. The low and middle handlers return 1 for a known kind.
- The victim is looked up from the record id at +0x12. If the record is gone the index 0xfffe is passed to the text formatter.
- For kind 0x18 the building name comes from the id at +0x21 through the format '%1G', with the default word 'Gebaeude' (written with a-umlaut in the binary). Languages 0 and 1 pass culprit, victim, building. Language 2 passes culprit, building, victim.
- The names of the crime kinds are not in these files. The text ids 0x140a to 0x148c identify them in the string table.
- The three range handlers are pure mappings from kind to text id and argument order. They are listed as part of this dispatcher in the ledger.

### [Council office 0x22 by wealth](machines/offices/amt-council-office-22-fill.md)

- Unlike the 0x1c and 0x1d fill, this scan does not exclude buildings owned by the city character.
- amt_NotifyOfficeAppointed and amt_NotifyOfficeLost only act for characters of type 5, 6 or 7 and post the text to every character of type 6 (message class 0x5fd) and 7 (0x5fe).

### [Council offices 0x1c and 0x1d by wealth](machines/offices/amt-council-richest-fill.md)

- The current holder is the holder of 0x1c when that slot is held, otherwise the holder of 0x1d (aemter.c:3742).
- The commands are status 1 system commands and are not waited for.
- In the same class branch the candidate's office slot is chosen by the candidate's profession, while the notification texts use the old holder's +0x169 byte.

### [Crime record state (Straftat)](machines/offices/gs-straftat-record-state.md)

- gs_RemoveStraftat lowers a positive count first. A nonzero count without force returns 2. Then a state other than 1 returns 1 unless the removal is forced and the state is not 0.
- The state value of a new record is copied from the add request with the other 0x2d bytes. The senders gm_TryRecordCrime and gm_SubmitCrimeReport were not read for the value they put there. The sweep and the pardon functions treat 1 as active.
- Forced removals: gs_ClearTargetStraftaten (pardons: gm_HandleAbbitte, ai_RunAblassKaufen, d2_RunAblassDialog, d2_OpenBeichteDialog) erases up to a given number of active crimes of one culprit. gs_ClearStraftatenByIds erases the crimes tried in cut_RunProzess. gs_RemoveEntityStraftaten erases every crime found by gm_FindStraftatId for one key. The first two tell up to 8 other players who held evidence that it expired.
- cm_ExRemoveStraftat maps the result: 0 sets the output byte to 1 and returns 0, the codes 1, 2 and 3 are returned unchanged.
- cm_PruneCompletedStraftaten waits for the last command after every 32 removals.
- gs_CollectStraftatenByState(state, out) lists up to 32 record indexes with a given state. cut_RunProzess uses it with the action id to get the crimes of a trial.
- cm_InitCrimeRecords sets all 512 records to free and the id counter to 0.
- The cm_ files are candidates of the commands slice. They are sources here because they write the same state field.

### [Daily office election round](machines/offices/amt-office-election-round.md)

- Groups are processed in the fixed order 6, 5, 4, 3, 2, 1. Once one group needs a session, lower groups are no longer resolved by AI in this call, even if no human is involved in them.
- The applicant scan walks the character table from its type byte (+2), so the tested byte is +0x168 (applied office) and the blocking byte is +0x1b1. The meaning of +0x1b1 is not established in this slice. A nonzero value excludes the character from voting and from the human test.
- amt_GetOfficeGroupHumanFlags (GoldTL 0x004ea130, SIZE_MISMATCH in C, verified in the native code) computes the same two bits for one group and returns bit 2. It is stricter for motions: the setter must be alive with +0x1b1 zero, the holder alive, and the setter must hold a slot of the same group. cut_RunOfficeSessions uses it to skip groups without humans. The server twin is amt_GetGroupVacancyFlags. That server copy carries no address in the source and was not compared with the server binary. No transition here cites it.
- amt_IsCandidateInOffice(group, slot) applies that motion test to a single slot.
- This function exists in GoldTL and GoldDETL. Gold has no body at this address range in aemter.c.

### [Evidence link slot (Beweis)](machines/offices/gs-evidence-link-slot.md)

- gs_CollectEvidenceForTarget and gs_CollectEvidenceIndicesForTarget list the crimes of one culprit for which a given character holds evidence, as crime ids or record indexes. They clear 32 output entries and stop only when the count exceeds 32, so a 33rd entry can be written past a 32 entry buffer.
- gs_AddBeweis formats the text 'gs_AddBeweis(): Executed---- owner = %i, st_id = %i, slot = %i' into a local buffer and does not use it.

### [Guild master privileges (three tiers)](machines/offices/amt-zunft-privileges.md)

- The server has amt_CanUpgradeBuildingTier1, Tier2 and Tier3 with the same tests (aemter.c:4285, 4328, 4410). The client names differ: gm_CheckZunftPreismanipulation, amt_CanUpgradeBuildingTier2, amt_CheckHighOfficeEligibility. The server copies of tier 1 and tier 3 carry no address in the source and were not compared with the server binary. No transition here cites them.
- Which execution function follows which check is taken from the used bit each one sets: gm_ExecZunftPreismanipulation sets 0x4000000, gm_ExecZunftAufruhr sets 0x8000000, amt_HandleOfficeAction sets 0x10000000. The checks themselves do not start the execution. The dialogs and AI methods of the ui and ai slices do.
- The three checks only compare the action points at +0x194. The execution functions take them off with gm_ModifyHealth: 3 for price manipulation, 5 for the unrest and 8 for the office intrigue (aemter.c:4606, 4682, 4763).
- Callers: d2_RunZunftPreismanipMenu, d2_RunZunftPreismanipulationDialog, ai_StartZunftPreismanipulation (tier 1). d2_StartZunftLevel2Action, d2_RunZunftLevel2Menu, ai_StartZunftAufruhr (tier 2). d2_RunZunftMenu, d2_RunHighOfficePrivilegeDialog, ai_StartZunftLevel3 (tier 3).

### [Guild master selection (amt_calc_zuenfte)](machines/offices/amt-zunft-master-selection.md)

- The candidate list holds at most 16 owners. The building scan stops once 16 candidates are collected, so total can undercount in large towns.
- The appointment is a status 1 system command for the council slot of the role. The function does not wait for it.
- The slot of the role is found by scanning slots 36 down to 0.
- The meaning of bit 1 of building byte +0x5a is not established in this slice. Buildings with the bit set are ignored as members and a guild house with the bit set blocks the selection.

### [Guild office intrigue (tier 3)](machines/offices/amt-zunft-office-action.md)

- amt_ExecuteOfficeAction (GOLD 0x004e9ce0) is the Gold body of the same handler. d2_RunOfficeDismissalDialog, d2_RunOfficeFeudDialog and d2_RunOfficeDiscordDialog call the GoldTL or the Gold function through a macro.
- The council office selects the dialog (d2_RunHighOfficePrivilegeDialog.c:50 to 61): 0x1e opens dismissal, 0x1f and 0x21 open discord, 0x20 opens favour. The names dismissal, favour and discord used in this machine describe the code effect.
- Every accepted attempt costs 8 action points and sets bit 0x10000000 at +0x1c8 before the outcome is reported.
- The group name in the texts is text id 0x1663 + group number.
- The dismissal uses a status 4 command, so the seat is closed until the next daily synchronisation and cannot be applied for on the same day.

### [Guild price manipulation](machines/offices/amt-zunft-preismanipulation.md)

- The function returns 0 on every path, also after a successful manipulation. Callers read packet[3] and packet[4].
- The news text is built from a random variant (0x1656 to 0x1658 for a rise, 0x165a to 0x165c for a cut) plus the guild name id 0x1648 + guild and the two product name ids. With a single product the second name id is built from product id 0.
- The function exists in GoldTL (0x004eb3e0) and GoldDETL. functions.tsv lists no Gold address for it.

### [Guild unrest (Aufruhr)](machines/offices/amt-zunft-aufruhr.md)

- The function exists in GoldTL (0x004eb780) and GoldDETL only.
- The bribe is taken from the actor before the worker count is known.

### [Historical rulers of slots 0x26 and 0x27](machines/offices/amt-historical-ruler-lifecycle.md)

- amt_SetType26OfficeHolder and amt_SetOfficeType0x27Handle write the slot holder directly, scanning slots 41 down to 1. They do not change the slot status, which stays at its reset value 0 until a command touches the slot.
- amt_InitRulerEntity also fills the whole 768 by 768 relation matrix with random values from -32 to 31 and zeroes the relation delta matrix every time a ruler is created (amt_InitRulerEntity.c:78).
- It gives the ruler 16000000 units of the town's currency object, fixed stats and five random bytes of 210 to 251.
- The retire step compares gm_CurrentHistoricalRulerId and gm_CurrentHistoricalOfficeId entries. Both steps need both ruler slots to exist and return early otherwise.
- The office command in the retire step passes the first byte of the slot copy as slot id.

### [Office application (Amtsbewerbung)](machines/offices/amt-office-application.md)

- amt_ValidateOfficeApplication is SIZE_MISMATCH in C. The checks and writes were read from GoldTL 0x004e7ff0 and agree with the C body.
- amt_SubmitOfficeApplication (GOLD 0x004e6180) is the Gold twin of amt_ApplyForOffice with the same decisions.
- The server uses amt_ValidateAndAssignOffice (aemter.c:404) with the same tests and writes. amt_ValidateOfficeCandidate (aemter.c:351) is a read only pre-check used by cm_ValidateOfficeCandidateCmd and cm_ChkOfficeCandidateGold: it also requires the alternate seat to have status 3.
- In amt_ApplyForOffice, when a two seat role has no second slot, the loop index ends at 30 and the fallthrough test at lines 82 to 90 reads slot 30. With the fixed table every two seat role (1, 4 and 7) has two slots, so this path needs both seats closed and then tests the second seat again.
- Callers: d2_RunAmtsbewerbungDialog, ai_RunAmtsbewerbung, d2_RunTutorialOfficeStep and amt_PurchaseOfficeApplication.
- A character whose application is pending cannot apply again until +0x168 is cleared.

### [Office bytes and title bits of a character](machines/offices/amt-office-holder-flags.md)

- Bit map of +0x1cc as used in this slice: 0x40, 0x80, 0x100 top city office of groups 4, 5, 6 (roles 0xf, 0x15, 0x1b). 0x200, 0x400, 0x800 titles 0x23, 0x24, 0x25. 0x1000, 0x2000 rulers 0x26, 0x27. 0x4000, 0x8000, 0x10000 nominated for title 0x23, 0x24, 0x25. 0x80000 office support privilege used.
- amt_InitOfficeHolders sets 0x80 for roles 0x18, 0x1a, 0x1b and 0x40 for roles 0x16, 0x17, 0x19 at game start (GoldTL 0x005121cb). This differs from the role to bit mapping in amt_ApplyOfficeAssignment.
- Bits 0x40, 0x80 and 0x100 are never cleared in this slice. A character keeps them after losing the office.
- No code in this slice clears 0x80000. ai_CheckAction031Predicate reads it.
- amt_ProcessPrivilegeIncome decodes the title with priority 0x1000, 0x2000, 0x800, 0x400, 0x200. amt_CalcRoleFavor (Gold only) uses the same order.
- amt_ProcessPrivilegeIncome pays only when its pay argument is nonzero, a guild hall exists and gm_QueryEntities finds an object 0x115 there. Characters of type 3 also get (random(level + 2) + level) * 6400 and gain action points equal to the role level (cm_RequestModifyHealth).

### [Office command round trip](machines/offices/amt-office-command.md)

- Wrappers: amt_VacateOfficeSlot(id) sends status 3 with mode 0xff. amt_AssignOfficeHolder(id, character, mode) sends status 1. amt_AssignEntityOfficeDefault(holder, challenger) looks up the holder's slot and sends status 2 with mode 1, which is the dismissal motion.
- Senders that need the result loop on cm_GetCommandStatus(handle) and call cm_StepCommandQueue until the status is nonzero. This pattern appears in amt_ResolveOfficeApplications, amt_ProcessOfficeElections, amt_SyncAllOfficeSlots, amt_UpdateAllOffices and amt_InitOfficeHolders.
- cm_ValidateGeneric (command/cm_ValidateGeneric.c:8) is the client validation entry that calls amt_ValidateOfficeRequest. The server uses amt_ValidateCommand with the same tests (aemter.c:680).
- In the validation the mode test comes first, so a system command is accepted even for an unknown slot id. The apply step then fails on the slot lookup.

### [Office slot status](machines/offices/amt-office-slot-status.md)

- amt_ApplyOfficeAssignment copies request byte 5 into the status without a range check. The game code in this slice only sends 1, 2, 3 and 4.
- amt_ReleaseEntityOffices with flag 0 keeps the holder: only setter references and the application of the character are dropped. cm_ExBlockCharacter passes the flag.
- amt_ClearEntityOffices exists as a server and Gold body (aemter.c:1403) and a GoldTL body (aemter.c:1448) that walks the same table through fixed addresses. Both write the same values.
- The daily synchronisation also clears the applied office byte (+0x168) of every character and the held office byte (+0x166) of a dead or missing holder record.
- Slots 30 to 41 (council, title and ruler slots) are never touched by the daily synchronisation. Their status only changes through commands.
- amt_SyncAllOfficeSlots is NEAR_MATCHING and amt_ValidateOfficeApplication is SIZE_MISMATCH in C. Their transitions were read from the GoldTL code at 0x004ea350 and 0x004e7ff0.

### [Office support privilege](machines/offices/amt-office-support-privilege.md)

- amt_ApplyOfficeSupportEffect walks the holders of the target's office group: the target gets relation +100 and, if a player, text 0x1e0a with sound tag _NACHRICHTEN_NEU_05. Every other holder gets -20 and, if a player, text 0x1e0b with _NACHRICHTEN_NEU_06. Then bit 0x80000 is set on the actor.
- On the player path the picked character is not tested for holding an office in this function. The effect function then looks up the group of office byte 0, which is group 0 and yields no holders, so only the used bit is set.
- No code that clears bit 0x80000 was found in this slice.
- The form name privillegien\verhoer is shared with the interrogation dialog.

### [Office swap between two holders](machines/offices/amt-office-swap.md)

- amt_SendAndWaitOfficeCommand returns cm_GetCommandStatus(handle) != 2 for the local player, so a command status of 2 means the swap was refused.
- The swap changes only +0x166 of both holders and the two slot holder ids. Status, applicant count and the highest office byte +0x167 are not touched.
- The server body amt_SwapOfficeHolders (aemter.c:1275) does the same without the notification.
- The calling dialog is named d2_RunGegenspionageDialog in the sources. Why a counter espionage dialog swaps offices was not followed in the ui slice.

### [Office table lifecycle (reset, populate, save, load)](machines/offices/amt-office-table-lifecycle.md)

- srv_InitBuildingTypeTable is the recovered name of the office table reset. The name is misleading, the body only touches the office table.
- The server loader (SERVER 0x1000baf0) has the same checks and logs a message per failed field through LogMessageInternal. The client loader fails silently.
- amt_fio_SaveAemter formats the text 'amt_fio_SaveAemter(): count is %i' into a local buffer and never uses it.
- A savegame older than 0x10051 fills 37 slots. Slots 37 to 41 (roles 0x23 to 0x27) then keep their reset values.

### [Offices and court overview](machines/offices/offices-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Outside candidates for unwanted offices](machines/offices/amt-office-npc-candidate.md)

- amt_GetRankLimits is a pure table keyed by office level: levels 1 and 2 give age 16 to 20, money 0x9c400 to 0x138800, attribute 3 to 4, rank 2 to 3. Levels 3 and 4: 20 to 24, 0x138800 to 0x1d4c00, 4 to 5, 3 to 4. Level 5: 24 to 28, 0x1d4c00 to 0x271000, 5 to 6, 3 to 4. Level 6: 24 to 28, 0x222e00 to 0x30d400, 6 to 7, 3 to 5. Levels 7 to 9: 28 to 32, 0x30d400 to 0x493e00, 7 to 8, 5 to 6. Other levels return 0.
- The money transfer is cm_RequestTransferCurrencyNoKill(candidate, -1, town, amount). The direction (grant or fee) is not established here. The summary calls it a fee after the function name.
- he_RunDailyCouncilEvent (actions slice) owns the timing: it runs daily at hour 17, spawns the first candidate always and a second with gm_RandomMod(3) nonzero, then waits for both spawn commands.
- In Gold the application call goes to amt_SubmitOfficeApplication.
- The server twin of the search is amt_FindVacantRoleBelow (aemter.c:2681). It carries no address in the source and was not compared with the server binary. No transition here cites it.

### [Round update of the council offices](machines/offices/amt-council-office-reconcile.md)

- amt_ReconcileOfficeHolders (GOLD 0x004e9260) is the Gold body of the same routine with the same switch and call order.
- The switch on the role (aemter.c:4122) is a pure range table. Roles outside 0x1c to 0x22 are skipped by its default case.
- amt_CheckZunftTaxLaw (aemter.c:4200, called from gm_CalcEntityTaxSlots) triggers the guild master step under the opposite condition: when an action of type 0x80 is running it calls amt_calc_zuenfte for the four guild roles and returns 0. Otherwise it maps its argument to a guild house category (1 to 0x18, 2 to 0x19, 3 to 0x1a, 4 to 0x17, 5 returns 0) and returns 1 when such a building exists and bit 1 of its byte +0x5a is clear. In Gold the cases 4 and 5 are exchanged.
- amt_NotifyOfficeLost is called even when the holder record is missing. It returns at once for a null pointer.

### [Start of a court trial (Prozess)](machines/offices/gs-court-trial-start.md)

- Callers: d2_RunBeweiseSichtenDialog and d2_RunBeweiseDetailsTrialDialog with mode 0, d2_RunBeweiseSichtenAltDialog and d2_RunBeweiseDetailsAltTrialDialog with mode 1.
- The names of city offices 13 and 0x11 are not in this file. Office 13 is used as judge here. The role of office 0x11 in the trial (for example prosecutor or bailiff) is unknown.
- The second participant search runs with the exclusion list updated by the first result only when the holder of office 0x11 was absent: the first result goes to list entry 2 if that is empty, otherwise to entry 3.
- The trial itself is cut_RunProzess in the cutscenes slice and he-start-court-trial in the actions slice.

### [Starting office holders of a new game](machines/offices/amt-office-holders-init.md)

- The C body is SIZE_MISMATCH against GoldTL 0x00511c60 (2577 bytes). The phase order, loop bounds, call sequence, the role tests at 0x005121cb to 0x00512283, the age test at 0x005122cb and the money table at 0x00511f80 to 0x00511fdd were read from the native code and agree with the C body.
- Unverified remainder: the floating point expressions for starting money, the byte written to attribute 0x84 and the dword written to 0x1ac for type 3 holders (0x00512028 to 0x00512180) were not decoded instruction by instruction. The argument order of the cm_RequestAllocSpieler calls was checked only for the type argument.
- The reuse scan stops at 12 characters, so at least 18 holders are always spawned.
- The title appointments for roles 0x19, 0x1a, 0x1b are not waited for.
- The flag bits set here (0x80 for 0x18, 0x1a, 0x1b and 0x40 for 0x16, 0x17, 0x19) do not follow the mapping used by amt_ApplyOfficeAssignment (0xf, 0x15, 0x1b). The title nomination later requires 0x40, 0x80 or 0x100.

### [Title offices 0x23 to 0x25: nominate, vacate, assign](machines/offices/amt-title-office-cycle.md)

- Tables read from the GoldTL data at 0x00664e0c: title by year modulo 4 is 0x23, 0x24, 0x25 for 1, 2, 3. Required bits are 0x40, 0x80, 0x100 (top city office of groups 4, 5, 6). The excluded mask is 0x3e00 for all three. Nomination bits are 0x4000, 0x8000, 0x10000.
- The index is not written directly. amt_SendSpecialOfficeSlot sends system message 0x14 and the command handler (command.c:5830) calls amt_SetSpecialOfficeIndex on every machine.
- he_RunSpecialOffices (actions slice) drives the cycle: its steps 0 and 1 handle the historical rulers, steps 2, 3, 4 call the three functions modelled here, with timed waits between them.
- amt_VacateSpecialOffice derives the title from the year again and does not read the selected index.
- amt_ScoreOfficeCandidate adds relation to the ruler times 0.01 (doubled in the assign step), 0.2 times (byte +0xd + 1), and for the held and the highest city office the average relation to the other holders of that group weighted by the office level divided by the level of role 0x1b.
- The initial value of amt_SelectedSpecialOfficeIdx before the first system message was not verified. The data is in BSS, which would give 0.
- In the nominate step a missing ruler returns after the index was sent, so the index stays selected with no nominees until the assign step resets it.

### [Used marks of the guild privileges](machines/offices/amt-zunft-privilege-used-flags.md)

- The code that clears these bits was not found. A search of the sources for a change bits command or mask with these values on +0x1c8 found only the three setters. The reset period is unknown.
- Other bits of +0x1c8 belong to other features (0x40000 marriage, 0x400 duel, 0x4000 citizenship) and are not part of this machine.

### [Plant model load (init_SetPflanzenMap)](machines/plants/plant-model-select.md)

- The C body has status SIZE_MISMATCH, so the transitions were read from GOLDTL 0x004bcf20. The native control flow agrees with the C body.
- GOLDDETL 0x004aada0 is the German twin. It reads the floor pointer from 0x661620.
- The function does not check the PlantInfo pointer before reading +0x43.

### [Plant slot command executor](machines/plants/plant-slot-command.md)

- GOLD 0x004c9520 and GOLDDETL 0x004b78a0 share this body.
- The d3 scene context of the building is selected around each object change and the previous context (g_633444) restored afterwards.

### [Plant slot lifecycle (Pflanzen map)](machines/plants/plant-slot-lifecycle.md)

- The owner field is modelled as a variable, not as states, because it is independent of the growth stage.
- has_object assumes d3_LoadObjectFile succeeds. On failure init_SetPflanzenMap leaves +0x14 at 0 (see plant-model-select).
- d2_HandleErnten (harvest click, GOLDDETL 0x005a7c10) only offers the harvest order when stage > 1 or gm_AllEntitiesControllable is set. It reads the slot and does not write it.
- GOLD has the same plt_SetPlantMapSlot body at 0x004bc7c0. The SERVER and SERVERDE builds have no 3D object: plt_SetPlantMap in plant.c performs the same slot search and the same stage writes (1 or 0xff) with the separate counter plt_NextDynamicMapEntryId and skips the stage write when its last argument is nonzero.
- The meaning of the _FALL model (mode != 0) is not named in the code. The command stores a worker id as owner at the same time.

### [Plants overview](machines/plants/plants-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [plt_SetPlantMapSlot slot search and write](machines/plants/plant-slot-set.md)

- GOLD.plt_SetPlantMapSlot.c is the same body at GOLD 0x004bc7c0.

### [2D line batch](machines/runtime/runtime-dd-line-batch.md)

- The initial value -1 of dd_LineVertexCount is assumed from the checks in all three functions. Its initializer was not located.
- A batch opened by the misuse case (count 1) keeps an odd counter. It passes the limit test at 63 and ends at 65, one vertex past the 64 the limit is meant for.
- ReportClientMessage produces no output with the client's handler flags 0x10, see runtime-err-report-dispatch.
- Render state 7 set to 0 is the depth buffer enable state in Direct3D 8. Vertex format 0x44 is position with rhw plus diffuse colour.
- GOLDDETL: dd_BeginLines 0x00419250, dd_Line 0x00419290, dd_EndLines 0x004193a0.

### [Crash dump frame line filter](machines/runtime/runtime-err-crash-frame-filter.md)

- st[5] is 0 when the exception filter builds the record (Error.c frameInfo[5] = 0) and this function only decrements it, so the "--> " branch is not reachable from the code read here.
- st[3] is written by AnalyzeInstruction: the call target for a direct E8 call, 0 for indirect calls. An indirect call therefore never confirms a link.

### [Debug hotkey dispatch](machines/runtime/runtime-d2-debug-hotkey-dispatch.md)

- d2_DispatchDebugHotkey is SIZE_MISMATCH. The jump table (targets at 0x0053656c, index bytes at 0x005365a8) and every guard were read from the native code. The C source agrees with them.
- The key letters assume a QWERTY layout. On a German keyboard the same scancodes carry the same letters for all keys used here.
- The marker byte +0x166 toggled by A is the byte that the D key tests when it picks its second participant.
- The UI slice documents the same function as runtime-d2-debug-hotkey-dispatch. This machine was written independently from the native code.
- gm_DispatchDebugMode (0x005365d0) belongs to another slice. It was only read far enough to see the call condition gm_CachedDebugMode == 2.
- The time offset in the two cutscene requests is gm_AddTime(time, 0, 0x1e, 0). The unit of the third argument was not established.
- The C body has status SIZE_MISMATCH. The key to handler mapping was read from the byte table at 0x005365a8 and the jump table at 0x0053656c, and every handler was compared with the C text. They agree.
- The function does not clear io_LastKeyScancode, so a handler runs on every call for as long as the scancode stays in the global.
- Scancode letters are the DirectInput set 1 keys on a US layout. The key names are added here, the code only has the numbers.
- The purpose of record fields +0x02, +0x08, +0x09, +0x24, +0x50, +0x5c and +0x166 is not named in the source. The meaning of action kinds 0x47 and 0x72 comes from the actions slice.
- The caller is gm_DispatchDebugMode (src/Develop/DieGildeAddOn/game/gm_DispatchDebugMode.c:34): numpad scancodes 0x4f, 0x50 and 0x52 set gm_CachedDebugMode to 1, 2 and 0, and mode 2 routes keys here. That file belongs to another slice and is not a source of this machine.
- The function has a GOLDTL address only.
- key-w at 0x00536212: Spawn a test character in the current building (interior building first, else visited building) with cm_SendAllocCharacter(0, building id, sv_SelectedBuilding +2, 0, 4, 0, ""). The command queue is stepped until the command has a status. If the new person has a model object, bit 0x10 of its byte +0x8d is set, "ub_BIERKRUG" is attached to slot 2, and the animations "sitzend/hinsetzen" and "sitzend/sitz_schreiben" (argument 4) are queued.
- key-s at 0x00536532: cm_RequestSysMessage(0x11, buffer) with a zeroed 0x7c byte buffer whose first dword is -1.
- key-d at 0x00535eeb: Stage a type 4 cutscene packet (byte +0x08 = 4, byte +0x26 = 0x22, +0x14 = -1, byte +0x30 = 2). Sender and first actor are the local player's entity id. The second actor is the first table record that is in use, has a nonzero byte +0x166 and is not the local player. The time stamp is the game time plus 0x1e in the second gm_AddTime field.
- key-h at 0x005361ba: Link the local player to a partner: search records after the local slot, up to index 0xfe, for one with byte +0x09 == 1, byte +0x02 != 0x0a and +0x5c == -1. That record gets byte +0x02 = 8, +0x5c = local entity id and the local word +0x50. The local record gets +0x5c = partner entity id and byte +0x08 = 0.
- key-k at 0x005362ed: Send message type 0x72 (byte +0x04) with +0x0c = -1, byte +0x36 = 2, sender = local entity id, the game time at +0x28, and the selected person's id (+0x04) at +0x5c.
- key-c at 0x005363bd: Stage a type 6 cutscene packet (byte +0x08 = 6, byte +0x26 = 0x20, +0x14 = -1, byte +0x30 = 2). +0x0c and +0x34 are the local player's entity id. +0x38 is the entity id of the first record from index 1 whose byte +0x09 differs from the local player's. Time stamp as for key D.
- key-b at 0x00536093: Send message type 0x47 (byte +0x04) with +0x0c = -1, byte +0x36 = 2, sender = local entity id, the game time at +0x28, +0x5c = local entity id, +0x58 = entity id of the record indexed by the selected building's word +0x27, word +0x60 = 0x1d6d and word +0x62 = 0x1d76.

### [Debug sit toggle (A key)](machines/runtime/runtime-debug-sit-toggle.md)

- Native: the toggle is at 0x00536498 to 0x005364a9 (0 becomes 0x0f, anything else becomes 0), the selected person test at 0x005364b7 and the seated bit test at 0x005364d7.
- The marker and the sit or stand choice are independent: the animation depends only on the character's seated bit.

### [Directory node lifecycle](machines/runtime/runtime-vfs-dir-node-lifecycle.md)

- vfs_AddFile is NEAR_MATCHING. Its branches were checked in the native code: lookup call 0x0042e76d, sorted insert 0x0042e862, first entry of an empty table 0x0042e9a4, pending list walk 0x0042ea5c, pool allocations 0x0042eaa0 and 0x0042eca0.
- The sort uses vfs_CompareFilesNoCase when the flag given to vfs_init is nonzero and vfs_CompareFiles otherwise (vfs.c:659).
- The collision text is only logged in SERVER builds. The client formats it and drops it.

### [Engine runtime bring-up and teardown](machines/runtime/runtime-engine-lifecycle.md)

- main_InitRuntime ignores the return values of tr_AllocTraceBuffer, vfs_init and tb_StartTimer.
- main_CreateGameWindowAndDevice runs a partial teardown of its own when the Direct3D device cannot be created: m_ShutdownAllocator and ShutdownClientLogAndErrorHandler only (main_CreateGameWindowAndDevice.c:154). See runtime-display-setup.
- The files main_InitRuntime.c and main_ShutdownClientSubsystems.c sit under Units/m_alloc and Units/vfs because of their address, they are client start code.

### [Error context stack](machines/runtime/runtime-err-context-stack.md)

- The stack exists only in the client builds (error.h:26).
- tr_AllocTraceBuffer.c is filed under Units/m_alloc by address. It belongs to the error context code.

### [Error report dispatch](machines/runtime/runtime-err-report-dispatch.md)

- The not-started box uses style 0x30 in ReportFatalError and 0x10030 in the other four functions.
- LogMessageInternal and LogClientMessage do not test flags == 0 separately and never show a report box.
- The format string without timestamp starts with a literal 't' ("tModule"), as stored in the binary (Error.c:1548).
- SERVER builds call ReportFatalError from the allocator and the pool code. The client build compiles those calls out (m_alloc.c:514, m_alloc.c:582, m_alloc.c:662, m_alloc.c:1256).
- GOLD has no LogClientMessage (Error.c:1569).

### [Fast chunk scan in an asset file](machines/runtime/runtime-vfs-fast-chunk-scan.md)

- vfs_ReadStreamToken returns 0x2b when no byte could be read and maps bytes below 0 or from 0x3b up to 0x27 (vfs_ReadStreamToken.c:9 to vfs_ReadStreamToken.c:15).
- The same loop is in vfs_SeekFastChunkOffset.c:24 to vfs_SeekFastChunkOffset.c:43, with failure value -1.
- The only caller found for vfs_OpenFastChunk is d3_LoadFastChunk (Units/m_alloc/d3_LoadFastChunk.c:57). The names of the other tags were not established.

### [File entry source override](machines/runtime/runtime-vfs-file-entry-override.md)

- Native compare in the loaded branch: `cmp new_date, entry.date; ja replace` (0x0042ea0b), `cmp new_date, -1; je replace` (0x0042ea0f), `cmp new_archive, entry.archive; jb replace` (0x0042ea14), then equality and source == 0 (0x0042ea19 to 0x0042ea24). The pending list branch repeats the same test at 0x0042ec2f to 0x0042ec4d.
- Both compares are unsigned, so the value 0xffffffff used for written files is the largest date.
- In the tie case the code clears source, zip position, entry count and archive number (0x0042ea2a). The model shows this as the switch to the loose file.
- The model treats an add with date 0xffffffff (the add call inside vfs_Tfopen) as the open-write event.

### [Fixed size pool lifecycle](machines/runtime/runtime-m-pool-block-lifecycle.md)

- Block header: +0 used count, +4 max items, +8 slot size, +0xc next block. A slot is free when its first dword is 0.
- m_PoolAlloc only reuses blocks whose slot size equals the requested one (m_alloc.c:1171).
- The model counts slots over all blocks. In the code a new block is added when no block of the right size has room, which is the same condition when all blocks share one size.
- Users in this slice: vfs_StreamPool (0x140 byte streams, 0x10 per block) and vfs_ItemPool (pending directory entries, 0x80 per block).

### [Floor tile water build](machines/runtime/runtime-d3-floor-water-prepare.md)

- PrepareFloorWater is SIZE_MISMATCH (4.5 KB). Verified in the native code: the order of the phases and their entry addresses, every allocation and free, the dry tile paths (0x0043dc23, 0x0043dc53) and the final flag write at 0x0043ecf1.
- Unverified remainder: the per sample arithmetic of the mask build (0x0043dc53 to 0x0043de00), the diagonal case switch at 0x0043e07b, the fill routine d3_FillWaterRegion, and the per cell strip and triangle loops from 0x0043e42e to 0x0043ebce. They were read in the C source only, and the C source is not byte exact.
- The label and mask frees at 0x0043ebd8 and 0x0043ebed and the cell cleanup at 0x0043ec0b to 0x0043ec76 are folded into the cleanup state.
- GOLD has its own version at 0x00440360 (PrepareFloorWater.c:827) whose tiles own raw point and polygon arrays instead of strip tables. GOLDDETL: 0x00436740. Neither was compared with the GOLDTL code.

### [Game text compile at start](machines/runtime/runtime-txt-compile.md)

- txt_OpenText is SIZE_MISMATCH (8.9 KB of native code). Verified in the native code: the order of the steps, every message string with its address, the directive compares, the 0x80 include limit (0x0042c2fa), the 0x4800 entry limit (0x0042cc9b) and the success tail.
- Unverified remainder: the label nesting and indent bookkeeping in the '_' handler (0x0042c615 to 0x0042c81c), the arithmetic that packs strings into the bank (0x0042cd0a to 0x0042cecb), the byte layout of the .res file and of the header lines (0x0042cecb to 0x0042d0d5), and whether the header step is skipped by the write_header argument alone or by further conditions.
- The message boxes use MessageBoxA with style 0x30 and the caption "Error", "Error in textfile" or "txt_OpenText". The return value on failure was not traced for each path.
- The output directory strings are "%s\resources\textbin_%s\" and "\project\DieGilde\gfx\textbin\" (0x0042c130, 0x0042c15a).
- GOLD: the same compiler is txt_CompileTextResources at 0x0042cbc0 (SIZE_MISMATCH). It was not compared instruction by instruction with the GOLDTL function. GOLDDETL has txt_OpenText at 0x00425eb0.

### [Game window and display device setup](machines/runtime/runtime-display-setup.md)

- The parameter is named topmost in the C source. A nonzero value selects HWND_TOP and 0 selects HWND_TOPMOST (main_CreateGameWindowAndDevice.c:120 to main_CreateGameWindowAndDevice.c:124), and `topmost == 1` is the windowed argument of the device calls, so this document calls it windowed.
- Device settings filled before creation: 16 bit format value 0x10, texture format DXT1 (0x31545844), texture divider from the INI file, LOD mode 2 (main_CreateGameWindowAndDevice.c:127 to main_CreateGameWindowAndDevice.c:149).
- The device failure path shuts down the allocator and the error handler but not the VFS or the timer (main_CreateGameWindowAndDevice.c:153 to main_CreateGameWindowAndDevice.c:155).
- GOLD uses DirectDraw and main_InitGraphicsAndUi (0x00531cb0) for this step. Its resolution choice is the machine runtime-gold-resolution-fallback.
- The file sits under Units/m_alloc by address. It is client start code.

### [GOLD Direct3D device list callback](machines/runtime/runtime-dd-device-enum.md)

- The function is STUB in the reconstruction, so the native GOLD code is the evidence: hardware branch rejections at 0x0041c486, 0x0041c494, 0x0041c4a2, software branch from 0x0041c592 with rejections at 0x0041c59d, 0x0041c5ab, 0x0041c5bd, the count increment at 0x0041c6c9 and the compare with 8 at 0x0041c6d7.
- The field meanings (colour model, render bit depth, triangle capability flag 0x40) follow the layout of the Direct3D device description structure and the C draft of the function. They were not confirmed through debug strings.
- Unverified remainder: the copy steps of the hardware branch (0x0041c4b4 to 0x0041c592) were not read instruction by instruction. Both branches meet at the shared count increment.
- The callers set dd_DeviceCount to 0 before each enumeration (dd_SelectDeviceDialogProc.c:112, dd_SelectDeviceDialogProc.c:190, d3_SelectBaseMorphSlot.c:191). The model covers one enumeration.

### [GOLD DirectDraw display mode probe](machines/runtime/runtime-dd-display-mode-enum.md)

- The callback reads width at +0xc, height at +8, pixel format flags at +0x4c and bit count at +0x54 of the surface description (dd_EnumVideoModesCallback.c:4 to dd_EnumVideoModesCallback.c:12).
- These functions exist only in the GOLD target. GOLDTL and GOLDDETL use Direct3D 8 (d3_EnumerateDisplayAdapters) and have no such flags.
- dd_SelectDirectDrawDriver (GOLD 0x0041cfb0, dd_ShowDeviceSelectionDialog.c:55) is summarized in the driver state and belongs to another slice.
- dd_Dd_vesa.c also holds dd_BuildGlyphIndexTable (GOLD 0x00418ce0, SIZE_MISMATCH), a fixed character to glyph index table without state.

### [GOLD primary surface lock with restore](machines/runtime/runtime-dd-surface-lock-retry.md)

- The loop has no retry limit. It ends when Lock succeeds, when Restore fails or when Lock fails for another reason.
- Lock and Restore are virtual calls through slots 25 and 27 of the surface interface (dd_Dd_vesa.c:266, dd_Dd_vesa.c:270).
- The function exists only in the GOLD target. It is called by the software viewport clear and the surface lock (d3_ClearSoftwareViewport.c:197, d3_LockSurface.c:80).

### [GOLD resolution fallback](machines/runtime/runtime-gold-resolution-fallback.md)

- main_InitGraphicsAndUi is SIZE_MISMATCH. The branch layout above was read from the native GOLD code. The chosen index is stored back at 0x00531de6.
- The rest of main_InitGraphicsAndUi (window sizing, driver start, d2_Open) was compared with the C only at the level of the call order and is not modeled here. The GOLDTL counterpart of that part is runtime-display-setup.
- The function lives in Units/vfs/main_ShutdownClientSubsystems.c because of its address.

### [Log and error handler lifecycle](machines/runtime/runtime-err-handler-lifecycle.md)

- Log file table (client, 32 bytes per name, indexed by level bit): 1 _error.log, 2 _ai.log, 4 _sim.log, 8 _dbg.log, 0x10 _script.log, 0x20 _cutscene.log, 0x40 _meister.log, 0x80 _d3.log, 0x100 _stats.log, 0x200 _msx.log, 0x400 ___tracker.log, 0x800 _meister2.log (Error.c:87, Error.c:102).
- SERVER and SERVERDE: three levels 1, 2, 8 with files __server.log, gilde_server.log, __dbg.log, and the functions are named InitializeLogAndErrorHandler and ShutdownLogAndErrorHandler (Error.c:1266, Error.c:1374).
- With the client value 0x10 no report produces output: bits 1, 2, 4 and 8 are clear. Only the crash dump frame option is on.
- The crash callback pointer is not cleared by the shutdown function.

### [Log output sink selection](machines/runtime/runtime-err-log-output-sinks.md)

- SERVER and SERVERDE: the level table has three entries (1 __server.log, 2 gilde_server.log, 8 __dbg.log) and the default file is __server.log (Error.c:170).
- Flag bit 2 (message box) is handled by the callers, not here.

### [Mount of one path](machines/runtime/runtime-vfs-mount-path.md)

- Archive extensions are stored 6 bytes apart in vfs_ArchiveExtensions in the order .BIN5, .BIN4, .BIN3, .BIN2, .BIN1, .BIN0, .BIN. The index in this list is the archive number stored with each packed entry (0 for .BIN5, 6 for .BIN).
- vfs_ScanArchive passes the zip position as the `stamp` argument and the member's DOS date (info[4]) as the `offset` argument of the add call. The loose file branch passes the packed last write time in the same `offset` argument (vfs.c:1290, vfs.c:1354). The field named offset therefore holds a DOS date and time.
- The model handles one folder level. Recursive calls are shown as calls on the entry transitions.

### [Network save game load](machines/runtime/runtime-ls-net-save-load.md)

- Every failure path runs the same three steps: CloseVfsStream, m_FreeTracked(cm_LoadBuf), cm_LoadBuf = 0, return 0. The stream open failure skips the close.
- The wait loop has no timeout. If the host never completes the transfer the client stays in it.
- The reads at ls_WaitAndLoadNetSave.c:85 to ls_WaitAndLoadNetSave.c:91 (an unnamed dword, 0x18 bytes of AI turn state, cutscene id, crime id) are not checked for failure.
- The meaning of entity states 5 and 6 belongs to the entity lifecycle in another slice.
- GOLD 0x00520bb0 and GOLDDETL 0x0050ee10 are built from the same source text (status RELOC in all three targets).

### [Open mode letters](machines/runtime/runtime-vfs-open-mode-flags.md)

- The letter switch is a jump table at 0x00430540 with the index bytes at 0x0043055c, applied to toupper of each character.
- vfs_OpenStream knows only R, W, Z and N (vfs.c:2845). There Z and N also switch off the gzip header autodetection of read streams.
- Fast chunk and net save code use "rb".

### [Particle emitter mode bits (script commands)](machines/runtime/runtime-emitter-mode-flags.md)

- m_is_tracked(0) returns 1, so a null handle passes the check and the write goes to a small address.
- All four commands return 0 in every case.
- GOLD: SetEmitterTextureMode (0x0040f750) writes at +0xcc instead of +0xd4 (SetEmitterTextureMode.c:15). The GOLD versions of the other three commands live in evt_SetEmitterFlags.c and d3_TriggerEmitter.c, which were not read.
- The initial bit values of a new emitter were not established. The model starts with all bits clear.

### [Pool item iterator](machines/runtime/runtime-m-pool-iterator.md)

- it[1] is set from a local that was loaded once on entry and counted up per scanned slot, so it is the index after the returned slot (m_alloc.c:1326).
- vfs_exit uses this pair to close every stream that is still in vfs_StreamPool (vfs.c:3055).

### [Runtime services overview](machines/runtime/runtime-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Sound sample bank compile](machines/runtime/runtime-sbs-compile.md)

- sbs_Compile is SIZE_MISMATCH. Call order, both early returns, the allocation failure path and the final release on -1 were read from the native code at the addresses cited. The C source shows the same structure at sbs_Compile.c:41 to sbs_Compile.c:185.
- Unverified remainder: the offset arithmetic inside the two load loops (0x00424a29 to 0x00424d4b) was read in the C source only.
- The first load loop stops at the first failing sample. The set loop keeps walking sets only while the result is 0 (sbs_Compile.c:114, sbs_Compile.c:123).
- Directory entry layout from the C source: +0 data offset, +4 name (0x32 bytes), +0x36 type, +0x38 and +0x3c cleared.

### [Stream handle lifecycle](machines/runtime/runtime-vfs-stream-lifecycle.md)

- vfs_Tfopen is SIZE_MISMATCH. The transitions of the fopen event cite the native code, which was compared with the C branch by branch: argument checks 0x0042ff69 to 0x0042ff90, lookup 0x0043000c, stream flag writes 0x004301b5 (zip), 0x0043032e (file), 0x00430346 (read streams) and 0x00430507 (write streams).
- When the lookup still fails after the new name was added, the write branch reports "vfs_Tfopen: Could write to ..." through ReportClientMessage (0x0043050e). This case has no input in the model.
- The "Could not find" text is formatted but not reported in the client build.
- GOLD: the memory open function is vfs_OpenMemoryStream at 0x004311d0 (SIZE_MISMATCH). Its letter jump table (0x00431464), pool allocation (0x0043125f) and cleanup (0x004313d0) match vfs_OpenStream.
- Mode byte at stream + 0x13c: bit 0 read, bit 1 binary, bit 2 first read not yet probed, bit 3 compressed, bit 4 zip member, bit 5 memory.
- On close with ret = 1 the real return value is the byte count at stream + 0x114.

### [Stream read dispatch](machines/runtime/runtime-vfs-read-dispatch.md)

- The gzip-in-zip text is not logged in the client build. A gzip file stored inside an archive is delivered still compressed.
- For a raw memory stream the request is clamped to the bytes left before the zero test (vfs.c:2197).

### [Stream seek dispatch](machines/runtime/runtime-vfs-seek-dispatch.md)

- The absolute forward seek reads off minus pos bytes (vfs.c:2541). The backward seek reads off bytes from the reopened start (vfs.c:2552).
- gzseek and fseek results are mapped to 0 or -1 (vfs.c:2583, vfs.c:2587). The model assumes they succeed.

### [Stream write dispatch](machines/runtime/runtime-vfs-write-dispatch.md)

- There is no zip member back end: archives are read only.

### [Text source line scanner](machines/runtime/runtime-txt-source-tokenizer.md)

- Character jump table at 0x0042d558 with index bytes at 0x0042d57c (character minus 9): tab 0x0042c530, '"' 0x0042c81d, '(' 0x0042c53c, '*' 0x0042c5da, '/' 0x0042c597, ';' 0x0042cbf1, '_' 0x0042c615, '{' 0x0042c582, all others 0x0042ccc8.
- Verified in the native code: the jump table targets, the depth increments and decrements, the line start test at 0x0042c493 to 0x0042c4c2, the pending flag set at 0x0042ca94, cleared at 0x0042ccbc and tested at 0x0042c615, and the entry limit compare at 0x0042cc9b.
- Unverified remainder: the exact boundary of the entry limit compare (the model uses >= 0x4800), the handling of a line inside a comment that contains a quote, the label bookkeeping behind '_', and the checks that lead to "Missing '/*'" (0x0042c985) and "Missing '*/'" (0x0042c9b5).
- The C source of this function is SIZE_MISMATCH and was not used for line references.

### [Time base callback slot](machines/runtime/runtime-tb-callback-slots.md)

- The message "tb_OpenFunction: Too many TimeBaseProcs" cannot be reached: the loop stops at i == 32 and the test is i > 32 (tb_OpenFunction.c:11 to tb_OpenFunction.c:13).
- tb_CloseFunction leaves the pause flag as it is. tb_OpenFunction clears it when the entry is reused.
- tb_OpenFunction.c carries only a GOLDDETL address annotation. functions.tsv lists the GOLDTL copy at 0x0042de90 with status RELOC.
- tb_CloseFunction.c and tb_SetCallbackPaused.c live under DieGildeAddOn/game and are used here because they write the same table.

### [Time base tick](machines/runtime/runtime-tb-timer-tick.md)

- While the game tick stands still in slow motion, the callbacks and the animation and half rate tests keep seeing the same gm_GameTicks value on each timer tick.
- The busy input stands for a second timer thread entering while tb_TimerInCallback is 1. In the model a tick completes at once, so the flag is an input.

### [Time base timer lifecycle](machines/runtime/runtime-tb-timer-lifecycle.md)

- tb_StartTimer has no guard against a second start. It would arm another event and overwrite the id.
- In one-shot mode tb_TimerCallback arms the next event itself (tb_TimerCallback.c:71).
- tb_StartTimer.c carries only a GOLDDETL address annotation. functions.tsv lists the GOLDTL copy at 0x0042dde0 with status RELOC.

### [Tracked allocator lifecycle](machines/runtime/runtime-m-alloc-heap-lifecycle.md)

- m_init has no guard against a second call. It would replace the slot table without freeing the old one.
- SERVER (not SERVERDE): m_alloc without m_init raises the fatal error "m_alloc() called without prior call to m_init()!" (m_alloc.c:515). The client returns 0 silently.
- The client build of m_ReportGroupInfo and of the leak sweep formats its texts but does not log them. The LogMessageInternal calls exist only in SERVER builds (m_alloc.c:939, m_alloc.c:1073).
- The group report lists each group as "[name] w/ size (k) bytes in n block(s) (called n times)" and skips groups whose name starts with '!' unless they still hold blocks.

### [Tracked heap block lifecycle](machines/runtime/runtime-m-alloc-block-lifecycle.md)

- m_is_tracked(0) returns 1 (m_alloc.c:725). Script commands such as SetEmitterFlags use it as their handle check.
- A tag prefix of 16 or more characters formats the warning "m_alloc_debug: GroupInformation too long: %s" and is still copied into a 16 byte stack buffer (m_alloc.c:532).
- SERVER: the untracked case raises the fatal error "No more free memory slots..." and m_FreeTracked logs "Memory freed more than once or tried to free invalid pointer" and raises "Memory-Underflow Error" when the byte total goes negative (m_alloc.c:663, m_alloc.c:755, m_alloc.c:774). SERVERDE keeps the log line but not the fatal errors.
- Group nodes are never removed before shutdown, so the groups variable only grows.

### [Unhandled exception crash dump](machines/runtime/runtime-err-crash-dump.md)

- SERVER and SERVERDE use CrashDumpUnhandledExceptionFilter with the same steps. Their failure branches also log "no dbg file", "bad dbg file", "no memory", "bad (small) dbg file" and "not open crashdump" through LogMessageInternal (Error.c:733 to Error.c:751). The client version has no such log calls.
- AnalyzeInstruction accepts these byte patterns before a return address: E8 rel32 (returns 1 and the call target), FF 14 xx, FF 15 abs32, FF /2 register and memory forms (returns 2). check_memory_protection accepts PAGE_EXECUTE variants, and read-only or read-write pages only when the function's own page has that protection.
- The exception name switch is a pure code to text mapping and is not modeled as states.

### [Virtual file system lifecycle](machines/runtime/runtime-vfs-lifecycle.md)

- vfs_init has no guard against a second call. It would replace the root pointer without freeing the old tree.
- The SERVER builds use the names vfs_ServerItemPool and vfs_ServerStreamPool for the same pools and log "vfs_init(): enter" style lines through LogMessageInternal. The client build compiles the log macro to nothing.
- The source comment says the SERVER link discards the body of vfs_exit.

### [Water sound slot tables](machines/runtime/runtime-d3sndw-tables.md)

- d3sndw_Shutdown does not reset d3sndw_SlotCount.
- The cleanup after a failed state table allocation writes d3sndw_SlotWaterIds = 0 twice and d3snd_ProbeSinTable = 0 once (d3sndw_Init.c:83 to d3sndw_Init.c:86), as in the binary.

### [Workshop production share update](machines/runtime/runtime-hp-prod-share-normalize.md)

- In the code the whole adjustment runs inside one call. The model uses one pass event per round over the plan.
- A share never leaves the range 0 to 100 (hp_UpdateProdSetting.c:99). The model ignores that an entry at the limit is skipped in its round.
- The loop does not look at the is_locked byte of a plan entry.
- Goods that the building type cannot make any more are not removed from the plan.
- ls_FreeProdNodes in the same file frees the list of plans recursively and has no state of its own.

### [Game server overview](machines/server/server-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Host selection](machines/server/server-host-selection.md)

- A leave request from a non host slot only closes that slot (server.c:379).
- The reply to command 3 carries the connection id at +0x14 and 1 for the host or 2 for other clients at +0x18 (server.c:1336).
- SERVERDE writes the same two reply fields with an if and else instead of a conditional expression (server.c:1327).

### [Lobby announce timer](machines/server/server-lobby-announce-timer.md)

- last_announce_tick starts at 0, so the first pass broadcasts when timeGetTime() is above 3000.
- The subtraction is unsigned in the code. The simulator uses signed 32 bit arithmetic.
- SendBroadcastPacket opens a UDP socket, sends and closes it on every call (broadcast.c:13).

### [Savegame relay to one client](machines/server/server-save-relay.md)

- The loop does not test srv_ShutdownRequested.
- One chunk per slot is queued per pass, and each pass sleeps 30 ms (see server-transfer-sleep-throttle for SERVERDE).
- When g_host_flags & 4 is set the whole loop is skipped and flag 4 is cleared on every slot (server.c:570).
- The comparison with total_size is unsigned in the code.

### [Savegame upload from the host](machines/server/server-save-upload.md)

- The chunk is copied without a bound check against total_size (server.c:1392). The client rounds the size up to a multiple of 0x80 (ls_SendGame.c:41), so its last chunk ends exactly at total_size.
- The comparison received >= total_size is unsigned in the code.
- The client side of this exchange is ls-send-game in the loadsave slice.
- SERVERDE sleeps 15 ms on every 16th pass of the receive loop.

### [Server connection idle deadline](machines/server/server-connection-timeout.md)

- The comparisons are unsigned in the code. The simulator compares signed 32 bit values.
- A recv or send that fails with WSAEWOULDBLOCK does not test the deadline, so an idle but open connection is only closed through a 0 result.

### [Server connection slot flag word](machines/server/server-connection-slot.md)

- Bit meanings read from the code: 0x1 used, 0x2 hello expected, 0x4 needs the savegame, 0x8 uploads the savegame, 0x10 awaits player allocation, 0x20 ready for the next clock tick, 0x40 sync command held, 0x80 complete packet waiting, 0x100 send buffer idle, 0x200 lobby mode, 0x400 host, 0x800 ready, 0x1000 leave requested, 0x2000 not yet joined, 0x4000 in game.
- Lobby commands are refused with a type 2 reply when 0x2000 or 0x4000 does not match (lobbycommands.c:60, lobbycommands.c:124, lobbycommands.c:271). The lobby handlers belong to the lobby slice and were read only for their flag writes.
- During the phases awaiting-data and data-complete a packet from a slot with flag 4 is answered with type 2, log "Unexpected Request from connection nr %i" (server.c:1401).
- After a drop in any phase the calling loop receives -1 and the server thread ends (see server-main-thread-phases).

### [Server game loop pass (sync and clock)](machines/server/server-game-loop-tick.md)

- Flag 0x20 is set by system message sub command 1 and flag 0x40 by sub command 0xe (command.c:5588, command.c:5592).
- The tick time comparison is unsigned in the code. The simulator compares signed 32 bit values.
- After a round end srv_AllPlayersSynced is 0 again, so the next round starts only when every slot sent system message 1 again.
- The client reads the dword of command 0x20 sub 2 to set bit 8 or bit 0x10 of nt_NetSyncFlags (command.c:5682). See ls-net-sync-flags in the loadsave slice.
- SERVERDE sleeps 15 ms per pass.

### [Server incoming command queue of a slot](machines/server/server-incoming-queue.md)

- srv_LoadBuf writes the slot index into byte 3 of the command before it queues it (server.c:1416, server.c:1423). The handlers and the reply routing use that byte as the sender.
- Nodes that belong to an open command group stay queued (see cm-server-process-command-queue).

### [Server lobby loop pass](machines/server/server-lobby-loop.md)

- The comparison at server.c:321 is equality. With more connected slots than srv_MaxPlayers the loop cannot end.
- The leave check and the sleep still run in the pass that sets phase_complete.

### [Server outgoing command queue of a slot](machines/server/server-outgoing-queue.md)

- Node links: previous at +0x91, next at +0x95.
- A -1 result ends the server thread in every caller except the savegame relay, which logs "Error is not critical!" and retries the chunk (server.c:521).

### [Server overflow connection slot](machines/server/server-overflow-slot.md)

- The type 2 reply is queued with srv_PutConnSCommand and the slot is closed in the next statement, before ProcessSendData could send it. ProcessSendData also visits only the 8 player slots (server.c:1514). Whether the client ever receives the reply was not verified.
- The loop at server.c:1444 repeats while bit 1 is set and the packet is not complete, so it spins inside srv_LoadBuf as long as the overflow connection is open and silent. srv_ReceivePacketHeader returns 0 without data in that case, which keeps the loop running until data, an error or the 300000 ms deadline.

### [Server packet receive framing](machines/server/server-recv-framing.md)

- The receive buffer is at conn + 0x18. The length word is read at conn + 0x19 before any bound check, so the function trusts the peer's length.
- The body path on re-entry (0x1000a3be, C line server.c:1183) was checked in the disassembly of server.dll: mov eax,[esp+0xc] loads the conn pointer and add word [esi+0x14a],ax adds it to the offset. A packet whose body does not arrive in the same call as its header therefore continues with a changed offset. What follows on the wire was not traced.
- recv returning 0 is treated as no data until the 300000 ms deadline passes.
- The header recv does not refresh the deadline. Only a body recv that returned data does.

### [Server packet send framing](machines/server/server-send-framing.md)

- The send buffer is at conn + 0xb1. The length is the word at offset 1 of the command, written by srv_PutConnSCommand from ahm_GetCommandPayloadSize.
- A partial send leaves flag 0x100 clear. Queued commands then wait for the next pump.
- A return of -1 ends the server thread in every phase.
- SERVERDE iterates the slots by index and passes the saved node pointer to list_unlink_relink (server.c:1493).

### [Server thread lifecycle (Init, Exit)](machines/server/server-thread-lifecycle.md)

- The flag is cleared only at server.c:658, inside the game loop. The lobby loop and the receive loop leave their loop when the flag is set (server.c:307, server.c:440) and continue with the next phase, so the flag is cleared only once the thread reaches the game loop.
- The send loop (server.c:493) and the player allocation loop (server.c:602) do not test the flag.
- exit-blocked follows from the code paths above. It was not observed at run time.
- SERVERDE: Init uses _beginthread and treats -1 as failure. Exit does not call TerminateThread or CloseHandle (server.c:222).

### [ServerMainThread phases](machines/server/server-main-thread-phases.md)

- A receive timeout or socket error on one client makes srv_LoadBuf or ProcessSendData return -1, which ends the whole thread through cleanup_and_exit in every phase.
- In the no host path (server.c:405) srv_CleanupSockets runs and execution continues into send_start_commands. The code does not return there.
- srv_Init has no checked result. If the listen socket could not be opened, srv_AcceptConnections returns -1 on every lobby pass.
- SERVERDE: every loop pass sleeps 15 ms instead of 30 ms, and the receive, send and allocation loops sleep only on every 16th pass (server-transfer-sleep-throttle). The thread function returns void.

### [srv_AcceptConnections](machines/server/server-accept-connection.md)

- 0x2103 = used (0x1), hello expected (0x2), send idle (0x100), not yet joined (0x2000).
- The host flag depends on the slot index only. If slot 0 is free again later, the next connection becomes host.
- The log line "No more Slots" is written on every call while all 8 slots are used, also when no connection is pending.

### [srv_Init and listen socket setup](machines/server/server-startup-init.md)

- srv_Init is declared int but has no return statement. ServerMainThread does not read a result.
- The source comments at server.c:906 and server.c:914 call option 0x1002 SO_SNDBUF and 0x1001 SO_RCVBUF. The log strings on the two failure paths say RCVBUF for 0x1002 and SNDBUF for 0x1001.

### [srv_LoadBuf packet routing](machines/server/server-packet-dispatch.md)

- The inner loop repeats while bit 1 of the slot is set and stops when srv_ReceivePacketHeader leaves flag 0x80 clear.
- The reply packet on the unexpected request arm is a local buffer of which only byte 0 is written (server.c:1405).
- SERVERDE indexes the slot table by slot number instead of walking a pointer (server.c:1296).

### [The game server from start to exit](machines/server/game-server.md)

- This machine joins the main phases of ServerMainThread. The linked machines contain every branch, including the error paths.

### [Transfer loop sleep throttle (German server)](machines/server/server-transfer-sleep-throttle.md)

- The counter is not reset between the send loop and the allocation loop.
- English server.dll: SRV_TRANSFER_SLEEP is Sleep(0x1e) (server.c:140).

### [2D animation slot playback](machines/ui/ui-d2-animation-slot.md)

- tick adds the elapsed animation ticks, at least 1 per call; the model adds 1.
- End mode 2 has no branch: a forward animation then runs past its last frame, and only the shown frame is clamped to count minus 1.
- GOLD (0x0047cb80) holds a per frame duration table: a frame is shown until the slot tick exceeds that frame's duration, and the shown picture id comes from the table. The loop, stop and free rules are the same.
- An odd no-op in GOLDTL (frame == 0x19 assigns 0x19) is kept in the C and has no effect.
- How slots are bound and restarted is in d2_SetControlAnimationState and related functions (see ui-d2-control-animation-state).

### [2D UI layer start-up (d2_Open)](machines/ui/ui-d2-open-init.md)

- Line numbers are for the GOLDTL body (lines 287-486). The GOLD body is at lines 134-274 of the same file and follows the same order.
- A missing black texture only reports a message (line 473) and does not fail the start.

### [3D book open and close (GOLD)](machines/ui/ui-d2-book-lifecycle.md)

- GOLD only. No GOLDTL row exists for these functions in functions.tsv.
- When the byte at 0x63342d is nonzero the Z buffer is switched off while the book is open and on again in d2_CloseBook (lines 77-81 and 117-119).
- A failed page leaves the page forms created so far allocated (line 62 frees only the record).

### [3D book open sequence](machines/ui/ui-journal-book-open.md)

- The page turn state (byte +0x270 current page, +0x268 and +0x26c) is only initialized here. The functions that turn pages and close the book are outside this list and were not read.
- The form table base is 0x10382e4 in GOLDTL and 0xfdd744 in GOLDDETL (0x0051d530). No GOLD address exists for this function.

### [Abduction cell menu](machines/ui/ui-d2-abduction-dialog.md)

- The function exists only in GOLD (0x005a5d10, RELOC).
- The body never writes d2_DialogCloseRequested. The loop ends when a sub dialog or the frame loop requests the close.
- The text pointers g_62c1c4, g_62c1b0 and g_62c19c are scene object names that were not resolved.

### [Ablass (indulgence) dialog](machines/ui/ui-d2-ablass-dialog.md)

- foreign_owner only changes which credit moves are sent. It is listed for the reader and has no guard.
- Price: severity * factor * wealth * 0.005, then a tenth of that clamped to 3200..320000. factor is 1.5 in the player's own church, else (200 - favor) * 0.01 (lines 71-85).

### [Action popup focus](machines/ui/ui-d2-action-popup-focus.md)

- d2_UpdateHoverSlotDialogs is the GOLD build of the same function (control size 0x2ec, selected flag at +0x28, active slot at 0x6f262c).
- Record type 0x11 with bit 0x40, and type 0x87, are the kinds that pause. 0x87 is the tutorial page (see d2_PollTutorialVoiceDone). The meaning of 0x11 is not named here.
- The unpause on closing only happens for pausing kinds; timer_paused = 0 in the model is exact only then.

### [Advanced graphics options dialog](machines/ui/ui-d2-advanced-gfx-options-dialog.md)

- Preview values: offset = (v + 50) * (master + 50) * 1e-4 - 0.5, scale and gamma = v * master * 1e-4 (lines 108-112).

### [Alchemist building hotspot menu](machines/ui/ui-d2-alchemist-menu.md)

- The hotspot handles are locals that keep their value from earlier frames. A hotspot registered once can still match after its UI flag was cleared. The guards model the registration frame only.
- d2_RunAlchemistCreatureHud (d2_RunAlchemistCreatureHud.c:19-29) is a second loop of the same pattern with flags 0x67fff: with UI flag 0x200 it registers ob_FLIEGENGLAS, ob_TERRARIUM and ob_TEICH, and a click on ob_TEICH calls d2_RunHandelSuchenDialog. It has no right click exit.

### [Alchemist contract (workshop) dialog](machines/ui/ui-d2-alchemistry-workshop-dialog.md)

- The progress gauge and its text are redrawn every frame while action_kind is nonzero (lines 204-239).
- The entry action kind and tick are not updated after a rebuild in the C body, so after 0x32 ticks the panel is rebuilt on every frame.

### [Alchemy order confirmation](machines/ui/ui-d2-alchemy-order.md)

- RELOC in GOLD (0x0057c820), GOLDDETL (0x0056abc0) and GOLDTL (301 bytes).
- ahm_GetWorkshopOwner is read here as a busy test because a non null result leads to the notice at string pointer 0x14b5440 (GOLDTL). The text itself was not read.

### [Alchemy recipe order dialog](machines/ui/ui-d2-alchemy-dialog.md)

- Read from GOLDTL native code (status SIZE_MISMATCH). Verified: the slot scan and early exit 0x005848de to 0x0058495a and the loop 0x00584e2a to 0x00584eec. The row layout code between them was only skimmed.
- The OK handler loops id over 0..2 and dispatches for the id that equals the radio index, also when that index is beyond the number of listed recipes.

### [Altern lassen (age a person) dialog](machines/ui/ui-d2-altern-lassen-dialog.md)

- Read from GOLDTL native code (status NEAR_MATCHING). The whole function was read and matches the C control flow.
- The target picker state links to ui-d2-target-picker, which is shared by several callers and keeps its own parent.
- When cm_SendCopyEntityData returns -1 the wait is skipped (0x0058f974).

### [Amt (office) candidates dialog](machines/ui/ui-d2-amt-candidates-dialog.md)

- Status texts per candidate: 0x6c9/0x6ca from byte +0xc, 0x6cc for a type 0x6f action (HE_GELIEBTE, lover) with the player, 0x6cd/0x6ce for crimes or a type 0x18 action (HE_SPIONAGE, espionage), 0x6cb for a type 0x45 action (HE_ERPRESSUNG, blackmail), else a health band 0x6d2, 0x6d1, 0x6d0, 0x6cf at 100, 350 and 650 (lines 129-185).
- A middle hold on a card whose record has slot 0xffff still forces a rebuild but sets no focus person (lines 241-246).
- GOLD (0x005c1650) centers with d2_CenterTopLevelWindows and frees the form with d2_FreeWindowSlot.
- The two early returns in the rebuild step leave the loaded form alive.

### [Amt (office) chamber overview menu](machines/ui/ui-d2-amt-chamber-menu.md)

- Button 0 gets its clickable fields only when enableFirst is nonzero (line 65). Both callers in this slice pass 1.
- d2_RunAmtCandidatesMenu (d2_RunAmtCandidatesMenu.c:10) and d2_OpenTagesordnungDialog (d2_OpenTagesordnungDialog.c:10) call d3_EndCameraAndUiMode after the menu returns.
- The callback state links to the candidates dialog. With d2_RunTagesordnungDialog as callback another dialog runs in that state.

### [Amtsbewerbung (office application) dialog](machines/ui/ui-d2-amtsbewerbung-dialog.md)

- Applying does not close the dialog. The card list changes on a later poll once the application took effect.
- The apply button is not guarded by apply_enabled here. A disabled element produces no button action in d2_ProcessMouseInput.

### [Angriff (attack) order dialog from the city map](machines/ui/ui-d2-taschendiebstahl-order-dialog.md)

- d2_OpenAngriffDialog (d2_OpenAngriffDialog.c:31-38) builds the city map query (size 0x400, kind 7, mask 0x90010), opens the player bar and runs d2_RunCityScrollMapDialog with this dialog as callback.

### [Angriff (attack) order dialog of the robber camp](machines/ui/ui-d2-taschendiebstahl-dialog.md)

- The command record carries the building owner id, the building id, the target id and eight id slots preset to -1; only the first six can be filled.

### [Arbeiter ausweisen (expel a worker) privilege dialog](machines/ui/ui-d2-expel-worker-dialog.md)

- The expelled worker's buildings go to the city entity (gm_TransferEntityBuildings) before the kill request.

### [Auction bid prompt](machines/ui/ui-cut-auction-bid-dialog.md)

- Same code in GOLD 0x004e24c0 and GOLDDETL 0x004d07f0 (all RELOC, 514 bytes). GOLD reads the window width as a short at +8 and uses accept code 0.
- The control range is min_bid to d2_ClampAmountToRange(min_bid, funds, 0x20), both converted with gm_AmountToUnits for the active town.

### [Bank hotspot menu](machines/ui/ui-d2-bank-contact-menu.md)

- The loop has no right click handler of its own. It ends when main_RunFrameLoop returns 0.
- After the Meisterbrief or wealth handler returns, sv_ClickedObjekt is read again and can match the exchange or loan hotspot in the same frame (lines 40-46).

### [Betteln (begging tour) order dialog, action 0xa1](machines/ui/ui-d2-blutrache-order-dialog.md)

- A right click wins over a button press in the same frame (else-if at line 86).

### [Beweise details and accuse dialog](machines/ui/ui-d2-beweise-details-trial-dialog.md)

- d2_RunBeweiseDetailsAltTrialDialog (d2_RunBeweiseDetailsAltTrialDialog.c:70-126) differs: it returns 0 without evidence, always creates the button and disables it when immune or nothing is usable (line 110), calls gs_StartCourtTrial with mode 1 and returns its result, 0x20 otherwise.
- GOLD body: 0x005cdce0, lines 39-116 of the same file, with d2_CenterTopLevelWindows and d2_FreeWindowSlot.
- The accuse guard models the disabled element. The C code itself only compares the element id.

### [Beweise faelschen (forge evidence) dialog](machines/ui/ui-d2-beweise-faelschen-dialog.md)

- The early return without a target does not call d3_EndCameraAndUiMode (line 142).
- A failed check leaves the dialog open without a message from this function.
- The target picker state links to ui-d2-target-picker, which keeps its own parent.

### [Beweise sichten (review evidence) dialog](machines/ui/ui-d2-beweise-sichten-dialog.md)

- d2_RunBeweiseSichtenAltDialog (0x005da820, d2_RunBeweiseSichtenAltDialog.c:196-270) is the same flow. Its AI path starts the trial with last argument 1 instead of 0 (line 215), and its loop also registers d2_RunBeweiseSichtenDialog as the frame loop identity (line 268).
- The details dialog sets d2_DialogCloseRequested to 3 when a trial starts, which also ends this loop on the next frame loop call.
- GOLD body of the Alt variant: 0x005ce2f0, lines 101-186 of the same file.

### [BMP pixel loader with RLE8 decoder](machines/ui/ui-bmp-rle8-decode.md)

- End of bitmap sets rowIndex to the signed biHeight while the loop compares against abs(biHeight). For a top-down file (negative height) the loop would not end on that escape.
- The decoder does not bound col or row against the buffer size.
- The file is opened with _wfopen although the mode string global is named str_rb. Whether the path and mode are wide strings was not checked.
- The function has a GOLDTL address only.
- vfs_LoadBmpBuffer is SIZE_MISMATCH. The code dispatch was checked in the native code at the addresses cited. The C source shows the same loop at vfs_low.c:409 to vfs_low.c:436.
- The loop does not check the column against the bitmap width or the result of the read call. A damaged file can write outside the row.
- Only biPlanes == 1 with 24 bit uncompressed or 8 bit (uncompressed or RLE8) bitmaps are accepted (vfs_low.c:341 to vfs_low.c:347). Header checks, palette conversion and the vertical flip around the loop were read in C only and are not modeled.
- GOLD 0x004014d0 and GOLDDETL 0x004014d0 hold the same function.

### [Bonus amount dialog](machines/ui/ui-d2-bonus-amount-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- GOLD tests the accept action against 0 instead of 2 (line 63).
- If the first main_RunFrameLoop call returns 0 the form is destroyed at once and 0 is returned (line 54).

### [Book page person slot state](machines/ui/ui-d2-book-action-gauge.md)

- The new state depends only on the two inputs, not on the old state. The busy check wins over an assigned person.

### [Book style paged panel](machines/ui/ui-d2-paged-panel.md)

- The page turn clicks are handled inside the same update call and do not change the render toggle.
- The toggle is one global byte shared by all paged panels.
- An unfinished animation blocks any turn (d2_TurnBookPages.c:165). While turning, up to five neighbouring pages keep their textures bound.

### [Books and lists](machines/ui/map-ui-books.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Borrower loan list dialog](machines/ui/ui-d2-borrower-kredite-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Status NEAR_MATCHING in GoldTL and GoldDETL. The transitions were read from GoldTL 0x005a4960 and agree with the C body.
- Nothing sets the refresh flag again after the first frame, so the list is never rebuilt while the dialog is open.

### [Brauerei contact menu](machines/ui/ui-d2-brauen-menu.md)

- d2_OpenContactEinkaufPanel runs every frame before the click test (line 142).
- A contact that is not registered keeps handle 0, so a click cannot match it.

### [Breakout attempt of the captive player](machines/ui/ui-d2-thief-rescue-attempt.md)

- The function name says thief rescue, but the code frees the local player's own captured character; the menu text is contact_AUSBRECHEN (break out). Entity byte +0x1b1 is the remaining captivity count. The meaning of that byte is inferred from its use as cost and block length.

### [Buergerrecht purchase dialog](machines/ui/ui-d2-buergerrecht-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The message time is game time plus 5 hours while the tutorial is active, otherwise plus 1 to 3 days (lines 123 to 128).
- The loop is a do/while, so the button test runs once before the first main_RunFrameLoop call.

### [Building action target pickers](machines/ui/ui-d2-target-select-launch.md)

- The action variable is a modelling device; in the game these are five separate functions.
- The filter words are bit masks over building categories whose bits were not decoded. Request field kind is 7 for Einbruch and Spy, 6 for Raubzug and Zollkasse, and id 0x727 in all four.
- d2_StartGrabpflege does not test for a null building.

### [Building entry request](machines/ui/ui-d2-enter-building-objekt.md)

- The C body is SIZE_MISMATCH in GOLDTL and GOLDDETL (585 bytes). Branch order and the writes to 0x7e2700 (flag), 0x774654 (close counter) and 0x7746cc (selected room) were read from the GOLDTL listing.
- GOLDDETL (0x0050fbe0) has no test of main_LoopFlags & 0x10000 according to the C comment; that listing was not read.
- Other code also clears the flag: gm_RunGebaeudeVisit, gm_IsGebaeudeOpen, sv_HandleObjects, cut_UpdateCutscenes, d3_UpdateBuildingInteriorState, d2_RunKanoneUI and d2_RunRoundSummaryDialog. Those paths belong to other slices.
- d2_HandleEntityChooser is one caller: it picks a building on the city map and requests the entry (machine ui-d2-entity-chooser).

### [Building floor plan widget](machines/ui/ui-d2-building-groundplan.md)

- GOLDTL 0x005279f0 and GOLDDETL 0x00510c00 are SIZE_MISMATCH, GOLD 0x005229f0 is a STUB. Verified from the GOLDTL native body: the three cache compares and the dirty flag (0x00527a16 to 0x00527a26), the 15 element loop, the mask lookup against 15 RGB triples (table end 0x6a2519), the room object kinds 2 and 6, the excluded object type 0xfd, tutorial event 0x19, the 0x4000 flag test and both room change calls.
- For buildings of prototype category 2 the room list comes from an entity query instead of the prototype's component list.
- The dirty flag d2_GroundplanDirtyFlag is cleared at the end of every call (0x00527ef7).

### [Building interior idle loops (GOLD)](machines/ui/ui-d2-building-interior-idle-loop.md)

- GOLD only: 0x005a50a0, 0x005a4040 (name suffix 0x4d) and 0x00596140 (suffix 0xd6). Which buildings use which copy was not traced; the suffixes are taken from the function names.

### [Building interior visit](machines/ui/ui-d2-enter-gebaeude-interior.md)

- The C body is SIZE_MISMATCH in GOLDTL (1488 bytes) and GOLD, NEAR_MATCHING in GOLDDETL. Call order and the type switch were read from the GOLDTL listing. The switch covers types 0x1e to 0x50 through the jump table at 0x005a8640: 0x1e Holzfaeller, 0x1f Steinbruch, 0x20 Schmiede, 0x27 Raeuber, 0x47 Kontor, 0x48 to 0x4a Friedhof, 0x4e to 0x50 Zigeuner, everything else default.
- Camera placement details (the two vector comparisons with tolerance 0.1 and building category 2) were taken from the C body and not checked instruction by instruction.
- Rooms inside a building are entered by d2_EnterObjektInterior (machine ui-d2-enter-objekt-interior) from within the interior loops.

### [Building marker in the trade route editor](machines/ui/ui-d2-trade-route-map-marker.md)

- Both fields are rewritten every frame: first from the picked building, then from the route list.

### [Building menu (construct a new building)](machines/ui/ui-d2-building-menu.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- GOLD (0x00590a80) is 1988 bytes, GOLDTL and GOLDDETL 1955; the GOLD difference was not analysed.
- The decompiler dropped most call arguments for this function; constants such as the category skip list and the control layout were taken from the C body, the branch structure from the native code.

### [Building panel work icon](machines/ui/ui-d2-building-panel-work-icon.md)

- Read from the GOLDTL bytes (0x0052eb5e to 0x0052eeb6); the C body is SIZE_MISMATCH.
- A set bit without a record leaves the marker as it is. For bits 4, 0x40 and 0x80 the function returns before touching the progress field. For bit 1 the progress field is written 0.05 without a record; with a record in phase (+0x70) 4 or later it is +0xc8 / +0xc4, never below 0.01.
- For the renovation (0x1c) and the upgrades (0x1e, 0x1f) the progress is elapsed minutes from +0x44 to now over the minutes from +0x44 to +0xb8 (kind 0x1c) or +0x52 (kinds 0x1e and 0x1f).
- The meaning of the four bits of building+0x5a follows from the Handlung kind searched for each bit and its name in he_ActionNames.
- The same array slot holds the first gear icon in the person branch and the first cargo image in the Transporter branch.

### [Building panel worker row](machines/ui/ui-d2-building-worker-row.md)

- GOLDTL 0x00529890 (2095 bytes) is SIZE_MISMATCH in all editions. Verified from the native body: the row table bounds (0x7e35d0 with stride 0x28, 32 rows), the 0xffff free marker, the filter mode test and category slots 0xa, 0xb, 0xc, building kinds 0x10, 0x13 and 4, the toggle read at control +0x38, the selected byte at entity +0x188, the row spacing 0x4e, the 0x51d action and the call order.
- Not verified instruction by instruction: the gear icon reuse logic between 0x00529e81 and 0x00529fa5 (an icon element is kept when its picture id is unchanged, otherwise destroyed and recreated; ids 0xdf to 0x3bb use the image element).
- List filter: mode 0 shows workers whose job byte matches the building prototype's two job ids and who are not apprentices of another kind (byte -0x20 zero); mode 1 shows category slots 0xa, 0xb and 0xc. The job names were not looked up.
- d2_SelectedPerson is cleared at the end when the selected person is no longer marked (0x0052a0ad).

### [Building upgrade effects dialog](machines/ui/ui-d2-tech-tree-effects-dialog.md)

- GOLDTL 0x005c3820 and GOLDDETL 0x005a5c60 are SIZE_MISMATCH. Call order, the class limits 3 and 0x24, the +0x5b bit test, both close writes and the loop flags 0x677c7 were read from the native body and agree with the C.
- The effect class names come from a table at 0x14a9180 (GOLDTL) that was not read.

### [Building upgrade request](machines/ui/ui-d2-building-upgrade-dialog.md)

- Status NEAR_MATCHING in all three editions. The transitions were read from GoldTL 0x005c30e0 and agree with the C body.
- This function has no frame loop of its own. Every dialog in it is a d2_ShowModalMessageBox call.
- For kind 3 the native code does not test the queried guild hall entity for null before d2_CheckFundsAndNotify (0x005c34e0).

### [Card game bet gauge](machines/ui/ui-d2-card-game-bet-gauge.md)

- Who resets d2_CardGameBetGaugeId to -1 was not traced.

### [Card game dialog: exchange toggles](machines/ui/ui-d2-card-game-dialog-swap-select.md)

- Read from GoldTL 0x005e6e00 (C status SIZE_MISMATCH).
- The toggle value lives in field +0x38 of each control record (stride 0x2f4, table pointer at 0x1015ea0).

### [Card game dialog: per round state handling](machines/ui/ui-d2-card-game-dialog-round.md)

- The C body has status SIZE_MISMATCH. The transitions were read from GoldTL 0x005e6e00 and agree with the C body. The switch is the jump table at 0x005e7b40 over state - 1, eleven entries.
- The state value belongs to card-game-round (game-rules). This machine shows which input lets the dialog call gm_StepCardGameRound again.
- The buttons are enabled from the flag word of the last step: bit 0x1 bet, bit 0x8 quit, bit 0x10 continue, bits 0x1 and 0x20 together the bet gauge (0x005e6f19 to 0x005e6f67). The handlers compare control ids and do not test the flag word again.
- In state 6 a swap click with no toggle set still steps the round natively (0x005e75e7 falls through to 0x005e75f2); the button is disabled in that case, so the guard models the reachable path.
- In states 3, 5, 6 and 9 the quit button closes directly, after the confirmation box of the outer loop and whatever its answer was.

### [Character actions HUD](machines/ui/ui-d2-character-actions-hud.md)

- The callee names follow the current C names. The SPIONAGE handle routes to d2_RunMeisterpruefungDialog and the MEISTERPRUEFUNG handle to d2_OpenSpionageTargetPicker (lines 64 to 69); either the handle variables or the callee names are swapped in the reconstruction.
- The SELBSTMORD handle is not reset when the tutorial is active (line 49 to 53), so it keeps its last value.

### [Character creation mode dialog](machines/ui/ui-d2-choose-character-intro-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- GOLD tests the accept action against 0 (line 34).
- Loop flags 0xc6.
- The caller, choose-history-dialog, maps 1 to the parent profession selection, 0 to the profession dialog and -1 to going back.

### [Character debug dialog](machines/ui/ui-d2-character-debug-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- GOLD has the same function at 0x0043bc20 with status SIZE_MISMATCH; this machine follows the GoldTL body (RELOC).
- The loop flags are main_LoopFlags with bits 0x38 cleared (line 56).

### [Chat console](machines/ui/ui-d2-chat-console.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The text is prefixed with a colour code built from the sender's field +0x54 minus 0x59a (line 106).
- Loop flags 0x657c7.

### [Church sermon dialog](machines/ui/ui-d2-church-sermon-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The refresh has no branch for a prepared object without a target (lines 222 to 233), so state 2 is not left by the refresh when the target fields are cleared elsewhere; the withdraw click sets state 1 itself.
- A redraw flag rebuilds the two text windows after each state change or refresh.
- GOLD uses an absolute form address and other helper names (lines 92 to 109). Loop flags 0x677c7.

### [City map building chooser](machines/ui/ui-d2-entity-chooser.md)

- RELOC in GOLD (0x00591250), GOLDDETL (0x0057f2b0) and GOLDTL (323 bytes).
- Scancode 0x32 is the M key on a standard layout. The key name is not stated in the code.

### [City map order launchers (Razzia, Ueberfall, Friedhof Gehilfen)](machines/ui/ui-d2-city-map-order-launcher.md)

- d2_OpenRazziaDialog (lines 29-41): map mode 1 with callback d2_RunStadtwacheDispatchDialog.
- d2_OpenUeberfallDialog (d2_OpenUeberfallDialog.c:16-21): map mode 4 without a query, callback d2_ConfirmUeberfall.
- d2_OpenFriedhofGehilfenDialog (d2_OpenFriedhofGehilfenDialog.c:21-24): runs d2_RunGraveyardPickerDialog with callback d2_ShowFriedhofGehilfenDialog, does not open the player bar and ends with d3_EndCameraAndUiMode instead of restoring the HUD.

### [City map scrolling and person lookup](machines/ui/ui-d2-city-map-scroll-input.md)

- io_MiddleButtonHeld is misnamed: io_UpdateMouseClickState sets this flag (input state index 10) when the right button (index 9) stays down for more than 0xf ticks or moves more than 3 pixels.
- GOLD opens ShowPersonTooltip instead of d2_RunPersonDialog and scrolls with d2_ScrollMinimapViewport.

### [City scroll map dialog](machines/ui/ui-d2-city-scroll-map-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The queue item loop runs in the same frame as the special and object tests, so one click can match in both.
- A queue item click with neither bit 1 nor bit 2 set only resets v to 0 (line 109).
- Loop flags 0x677c7. GoldTL and GoldDETL only.

### [Combat end cutscene (result pages and spoils)](machines/ui/ui-d2-combat-end-cutscene.md)

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- The global names cut_CombatAttackerEntity and cut_CombatDefenderEntity are not reliable role names: the "defender" is the party that receives a conquered building. The machine calls them party A and party D.
- All pages use the frame loop flags 0x7d6c6 and wait for a right click or dialog button action 2.
- For building types 0x1e, 0x1f and 0x20 the choice box has three lines and the answer is raised by one, so the first line means plunder.
- Unverified: the exact address of the frame loop that serves the final wait after plunder and payout (the C labels it sync; 0x004d681a is the last frame loop call in the function), and how flags values with several bits set are ordered beyond the tests bit 1, then bit 2, then bit 4.
- GOLD (0x004d4d70, 4915 bytes) is 8 bytes shorter than GOLDTL and GOLDDETL (0x004c30c0); the difference was not located.

### [Combat slot status banner](machines/ui/ui-d2-combat-slot-status.md)

- This function only reads the combat slot state; the writers are not covered by this machine. The meaning of values 1 to 4 was not derived here beyond the texts they select.

### [Combat turn frame update](machines/ui/ui-d2-combat-turn-frame.md)

- What order code 5 means (for example flee or surrender) is not named in the code.

### [Combat unit card selection toggle](machines/ui/ui-d2-combat-unit-select-toggle.md)

- Six cards in g_9b4840 (GOLDTL name, d2_CombatUnitCards in the GOLD body), 0x20 bytes each. Line numbers refer to the GOLDTL and GOLDDETL body in the second half of the file.
- GOLD keeps the same logic with other control offsets (selection at +0x28) and window stride 0x3c4. The GOLD twin is NEAR_MATCHING, the GOLDTL and GOLDDETL bodies are RELOC.
- The cards are built by d2_InitCombatUnitCards and closed by d2_ClearCombatHudSlots. Those functions were not modelled here.

### [Combat unit card weapon icon](machines/ui/ui-d2-combat-unit-weapon-icon.md)

- This function never removes the icon when the unit loses its weapon record. With weapon == 0 the icon and the count label keep their last content.
- The count label (field label of the card) is only written when it exists (not -1).
- d2_InitCombatUnitCards sets name to -1 and may create the first icon while building the card. That path was not modelled here.

### [Control animation run flag](machines/ui/ui-d2-control-animation-state.md)

- Other mode values change nothing. Only a GOLDTL address is recorded for this function.

### [Control move by kind](machines/ui/ui-d2-position-control.md)

- GOLD has the same routine as d2_MoveElement (0x0046cd90, d2_MoveElement.c).

### [Council session cutscene sequence](machines/ui/ui-cut-office-sessions.md)

- The C body is SIZE_MISMATCH in GOLD (0x004d8e20, 7089 bytes), GOLDDETL (0x004c7160) and GOLDTL (0x004da690, 7057 bytes). Evidence is the GOLDTL listing: the order of all 224 calls was compared with the C body and matches.
- Unverified remainder: branch conditions (vote comparison, candidates == 1, voters == 0, tie detection) were taken from the C body and not checked instruction by instruction. The loops that collect candidates and voters, the per voter text selection (0x4db0b2..0x4db312 and 0x4dbd03..0x4dbe42) and the exact arguments of amt_SendOfficeCommand were not decoded.
- The slot kinds 2 and 3 and the office commands 1, 3 and 4 are native constants. Their game meaning (dismissal motion, vacancy, keep, remove) is inferred from the forms and texts used and is not confirmed against the amt_ sources.
- Wait values are passed to cut_WaitSeconds as 0x3e8, 0x9c4 and 0xfa0. They are read here as milliseconds because of the function's use elsewhere; the unit was not verified.

### [Council vote dialog](machines/ui/ui-d2-council-vote-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The loop flags are cut_EventLoopFlags. There is no right click handling.
- The meaning of the values 0, 1 and 2 is decided by the caller; this function only maps the items.

### [Council vote tally rows](machines/ui/ui-d2-vote-tally-rows.md)

- Which row stands for yes, no and abstain depends on texts 0x12d3 to 0x12d5, which were not looked up. Screen order top to bottom is row 0, row 2, row 1.
- d2_UpdateVoteTallyMarkers is the GOLD build (0x004d8cb0) without the 16 bit truncation of x.

### [Countdown progress bar](machines/ui/ui-progress-bar-countdown.md)

- The game computes the percentage in float and truncates. The model uses integer arithmetic, which can differ by one near a step.
- There is one start tick and one duration for the whole client, so two timed prompts cannot count independently.
- Same code in GOLD (0x004e53e0) and GOLDDETL (0x004d35c0).

### [Create player wizard](machines/ui/ui-d2-create-player-wizard.md)

- Only GoldTL has this function (0x005144a0).

### [Dependency diagram node state](machines/ui/ui-d2-dependency-node-state.md)

- The C body is SIZE_MISMATCH on GOLDTL and GOLDDETL and NEAR_MATCHING on GOLD. The state computation (0x0050eef3 to 0x0050f1b8), the compare with the stored byte at node+0x30 (0x0050f1cc), the four rebuild branches and the store at 0x0050f5e8 were read from the GOLDTL bytes and agree with the C.
- Windows are only rebuilt when the computed state differs from the stored byte (0x0050f1ce). The eval exits here always pass through the rebuild call sites; rebuilds counts the real rebuilds.
- Parent counting for upgrade nodes (kind 6) additionally requires field +0x60 of the parent's icon control to be 0 (0x0050efb6). Non upgrade nodes do not test that field.
- Nodes are 0x34 bytes at 0x7f3f00 on GOLDTL. Only nodes before the current one in the array are scanned as parents.

### [Dependency diagram open](machines/ui/ui-d2-dependency-diagram-open.md)

- The node states themselves are documented by another machine (ui-d2-dependency-node-state).

### [Dialog button action latch](machines/ui/ui-dialog-button-action.md)

- The C body is SIZE_MISMATCH in all three editions. States and transitions were read from the GOLDTL listing at 0x00474e80.
- d2_UpdateRadioGroup also writes d2_DialogButtonAction when Enter presses the selected radio control. That path belongs to ui-radio-group-update.
- GOLD stores the action in the same global but reads control fields at different offsets (+0x48, +0x4c, kind at +0x18) per the C macros. The GOLD listing at 0x004784b0 was not read.

### [Diebesgilde info list](machines/ui/ui-d2-diebesgilde-info-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- What the 0xca objects stand for (planned burglaries, by the texts) was not established from this file alone.
- GOLD uses other control field offsets through the GUILD_ macros. Loop flags 0x677c7.

### [Diebesgilde training dialog](machines/ui/ui-d2-diebesgilde-training-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- d2_RunDiebesgildeTrainierenDialog (GoldTL only, 0x005c7170) has the same loop without the owner check and also centers the form (d2_RunDiebesgildeTrainierenDialog.c:32 to 61).
- The rows and counters are maintained by d2_UpdateTrainingRows, which is not covered by this machine. Loop flags 0x677c7.

### [Divorce action](machines/ui/ui-d2-divorce-action.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The scan listed this file for a state write; the write is the local return mode (s.mode), not persistent state.
- Field +0x194 holds the action points; d2_CheckActionBlocker compares the same field with the cost.
- GOLD uses accept action 0 through DIVORCE_ACCEPT. Loop flags 0x657c7.

### [Domizil cabinet busy dialog](machines/ui/ui-d2-domizil-kabinett-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- What the pending entry is (a running poison or spy action, by the contacts of the menu) is not visible in this file. The cost is in action points: gm_ModifyHealth changes field +0x194.
- The wait loop calls main_RunFrameLoop(0, 0x20007). Loop flags 0x677c7.

### [Domizil cabinet menu](machines/ui/ui-d2-domizil-kabinett-menu.md)

- The callee names follow the current C names: the VERGIFTEN handle opens d2_RunSpyCabinetDialog and the SPIONE_AUSSCHALTEN handle d2_ShowCabinetSpyDialog.
- Loop flags 0x67fff.

### [Domizil cannon menu](machines/ui/ui-d2-domizil-kanone-menu.md)

- GoldTL and GoldDETL only. Loop flags 0x67fff.

### [Domizil skill confirm dialog](machines/ui/ui-d2-domizil-skill-confirm-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The guard on yes models the disabled button (line 83); the click handler itself does not test it.
- Why kind 3 can never be confirmed is not visible here. Loop flags 0x677c7.

### [Domizil skill payment dialog](machines/ui/ui-d2-domizil-skill-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The ahm_ prefix and the float value are not explained by this file; the meaning of the service is unknown.
- Loop flags 0x677c7.

### [Dunkle Ecke evidence offers](machines/ui/ui-d2-dunkle-ecke-owner-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The order button exists only when the guard holds (lines 164 to 170); otherwise its id stays -1.
- The slots are polled every frame, so the list follows changes made elsewhere. GoldTL and GoldDETL only. Loop flags 0x677c7.

### [Ehrerbietung (homage) dialog](machines/ui/ui-d2-ehrerbietung-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The points are action points (+0x194): d2_CheckActionBlocker tests them and gm_ModifyHealth takes them off.
- GoldTL and GoldDETL at these addresses; GOLD has its own copy (0x005d96f0). Loop flags 0x677c7.

### [Entfuehrung (kidnapping) dialog](machines/ui/ui-d2-entfuehrung-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The henchman marker is byte 0x0c of the unnamed block at +0x17c of the entity record; its exact meaning is not named in the source.
- GoldTL and GoldDETL only. Loop flags 0x677c7.

### [Ernten (harvest) hover and order](machines/ui/ui-d2-ernten-hover.md)

- RELOC in GOLD (0x005b9f00), GOLDDETL (0x005a7c10) and GOLDTL (382 bytes).
- The handler keeps no variable of its own. The states name what the player sees after each call.
- Reading plant byte +0xd above 1 as grown and action 0x28 as harvest follows from the function name and the tooltip split. The two tooltip texts (pointers 0x14a555c and 0x14a5558 in GOLDTL) were not read.

### [Erpressung (blackmail) confirmation dialog](machines/ui/ui-d2-erpressung-victim-dialog.md)

- The roles follow from the packet: sender and +0x58 are the first argument, +0x5c the second, and he_StartDuellChallenge gives the first one the blackmailer's flag 0x100.
- Entities whose kind byte +2 is not 6 or 7 return 0 without a dialog.
- ui-d2-erpressung-dialog is the victim list that opens this dialog (d2_RunErpressungDialog).
- GOLD uses button action 0 for the first answer and a literal form name address.

### [Erpressung (blackmail) dialog](machines/ui/ui-d2-erpressung-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Bit 0x200 at +0x1c8 marks a person who is already being blackmailed (set by he_StartDuellChallenge). GOLD differs by 3 bytes in size and uses ERPRESSUNG_ macros for form and message. Loop flags 0x657c7.

### [Fest (feast at the residence) invitation](machines/ui/ui-d2-fest-invitation.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- In the guest list loop the right button test sits inside the branch that runs only when a dialog button action is pending (0x005c1f2c to 0x005c1f49), so a right click alone may not close that form; this reading follows the C body and the jump at 0x005c1f2e and was not confirmed by running the game.
- All frame loops use flags 0x677c7.
- GOLD (0x005b5fd0) and GOLDDETL (0x005a3d20) have the same size, 2753 bytes; not compared.

### [Fight and cannon screens](machines/ui/map-ui-combat.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [File selector dialog](machines/ui/ui-d2-file-selector.md)

- The loop tests main_RunFrameLoop before the body, so inputs are read one frame after they occur.
- GOLD (0x005d3600, lines 48-124) has the same flow. It centers with d2_CenterTopLevelWindows, reads g_14673a0 for the right button and frees the form with d2_FreeWindowSlot.

### [Fire extinguish dialog](machines/ui/ui-d2-fire-extinguish-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The scan listed this file for a state write; it is the Handlung field pending_command_id (line 96), not dialog state.
- One frame is pumped with main_RunFrameLoop(0, 0x677c7) before the loop starts (line 62). GoldTL and GoldDETL only.

### [Floating stat text over a character](machines/ui/ui-floating-stat-text.md)

- The machine shows one slot. The speed field is a float. The model keeps it as an integer count of half units.
- If d2_CreateShowTxtElement returns -1 the slot stays without an element, still loses 0.5 per update and a new create is tried on the next update. The model does not show that failure.
- d3_ScheduleActionTimer does nothing when all 16 slots are in use.
- The ADDRESS comments in the two d3 files name GOLDDETL only. The GOLDTL addresses come from functions.tsv (both RELOC). GOLDDETL: d2_UpdateFloatingStatTexts 0x004bd180.
- d2_UpdateFloatingDamagePopups (GOLD 0x004cee20) is the GOLD version on the same slots. Its unstyled text is "-%i" where the other editions show the plain number.
- d2_UpdateFloatingDamagePopups (GOLD 0x004cee20) is the GOLD version on the same slots. Its unstyled text is "-%i" where the other editions show the plain number.

### [Fluch (curse) contact menu](machines/ui/ui-d2-curse-contact-dialog.md)

- Only the GOLD edition has this function (0x005d9c70). he_ApplyFluchEffect is not a dialog; the loop continues after it returns.
- Loop flags 0x67fff.

### [Fortune teller menu](machines/ui/ui-d2-fortune-teller-hud.md)

- The contact name says curse while the callee is named d2_RunBlutracheDialog (blood feud) in the current source. The callee orders a curse (action 0x9d), so the contact name is right.
- Loop flags 0x67fff.

### [Friedhof (graveyard) fog order dialog](machines/ui/ui-d2-friedhof-fog-dialog.md)

- The source header comment calls this an arena betting page. The strings and the 0x90 action show a graveyard order. The meaning of the two gauges is not named in the code.

### [Friedhof action menu](machines/ui/ui-d2-friedhof-actions.md)

- d3_TriggerFriedhofChatScript and d3_UpdateBuildingInteriorState run every frame. he_DispatchEntityInteractReturn runs before an owner contact is dispatched (line 63).
- The VERSICHERUNG (insurance) contact opens the death pact dialog.
- Loop flags 0x67fff.

### [Friedhof death pact dialog](machines/ui/ui-d2-death-pact-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The scan bound in the C body is written as g_entity_base + 0x188, which covers very few slots at stride 0x21c; the exact slot range was not verified.
- GoldTL and GoldDETL only. Loop flags 0x677c7.

### [Friedhof Gehilfe (graveyard helper) hire dialog](machines/ui/ui-d2-friedhof-gehilfen-dialog.md)

- The script name and argument format are the strings at 0x6a9714 and 0x6a9748, not read here.

### [Friedhof grave slot dialog](machines/ui/ui-d2-friedhof-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- While waiting for the server the dialog pumps main_RunFrameLoop with flags 0x20007 and then sets main_LoopFlags to 0x677c7 (lines 77 to 80).

### [Friedhof improve helper dialog](machines/ui/ui-d2-friedhof-upgrade-worker-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- A skill click for which d2_SendFriedhofUpgradeWorkerCmd returns 0 leaves the dialog open; that case has no transition because nothing changes.
- The names of skills 1, 2 and 4 are not in this file. Which season number 2 is depends on gm_GetSeason. Loop flags 0x677c7.

### [Friedhof interior menu](machines/ui/ui-d2-friedhof-interior-hud.md)

- Loop flags 0x67fff.

### [Friedhof seance menu](machines/ui/ui-d2-friedhof-seance-menu.md)

- Unlike the other menus this one does not call d2_ClearStatusTextSlots first. GoldTL and GoldDETL only. Loop flags 0x67fff.

### [Friedhofskapelle menu](machines/ui/ui-d2-friedhof-kapelle-menu.md)

- d3_TriggerFriedhofChatScript runs every frame and he_DispatchEntityInteractReturn every frame in which the contacts are registered.
- Loop flags 0x67fff.

### [Full screen fade overlay](machines/ui/ui-d2-screen-fade-overlay.md)

- d2_TickFadeOverlays and d2_CreateOverlaySprite are the GOLD builds of d2_SweepFadeOverlays and d2_StartScreenFade. GOLD passes 1 instead of 0 as the second texture load argument.
- With neither flag 1 nor 2 set the opacity is never assigned in d2_UpdateScreenFade; no such caller was looked for.
- main_RunFrameLoop.c:475 calls the sweep only when the render branch was skipped and d2_InsideBuildingActive is set.

### [Game options screen](machines/ui/ui-d2-game-options.md)

- Control ranges: game speed 0 to 0xa0, mouse speed 0 to 500, scroll and camera speed 0 to 100.
- When the panel layout changed outside the town view only the option value is stored; the form is hidden but no panels are rebuilt.

### [Gebaeude options panel](machines/ui/ui-d2-gebaeude-optionen-dialog.md)

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x005c3f10; the dispatch agrees with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Guards combine the conditions under which an option is added to the list (0x005c4160 to 0x005c4494) with the click test; the click handlers themselves only compare control ids.
- The stranger view also needs prototype kind other than 1; the tech tree needs kinds other than 3 and 0x21; the 0x17a6 item needs kind other than 0x10. These prototype kinds are not modelled as variables.
- The scan listed this file for a state write; no persistent dialog state exists besides the rebuilt handle set.
- Loop flags 0x657c7. Tutorial input 0x10 is dispatched on open and close for an own building.

### [Gebaeude purchase offer dialog](machines/ui/ui-d2-sell-gebaeude-dialog.md)

- NEAR_MATCHING in GOLDDETL and GOLDTL, no GOLD row in functions.tsv although the C file has a REBREW_GOLD block. All transitions were read from the GOLDTL listing and decompile of 0x005c35d0 (586 bytes). The control flow equals the C body.
- The function name says sell, but the checks (gm_CanBuildBuildingType for the local player, the local player's funds, the owner as message subject) show the local player as the bidder.
- The reject text address differs by edition according to the C file: GOLDTL 0x14ab29c, GOLDDETL 0x14501fc, GOLD 0x144013c.

### [Gegenspionage (counter espionage) order](machines/ui/ui-d2-gegenspionage-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The rank to subordinate mapping (lines 60 to 74) is a lookup embedded in this function.
- The frame loop key is gm_HandleGegenspionage, not this function (line 128). Loop flags 0x657c7.

### [Geldleihe (money lender) loan dialog](machines/ui/ui-d2-loan-dialog.md)

- Transitions were read from the GOLDTL native code (function status NEAR_MATCHING); the C body in the repository agrees with the native control flow where it was compared.
- A radio group is created only for 1, 2 or 3 rows. With 3 or more credits only the second button is created.
- Each row shows text 0x18d6 with the credit fields +0xb4, +0xc0 and the string at +0xc4.
- Despite its name d2_AcceptLoanOffer repays the selected credit: after a yes or no question (text 0x18d5) the amount at +0xb4 moves from the borrower to the lender and the credit record is freed. The button text is the global g_14ab65c.
- Both buttons react only to button action 2.
- GOLDDETL address 0x005891a0; GOLD has no entry in functions.tsv.

### [Geldleihe Wechsel dialog](machines/ui/ui-d2-geldleihe-wechsel-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Scroll arrows (button actions 3 and 4) move the town and store lists by 0x4c pixels; they appear only with more than four rows (lines 252 to 294).
- GOLD has a larger body (2339 bytes, status SIZE_MISMATCH) behind the WECHSEL_ macros; this machine follows the GoldTL and GoldDETL body (RELOC) and the GOLD differences were not read.
- Loop flags 0x677c7.

### [Geliebte (lover) detail dialog](machines/ui/ui-d2-geliebte-detail-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The second button is disabled while the action record's f_bc is not in the past (lines 95 to 100); a click on a disabled button is assumed not to reach the loop.
- gm_ModifyHealth(-2) takes 2 action points (+0x194) from the player. What cm_RequestCopyEntityData(target, lover, 0xffffffdf, 1) transfers was not traced.
- Loop flags 0x677c7.

### [Geliebte (lover) room HUD](machines/ui/ui-d2-geliebte-hud.md)

- Loop flags 0x67fff.

### [Gesetz (law change) dialog](machines/ui/ui-d2-gesetz-dialog.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The C body uses confirm code 0 for GOLD and 2 for the other editions; only the GOLDTL value 2 was verified natively.
- When the action blocker refuses, button 2 does nothing and the form stays open.

### [Gesetzbuch (law book) dialog](machines/ui/ui-d2-gesetzbuch-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The per book constants (lines 56 to 79) are a lookup embedded in the function.
- A law kind outside 0..3 opens no info box (switch without default, line 111).
- Loop flags 0x677c7.

### [Gesetzbuch law info box](machines/ui/ui-d2-gesetzbuch-info-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Loop flags 0x677c7.

### [Gilde info room HUD](machines/ui/ui-d2-gilde-info-hud.md)

- Status text slots are cleared once before the loop (line 21). Loop flags 0x67fff.

### [Gildenkasse (guild treasury) dialog](machines/ui/ui-d2-gildenkasse-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The direction of cm_RequestMoveCredits(treasury id, player id, town, amount) and what gm_CheckEntityStock tests were not traced; the form text decides whether the player sees it as a withdrawal.
- Loop flags 0x677c7.

### [Graphics options screen](machines/ui/ui-d2-graphics-options.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The fog option is stored as 100 minus the slider value.

### [Graveyard grave entry](machines/ui/ui-d2-graveyard-dialog.md)

- The message text pointer is the global g_14b5f00; its wording was not read, the meaning 'grave elsewhere' follows from the gv_FindEntityGraveSlot test.

### [Graveyard grave picker](machines/ui/ui-d2-graveyard-picker-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Status SIZE_MISMATCH in all editions. The native control flow of GoldTL 0x0058bb10..0x0058bfc4 was compared with the C body branch by branch and agrees: tab scan 0x58bcba, entry scan 0x58bd04, row scan 0x58bd55 (mode 0), button test 0x58be5e (mode 1), rebuild tests for bits 4, 2, 1 at 0x58bf30.
- Not verified: the exact stack slots of the DialogState fields and the content of the three populate functions (d2_PopulateBuildingSlotList is SIZE_MISMATCH, d2_PopulateHireCandidateRows NEAR_MATCHING), so what the tabs, entries and rows stand for in game terms is taken from the form name and callers only.
- With neither callback nor result a final click has no effect.
- Loop flags 0x677c7.

### [Graveyard helper picker: info pane refresh](machines/ui/ui-d2-hire-candidate-rows.md)

- Read from GOLDTL native code (status NEAR_MATCHING). Verified anchors: row filter cmp [edx], -1 at 0x0058b486, button id reset at 0x0058b4e6, slot empty test at 0x0058b7ff, gm_LookupEntityRecordById at 0x0058b83a, picker_mode == 1 test at 0x0058b92d, d2_AddWindowTextButton at 0x0058b96c and the store at 0x0058b977.
- The row layout between 0x0058b4e6 and 0x0058b7ff was not read instruction by instruction. Its description follows the C body (d2_PopulateHireCandidateRows.c:139-187).
- action_button = 1 stands for 'holds a control id'. The real value is the id returned by d2_AddWindowTextButton.

### [Graveyard rent menu loop](machines/ui/ui-d2-rent-a-grave-menu.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.
- The meaning of the value 3 in *s->x1c is not visible in this file.

### [Green message box](machines/ui/ui-d2-green-message-box.md)

- Unlike the modal box there is no hovered window test on the button actions.

### [GUI control slot lifecycle by kind](machines/ui/ui-element-lifecycle.md)

- d2_CreateElementCore is SIZE_MISMATCH in GOLDTL and GOLDDETL. The kind switch was read from the GOLDTL jump table at 0x00469bfc: kind 1 to 0x469ad0, 4 to 0x469af3, 5 and 8 to 0x469b7e, 17 to 0x469b45, all others to 0x469bf2. Field writes inside each case were taken from the C body.
- GOLD twin of the create path is d2_CreateGuiElement (0x0046cb10, status STUB, 608 bytes). Its C body shows the same kind switch with 0x2ec byte controls; it was not checked against the GOLD binary.
- In d2_DestroyGuiElement every kind case continues into the common tail (lines 103 to 148). The model shows the tail only on the default row.
- d2_DestroyGuiElement is the GOLD destructor (RELOC). The add-on editions call d2_DestroyElement, which was not read in this part.

### [GUI element destroy by control kind](machines/ui/ui-element-destroy.md)

- The Z order loop scans indices 0 to capacity - 2, so the test for the last index inside the loop can never be true.
- The names of kinds 4 and 0x41 are inferred from the teardown calls. control_kinds.h names only 9, 0x40, 0x43, 0x46 and 0x47.
- Same code in GOLDDETL (0x0045e930). GOLD uses a separate function, d2_DestroyGuiElement, which was not read here.

### [GUI window slot lifecycle](machines/ui/ui-window-lifecycle.md)

- d2_CreateWindow is NEAR_MATCHING in GOLDTL and GOLDDETL. The call order (three d2_CreateSurface calls, d2_ClearSurface, d2_AllocateElement, m_alloc, three d2_AddElementToWindow calls, m_alloc) was confirmed in the GOLDTL listing. Flag tests and field writes were taken from the C body.
- Flags seen in the body: 1 translucent (alpha 0.65, plus overlay surface with 0x1000), 4 border resource, 8 icon at the top left, 0x10 text storage, 0x20 two scroll icons at the right edge, 0x200 scrolling content, 0x1000 own background surface, 0x10000 effect surface.
- Small owners that only close their window and reset the stored id to -1: d2_CloseInventoryPanel (d2_CloseWindow), d2_CloseExpelWorkersWindow (GOLD, through d2_FreeWindowSlot) and d2_CloseAllEntityStatusPopups (32 ids, d2_CloseWindow).
- d2_CreateWindow returns the control id while d2_CloseWindow takes an index into the window table. How callers convert between the two was not traced.
- GOLD uses 0x3c4 byte records (d2_CloseWindow GOLD 0x00472cd0), the add-on editions 0x3cc bytes.

### [Guild level 2 action start](machines/ui/ui-d2-zunft-level2-start.md)

- The follow up dialog is documented in ui-d2-zunft-level2-dialog.

### [Handel suchen (raw material search) dialog](machines/ui/ui-d2-trade-search.md)

- No GOLDTL row exists for this function in functions.tsv.
- Prototype category 0x1f offers goods 0x293, 0x294, 0x295, every other category 0x225, 0x226, 0x227 (lines 81-98).
- The right button is only read in frames without a button action (else-if at line 253).
- When cm_SendCopyEntityData returns -1 the wait is skipped (line 236).

### [Handel suchen (search for trade) dialog](machines/ui/ui-d2-handel-suchen-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Status SIZE_MISMATCH in GoldTL and GoldDETL (GOLD is RELOC with its own body). The native control flow of GoldTL 0x0059ecc0..0x0059f187 was compared with the C body and agrees in call order, constants and branches.
- The meaning of the entity byte at offset 0x184 (scan from 0x7f4ca4 to 0x85a0a4 in steps of 0x21c) is not established; the worker voice call suggests the currently selected employees. The wording of the message at 0x14ab324 was not read.
- The running searches are counted per good from Handlung field 0xae (good id) and byte 0xac (count).
- Loop flags 0x677c7.

### [Handel/Transport panel (carts, storage and trade)](machines/ui/ui-d2-trade-inventory-panel.md)

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- GOLDDETL (0x0059d110) has the same size, 11948 bytes. GOLD carries the same panel as d2_RunTradeTransportPanel (0x005af320, 11961 bytes); neither was compared instruction by instruction.
- Unverified remainder: the per frame cart list rebuild and drawing (0x005bb30b to 0x005bbdd5, apart from the escort and route clicks), the button enable logic (0x005bbeb7 to 0x005bc052) and the address used for the return from d2_ShowNewCartDialog were read from the C mirror only and not checked against the disassembly.
- The destination button is the only button of the row outside cart management mode. For a foreign building the repair, new cart and sell buttons are hidden again every frame (0x005bd632).
- Two dispatch loops exist for the destination (0x005bd0a1 and 0x005bd177), chosen by gm_CheckEntityType of the target and of the current building; their bodies are the same in the C mirror.

### [Held right button hover latch](machines/ui/ui-d2-hover-latch.md)

- io_MiddleButtonHeld is misnamed: io_UpdateMouseClickState sets this flag (input state index 10) when the right button (index 9) stays down for more than 0xf ticks or moves more than 3 pixels.
- d2_HoverStartTime records when the latch was last dropped. No reader of it was found in the recovered C.

### [High office privilege entry](machines/ui/ui-d2-high-office-privilege-dialog.md)

- Which guild each grade 0x1e..0x21 belongs to is not named in this file; the Gildenkasse dialog pairs them with building categories 0x17..0x1a.
- The English names dismissal, discord and feud come from the callee names. Dismissal and discord fit the effect; the feud dialog raises the relation to the office holders instead (see amt-zunft-office-action).

### [History mission end dialog](machines/ui/ui-d2-active-history-mission-dialog.md)

- The dialog has no right click exit. The frame loop runs with flags | 0x80.

### [History mission wrap up](machines/ui/ui-d2-finish-history-mission-dialog.md)

- The C body is SIZE_MISMATCH in GOLDTL and GOLDDETL (394 bytes). The three result branches and all calls were read from the GOLDTL listing and match the C body.
- GOLD has no such function. Its d2_RunMissionDialog (GOLD 0x004b5c20) shows the three choices as buttons of form special\mission; see ui-d2-mission-dialog.
- What the flag in system message 10 (field +0x10) means to the receiver was not traced.

### [Hit result log box](machines/ui/ui-d2-deal-summary-log.md)

- The table name d2_KanoneHitTable and the function name disagree on what is listed (hits or deals). Wording follows the table name and the text selection by a float threshold of 25.0, which fits damage. Treat the game meaning as likely, not proven.
- Wording: entry kind 1 with value above 25.0 uses 0x4073, kind 1 otherwise 0x4072, other kinds 0x4071.
- d2_DealSummaryDirty is set while a pending row is processed and cleared before every return.

### [Holzfaeller interior HUD](machines/ui/ui-d2-holzfaeller-interior-hud.md)

- Zielscheibe (target) and Strohpuppe (straw dummy) open the same worker training dialog.
- Contact handles are kept from the last frame in which bit 0x200 was set, so the guard on the click transitions is slightly stricter than the code.
- d3_UpdateBuildingInteriorState and d2_HandleErnten (harvest) run every frame. Loop flags 0x67fff.

### [Host a network game (GOLD)](machines/ui/ui-d2-host-network-game.md)

- The function exists in GOLD only (RELOC, 370 bytes). The add-on editions host through d2_RunLoadNetworkGameDialog and related menu code.
- Reading client mode flag 0x10 as hosting is inferred from this function only.

### [HUD visibility switch](machines/ui/ui-d2-hud-visible-flag.md)

- The buttons are family tree, ranking, city statistics, inventory, player statistics, message filter, one unused button, city map, compass and player title.

### [Image cross fade element (GOLD)](machines/ui/ui-d2-image-crossfade-gold.md)

- The creator of kind 0x44 elements was not found by searching the recovered C, so the start value 0 is an assumption.
- The address 0xf8abc8 is cleared at the end; its name is unknown and 'running fade marker' is inferred from that use.

### [Info panel slot (right side panel)](machines/ui/ui-d2-info-panel-open.md)

- The four panel states all store a form id in d2_InfoPanelFormId. Which panel it is follows from the function that created it.
- Line numbers of d2_OpenPersonInfoPanel are for the GOLDTL body (lines 132-174).

### [Input field creation](machines/ui/ui-d2-input-field-open.md)

- Line numbers are for the GOLDTL body (lines 133-194).

### [Input field key handling](machines/ui/ui-d2-text-input-keys.md)

- The C body is SIZE_MISMATCH in all editions. The key switch was read from the GOLDTL jump table at 0x00474714 (scancode minus 1, range 0x57): 1, 59 to 68, 87 and 88 go to the common tail, 14 to 0x47433a, 15 to 0x474426, 28 to 0x474364, all others to 0x47461e.
- For numeric fields the code converts the stored number to text before appending (call at 0x00474663) and back to a number in the common tail (call at 0x004743c5). The two callees are unnamed in the listing and are _itoa and atoi in the C body.
- The maximum length is field +0x18 for text fields (flag 1) and byte +0x24 otherwise.

### [Interface repair list per screen page (GOLD)](machines/ui/ui-d2-gold-dirty-rect-pages.md)

- GOLDTL has no page lists. Its d2_AddDirtyRect keeps one list with an owner per entry, which matches GOLD d2_QueueDirtyRect (0x00468fa0) with the list at 0x006ed9a0.
- d2_Open allocates 0x3000 bytes for each page list (text d2:d2_RedrawInfo2 for the second). That is 768 entries of 16 bytes.
- The meaning of the skipped area is inferred from its use. Only d2_Open, cut_ExecuteCutscene, d2_InitScreenControls and d2_ShowAmountDialog were seen to touch it.

### [Interrogation privilege, mode 2](machines/ui/ui-d2-verhoer-mode2.md)

- The bits of the status codes are not decoded here.
- ui-d2-verhoer-dialog documents the sibling d2_OpenVerhoerDialog with office group 4.
- Field +0x194 holds the action points; he_StartDuellChallenge takes 4 of them when the mode is not 0.

### [Inventory panel item slot](machines/ui/ui-d2-inventory-item-slot.md)

- GOLDTL 0x005c5e70 and GOLDDETL 0x005a80f0 are SIZE_MISMATCH. The call sequence, the slot table bounds (0x776c64 to 0x776c94), the kind 9 exclusion and the six slot limit were read from the native body and agree with the C.
- Item prototype kind 9 is excluded from the buttons; its meaning is not named.
- The tooltip strings are "%s~ %li %s" on refresh and "%s~ %li St" on creation.

### [Kanone (cannon) aiming screen](machines/ui/ui-d2-kanone-ui.md)

- Status RELOC in GOLD, GoldTL and GoldDETL. The GOLD body is 25 bytes longer (2501 against 2476); line numbers follow the GoldTL body and the GOLD difference was not examined.
- Per frame details are separate machines by another author: ui-d2-kanone-camera-drag, ui-d2-kanone-shift-ramp and ui-d2-kanone-dialog-controls.
- The names of the three ammunition types are not in this file. That ammo follows the clicked button is assumed from d2_SwitchKanoneMode(obj, S, res, 0/1/2, flags); the callee was not read here.
- d2_ActiveCannonUiState remembers aim rotation and ammunition per cannon id and is reset when another cannon is opened (lines 250 to 258). The selected ammunition is clamped to the control maximum f_dc (line 307).
- Main loop flags 0x2656c7. The loop can also end through any other close request; that path is not modelled as an extra event.

### [Kanone (cannon) fire trigger](machines/ui/ui-d2-kanone-fire-input.md)

- d2_CheckKanoneFireInput is RELOC in GOLD (0x0057f8e0), GOLDDETL (0x0056dc50) and GOLDTL.
- The reset of field +0x7c is in d3_UpdateCannonAimCamera (SIZE_MISMATCH in all editions, GOLDTL 0x00587a50). The GOLDTL listing was read for that part only: flag test at 0x00587d87, compare of +0x78 plus 0x54 with +0x6c at 0x00587da4, flag and shot time cleared at 0x00587db4 and 0x00587db7. The rest of that function was not read.
- No writer that sets d2_KanoneFireKeyPending was found in the C sources. The key that sets it is unknown.
- The unit of the cannon clock (+0x6c) was not established.

### [Kanone camera mouse drag latch](machines/ui/ui-d2-kanone-camera-drag.md)

- The C body is SIZE_MISMATCH on all three client editions. The latch logic was read from the GOLDTL bytes at 0x0058765b to 0x0058772c and agrees with the C.
- A latch value other than 0 or 1 falls through to key and edge steering (0x005876d6). No such value is written here.
- After every unlocked frame the pitch is clamped to -pi/12 .. pi/4 (floats at 0x665f18 and 0x665f14, values read from the binary) and the pitch speed is zeroed when the clamp applied. Yaw is wrapped with fmod 2 pi.
- The writer of the lock field +0x7c was not traced. It lives outside this file.

### [Kanone dialog control gates](machines/ui/ui-d2-kanone-dialog-controls.md)

- Line numbers refer to the GOLDTL and GOLDDETL body (second half of the file). GOLD differs only in the window stride 0x3c4 and a 16 bit width read. All three editions are RELOC.
- The level slider (element f_b0) is clamped to f_e0 from gm_GetArtilleryLimits (lines 195 to 199).
- The refresh also fills three gauges (weather strength, d2_CalcKanoneProgress, ammunition stock) and saves the slider level, percent, ammunition type and the three fields +0x10, +0x14, +0x18 to the globals g_9a9214, g_9a9218, g_9a921c, g_9a9208, g_9a920c, g_9a9210 (lines 265 to 270).
- The ammunition switch itself (f_a0 writes) is in d2_SwitchKanoneMode and d2_RunKanoneUI and is not modelled here.

### [Kanone shift key ramp](machines/ui/ui-d2-kanone-shift-ramp.md)

- Native: value += dt * 0.8 (float at 0x662948) with the key down, value -= dt * 1.6 (float at 0x665f50) otherwise, then clamped to 0.0 .. 1.0. The float values were read from the GOLDTL binary.
- d2_UpdateKanoneDialog.c:216 enables the fire button only when f_20 <= 0.01f. fire_allowed here is that single condition; the other conditions are in ui-d2-kanone-dialog-controls.
- What the ramp drives besides the fire button was not traced. Other readers of +0x20 are outside these two files.

### [Kerker cell menu loop](machines/ui/ui-d2-kerker-zelle-menu.md)

- The handles kidnap, ransom and escape keep their last registered value when their condition turns false, so a stale handle can still match. The guards model the normal case where the entry is currently registered.
- Only a GOLDTL address is recorded for this function.

### [Kerkerplan dialog](machines/ui/ui-d2-kerkerplan-dialog.md)

- GOLDTL and GOLDDETL are NEAR_MATCHING, GOLD is SIZE_MISMATCH. The GOLDTL decompile of 0x005aceb0 shows the same control flow as the C body: slot walk from 0x7f4ca0 to 0x85a0a0 in steps of 0x21c.
- GOLD passes the form name by address 0x62bffc and walks g_slot_table according to the C source. The GOLD native code was not read.

### [Kidnapping action start](machines/ui/ui-d2-entfuehrung-start.md)

- Action kind 0x3c is the Entfuehrung (kidnapping) and kind 0x3d is the held victim, see the actions slice.
- The prisoner test reads byte +0x1b1 of the victim record, the block counter that cm_SendBlockCharacter raises while a character is jailed or held captive.

### [Kirche donation dialog](machines/ui/ui-d2-kirche-spenden-dialog.md)

- GOLD uses g_slot_table, form name g_62beb8 and d2_UpdateWindowSpriteBounds through macros. The control flow in the C body is shared by all three editions (all RELOC).

### [Kirche menu loop](machines/ui/ui-d2-kirche-menu.md)

- The click dispatch at line 55 only tests e+0x27 against gm_LocalPlayerSlot, while registration at line 36 also needs e+0x27 != 0xffff. For an unowned church the handles keep their old values. The guards model the registered case.
- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.

### [Kreditfreigabe dialog](machines/ui/ui-d2-kredit-freigabe-dialog.md)

- GOLD.d2_RunKreditFreigabeDialog.c holds the same body with the GOLD address. GOLD accepts on button action 0 and reads tables by fixed address.
- This dialog does not call d3_EndCameraAndUiMode. Its caller d2_RunKreditGeberDialog keeps running.

### [Kreditgeber dialog](machines/ui/ui-d2-kredit-geber-dialog.md)

- GOLD accepts button action 0 instead of 2 (KREDIT_ACCEPT) and uses d2_DrawWindowFrame, d2_GetWindowChildByIndex and d2_AddSpinControl. GOLD.d2_RunKreditGeberDialog.c holds the same body with the GOLD address.
- The loop calls main_RunFrameLoop before the first rebuild, so the list appears after the first frame.
- In the dirty state the rebuild and the button test run in the same frame. A button press in that frame is tested against the fresh rows.

### [Label first draw mode](machines/ui/ui-d2-label-redraw-mode.md)

- Native: cmp edi, 2 at 0x0046a994 and the store of 1 at 0x0046a999.
- The hidden modes (0 or less) are set by other code and are not modeled here. What else reads the fresh mark was not traced.

### [Lageroptionen (storage options) dialog](machines/ui/ui-d2-lager-options.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- Storage objects of type 0x116 have a single slot axis and use texts 0x104 to 0x107 and the plain production slot grid; type 0x2a has two axes (limits at prototype bytes +0x240 and +0x241, single axis limit at +0x242).
- When capacity is at level 3 and both axes are full, both buttons are removed and text 0x112 is shown instead.
- Each payment waits in a cm_StepCommandQueue loop for the command status; the paid amount is also added to player table entry field +0x50.
- The C body in the repository mirrors the native code and carries GOLDDETL addresses (0x005a05a0) beside the GOLDTL ones. GOLD has no entry in functions.tsv.
- capLevel is not advanced here; it rises when the building action completes.

### [LAN server browser (multiplayer join)](machines/ui/ui-d2-server-browser.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The meaning of announcement states 0x3f and 0x7f (open lobby and saved game in progress) is inferred from how each is filtered and from the savegame lookup; the sender side was not read.
- The coat of arms resource is _STADTWAPPEN_<TOWN> with _STADTWAPPEN_BERLIN as fallback.
- GOLD (0x00532e10) is 1739 bytes, GOLDTL and GOLDDETL 1771; the difference was not analysed.
- The main menu and the multiplayer menu that call this browser are not covered by this machine.

### [Law target dialog dispatch](machines/ui/ui-d2-law-target-dialog-dispatch.md)

- The C body is SIZE_MISMATCH in GOLD (0x005c4250), GOLDDETL (0x005b1e70) and GOLDTL (75 bytes). The GOLDTL listing was read: null test at 0x005d0467, gm_GetBuildingCategorySlot at 0x005d0477, tail jump at 0x005d048c, dialog call at 0x005d04a1. It matches the C body.
- GOLD calls am_RunBuergermeisterUpgrade as the zero returning helper according to the C body. The GOLD listing was not read.
- Which building categories have a slot was not traced, so the game reason for skipping the dialog is unknown.

### [Law target select dialog](machines/ui/ui-d2-law-target-select-dialog.md)

- The slot pointer is stored at 0x005d03e4 before the callback test, so the function also returns the last picked slot when a callback is used and the dialog is later closed by a right click.
- Candidate collection read from native: word rec+0x25 (0x005cff5e), word rec+0x27 if different (0x005cff7c), category 1 or 2 slots with field +0x170 equal to rec (0x005cffde), categories 4 to 9, 11 to 14, 16 and 18 to 22 slots with field +0x16c equal to rec (0x005d004d). The row construction between 0x005d0158 and 0x005d036d was checked by its calls and branches, not every operand.
- Disabled rows (filter failed but filter word 0 nonzero) stay outside the radio group. Whether their buttons can still produce a button action was not traced.
- GOLDDETL (0x005b1930, NEAR_MATCHING) was not read. No GOLD entry exists.

### [Load network game dialog](machines/ui/ui-d2-load-network-game-dialog.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD (520 bytes), GOLDDETL and GOLDTL (513 bytes). GOLD reads the hover parent and windows through fixed addresses.
- A left press that hits no slot skips the rest of the frame body with continue.

### [Loading progress overlay](machines/ui/ui-d2-progress-overlay.md)

- GOLD keeps a copy of the screen and blits it back instead of clearing through Direct3D, and it has no fade; the gauge logic is the same.
- d2_UpdateSceneLoadProgress is a second, simpler reporter for d2_SetProgressPercent: mode 0 maps a * 70 / (b * 2) + 10, mode 1 maps the same plus 0x2d and skips the call when the percent did not change (d2_SceneLoadProgressLastPct).
- If the gauge cannot be created the call only counts the step.

### [Lobby chat input toggle](machines/ui/ui-d2-net-lobby-setup-chat-input.md)

- The text is copied into a 0x48 byte stack buffer with strcpy before the control is cleared.
- In the inactive state a selected control is tested before the Enter key (0x00592b59).

### [Lobby chat target selection](machines/ui/ui-d2-net-lobby-setup-chat-target.md)

- The loop that clears the other rows runs from 0x00592ece to 0x00592ef7.
- The selection is reset to -1 on entry to d2_RunNetLobbySetup (0x0059273e). A list refresh after a scene change does not reset it in this function.

### [Loesegeld dialog](machines/ui/ui-d2-loesegeld-dialog.md)

- The file comment calls this the recruitable thief offer. The code checks actions 0x3e (ransom) and 0x3d and text ids 0x19c4 to 0x19c9. The reading as a ransom dialog follows the function name and the caller d2_RunKerkerZelleMenu (contact_LOESEGELD).
- GOLD uses g_slot_table and renamed form helpers through macros. All three editions are RELOC.

### [Main menu screen](machines/ui/ui-main-menu.md)

- The teardown test reads main_MenuMusicTrack, not the local roll. With music disabled the global keeps whatever value it had before the call. The model treats it as 0 in that case.
- The click tests run in a fixed if/else order: New Game, Tutorial, Create Save with INI, Create Save for Network, Load Game, Network, Graphics Options, Sound Options, Game Options, Quit, Check Textfile, Credits. Button ids that were not created stay -1 and never match because the dispatch requires d2_CurrentElementId != -1.
- In save tool mode the Game Options button (slot 4) is still created first and the Create Save with INI button is added on the same slot. The radio group then lists New Game, Load Game, Tutorial, Network, Game Options, both Create Save buttons, Credits and Quit, so Check Textfile is clickable but not in the group. How the two buttons on slot 4 overlap on screen depends on d2_AddMainMenuButton, which was not read here.
- Button labels come from text pointers at fixed addresses (GOLDTL 0x14ac4ac and others, GOLDDETL 0x145140c and others). The function exists in GOLDTL (0x0053a400) and GOLDDETL (0x00521c00) only.

### [Market square object clicks](machines/ui/ui-d2-market-square-objects.md)

- RELOC in GOLDTL and GOLDDETL (0x00588840, 734 bytes). No GOLD row exists for this function.
- The opened panels run inside the call. The states for them stand for the time the callee is on screen.
- The glosses of the stall names are translations of the object names. The goods actually offered by panels 0x92 to 0x97 and 0x2db were not read.

### [Market square object clicks](machines/ui/ui-d2-marktplatz-click-dispatch.md)

- functions.tsv lists this function for GOLD only; no GOLDTL or GOLDDETL row exists under this file.
- The three contact_MARKTFLECKEN objects are registered only when the active town is named Nuernberg.
- The clicked variable stands for the string compares against sv_ClickedObjekt.

### [Meisterbrief dialog dispatch](machines/ui/ui-d2-open-meisterbrief-dialog.md)

- Same code in GOLD 0x005c3350 and GOLDDETL 0x005b0f80 (all RELOC, 437 bytes).
- Mode names 0x10 to 0x50 are the native constants. The labels describe the called dialog; which game situation prototype classes 5 and 9 stand for was not resolved.

### [Meisterbrief request dialog](machines/ui/ui-d2-confirm-meisterbrief-dialog.md)

- Same code in GOLD 0x005c2900 and GOLDDETL 0x005b0540 (all RELOC, 593 bytes).

### [Meisterliste form builder](machines/ui/ui-d2-meister-liste-dialog.md)

- Despite the Run name this function has no frame loop. d2_MeisterListeRows is also referenced by d2_InitMeisterListeDialog.c and d2_OpenPlayerStats.c, which are not covered by this machine.
- Only GOLDTL and GOLDDETL addresses exist for this function.

### [Meisterpruefung dialog](machines/ui/ui-d2-meisterpruefung-dialog.md)

- The button handling does not look at the page. With a pending exam and a grade of at least 1.0 the confirm action still sends a second action 0x26.
- GOLD (0x005970d0, 1296 bytes) is SIZE_MISMATCH against this C body and was not read. The C macros say GOLD confirms on button action 0 and uses d2_AddWindowSlider. The machine describes GOLDTL and GOLDDETL (RELOC).

### [Message box dialog](machines/ui/ui-message-box.md)

- The frame loop mode is main_LoopFlags with bits 0x38 cleared, or 0x717c6 when flag 0x08 is set.
- Which button writes d2_DialogButtonAction 1 or 2 is decided by the button's flag bit 0x10 in d2_UpdateRadioGroup (Enter) and by the click handling in the frame loop.
- functions.tsv lists d2_ShowMessageBox for GOLDTL (0x004e6eb0) and GOLDDETL (0x004d3650) only. The file keeps a REBREW_GOLD branch for the control kind test, but no GOLD address row exists for this function.

### [Message filter dialog](machines/ui/ui-d2-message-filter-dialog.md)

- The loop calls main_RunFrameLoop first, so a close request made during the last frame is applied on the next loop pass only if the loop runs again. The apply step sits inside the loop body.
- Only GOLDTL and GOLDDETL addresses exist for this function.

### [Message filter mask bits](machines/ui/ui-d2-message-filter-mask.md)

- d2_TestTutorialFlag exists only in the GOLD list (0x00575900) and reads g_6f263c, the GOLD address of the same mask. The name is the project's; the function is the reader of the filter bits.
- What each of the nine message types is was not established here. See ui-d2-message-filter-dialog for the check boxes.

### [Mine interior HUD loop](machines/ui/ui-d2-mine-interior-hud.md)

- The handles keep their last value when bit 0x200 turns off. The guards model the registered case.

### [Mission assignment dialog](machines/ui/ui-d2-mission-assignment-dialog.md)

- GOLD only (0x004b3d50, RELOC).

### [Mission briefing dialog](machines/ui/ui-d2-mission-briefing-dialog.md)

- The loops pass handler 0 to main_RunFrameLoop and ignore its return value, so d2_DialogCloseRequested and right clicks do not end this dialog.
- Only GOLDTL and GOLDDETL addresses are recorded in the C file. functions.tsv also lists a GOLD RELOC entry at 0x004b5460.

### [Mission choice dialog (GOLD)](machines/ui/ui-d2-choose-mission-dialog-gold.md)

- GOLD only (0x004b4040, RELOC). The add-on editions use d2_RunChooseMissionDialog (machine ui-d2-choose-mission-dialog).
- The back entry (text 0x7e) is added to the radio group. Its button action is expected to be 1, which the code treats as cancel; the form file was not read.
- If button action 0 arrives on a control that matches none of the seven ids, the else branch at line 80 still calls d2_ChooseMission with the previous gm_SelectedMissionIndex.

### [Mission end dialog](machines/ui/ui-d2-mission-dialog.md)

- When no job is found the code still calls d2_RunMissionBriefingDialog with a null spec.
- b_ok starts at -1 and is only assigned when level is 0 to 3, so the next mission button cannot match otherwise.
- GOLD.d2_RunMissionDialog.c (GOLD 0x004b5c20) has the same body. Only include order and the cast in the main_ExitToGameLoop call differ.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set. The loop can also end for reasons inside main_RunFrameLoop that this file does not show.

### [Mission pick with multiplayer warning](machines/ui/ui-d2-choose-mission-warning.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Only GoldTL has this function (0x0053cf30).
- Loop flags 0xc6.

### [Mission start menu](machines/ui/ui-d2-choose-history-menu.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Only GoldTL has this function (0x0053e020).
- The unsigned byte 0xff stored for the default item reads back as -1 through the signed gm_SelectedMissionIndex (line 121).
- Quirk kept from the code: when d2_RunParentProfessionSelection fails, accepted_selection stays nonzero and the menu still closes as accepted (lines 144 to 173).
- Loop flags 0xc6.

### [Modal dialog run loop](machines/ui/ui-dialog-loop.md)

- main_RunFrameLoop is RELOC in GOLDTL and GOLDDETL and a stub in GOLD (0x005309d0). The GOLD loop was not read.
- d2_ProcessMouseInput is SIZE_MISMATCH. The write of d2_DialogButtonAction was read from GOLDTL 0x00474f2a..0x004750fc and matches the C body.
- d2_ChoosePlayerCount stands in for the dialog side of the protocol. Every d2_Run* dialog repeats lines 51 to 80 with its own form and buttons.
- Button action codes used by the dialogs: 1 is cancel in all editions, the accept code is 2 in GOLDTL and GOLDDETL and 0 in GOLD (see the *_ACCEPT macros in the dialog files).
- A call with handler 0 never touches the stack and always returns 1 (main_RunFrameLoop.c:289). Fade loops and command waits use it.
- The frame mask (flags) selects what a frame does: 1 game actions, 4 mouse, 0x40 3D scene, 0x80 2D render and present, 0x100 building camera, 0x2000 hotkeys and pause menu, 0x10000 no cutscenes and no round end. Common masks are 0x677c7 (dialog over the world) and 0x24087 (menu).

### [Modal message box](machines/ui/ui-d2-message-box.md)

- The frame mask is main_LoopFlags without bits 0x38, or 0x717c6 with flag 8.
- Only GOLDTL and GOLDDETL addresses exist for this function.

### [Modal message box](machines/ui/ui-d2-modal-message-box.md)

- Button actions count only while d2_HoveredWindow is the text window of the box; the Escape key works regardless.
- Callers in this slice pass flags 0 for an information box, 1 or 0x101 for a yes/no question and test the result for nonzero. Bit 1 is not tested inside this function; the buttons come from the text markup.

### [Mouse overlay animation slot](machines/ui/ui-d2-overlay-animation.md)

- Most dialogs in this slice call d2_SetOverlayAnimation(0, 0) when they open, which drops any drag overlay and resets the cursor.
- d2_AllocAnimationSlot can itself return -1; that case would leave the machine in the no overlay state and is not modelled.

### [Network lobby setup screen](machines/ui/ui-d2-net-lobby-setup.md)

- GOLDTL 0x005926f0 is SIZE_MISMATCH. Every transition was read from the GOLDTL listing.
- Within one frame the order is: chat input, connection-lost test, ready poll, button dispatch, reset of d2_DialogButtonAction, scene-changed check. A lost connection or an all ready poll skips the button dispatch.
- The ready variable assumes the host applies each toggle request. The code copies entry field +4 after the command finished and does not check the command status.
- The edit button toggles ready off first when ready is set (0x00592cf5), then tests the field again before opening the editor.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set.
- GOLD (0x0058a1e0) and GOLDDETL (0x005783a0) are also SIZE_MISMATCH and were not read. The C file lists different data addresses for them through ADDR_ macros.

### [New cart purchase dialog](machines/ui/ui-d2-new-cart-dialog.md)

- The confirm action code is 0 in GOLD and 2 in GOLDTL and GOLDDETL. GOLDDETL (0x0059c180) has status NEAR_MATCHING; GOLDTL and GOLD match, so the C body was used.

### [New game, mission and network screens](machines/ui/map-ui-session.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [New game: choose city](machines/ui/ui-d2-choose-city-dialog.md)

- The C body has status NEAR_MATCHING (GOLD: SIZE_MISMATCH). The transitions were read from GoldTL 0x0053ed60 and agree with the C body unless a note says otherwise.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The load part before 0x0053f1a0 was checked against the C body only by its call order; its src refs use the function address.
- After the opponents dialog returns, the code tests the button action and current element again (0x0053f34a), so a click that ended that dialog can count as the first row button. The model returns to browsing.
- Loop flags 0x10d6. On exit both forms, the tower object and all city markers are destroyed.
- GOLD uses accept action 0 and absolute addresses for the strings (C lines 61 to 96).

### [New game: city choice entry points](machines/ui/ui-d2-new-game-city-entry.md)

- d2_StartLocalSessionSetup has no GOLD row in functions.tsv.
- d2_ChoosePlayerCount was not read.

### [New game: difficulty menu](machines/ui/ui-d2-choose-intro-menu.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The form is the same resource as the character intro dialog (str_menu_choosecharacter_intro).
- Accept in the same frame as Esc wins: result is set to 0 first and to 1 afterwards (lines 60 to 81).
- GOLD uses accept action 0.

### [New game: distribute talent points](machines/ui/ui-d2-choose-talent-dialog.md)

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x0053b1b0; it agrees with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Natively the plus test is only pool > 0 (0x0053b5eb) and the minus test is value above the minimum table entry (0x0053b61d). The limits of 126 are enforced by disabling the buttons during redraw (0x0053b44c).
- Enter (scancode 0x1c) also accepts, but only in a frame with a button action, and without testing the pool (0x0053b4eb).
- Accept mapping, jump tables 0x0053b688 and 0x0053b69c: favoured talent 0 to 4 gives setup byte 0 = 0x1c, 0x31, 4, 0x37, 0x10 and setup byte 1 = 0x1c, 0x25, 4, 0, 0x49.
- Loop flags 0x12d6. GOLD uses accept action 0.

### [New game: history wizard](machines/ui/ui-d2-choose-history-dialog.md)

- The C body has status SIZE_MISMATCH. The transitions were read from GoldTL 0x0053dc20 and agree with the C body unless a note says otherwise.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Quirk kept from the code: after a failed parent selection the local again is still nonzero, so Esc or a right click in the resume state returns nonzero and sets bit 8 of gm_ClientModeFlags (0x0053df2d, 0x0053dfea).
- The retry paths read d2_CurrentElementId again before the mission dialog opens, so the speed flag is set from whatever control was clicked last.
- GOLD and GoldDETL share the structure. GOLD uses accept action 0 and a byte sized scroll mode global (C lines 36 to 77).
- Loop flags 0xc6.

### [New game: mission list](machines/ui/ui-d2-choose-mission-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The loop passes main_LoopFlags unchanged to main_RunFrameLoop.
- The file also holds 63138 bytes of layout padding data after the function; it is not code.
- d2_RunChooseHistoryLevelDialog registers this function's address as its frame loop key.

### [New game: opponent starting bonus](machines/ui/ui-d2-choose-opponents-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- There is no cancel path: every exit stores the values (lines 98 to 100).
- GOLD has status SIZE_MISMATCH and uses accept action 0; this machine follows the GoldTL and GoldDETL body (RELOC).

### [New game: player data wizard](machines/ui/ui-d2-choose-player-dialog.md)

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x0053d490.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- On exit the five values are written back to the Network section of the game ini (keys Name, Familienname, Wappen, Geschlecht, Glauben).
- A redraw flag is set on every step change; the redraw shows list items 0 to step and hides the rest.
- Callers: d2_RunChooseHistoryDialog and d2_RunChooseHistoryMenu, both with a1 = 0.

### [New storage slot dialog](machines/ui/ui-d2-room-slot-dialog.md)

- The button texts take the argument 0x1f40 (8000). The caller acts on the return value. This function sends no command.
- GOLD, GOLDDETL and GOLDTL are RELOC. The source has no edition differences besides the function address.

### [Next mission level dialog](machines/ui/ui-d2-choose-history-level-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- No right click, Esc or cancel handling exists in this loop.
- The frame loop key is the address of d2_RunChooseMissionDialog, not of this function (lines 70 and 107).
- The simulator does not block disabled items; the game disables their controls with d2_SetElementEnabled.

### [Office candidate vote prompt](machines/ui/ui-d2-office-candidate-election.md)

- GOLD only (0x004dab50, RELOC).
- The loop passes d2_RunCouncilVoteDialog as the frame handler, not its own address.
- The unit of the 0x5dc gauge duration is defined by d2_UpdateProgressBar (ui-progress-bar-countdown).

### [Office discord dialog](machines/ui/ui-d2-office-discord-dialog.md)

- GOLD differs through the REBREW_GOLD macros in the same file: accept code 0, form name at 0x62be50, g_slot_table, d2_UpdateWindowSpriteBounds and amt_ExecuteOfficeAction instead of amt_HandleOfficeAction.
- A right click in the same frame as the accept button is overwritten by the accept value because the right click test runs first.
- The C file lists GOLD and GOLDDETL addresses only. functions.tsv lists the GOLDTL function as RELOC.

### [Office dismissal dialog](machines/ui/ui-d2-office-dismissal-dialog.md)

- GOLD differs through the REBREW_GOLD macros in the same file: accept code 0, form name at 0x62be50, g_slot_table, d2_UpdateWindowSpriteBounds and amt_ExecuteOfficeAction instead of amt_HandleOfficeAction.
- A right click in the same frame as the accept button is overwritten by the accept value because the right click test runs first.
- The C file lists GOLD and GOLDDETL addresses only. functions.tsv lists the GOLDTL function as RELOC.

### [Office feud dialog](machines/ui/ui-d2-office-feud-dialog.md)

- GOLD differs through the REBREW_GOLD macros in the same file: accept code 0, form name at 0x62be50, g_slot_table, d2_UpdateWindowSpriteBounds and amt_ExecuteOfficeAction instead of amt_HandleOfficeAction.
- A right click in the same frame as the accept button is overwritten by the accept value because the right click test runs first.
- The C file lists GOLD and GOLDDETL addresses only. functions.tsv lists the GOLDTL function as RELOC.
- Only the guild master of grade 0x20 reaches this dialog. For that grade amt_HandleOfficeAction raises relations, see machine amt-zunft-office-action. The name feud is misleading.

### [Office list dialog](machines/ui/ui-d2-office-list-dialog.md)

- GOLDTL 0x005cadc0 and GOLDDETL 0x005ac850 are SIZE_MISMATCH. All transitions were read from the GOLDTL listing. The C body shows the same branches.
- In list mode a click is only handled while flag 0x14ce8e8 is clear. In detail mode it is only handled while the flag is held, because a clear flag leaves detail mode first (0x005cb302).
- A click whose element matches no row handle still sets the redraw flag (0x005cb3cb). This is modeled only through the click-row transitions.
- The meaning of 0x14ce8e8 is taken from the C name io_MiddleButtonHeld and was not checked against the input code.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set.

### [Office list row status texts](machines/ui/ui-d2-office-list-dialog-row-status.md)

- The other row texts are independent flags and are not modeled as states: +0x1c is 0x6c9 when person byte +0xc is nonzero, else 0x6ca. +0x20 is 0x6cc when the person is of another family byte (+9), has bit 0x800000 in +0x1c8 and a Handlung of type 0x6f by the local player targets them. +0x24 is 0x6cd when CountMatchingStraftatEntries is above 0, else 0x6ce when a Handlung of type 0x18 by the local player targets them (+0xc4).
- The float constants were not read from the binary. 100.0 comes from the C name flt_100_0, 350.0 and 650.0 from flt_350_0 and flt_650_0.
- The exact compare instructions for the thresholds lie between 0x005cb15c and 0x005cb1c3. The src refs point at the gm_GetEntityHealth call.

### [Office overview target picker](machines/ui/ui-d2-target-picker.md)

- Read from GOLDTL native code because the C body has status SIZE_MISMATCH. The loop from 0x005cd6d5 to 0x005cd7ff was read instruction by instruction and matches the C body.
- The button order table maps button index 0..8 to office groups 0, 8, 6, 4, 5, 1, 2, 3, 7 (stores at 0x005cd450).
- The C body leaves button 1 unclickable when query+0x18 is nonzero. That setup loop (0x005cd5fe to 0x005cd69e) was not checked instruction by instruction.
- Wrappers d2_OpenDuelTargetPicker, d2_OpenPaymentTargetPicker, d2_OpenSpionageTargetPicker and d2_OpenStraftatAccusePicker only fill the 0x50 byte query and pass a callback.

### [Office, title and council screens](machines/ui/map-ui-office.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Orders and intrigue dialogs](machines/ui/map-ui-intrigue.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Own Beweise sichten dialog](machines/ui/ui-d2-own-beweise-sichten-dialog.md)

- d2_DialogButtonAction is not reset inside the loop by this function. Whether main_RunFrameLoop resets it each frame is not shown in this file.

### [Paintbox plot brush](machines/ui/ui-d2-plot-brush.md)

- Line numbers are for the GOLDTL body (lines 76-121).
- d2_PlotRadius is set by other code. This function only reads it.

### [Pamphlet (smear campaign) order dialog, action 0x35](machines/ui/ui-d2-action-0x35-dialog.md)

- Action type 0x35 is HE_PAMPHLET (pamphlet) in he_ActionNames.

### [Parent profession selection scene](machines/ui/ui-d2-parent-profession-selection.md)

- GOLDTL 0x0053c560 and GOLDDETL 0x00523d60 are SIZE_MISMATCH. All transitions were read from the GOLDTL listing.
- Mode values per figure: Nacht und Nebel 2, Handwerkskunst 1, Kampf 3, Verhandeln 0, Rhetorik 4. There is no female Kampf figure.
- The slot index is found by scanning slots 4 and 5 for -1 whenever the redraw flag is set (0x0053c8b0). A pick cannot be undone inside this function.
- In chain-retry no slot is free, so every frame runs the dialog chain again until it succeeds or the talent dialog is cancelled.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set. In the closing state the loop is assumed to return 0 on the next call.
- The four grandparent dummy names in the local table (slots 0 to 3) are never used by this function.

### [Pause options menu](machines/ui/ui-d2-pause-options-menu.md)

- Whether main_ExitToFrameHandler returns to this function was not checked. The final check of main_ExitGameLoopFlag at line 133 suggests the cleanup can also run with the flag set.
- GOLDDETL uses the same code with different global addresses (see the ADDR_ macros). No GOLD entry exists in functions.tsv.
- Button index 6 is not used: the buttons are created with indexes 0 to 5 and 7.
- That bit 0x10 of gm_ClientModeFlags means network host is an assumption from its use here.

### [Payment to a person dialog](machines/ui/ui-d2-payment-target-dialog.md)

- GOLDTL and GOLDDETL are NEAR_MATCHING. The GOLDTL listing of 0x005c02a0 was read in full and has the same control flow as the C body.
- The meaning of the value passed to cm_RequestCopyEntityData and of crime type 0x10 is not established here. The reading as a bribe is an inference from the crime record and the wealth based default amount.

### [Per frame mouse click dispatch](machines/ui/ui-d2-mouse-click-dispatch.md)

- Read from GOLDTL native code (status SIZE_MISMATCH) up to 0x004751db. That part matches the C body. Transitions without a known instruction address cite the matching C line.
- After the click handling the function also scans 32 hot rectangles for hover and press (lines 245-257) and moves the scrollbar thumb of a window with flag 0x20 while the left button is held (lines 258-271). The tail after 0x004751db was not read natively.
- The control offsets given are the GOLDTL ones (+0x58, +0x5c, +0x38, +0x3c). GOLD uses +0x48, +0x4c, +0x28.

### [Person marker on the city map](machines/ui/ui-d2-city-map-person-marker.md)

- There is one marker slot for each of 0x300 character slots. A slot whose character vanished is skipped, so its marker element is left as it is until the dialog ends.
- World coordinates are stretched outward by up to 51 pixels toward the map edge before they are used.
- The emblem picture is the owner's field +0x54 minus 0x53.
- GOLD uses d2_CreateElementAt, d2_MoveElement and d2_DestroyGuiElement and other field offsets; the logic is the same.

### [Person relation gauge widget](machines/ui/ui-relation-gauge.md)

- The meaning of person fields +0x174 and +0x164, of the role bytes role_230 and role_22f, and of the four text ids 0x1a39 to 0x1a3c is not named in the source. The labels above use the raw values.
- With full set, the two segmented bars show person bytes +0x83 and +0x82 with resource 0x4df at y + 0x64 and y + 0x74.
- d2_UpdateGauge has addresses for GOLDTL and GOLDDETL only (GOLD 0x005aa340 is listed in functions.tsv as RELOC but has no ADDRESS comment in the file). d2_CreateGauge exists in all three client editions. GOLD writes x and y in the opposite order and uses control field offsets 0x4c and 0x5c instead of 0x5c and 0x6c.

### [Person tooltip dialog](machines/ui/ui-d2-person-dialog.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC for GOLDDETL and GOLDTL.

### [Personalbuch dialog](machines/ui/ui-d2-personalbuch-dialog.md)

- GOLDTL status is SIZE_MISMATCH. All transitions were read from the GOLDTL listing 0x005b88b0 to 0x005b9979; the setup part 0x005b88b0 to 0x005b8d37 was only checked against the C body at the level of calls and loop bounds.
- Button handles are not invalidated when window 2 is cleared by another selection (only the fire handle is reset after firing). The states model the button that is currently displayed.
- During a page turn (byte win+0x270) the bonus, manager row and hire handling is skipped (0x005b8da7); the fire check, the row refresh and the worker row handling still run.
- What gm_FindBuildingOwner returns for a workshop and the meaning of its byte +8 were not traced. The term manager is taken from the hire and fire texts and the separate gauge, it is an interpretation.
- gm_ApplyEntityHealthDelta(worker, -1000) brings the real health to zero or below, and that creates action 0x72 (HE_KILL_PLAYER). A dismissed worker is therefore removed by the same path as a dead character.
- GOLDDETL (0x0059b0b0) uses different addresses for the two label strings according to the C macros; its native code was not read.

### [Personalbuch worker location link](machines/ui/ui-d2-worker-overlay-slot.md)

- The overlay is never destroyed here, also not when the worker returns to the current building. The slots are set up by d2_InitWorkerOverlaySlots, which was not modelled.
- Place resolution (lines 62 to 77): a worker with an assignment (+0x24) uses gm_StartFilteredEntitySearch(1, 1, assignment+0xb4) and text id 0x1a3e; otherwise gm_EntityAccumulate(worker) with text id 0x1a3f, replaced by gm_MarketEntity when its first byte is 0x44.
- When the assignment search returns nothing the label buffer is not formatted but still written to the label (line 81).
- GOLDTL is RELOC. The GOLDDETL twin (0x00598930) is NEAR_MATCHING and uses the addresses 0x720264, 0x720270 and 0x72027c for the three arrays.

### [Personalbuch worker row state](machines/ui/ui-d2-personalbuch-dialog-row-state.md)

- Evidence is the GOLDTL listing of d2_RunPersonalbuchDialog, 0x005b935a to 0x005b9779.
- record_changed is declared for documentation; the destroy step it triggers is folded into the s1 transitions.
- The relation_value 50 in the simulator is a placeholder for the computed gauge value.

### [Player bar form for person pick dialogs](machines/ui/ui-d2-player-bar-form.md)

- Both functions are RELOC in GOLDTL and GOLDDETL. d2_RestoreHudAfterDialog is also RELOC in GOLD (0x00525480). d2_InitPlayerBar has no GOLD row.
- The meaning of the filter mode argument (0 or 1, stored in d2_PlayerBarEntityFilterMode) was not traced. d2_ShowTrainingDialog passes 1, the other callers pass 0.
- The slots are filled by other code after the form exists; that code is not covered by this machine.

### [Player bar open (GOLD)](machines/ui/ui-d2-player-bar-open.md)

- GOLD only. The GOLDTL twin is d2_InitPlayerBar at 0x0052a0c0, outside this candidate list.
- Closing the bar is done by d2_RestoreHudAfterDialog, which is not part of this file.

### [Player count dialog](machines/ui/ui-d2-choose-player-count.md)

- RELOC in GOLD (0x00532850), GOLDDETL (0x00520b80) and GOLDTL.
- GOLD uses accept code 0, centers with d2_CenterTopLevelWindows and frees the form with d2_FreeWindowSlot.
- The frame mask is 0x24087. The cancel test comes before the accept test, and a right click sets the close request before either.

### [Player editor wizard](machines/ui/ui-d2-player-editor-dialog.md)

- If Enter and a crest click arrive in the same frame at step 4, sel is incremented twice to 6. No branch handles 6, so the dialog then stays open with nothing active until back is used. This is in the code at lines 305 to 318 and is not modeled as a state.
- At step 5 both branches of the gm_SelectedMissionIndex test set result = 1.
- GOLD compiles the same body with d2_CenterTopLevelWindows, d2_ApplyElementEnabled and d2_FreeWindowSlot and the GOLD control layout (macros at the top of the file). functions.tsv has no GOLD entry for this function; GOLDTL and GOLDDETL are RELOC.
- The mapping of gender and faith values 0 and 1 to their labels depends on the button texts g_14abe74 to g_14abe84, which were not resolved.

### [Player ranking dialog](machines/ui/ui-d2-compare-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Only the GOLD edition has this function (0x005c8440).
- Loop flags 0x657c7. Buttons are ignored; d2_DialogButtonAction is only reset to -1.

### [Player ranking dialog](machines/ui/ui-d2-player-ranking-dialog.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC for GOLDDETL and GOLDTL.
- What the bar value (entry field +0x1c times 100) and the number (entry field +0x20) measure is decided inside gm_RankPlayers, which was not read.

### [Player Stammtisch dialog](machines/ui/ui-d2-player-stammtisch-dialog.md)

- GOLDTL and GOLDDETL are NEAR_MATCHING; the GOLDTL listing of 0x005a2080 was read in full and agrees with the C body in the #else branch.
- GOLD (0x00598ea0, RELOC) tests d2_DialogButtonAction == 0 instead of 2 for the join, and reads the window width as a short at +8 instead of an int at +0xc, according to the REBREW_GOLD branch of the C file.
- A right click takes priority: in the same frame the button is not evaluated (0x005a23c0).
- Value 0 of state exists only inside the classification pass and is never visible to the button code.
- The simulator re-enters classify on every frame; in the game the windows are only redrawn when a seat pointer changed since the last frame (0x005a2213).

### [Player statistics panel tabs](machines/ui/ui-d2-player-stats-tabs.md)

- The row and scroll buttons are tested in every tab as long as their form exists. They are modeled only in the tab where the form is visible.
- The file header comment describes a scripted scene driver. The code is the statistics panel described here.

### [Poker dialog form slot](machines/ui/ui-d2-poker-dialog-open.md)

- The C file is a byte transcription of the native code (naked function with _emit). Line numbers point at the transcribed instructions.
- Which function resets the form id to -1 is outside this candidate list.

### [Privilegien (office privileges) list](machines/ui/ui-d2-privilegien-dialog.md)

- gm_CheckPrivilege is used in four request kinds: 1 and 2 query the state for the own or the other list, 3 and 4 execute. The privilege dialogs in this group (ui-d2-gesetz-dialog, ui-d2-unterschlagung-dialog, ui-d2-expel-worker-dialog) receive request kind 3 or 4 as their first request field.
- More than 9 entries add scroll buttons to the list.
- The form name and message are macros (PRIV_FORM, PRIV_MESSAGE) per edition. GOLD is 1403 bytes, GOLDTL and GOLDDETL 1400.
- usedOk is declared for documentation; the redraw after a used privilege is not modelled as a separate state.

### [Production settings dialog](machines/ui/ui-d2-prod-settings-dialog.md)

- d2_ProdSettingsFocusMode is read and written only in this function. It is a global, so the page shown last is the page shown at the next open unless no settings record exists.
- A right click takes priority over the held left button test in the same frame (if / else if at lines 129 to 132). The lock icon test and the button action test still run in that frame.
- The lock icon loop at line 173 runs in both modes and reads share_lock_icon_ids, which is only filled by d2_PopulateProdSettingBars. The model offers click-lock on page 1 only.
- The flags output starts at 0 in the simulator. In the game it starts from the word at actor+0x1b4 and is reloaded from there before each flag change.
- GOLD writes the lock icon state to control field +0x28, GOLDTL and GOLDDETL to field value_038 (line 178 to 183). The GOLD body is 4 bytes longer.

### [Production trade dialog](machines/ui/ui-d2-production-trade-dialog.md)

- GOLDTL and GOLDDETL are SIZE_MISMATCH. All transitions were read from the GOLDTL listing 0x0059ba40 to 0x0059bff5. The control flow of the C body agrees with it.
- The whole listing was read. No part is unverified.
- The selection test reads the worker table field +0x10, the selection writes go to byte +0x188 of the entity record (0x7f4e28 + slot * 0x21c). The model treats both as one selection state.
- The row limit is the address compare against 0x7796e0 at 0x0059bedd, which is 16 rows of 0x58 bytes from 0x779160.
- The press-ware handler loops over all rows, so it acts once per row whose button id matches. In the wait-command path the result of cm_GetCommandResult is used without a null check (0x0059bdf4).
- GOLDDETL uses other absolute addresses for the entity table and the window margins according to the C source. Its native code was not read.

### [Produktion dialog](machines/ui/ui-d2-produktion-dialog.md)

- GOLDTL and GOLDDETL are SIZE_MISMATCH. Transitions were read from the GOLDTL listing 0x005944d0 to 0x00594dd6. Every compare, branch and call of the listing was checked against the C body and agrees with it.
- The per row stock arithmetic at 0x00594b3b to 0x00594c82 (minimum over four ingredients, times the batch size at ware prototype +0x36) was checked only at the level of its calls and branches. It does not change dialog state.
- The selection test reads the worker table field +0x10, the selection writes go to byte +0x188 of the entity record (0x7f4e28 + slot * 0x21c). The model treats both as one selection state.
- A missing room exits with return 0 and skips d2_DestroyForm, d2_RestoreHudAfterDialog and the closing d2_DispatchTutorialInput.
- The source comment calls this the town trade dialog. The form name and the type 4 action requests show it is the workshop production dialog.
- GOLDDETL uses other absolute addresses for the three message texts and the window fields according to the C source. Its native code was not read.

### [Produktion dialog order checks](machines/ui/ui-d2-produktion-dialog-order.md)

- Read from the GOLDTL listing 0x00594792 to 0x00594a1e. The message text globals are named PROD_MESSAGE_FULL, PROD_MESSAGE_TYPE and PROD_MESSAGE_MATERIALS in the C source.
- The parent machine reports this chain through its order-assigned and order-refused events.

### [Produktion panel elements](machines/ui/ui-d2-produktion-panel.md)

- The C body is SIZE_MISMATCH on GOLDTL and GOLDDETL. All transitions were read from the GOLDTL bytes.
- Teardown writes -1 to the fields +0x2c, +0x30, +0x34, +0x38, +0x3c to +0x48 and +0x4c of each remaining entry whose window id is not negative (0x005952ef to 0x00595312).
- Each ingredient image gets overlay 0x74f (not in stock), 0x74e (too little) or 0x74d (enough). The product badge is 0x750 plus the worst ingredient status.
- The building is d2_VisitedBuilding when set, otherwise d2_InteriorBuilding (0x00594de6). The fourth argument that d2_ShowProductionDialog passes is not read.
- GOLD has no row for this function in functions.tsv.

### [Produktion slot tile elements](machines/ui/ui-d2-produktion-slot-tile.md)

- The icon kind is fixed at creation. A later refresh with another make_icon value keeps the existing element but still runs the branch for the new value (lines 220 to 249).
- First price (mode bit 2): season price of the item times 1.1 when the building prototype's first byte is 0x0a, times the float at building+0x49 otherwise, and the price of town building+0x65 when the building type is 0x47. Second price (mode bit 1): season price times 0.9, or the same town price for type 0x47.
- Input field tiles clamp the selected amount to r->item_quantity and limit the range to quantity minus r->f2c unless d2_SelectedEntityUiFlags has bit 0x200. Control field +0x60 is 1 when the quantity is 0.
- GOLD uses d2_AddWindowSlider, d2_DestroyGuiElement and the 0x3c4 window stride for the same steps. GOLD has no row in functions.tsv; GOLDTL and GOLDDETL are RELOC.

### [Produktion stock grid slot](machines/ui/ui-d2-produktion-stock-slot.md)

- d2_UpdateProduktionSlotGrid never frees a slot. A slot whose type left the storage keeps its id and its last x30 and x34 until d2_SyncWareProduktionSlotGrid or the reset clears it.
- A new type is dropped silently when all 16 slots are claimed (line 53).
- The function also fills the four lane kinds g_778d4c[i].kind from a constant 17 by 4 table indexed by the byte ep+0x1c (line 34). That part is a pure lookup.
- Only GOLDTL has a row for d2_UpdateProduktionSlotGrid (RELOC). d2_BuildProduktionSlotGrid claims slots in the same way and was not modelled.

### [Produktion stock row status icon](machines/ui/ui-d2-produktion-stock-row-icon.md)

- Read from GOLDTL native code (status SIZE_MISMATCH). Verified 0x00595900 to 0x005959a0: icon 0x4fc at 0x00595945, 0x50b at 0x00595954, 0x50c at 0x0059595f, the compare of the existing icon's resource id and its removal at 0x0059597d to 0x0059598c, then the add. The rest of the function (row layout, slot icons, texts) was not read natively.
- An action of another kind than 3 or 4 would add an icon with resource id 0 (C line 233). The two searches only return types 4 and 3, so this is not modeled.
- Progress: type 4 uses 1 - f_b4 / f_b8, type 3 uses 1 - f_b0 / f_b4 (C lines 255-261).
- The slot states of the same list are documented by another machine (ui-d2-produktion-stock-slot).

### [Profession select dialog](machines/ui/ui-d2-profession-select-dialog.md)

- The source comment describes the buttons as stat gauges, while the request sent is cm_RequestSetEntityLevel with the value from gm_CheckStatLevel. The function name says profession. The model keeps the function name's reading and records the cost and the sent requests as the code has them.
- The setup loop creates 15 buttons (index 0 to 14), the click loops test index 0 to 0xf, so one more id (0x5b1) is accepted than is created.
- The right click test and the left click test run in the same frame after main_RunFrameLoop returned nonzero. GOLDDETL uses other absolute addresses for the form name, format string and icon table.

### [Public places and guild houses](machines/ui/map-ui-places.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Quick chat line overlay](machines/ui/ui-d2-quick-chat-overlay.md)

- GOLD frees the window slot with d2_FreeWindowSlot instead of d2_DestroyForm.
- d2_QuickChatLastTick starts at -1 (never).

### [Radio group selection update](machines/ui/ui-radio-group-update.md)

- The C body has status SIZE_MISMATCH in GOLDTL, GOLDDETL and GOLD. All transitions were read from the GOLDTL bytes at 0x00469630 and agree with the C text.
- The initial value of d2_RadioGroupCursorInit (0x67d3d0, initialized data) was not read from the image. The model starts with 0.
- The flag and the saved cursor position are single globals shared by all radio groups, not per group fields.
- GOLD (0x0046c6b0): the Enter branch is reversed for kind 9. It writes d2_DialogButtonAction = (flags byte +0x1c0 & 0x10) >> 4 for kind 9 and the +0x08 value for every other kind, per the C text for that edition. That branch was not checked against GOLD bytes.
- A group record is 0x8c bytes: flags, count, sel, then 32 ids (0x102cbc0 base in GOLDTL).

### [Raeuber interior HUD loop](machines/ui/ui-d2-raeuber-interior-hud.md)

- Status text names were read from the GOLDTL string pushes at 0x0059de6a to 0x0059df9d. The C file refers to them by address only.
- Handles are kept across frames, so a handle registered in an earlier frame can still match after its flag bit clears. The guards model the currently registered case.
- The click chain is an else-if chain in the order lager, gelage, transport, ausruesten, training, auf lauer, angriff, schutzgeld, ausspionieren, raubueberfall.

### [Raeuberlager (robber camp) Schutzgeld order dialog](machines/ui/ui-d2-raeuberlager-target-dialog.md)

- The German comment in the source calls this the Jahrmarkt dialog of an object. The form name was read from the GOLDTL string push at 0x0059d478.
- Field +0x58 of the packet is left unset when no context character has byte +0x188 set.

### [Raeuberlager menu loop](machines/ui/ui-d2-raeuberlager-menu.md)

- Status text and scene object names were read from the GOLDTL string pushes at 0x005ae1d8 to 0x005ae365.
- Handles are kept across frames. The guards model the currently registered case.

### [Rathaus (town hall) building sale list](machines/ui/ui-d2-rathaus-geb-info.md)

- The row click does not set d2_DialogCloseRequested here. Whether d2_EnterBuildingObjekt closes the dialog is decided in that function.

### [Rathaus council room menu loop](machines/ui/ui-d2-rathaus-council-menu.md)

- Status text names were read from the GOLDTL string pushes at 0x005a9c8d to 0x005a9d3e.
- d2_IsTutorialActionAllowed returns 1 whenever no tutorial is active, so outside the tutorial only the slot conditions of contact_BUERGERRECHT matter.

### [Razzia Wache menu loop](machines/ui/ui-d2-razzia-wache-menu.md)

- Status text names were read from the GOLDTL string pushes at 0x005afeec to 0x005aff52.

### [Residence rooms](machines/ui/map-ui-residence.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Rhetoric actions menu loop](machines/ui/ui-d2-rhetoric-actions-hud.md)

- The callee names come from the reconstruction: DROHBRIEF (threat letter) calls d2_OpenStraftatAccusePicker and PAMPHLET calls d2_OpenDuelTargetPicker. The pairing is as written in the matched code.
- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.

### [Right click and Enter handling in the world and building views](machines/ui/ui-d2-building-view-right-click.md)

- GOLDTL 0x00533090 (1798 bytes) is SIZE_MISMATCH in all three editions. Verified from the native body: the popup type compares 0x11, 0x26, 0x69, 0x87 and their three outcomes, the Enter scancode 0x1c, the 0x800, 0x100 and 8 flag tests, the tutorial event ids 0x1a and 0x1c, the room change call, the close request writes and the call order.
- Not verified instruction by instruction: the camera branch between 0x005333a0 and 0x005334d0 (comparing camera position and rotation with the stored transform within 0.1, freeing a running camera animation, and the choice between closing one loop level and starting the fly back). The model reduces it to 'leave one level'.
- Not modelled: a right click on a popup's own button writes -1 to the popup record field +0x70 and clears the modal flag (0x005331bd); room object 0xf2 leads to gm_SetupEntityQuery and a room change instead of leaving (0x0053361b); the scene object callback at +0x18c is called with 3 when the view is left (0x005334ce).
- After the input part the function refreshes the selection panels (flag 0x100), scrolls the camera at the screen edges for own buildings (flag 8) and recomputes d2_SelectedEntityUiFlags when the shown building or room changed.
- The frame handler address compared at 0x005330a8 is 0x59a340 in GOLDTL, 0x57f660 in GOLDDETL and 0x591600 in GOLD.

### [Right click dismiss loop](machines/ui/ui-d2-right-click-dismiss-loop.md)

- The function does not clear d2_DialogCloseRequested itself. Any other code that sets it during the frame also ends the loop.
- Only a GOLDTL address is recorded for this function.

### [Rohstoffsuchen dialog](machines/ui/ui-d2-rohstoffsuchen-dialog.md)

- GOLDTL and GOLDDETL are SIZE_MISMATCH. All transitions were read from the GOLDTL listing of 0x0058d5f0 (0x0058d5f0 to 0x0058dbcb). The C body was used for names only.
- The status poll is tested before the first inner frame, so a command that is already done costs no frame. The model needs one frame event for it.
- The per frame label refresh (0x0058d92a to 0x0058da2d) changes no control flow. A button stays enabled while searches for its good are running.
- functions.tsv has no GOLD entry for this function. GOLDDETL 0x005732b0 was not read.

### [Room upgrade dialog](machines/ui/ui-d2-room-upgrade-dialog.md)

- GOLDTL and GOLDDETL are NEAR_MATCHING. The loop from 0x005c2d28 to 0x005c30c0 was read in the GOLDTL listing and agrees with the C body. The setup from 0x005c2a40 to 0x005c2d28 was compared through the decompile and the call order only.
- The loop is a do while loop: the input checks run once before the first frame.
- GOLDDETL uses other data addresses for the labels (0x14501c0, 0x14501c4, 0x14501c8). functions.tsv has no GOLD entry.
- The row button test does not look at the enabled flag. The guard row_available models that the GUI does not report a press on a control whose field +0x5c is 0. That GUI rule lives outside this function.

### [Room upgrade row state](machines/ui/ui-d2-room-upgrade-dialog-row.md)

- Nothing in this function sets the button field +0x5c back to 1 or restores the price label, so a row cannot return to Available while the dialog is open.
- When the action record disappears before the room is found by the query, the row keeps the in progress label and its gauge is reset to 0 at 0x005c2f5c on the next pass with any running action.

### [Room visit inside a building](machines/ui/ui-d2-enter-objekt-interior.md)

- RELOC in GOLD (0x0059f560), GOLDDETL (0x0058d3a0) and GOLDTL (1418 bytes each).
- GOLD opens d2_RunCurseContactDialog for room id 0x28a instead of the fortune teller screen.
- The English glosses of the room ids come from the called function names. Room ids 0x2c and 0x109 share the upgrade tree screen.

### [Round summary scroll](machines/ui/ui-d2-round-summary-dialog.md)

- GOLD, GOLDDETL and GOLDTL are SIZE_MISMATCH. Control flow was read from the GOLDTL listing of 0x00541620: entry and fade loop (0x00541620 to 0x00541720), scroll loop and everything after it (0x00541e48 to 0x00541fee).
- Unverified remainder: the report building block 0x005417a4 to 0x00541db4 (line items, loan and tax sums) was compared with the C body by call order only, not instruction by instruction. It contains no loop exit and no input handling, but the sums passed to gm_CheckAndCollectEntityDebt come from it.
- The fade loop tests the sprite once before the first frame (0x00541677). The model needs one frame event for a fade that is already done.
- If the first main_RunFrameLoop call of the scroll loop returns 0 the scroll is destroyed without an input check.
- Edition difference from the C source: the accept button action is 2 in GOLDTL and GOLDDETL and 0 in GOLD. GOLD also uses window stride 0x3c4 and a different tax line format address. The GOLD and GOLDDETL native code was not read.

### [Route settings dialog](machines/ui/ui-d2-routing-settings-dialog.md)

- The loop is a while loop: main_RunFrameLoop runs before the first input check.
- GOLD includes d2_gold_gauge_calls.h for the gauge helpers. The control flow in the source is the same for GOLD, GOLDDETL and GOLDTL, all RELOC.
- The meaning of the gauge steps and of byte p+0x33 is not named in this file. The labels come from g_14b5eb4 to g_14b5ec4 and g_14b5ed8.

### [Sabotage actions menu loop](machines/ui/ui-d2-sabotage-actions-hud.md)

- The status text names were read from the GOLDTL strings at 0x6aa714, 0x6aa700, 0x6aa6e4 and 0x6aa6d0.
- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.

### [Sabotage order dialog](machines/ui/ui-d2-sabotage-dialog.md)

- The loop is a while loop: main_RunFrameLoop runs before the first input check.
- The packet buffer ev is also used for the 0x1705 message text, so the packet fields that the loop does not write keep whatever the stack held. The source comment records this as native behavior.
- No credit move is sent here. The price travels in the packet at +0x7c.
- GOLDTL and GOLDDETL are RELOC. functions.tsv has no GOLD entry for this function.

### [Save game dialog](machines/ui/ui-d2-save-game-dialog.md)

- After a save or a declined overwrite the for loop over slots 2 to 15 continues with the next index instead of breaking. Only a cancelled name edit breaks out.
- The save copies the 0x9600 byte preview blob from the argument to ls_SavePreviewPixels and names the file with format s_6ad004 and the slot index.
- GOLD uses d2_FreeWindowSlot and d2_ApplyElementEnabled in place of d2_DestroyForm and d2_SetSlotVisibility, and its own window and control table layout, according to the REBREW_GOLD macros in the C file. GOLD is 839 bytes, GOLDTL and GOLDDETL 823 bytes, all RELOC.

### [Savegame slot list fill](machines/ui/ui-d2-save-slot-list.md)

- Preview pictures are only drawn when ls_SaveVersion is 0x10028 or newer (line 92).
- The savegame dialog that uses this list is documented by another machine (ui-d2-save-game-dialog).

### [Scaled shape draw from a shape bank](machines/ui/ui-shp-scaled-shape-draw.md)

- For shape types 0, 1 and 2 the function returns from inside the switch, so d2_RenderSurfaceWidth is not restored and the last drawn size is not updated. The size is recorded only when drawing is suppressed or the type is above 2.
- The function has a GOLDTL address only (0x00479c30, RELOC).

### [Scene and element tooltip](machines/ui/ui-d2-scene-tooltip.md)

- The C body is SIZE_MISMATCH on GOLDTL, GOLDDETL and GOLD. The whole function (862 bytes) was read from the GOLDTL bytes; it agrees with the C.
- Element resolution (0x0059075e to 0x00590883): the control's associated object pointer (+0x2f0) is classified by address range: 0x7f4ca0 to 0x85a09f person (dropped when its first word is 0xffff), the Gebaeude instance block (0xa900 bytes, type byte below 0x58), the Gebaeude prototype block (0xca78 bytes, index = offset / 0x24d), the Objekt instance block (0x14f218 bytes, type word below 0x2dc) and the Objekt prototype block (0xb9dc bytes, index = offset / 0x41). Without a pointer the hover id range decides.
- Item tooltips: prototype kind bytes 0x20, 0x17, 0x25 and 0x27 use d2_ShowObjectTooltip, all others d2_OpenObjektUpgradeTooltip (0x005908e7).
- The close path at 0x005906b7 calls d2_DestroyForm even when the form id is already -1 (hover ended while no form was open but 0x6a99ec was still set).
- d2_HoverLatchedFlag is written by the mouse hover code (d2_UpdateMouseHoverAndScroll and others), which is outside this file.
- GOLD calls d2_CreatePersonTooltip instead of d2_ShowPersonTooltip and uses a 684 byte form stride (700 on GOLDTL and GOLDDETL).
- The code name io_MiddleButtonHeld is misleading: io_UpdateMouseClickState sets it when the right button stays down for more than 0xf ticks or moves more than 3 pixels.

### [Scene checker debug dialog](machines/ui/ui-d2-scene-checker.md)

- Only a GOLDTL address (0x005b4f70, RELOC) is recorded for this function.
- The redraw and the frame counter increment run inside the loop body after the button dispatch. The model attaches them to the frame event.

### [Schleichende Laehmung dialog](machines/ui/ui-d2-schleichende-laehmung-dialog.md)

- SIZE_MISMATCH in GOLD, GOLDDETL and GOLDTL. All transitions were read from the GOLDTL listing and decompile of 0x0058a6b0 (1047 bytes). The native control flow agrees with the C body.
- A right click is tested first and skips the button handling of that frame (jump at 0x58a821).
- The title text address differs by edition according to the C file: GOLDTL 0x14b53d0, GOLDDETL 0x145a330, GOLD 0x144a270. GOLD is 1056 bytes and was not read.

### [Schmiede interior menu loop](machines/ui/ui-d2-schmiede-interior-hud.md)

- The click dispatch itself does not test bit 0x200. Handles keep their last registered value when the bit clears, so the guards model the registered case.

### [Schneider menu loop](machines/ui/ui-d2-schneider-menu.md)

- The local handle names in the C file (stats, family, title, diary, info, trade, build) do not match their strings. The strings were read from the GOLDTL listing at 0x005e51f0: contact_LAGER, contact_TRANSPORT, ob_PERSONALBUCH, ob_MEISTERBRIEF, contact_PRODUKTION_SCHNEIDER, contact_ROHSTOFFE_SUCHEN_SCHNEIDER, contact_PLAUSCH.
- The click dispatch does not test the flag bits. The guards model the case where the entry is currently registered.

### [Schwarzes Brett (notice board) dialog: take down a pamphlet](machines/ui/ui-d2-schwarzes-brett-dialog.md)

- SIZE_MISMATCH in GOLDDETL and GOLDTL, no GOLD row. All transitions were read from the GOLDTL listing and decompile of 0x005c1110 (890 bytes).
- The row loop stops after 4 stored rows (byte offset 0x10 at 0x5c11e5). When 4 rows were filled the hide pass is skipped (0x5c12d7).
- A right click is tested first and skips the button handling of that frame.

### [Scroll arrows and mouse wheel](machines/ui/ui-d2-window-scroll-input.md)

- How the step is animated is in ui-window-scroll. Which screen direction plus and minus are was not checked.

### [Scroll parchment loop](machines/ui/ui-d2-scroll-perga.md)

- Only a GOLDTL address (0x005b4460, RELOC) is recorded for this function.

### [Seance action flow](machines/ui/ui-d2-seance-action.md)

- NEAR_MATCHING in GOLD, GOLDDETL and GOLDTL. All transitions were read from the GOLDTL listing at 0x0058ee70 (419 bytes). The control flow equals the C body.
- d2_OpenSeanceDialog sets kind from the pressed ritual button times d2_CheckActionBlocker(local slot, 4, 6 or 8), so the costs match those action point checks. That function belongs to another part of the ui slice.
- Callers: d2_RunFriedhofSeanceMenu and, in GOLD only, d2_RunSeanceContactDialog.

### [Seance contact menu loop (GOLD)](machines/ui/ui-d2-seance-contact-dialog.md)

- functions.tsv has only a GOLD row (0x00587960, RELOC). The string at GOLD 0x62a83c reads contact_SEANCE in the GOLD listing. The text id comes from GOLD 0x144a764.
- In GOLDTL and GOLDDETL the seance is reached through d2_RunFriedhofSeanceMenu, which is not covered by this machine.

### [Seance formula playback](machines/ui/ui-d2-seance.md)

- In the voiced branch nothing reads d2_DialogCloseRequested, so the playback cannot be skipped there.
- At line 72 a failed head set lookup for the player retries with variant 0 but discards the result, so p stays 0 and p+4 is passed to sprintf. This is what the RELOC matched C body does.
- The C file records GOLDTL 0x0058e220 and GOLDDETL 0x00573ee0. GOLD 0x00585c80 is also RELOC.

### [Seance menu loop](machines/ui/ui-d2-seance-menu.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058edc0).

### [Seance result dialog: evidence](machines/ui/ui-d2-seance-dialog.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058e510).

### [Seance result dialog: item](machines/ui/ui-d2-seance-items-dialog.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058ea60).

### [Seance result dialog: treasure](machines/ui/ui-d2-seance-treasure-dialog.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058e790).

### [Selected field control (text input, spin value, cycle field)](machines/ui/ui-selected-control.md)

- d2_UpdateSelectedControl has status SIZE_MISMATCH in GOLDTL, GOLDDETL and GOLD. Its transitions were read from the GOLDTL bytes at 0x004748b0 and agree with the C text. The drag start and the selection clear come from the RELOC C of d2_UpdateSelectedControlDrag and d2_ClearSelectedControl.
- The native call order inside one frame is fixed: drag reset, latch clear, caret cleanup, selection change, latch set, repeat step, right release, idle and text input, drag, cycle step, slider input, tooltip. The model picks one transition per frame, so a frame that both repeats and cycles is shown as the first matching one.
- d2_HandleTextInput (0x00474300, SIZE_MISMATCH) and d2_HandleSliderInput are called here but belong to other machines. Their effect on tp_d2_SelectedControl was not read for this machine.
- The tooltip at the end is independent of the selection: any hovered control with bit 0x40 in byte +0x1d0 shows its text at +0xcc.
- GOLD (0x00477ec0): the control stride and offsets differ (kind at +0x18, mark at +0x2c, tooltip flag +0x1c0, text +0xbc), the caret Y offset and image come from globals 0x5febac and 0x5fe758 instead of 7 and d2_ExtraSymbolsResourceId + 8, and d2_HandleSliderDrag is called without the early return 1. Read from the C text only.

### [Selection info panel](machines/ui/ui-d2-selection-info-panel.md)

- The C body is SIZE_MISMATCH on GOLDTL, GOLDDETL and GOLD. The compare chain (0x0052fb1d to 0x0052fba1), the opener choice (0x0052fbb2 to 0x0052fc53) and the snapshot stores (0x0052fc6a to 0x0052fdd1) were read from the GOLDTL bytes and agree with the C.
- Every opener returns without action when d2_InfoPanelFormId is not -1, so only the first successful opener of a rebuild creates the form. The form values of the first phase follow d2_OpenBuildingInfoPanel.c:50 to 67.
- Openers can decline for reasons not modelled here: d2_OpenTransporterInfoPanel needs gm_ResolveParentEntity to succeed, d2_ShowGebaeudeItemInfoPanel skips item types 0x92 to 0x97 and 0x2db. The panel then stays closed, or the second phase opens another one.
- When the rebuild is caused by the dirty flag alone and a person is still selected, the person branch at 0x0052fc2e opens nothing because person and count equal their snapshots. Whether d2_DestroyAllHudPanels also resets those snapshots was not traced.
- All snapshot stores write the current values. The path at 0x0052fca4 writes 0 to the interior and visited snapshots, which equals their current values on that path. d2_LastFocusedEntityObject (0x774648) is stored but never compared in this function.
- The five openers are called only from this function. A selected building reaches d2_ShowBuildingInfoPanel only through the second phase, which needs d3_FocusedEntityObject, an interior building or a visited building; otherwise the first phase opens the standard panel.
- The model applies the second phase test at 0x0052fd0d with the first phase result; natively it reads d2_InfoPanelFormId == -1.

### [Selection info panel buttons](machines/ui/ui-d2-selection-panel-buttons.md)

- Read from the GOLDTL bytes (0x0052f7d7 to 0x0052fb18); the C body is SIZE_MISMATCH. The native test order is: bit 0x2000 and top button first, then inventory button, then picker button, each also requiring d2_DialogButtonAction != -1.
- flag10 stands for one value per branch. Natively the top button path computes the flags for the visited building, the interior building (or its Objekt record when sv_SelectedBuilding is set) or the selected building, and recomputes them for the selected building before the category test at 0x0052f97d.
- With no visited, interior or selected building the top button does nothing (0x0052f8d5).
- The inventory handler stores gm_GetEntityUiFlags of the selected building in d2_SelectedEntityUiFlags (0x7746d8) before opening the panel.
- The meaning of the query filters 0x2a and 0x116 was not traced.
- After any handler the function continues with d2_UpdateSelectionPanel and the snapshot compare of ui-d2-selection-info-panel.

### [Selection info panel content refresh](machines/ui/ui-d2-selection-panel-refresh.md)

- The C body is SIZE_MISMATCH on GOLDTL, GOLDDETL and GOLD. The branch tests, the slot icon loops and the constants below were read from the GOLDTL bytes (3289 bytes) and agree with the C. The floating point arithmetic of the progress ratios was not checked instruction by instruction.
- Portrait progress of an own person by the kind byte of its action record (+0x17c), read at 0x0052f028 to 0x0052f3d9: 0x8f, 0x16 elapsed from +0x44 to +0xb8; 0x40 phase (+0x70) below 2 gives 0.01, phase 2 runs from +0x44 to +0x52; 0x61 eight hours from +0xc4; 0x43 0x18 (24) hours from +0x44; 0x62 phase below 4 gives 0.01, phase 4 runs 0x60 (96) hours from +0x44; 0x65 phase below 2 gives 0.01, otherwise 0x18 (24) hours; 0x48 phase below 1 gives 0.01, phase 1 runs from +0x44 to +0xcc; 0x6c from +0x44 to +0xb4. Other kinds give 0. This is a pure mapping and has no machine of its own.
- A transporter window with a selected item that is not a Transporter (0x0052f507) also ends in the cleared state after the icons are destroyed.
- The trade route click needs d2_InfoPanelTradeRouteBtnId != -1, d2_DialogButtonAction != -1, the button as current element and bit 0x2000 of main_LoopFlags (0x0052f50d to 0x0052f531).

### [Set element value dispatcher](machines/ui/ui-d2-set-element-value.md)

- d2_SetElementFont is the same kind of write for the font: it stores the font on the control and, for kind 0x40 and 0x41, also in the kind specific side table.
- GOLD is 390 bytes, GOLDTL and GOLDDETL 389.

### [Shape draw with forced mode 2](machines/ui/ui-shp-mode2-override.md)

- The override does not persist between calls. What mode 2 selects inside d2_BlitShape was not read for this machine.
- GOLD (0x0047c960) truncates the index to one byte for both the range check and the table lookup.

### [Shape renderer state flags](machines/ui/ui-shp-render-state-flags.md)

- Only one reader of shp_SuppressDraw was read for this machine (shp_ShowScaledShapeFromBank). Other shape draw functions may test the same flag. The readers of shp_ShapeBlendMode were not traced.
- The initial value of shp_SuppressDraw before the first shp_InitRenderState call was not read from the image. The model starts with 0.
- GOLD (0x00479de0) does more: when suppressDraw is 0 it first calls shp_BuildLightTable(0x30), then builds the half-brightness mask from the screen's channel shifts and widths instead of the constant 0xbdef, stores it as a word and as a doubled dword, and formats a debug string. GOLDTL and GOLDDETL use the fixed mask 0xbdef.

### [Slider control input](machines/ui/ui-d2-slider-input.md)

- RELOC in GOLDTL and GOLDDETL (694 bytes). GOLD (0x00477b90, 807 bytes) is SIZE_MISMATCH and was not read from the binary.
- In the code a drag and an arrow step can both run in the same call. The model takes the drag first.
- Per the GOLD branch of the C body, GOLD keeps the dragged slider captured in a global at 0x5febcc while the button is held and reverses the arrow direction for horizontal sliders. The add-on editions have no capture.
- When the slider's window is itself being dragged (owner +0x198), the stored capture coordinates replace the live mouse position.

### [Social actions HUD loop](machines/ui/ui-d2-social-actions-hud.md)

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.

### [Soeldner (mercenary) amount prompt](machines/ui/ui-d2-soeldner-amount-prompt.md)

- A right click after an accept in the same frame keeps the accepted value: line 85 only sets the close flag.
- GOLD is at 0x005aa0d0 and compares the button action with 0 instead of 2 (lines 39 and 46).

### [Soeldnerbuch dialog](machines/ui/ui-d2-soeldnerbuch-dialog.md)

- GOLDTL 0x005b7880 and GOLDDETL 0x0059a080 are SIZE_MISMATCH, so this machine was read from the GOLDTL listing. The C body was used for names only.
- The arrow keys and the page buttons work in every state. They are modeled on the state none only, because the page number lives inside the book helpers (d2_HandleBookPageButton, d2_TurnBookPagesForward, d2_TurnBookPagesBack), which were not read here.
- Verified instruction by instruction: 0x005b7c74 to 0x005b7e7f and 0x005b8252 to 0x005b8752. Read from the decompile and the call and branch list only: the setup 0x005b7880 to 0x005b7c74 and the row refill and repaint 0x005b7e7f to 0x005b8252.
- Action 0x32 is HE_BEFOERDERN (promote) in he_ActionNames. The meaning of entity field +0x174 and of byte +0x165 is not named in the source, so the labels use the offsets.
- A hire click on a row that already shows the pending label sets the same flag again or sends another type 6 packet when the action no longer exists.

### [Soeldnerbuch row state](machines/ui/ui-d2-soeldnerbuch-dialog-row.md)

- Read from the GOLDTL decompile of 0x005b7880 plus the call and branch addresses of 0x005b7e7f to 0x005b8252. The state byte writes are at row offset +0x20: 1 after the gauge is created, 2 on the pending path, 0 on the empty path.
- The refill keeps an entity in the row it already had and puts a new entity into the first free row.

### [Sound options dialog](machines/ui/ui-d2-sound-options-dialog.md)

- GOLD uses gauge helpers from d2_gold_gauge_calls.h for the labels; the flow is the same.
- Whether the live volume is restored after Cancel depends on code outside this function.

### [Special mission dialog](machines/ui/ui-d2-special-mission-dialog.md)

- The loop tests main_RunFrameLoop before the first input check, so a 0 return on the first frame closes the dialog without reading input.
- Addresses exist for GOLDDETL and GOLDTL only.

### [Speech label above a person](machines/ui/ui-d2-person-speech-label.md)

- When all labels are in use the last one whose time stamp lies before the current tick is reused, not the oldest.
- d2_RenderHoverTooltips is SIZE_MISMATCH; all of GOLDTL 0x00532650 was read and agrees with the C.
- If every label was set in the current tick, the new line is dropped (line 55).

### [Spionage dialog](machines/ui/ui-d2-spionage-dialog.md)

- GOLDTL and GOLDDETL are NEAR_MATCHING. The GOLDTL listing of 0x005bf580 was read in full and has the same control flow as the C body.
- A confirm press without enough money does nothing visible in this function: the confirm branch falls through to the cancel button compare at 0x005bf987, which does not match. gm_CheckEntityStock may show its own message; that was not checked.
- The float constants 0.33, 1.0 and 0.005 are taken from the C source. The native code loads them from 0x664188, 0x6628a0 and 0x664138.

### [Sprite capture from a surface by pixel format](machines/ui/ui-shp-create-sprite-from-surface.md)

- All grabbers receive the origin, the size, the surface pixel pointer (+0x1c), the mode and the row stride.
- GOLD twin shp_CreateShapeFromSurface (0x0047b210, file src/Develop/Units/d3/shp_CreateShapeFromSurface.c): same switch and the same five grabbers. The row stride is read as a 16 bit value at surface +0x04 and passed as short. GOLDTL reads a 32 bit value at +0x04.
- The kind byte matches the shape type byte tested by shp_ShowScaledShapeFromBank at shape +0x0c. That link is by offset only.

### [Spy cabinet dialog](machines/ui/ui-d2-spy-cabinet-dialog.md)

- GOLDTL (0x0058a250) and GOLDDETL are NEAR_MATCHING. The GOLDTL listing was read in full and agrees with the C body: the C prices n + 3, n + 5, n + 8 with n = level / 3 + 2 equal the native level / 3 + 5, + 7, + 10.
- A right click in the same frame wins over the buttons: the button tests are skipped (jne at 0x0058a469).
- The value passed to gm_ModifyHealth is a price in action points: the command lowers field +0x194.
- GOLD 0x00581c10 is SIZE_MISMATCH with 2176 bytes against 1110 here. The GOLD body was not read.

### [Stadt bauen dialog](machines/ui/ui-d2-stadt-bauen-dialog.md)

- GOLDTL 0x00599b00 is NEAR_MATCHING and the only edition with an address. The listing was read in full and agrees with the C body.
- The category list is the fixed array 8, 9, 10, 1 ended by 0. A new button row starts when the prototype kind byte changes.
- The scroll output is a plain sum; d2_ScrollWindow may clamp, which was not checked.

### [Stadt statistik dialog](machines/ui/ui-d2-stadt-statistik-dialog.md)

- All three editions are SIZE_MISMATCH. The GOLDTL listing of 0x005d42e0 was read in full; its control flow agrees with the C body.
- A mask of 0 is allowed while the dialog is open (all boxes off). It is only replaced by 1 at the next call.
- The loop never resets d2_DialogButtonAction itself, so the rebuild and redraw repeat every frame while the frame loop keeps the value. The toggle event models one user click.
- GOLD differences according to the C macros: control record size 0x2ec instead of 0x2f4 and a different summary float for text 0x1f22. The GOLD native code was not read.

### [Stadtkasse menu loop](machines/ui/ui-d2-stadtkasse-menu.md)

- The meaning of slot byte +0x166 is not named in the source.

### [Stadtwache dispatch dialog](machines/ui/ui-d2-stadtwache-dispatch-dialog.md)

- When a right click and the confirm button arrive in the same frame, confirm runs second and overwrites d2_DialogCloseRequested with 2.
- Addresses exist for GOLDTL and GOLDDETL only.

### [Stammbaum dialog](machines/ui/ui-d2-stammbaum-dialog.md)

- All editions are SIZE_MISMATCH. This machine was read from the GOLDTL listing and decompile of 0x005d0660 to 0x005d1785; the C body was used for names only.
- The person shown never changes inside this function. A click on a relative opens d2_ShowSpielerInfoDialog for that relative; it does not move the tree.
- In mode 0xa (bit 8) the dialog can only end through d2_DialogCloseRequested being set elsewhere. d2_ShowSpielerInfoDialog.c writes that global (values 1 and 2); the link was not traced further.
- Callers: main_RunFrameLoop passes mode 0x11 and frame mask 0x657c7 for the HUD button, cut_PlayDeathCutscene passes mode 0xa.
- The tree layout code 0x005d0730 to 0x005d15f1 was read from the decompile only. Its coordinates are not modeled. Which relatives the lists hold (parents, siblings, children) is inferred from the row layout and is not named in the code.
- The partner at +0x5c is drawn only when neither record has bit 0x40000 in the flags at +0x1c8. Bottom row records need byte +2 at most 9 (compare at 0x005d08a1).
- GOLD 0x005c42a0 is 4542 bytes against 4389 here. The GOLD body was not read.

### [Stammbaum portrait click enable](machines/ui/ui-d2-stammbaum-dialog-clickable.md)

- Read from the GOLDTL decompile. With mode 0x11 every frame is clickable. With mode 0xa only bottom row records with word +0xa above 10 are clickable.
- The frames of the person and the partner are created without a +0x5c write in the decompile, so their click state is the element default. This was not verified in the listing.

### [Stammtisch dialog](machines/ui/ui-d2-stammtisch-dialog.md)

- The change test compares each resolved record with the card at the current write position, and the cards start zeroed. With an empty table on the first frame nothing differs, so nothing is drawn, not even text 0x188e. Text 0x188e appears only after the table had guests and lost them.
- GOLD variant (GOLD.d2_RunStammtischDialog.c, 0x00598c60): the available width is read as a short at d2_CurrentWindow+8 instead of an int at +0xc, and the helpers have other names (d2_CenterTopLevelWindows, d2_UpdateWindowSpriteBounds, fcn_005be500, d2_FreeWindowSlot). The control flow is the same.

### [Status banner text](machines/ui/ui-d2-status-banner.md)

- There is no queue: a second announcement overwrites the first one.

### [Steinbruch (quarry) interior HUD](machines/ui/ui-d2-steinbruch-interior-hud.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- d3_UpdateBuildingInteriorState runs every frame before the click test.

### [Steinmetz (stonemason) menu](machines/ui/ui-d2-steinmetz-menu.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- d2_OpenContactEinkaufPanel(e) runs at the top of every frame.

### [Stop number on the trade route map](machines/ui/ui-d2-trade-route-stop-number.md)

- A stop that is not found in the list gets the number after the last one, because d2_FindLinkedRecordIndex returns the list length.
- d2_UpdateActiveSlotImages is the GOLD build of d2_UpdateAllRoutePointImages.

### [Straftat (crime) accusation dialog](machines/ui/ui-d2-straftat-accuse-dialog.md)

- cm_RequestModifyHealth(me, -2) runs before the roll, so the 2 action points are spent on both outcomes.
- A right click wins over a list click in the same frame (else-if at line 105).

### [Studium (university study) offer dialog](machines/ui/ui-d2-studium-offer-dialog.md)

- d2_RunStudiumDialog is the GOLD build of the same function (0x005cf640); its loop is identical.

### [Supermap debug view](machines/ui/ui-d2-supermap-dialog.md)

- GOLDTL 0x005b5290 is NEAR_MATCHING. The loop flags 0x277c7, the modulo 8 test at 0x005b5302, the cell type compares and the counter increment at 0x005b5460 were read from the native code and agree with the C.
- The meaning of the cell types is not named in the code.

### [Surface creation by storage flags and pixel format](machines/ui/ui-gfx-create-surface.md)

- The C body is a STUB and only GOLD has an address row. Everything here was read from the GOLD bytes at 0x00478cb0 (target Europa1400Gold.exe).
- After CreateSurface the code calls vtable slot +0x74 of the new surface with the arguments (8, pointer to a local). The interface method behind that slot was not identified.
- The blue mask 0x1f is the same for 15 and 16 bit and is not shown as an output variable.
- The GOLDTL counterpart is not listed under this file in functions.tsv. Callers in the shared sources (d2_CreateGuiWindow, d2_CreateRenderableForm, d2_CloneSurface, d2_LoadCityMapImage) pass flags 0xb, 3 or a copied value.

### [Surface pixel write by bit depth](machines/ui/ui-surface-pixel-write.md)

- No state persists between calls. The machine documents the format dispatch only.
- GOLD (0x004799d0): the clip rectangle is at +0x24..+0x30, the packer is d3_PackSurfaceRgb, the 24 bit case uses pitch * y + x * (bpp >> 3) as the byte offset, and the 32 bit case stores the packed color as one dword without forcing alpha to 0xff.

### [Surfaces, shapes and start-up](machines/ui/map-ui-drawing.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Tabbed building or person list dialog](machines/ui/ui-d2-tabbed-selection-dialog.md)

- The work code is the local variable state. It is consumed at the top of each loop pass and set at the bottom, before main_RunFrameLoop(handler, 0x657c7).
- With a callback the result is overwritten with 0 on the next pass, so a nonzero return needs the callback itself to request the close.
- The code name io_MiddleButtonHeld is misleading: io_UpdateMouseClickState sets it when the right button is held.
- A right button hold while another person is already the reference goes to the normal click handling.
- d2_SelectionDialogActiveTab keeps the last tab between calls; 8 means no tab has rows.
- GOLD differs in struct layout only (1972 against 1952 bytes).

### [Tagesordnung (council agenda) dialog](machines/ui/ui-d2-tagesordnung-dialog.md)

- Text 0x139d is appended when a list is empty.

### [Talent level popup](machines/ui/ui-d2-talent-level-dialog.md)

- RELOC in GOLD (0x0054da20), GOLDDETL (0x0053be30) and GOLDTL.
- Text ids: 0x16c8 headline, 0x16c9 + base + kind * 6 talent name, 0x16e6 + level for levels below 6, 0x16ec + kind at the top level, 0x16f1 button line.
- Who writes action state -1 or -2 was not traced. The values are treated as cancel markers because the handler frees the action on them.

### [Talente (talent training) dialog](machines/ui/ui-d2-talente-dialog.md)

- Button 2 does nothing in the running, maxed and poor states (flag stays 0).
- The cost is stored in an unsigned char, so a privilege on the lowest band gives cost 0.

### [Taufe (baptism, change of confession) dialog](machines/ui/ui-d2-taufe-dialog.md)

- When the player cannot pay, the first entry does nothing and the form stays open.
- The confession name text is 0x197a or 0x197c plus the confession value, chosen by whether the year value is at least 0x75.
- d3_EndCameraAndUiMode is not reached on the two early returns or after message 0x1970.

### [Tavern card game dialog](machines/ui/ui-d2-card-game-dialog.md)

- The C body has status SIZE_MISMATCH. The transitions were read from GoldTL 0x005e6e00 and agree with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Both loops pass 0x777c7 as loop flags to main_RunFrameLoop.
- The return value is 1 for every exit from the round loop, including a quit before the round is settled.

### [Tavern dice game display step](machines/ui/ui-d2-wirtshaus-dice-step.md)

- The redraw interval starts at 2 ticks and is multiplied by 1.5 after every redraw.
- The wait loops call main_RunFrameLoop(0, 0x777c7) with no handler, so this is not a dialog of its own; it runs inside the dice game dialog.
- Modes 3 and 4 differ only in the text id (0x1885, 0x1886). What each text says was not looked up.

### [Tech tree (building upgrade) dialog](machines/ui/ui-d2-tech-tree-dialog.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- A node click refused by the tutorial (event 0x2b returns 0) skips the diagram update of that frame.
- The log markers around a purchase use the string "upgrade".
- GOLD (0x00591cd0) and GOLDDETL (0x0057fd30) have the same size, 1593 bytes; they were not compared instruction by instruction.

### [Text caret element](machines/ui/ui-text-caret-element.md)

- Read from the GOLDTL bytes of d2_UpdateSelectedControl (SIZE_MISMATCH C). The caret is not moved here while the user types. d2_HandleTextInput (0x00474300, SIZE_MISMATCH) also references the caret globals and was not read for this machine.
- GOLD uses the Y offset global 0x5febac and the image global 0x5fe758 instead of the constants 7 and d2_ExtraSymbolsResourceId + 8 (C text only).

### [Text line drawing tokens](machines/ui/ui-d2-markup-line-tokens.md)

- Read from GOLDTL native code (status SIZE_MISMATCH). The token switch uses the byte table at 0x0046bba4 and the jump table at 0x0046bb8c with base character 0x48. The case targets were decoded from the tables. The glyph loop and the default case at 0x0046b83b were only skimmed, and the transitions for the glyph loop cite the function start.

### [Text markup alignment mode](machines/ui/ui-d2-markup-align-mode.md)

- Native: $Z loads 0x100 at 0x0046d3a8, $R 0x40 at 0x0046d3bb, $B 0x80 at 0x0046d3fa, $L 0 at 0x0046d40d. The shared store is at 0x0046d3eb.
- The start value left is taken from the C body. The native initialisation was not located.

### [Text markup commands ($ escapes)](machines/ui/ui-d2-markup-text-escapes.md)

- Read from GOLDTL native code (status SIZE_MISMATCH). The command switch uses the byte table at 0x0046dd04 and the jump table at 0x0046dcb0 with base character 0x25. All case targets were decoded from the tables. The handler bodies were only skimmed, so the descriptions of $i variants, $M and $% are incomplete as marked.
- Handler addresses: A 0x0046c785, N 0x0046c80f, Y 0x0046c88d, i 0x0046c8e5, C 0x0046cd56, m 0x0046cd99, l 0x0046cf4c, M 0x0046cff3, t 0x0046d066, T 0x0046d17b, > 0x0046d240, < 0x0046d2a2, [ 0x0046d308, ] 0x0046d379, Z 0x0046d3a8, R 0x0046d3bb, B 0x0046d3fa, L 0x0046d40d, F 0x0046d429, % 0x0046d50a, default 0x0046d516.
- The plain text path (measuring, wrapping, the address of the $ test) was not read instruction by instruction. The transitions for it cite the function start.

### [Text placeholder expansion](machines/ui/ui-d2-placeholder-markup-dispatch.md)

- The C body is SIZE_MISMATCH in GOLDTL (6048 bytes), the only edition with a row for this function. The GOLDTL listing was read for the scanner: trigger test up to 0x0051c9be, dispatch at 0x0051ca00 through the jump table at 0x0051df28 with index bytes at 0x0051df88 for characters 0x25 to 0x77.
- Native case targets: C 0x51ca07, S and s 0x51ca43, F 0x51caa2, t 0x51ceb0, l 0x51ced4, T 0x51cef8, w 0x51cf9f, i 0x51cfe2, I 0x51d39f, m 0x51d491, W 0x51d523, u 0x51d63e, U 0x51d674, b 0x51d6bd, B 0x51d715, e 0x51d76d, E 0x51d777, N 0x51d7ef, a 0x51d890, r 0x51d96d, D 0x51da9f, G 0x51db24, percent 0x51de36, all others 0x51c9af. The set of letters matches the C switch.
- Unverified remainder: the bodies of all cases (what each letter substitutes, buffer arithmetic, the icon list writes) were taken from the C body and not checked against the binary. The entry checks before 0x0051c9be were also taken from the C body; the address 0x0051c8a0 cited for the rejection is one compare inside that block. The final length test (cmp with 0x17cf at 0x0051debd) was read from the listing.
- The grouping of letters into substitution and icon classes is a reading aid of this model. The code handles each letter in its own case.

### [Theater interior HUD](machines/ui/ui-d2-theater-interior-hud.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.

### [Theaterstueck (theatre performance) booking dialog, action 0xa0](machines/ui/ui-d2-show-blutrache-dialog.md)

- The theatre HUD opens this dialog from contact_THEATERSTUECK, and the run handler of action 0xa0 announces and plays a performance at the Zirkuszelt (circus tent), see actions/he-update-event0a0. The texts 0x41f4 to 0x41fb were not read.
- In the pending and running states the buttons are disabled through d2_SetElementEnabled, which the model expresses by having no button transitions there.
- GOLD reads the window width as a short at +8, the other editions as an int at +0xc.

### [Theatre cutscene picker (test menu)](machines/ui/ui-d2-theatre-cutscene-picker.md)

- The random start time of plague, fire and storm adds 7 to 10 hours when the hour field is at least 0x17, else 0 to 3 hours, plus 0 or 30 minutes.
- The source file has no ADDRESS annotation; functions.tsv lists the function only for GOLDTL at 0x005b3b60. The loop registers itself with that literal address.
- The source scans the entity table through literal addresses (0x7f4e06, 0x7f4ca2, 0x7f4ca0).

### [Tischlerei (joinery) interior HUD](machines/ui/ui-d2-tischlerei-interior-hud.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- d2_OpenContactEinkaufPanel(e) runs every frame after the hotspots are registered.

### [Title award popup](machines/ui/ui-d2-title-award-popup.md)

- Record states -1 and -2 are treated like an invalid record and free it.
- State 1 with no popup pointer falls back to state 0 (line 62).
- Title kinds come from record field +0xc0: 0x23, 0x24, 0x25 select text ids 0x42ad, 0x42af, 0x42ab (own) or 0x42ae, 0x42b0, 0x42ac (other). Person byte +0xd (8, 9 or other) selects the form of address.
- No GOLD row exists for this file.

### [Town overview fade transition](machines/ui/ui-d2-town-view-fade.md)

- Both functions exist only in GOLD and are RELOC.
- The function names come from the reconstruction. Which caller pairs them was not traced, so the two halves are joined here by their matching overlay and HUD calls.
- The meaning of overlay arguments 0x1e, 1 and 0x32, 10 (duration and mode) is defined by d2_CreateOverlaySprite, which was not read.

### [Town view and HUD](machines/ui/map-ui-hud.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Trade panel: moving goods by click](machines/ui/ui-d2-trade-inventory-transfer.md)

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- The three picked flags are inferred names: v38 is the result of the storage grid sync functions, has_cart_selection comes from the cart cargo controls and has_active_item_slots from d2_UpdateActiveItemSlots.
- Cart clicks arrive as dialog button actions on the cart control; storage and inventory clicks are tested through d2_HoveredWindow with io_LeftButtonClicked or io_LeftButtonPressed. The cart to inventory case tests the current element against the inventory window id at 0x6abb00.
- cm_SendSellObjekt is called as (target, source, good, amount, town, price) in most cases. The cart to inventory call in the C mirror passes (player, good, cart, amount, town, 0); the native argument order at 0x005bcb82 was not checked.
- In cart to storage, a refused good shows its message and the loop continues with the next cargo place, so one click can both move and refuse.
- Unverified: which good each control stands for is taken from the control image id minus 0xdf, as in the C mirror.

### [Trade panel: who may move goods in which direction](machines/ui/ui-d2-trade-panel-mode.md)

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- The per frame test does not clear flags set at setup except in the closed case, so the states describe the usual combinations, not every reachable one. The export state is left by the generic frame transitions.
- The meanings given to the frame fields v3c, v40 and v4c are inferred from how the transfer code uses them.

### [Trade route editor (cart route map)](machines/ui/ui-d2-trade-route-editor.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- Route points can be removed inside d2_EditRoutePointDialog; the points counter here does not model that.
- d2_UpdateRouteMapControlStates, d2_UpdateAllRoutePointImages and d2_PollRadioSlots run every frame.
- Only GOLDTL and GOLDDETL (0x004ad980) have this function in functions.tsv.

### [Trade route: choose good](machines/ui/ui-d2-choose-routing-good-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- At most 10 entry ids fit the local array; the code does not bound the count (lines 52 and 82).
- GOLD loads the form from an absolute address and uses other control field offsets (lines 15 to 29).
- Loop flags 0x657c7.

### [Trade transport dialog (import/export pages)](machines/ui/ui-d2-transport-dialog.md)

- The form background fades in: window alpha = min(0.25, (gm_GameTicks - t0) * 0.00133) with t0 taken at each rebuild.
- The button row has three buttons; the first (text g_14a566c) is hidden, the second is Import and the third Export.
- The source file has no ADDRESS annotation; functions.tsv lists GOLDTL 0x0059e090 only.

### [Training dialog unit row](machines/ui/ui-d2-training-row.md)

- The removal path at lines 63 to 76 does not destroy the row's item buttons and leaves their ids and Objekt ids in place. d2_ResetTrainingRows clears all fields without destroying elements.
- A listed entity gets no row when all 32 rows are taken (line 145).
- The function returns 1 when any item button of any row has a nonzero value (see ui-d2-training-row-item-button).
- GOLDTL and GOLDDETL are RELOC. GOLD has no row in functions.tsv. The C names only the GOLDDETL address of d2_ResetTrainingRows; functions.tsv lists it as RELOC on GOLDTL at 0x005c69d0.

### [Training row item button](machines/ui/ui-d2-training-row-item-button.md)

- The range update is d2_SetElementValue(button, 0, quantity, current value). That the element clamps the value to the range is assumed here; the clamp itself is in d2_SetElementValue.
- When a held type has no button and all six are taken, line 115 jumps to the value update with j == 6, which reads the button field one entry past the row's item array. This is what the RELOC body does.
- Item types whose Objekt prototype kind byte is 9 never get a button (line 103).

### [Tutorial chapter 1 focus lesson filter](machines/ui/ui-d2-tutorial-ch1-focus-filter.md)

- The filter compares d2_TutorialState[1] (the resume state) and writes both state words plus the timer state[3].
- Event ids 0xa and 7 are raised by callers that were not traced, so their game meaning is unknown.

### [Tutorial chapter 2 visit lesson filter](machines/ui/ui-d2-tutorial-ch2-visit-filter.md)

- d2_UpdateTutCh2Node13Step.c:9 and :16 are the same two writes for room type 0x13.
- Event ids are confirmed by their raisers: 0x19 in d2_UpdateBuildingGroundplan (room click), 0x1a and 0x1c in d2_UpdateBuildingCameraAndUi (right click leaves room or building). The raiser of 0x1b was not read.
- An enter event in a state other than 4 falls through to the leave test in the C, which cannot match because the event id differs.

### [Tutorial chapter 4 building action lesson filter](machines/ui/ui-d2-tutorial-ch4-action-filter.md)

- The three files differ only in building category, panel event id and action id list.
- A panel-open event after the action was started keeps the resume state and only refreshes state[0] and the timer.
- Building categories 2 and 0x12 and the action ids are prototype table values; their names were not looked up.

### [Tutorial completion countdown gauge](machines/ui/ui-d2-tutorial-progress-gauge.md)

- d2_OpenTutorialProgress and d2_CloseTutorialProgress were not read; the handle fields state[26] and state[27] are inferred from this file and d2_StartTutorial.

### [Tutorial cue box placement](machines/ui/ui-d2-tutorial-cue-form.md)

- The state word is d2_TutorialState[0x11] (struct tutor field state at +0x44). 4 means no form.
- After filling the box the lesson's cue callback (lesson +0x54) runs, and a running voice line is stopped before the cue's own sound starts.

### [Tutorial hint box blink](machines/ui/ui-d2-tutorial-hint-blink.md)

- Read from the native body of d2_StepTutorialStateMachine (NEAR_MATCHING). The 0x238 constant is at the add in case 4.
- The native order tests the hint delay first. When it has passed, the timer restarts whether or not a hint exists.

### [Tutorial lesson sequencer](machines/ui/ui-d2-tutorial-lesson.md)

- d2_StepTutorialStateMachine is NEAR_MATCHING in GOLDTL (0x0057e0a0) and GOLDDETL (0x00563e90). The jump table at 0x0057e828, every state write and every call were compared with the C text and agree. Case addresses are used as src.
- Simplification: when the page popup loses focus the native code copies state[1] to state[0] at 0x0057e12e and runs the switch for that state in the same call. The model stops at the restored state.
- Simplification: can_run folds three native tests (d2_TutorialPaused at 0x0057e155, d3_CameraAnimating and d2_InsideBuildingActive at 0x0057e166). State 1 also waits for d3_ActiveCameraAnimation to be 0.
- d2_ShowTutorialPage returning nonzero in state 1 makes the step return -4 without a state change. Not modelled.
- Lesson records are data that was not read. Field meanings come from how the code uses them. next_state values other than 10 and 11 are possible in data.
- The lesson filters at lesson +0x3c return 1 (handled), 3 (not for this lesson) or the value of the lesson logic. d2_DispatchTutorialEvent returns 0 while the game clock is paused, which makes callers discard the click.
- Whether anything calls d2_ShutdownTutorial after the last lesson was not traced.
- State 8 has no handler: jump table entry 0x0057e844 points at the common return 0x0057e822, and no code that was read assigns 8. It is left out of the state list.
- No GOLD row exists for d2_StepTutorialStateMachine in functions.tsv.

### [Tutorial main dialog: open and wait for continue](machines/ui/ui-d2-tutorial-main-dialog.md)

- A button action on another element than the continue button returns 0, also when Enter is down in the same frame (the key is only read when there is no button action, line 36).

### [Tutorial office step](machines/ui/ui-d2-tutorial-office-step.md)

- Any other action value returns at once.

### [Tutorial pointer arrow animation](machines/ui/ui-d2-tutorial-arrow.md)

- State word is d2_TutorialState +0x58, path index +0x54, phase start tick +0x5c, element handle +0x60, owning frame loop depth +0x64.
- The function does nothing when the lesson has no path table (lesson +0x64 is 0 or lesson +0x5c is below 1).
- GOLD 0x0057bb60 is SIZE_MISMATCH against this C. The GOLDTL and GOLDDETL bodies match.

### [Tutorial Schmiede (smithy) HUD](machines/ui/ui-d2-tutorial-schmiede-hud.md)

- d2_ClearStatusTextSlots runs again after the loop ends (line 88).
- d2_OpenContactEinkaufPanel(e) runs at the end of every frame.

### [Tutorial step input dispatch](machines/ui/ui-d2-tutorial-input-dispatch.md)

- Both functions are RELOC in GOLD, GOLDDETL and GOLDTL.
- The function writes want (+4) and, in most paths, state (+0). States other than 4, 5, 9, 10 and 0xb are handled by d2_StepTutorialStateMachine, which belongs to another part of this slice.
- The names for states 4, 5, 9, 10 and 0xb are derived from the transitions in this function. The game meaning of the third argument (0 and 1) is inferred from the paired open and close reports.
- d2_AdvanceTutCh3BookCue and d2_CheckTutorialStep0x1a read the same record but do not change it.

### [UI control drawing by kind](machines/ui/ui-d2-render-element-kinds.md)

- Read from GOLDTL native code (status SIZE_MISMATCH). The switch at 0x0046a37x subtracts 1 from the kind, compares with 0x46 and uses the byte table at 0x0046abe4 and the jump table at 0x0046abbc. All ten case targets were decoded from those tables and match the C switch.
- The code inside each case and the dirty rectangle logic before the switch were not read instruction by instruction. Their description follows the C body.
- d2_RenderFormToTextures (0x00471490) draws one form into book page textures with the same kind switch (tables 0x004719e0 and 0x004719c4): kinds 1, 4, 5/8, 0x41, 0x43 and 0x45 are handled, windows, text buttons and bitmaps are not.

### [UI surface lock state](machines/ui/ui-d2-surface-lock.md)

- Line numbers of d2_LockSurface are for the GOLDTL body (lines 115-141). The GOLD body above it uses DirectDraw Lock with an error report.

### [Unterschlagung (embezzlement) dialog](machines/ui/ui-d2-unterschlagung-dialog.md)

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The amount is (gm_RandomMod(0xb0) + 0x19) * the float at 0x664138 * the income value filled by amt_ProcessPrivilegeIncome.
- When the action blocker refuses, the accept button does nothing and the form stays open.
- GOLD (0x005ca9b0) is 589 bytes, one byte shorter; not compared.

### [User interface overview](machines/ui/ui-overview.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Video window message dispatch](machines/ui/ui-video-window-proc.md)

- Same code in GOLD 0x00422c90 and GOLDDETL 0x0041bf80 (all RELOC, 205 bytes).

### [Wache (guard house) interior HUD](machines/ui/ui-d2-wache-interior-hud.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.

### [Wachstube (guard room) menu](machines/ui/ui-d2-wachstube-menu.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- The storage dialog gets the entity id read from sv_SelectedBuilding + 0x14, not from the menu argument.

### [Wachstube (guard room) regeneration menu](machines/ui/ui-d2-wachstube-regen-menu.md)

- The two hotspot names are referenced only through the externs s_6aa3b0 and s_6ab2a0; their text was not read.

### [Wechselgebuehren (exchange fee) dialog](machines/ui/ui-d2-wechsel-gebuehren-dialog.md)

- The accept action code and the form name are macros (WECHSEL_ACCEPT, WECHSEL_FORM) that differ per edition; GOLD is 310 bytes, GOLDTL and GOLDDETL 311.

### [Werbung (courtship) dialog](machines/ui/ui-d2-courtship-dialog.md)

- The C body has status SIZE_MISMATCH in all three editions. Read from GoldTL 0x005d3120; it agrees with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Buttons are handled only in mode 4 (0x005d348c). A gift click that the player cannot pay leaves the dialog open.
- Gift reaction text: 0x1d02 plus a random index; the range depends on the progress step (0x005d353b to 0x005d3594).
- Loop flags 0x657c7.

### [Werbung (courtship) dialog](machines/ui/ui-d2-werbung-dialog.md)

- The accept code is the macro WERBUNG_ACCEPT; GOLD is 395 bytes, GOLDTL and GOLDDETL 398.
- d2_DialogButtonAction is reset to -1 and io_ClearInputButtonFlags(0x11) runs on exit.

### [What a clicked person says](machines/ui/ui-d2-person-speech-click.md)

- GOLDTL 0x00531d20 is NEAR_MATCHING. The gates, the byte table at 0x005325a8 with all 21 action kinds, the jump table at 0x00532554, every text base and the final selection were read from the native code and agree with the C.
- Action kinds were named from the actions slice and from the handler registration in he_RegisterEventHandlers.c. The texts themselves were not looked up.
- The town value is multiplied by 15 before it is truncated, so wordings of neighbouring quality steps overlap and a full value of 1.0 reaches into the next subject's lines.
- When the event remark is chosen but no event is current, the native code keeps the planned line; for small talk that is the first text of the subject (line = topic * 0xf + 0x11e9).
- The meaning of city statistics 0, 1 and 2 is not named in the code that was read.
- The function name says hover, but it acts only on a left click (io_LeftButtonClicked).

### [Window content drag with the right mouse button](machines/ui/ui-window-drag.md)

- The drag state is one set of globals, not per window. Only one window can be dragged at a time.
- On the release call the model restores the bounds to fixed numbers. The game restores whatever was saved on the press.
- GOLD (0x005a7b30): same logic with window offsets +0x258 (X) and +0x248 (Y) and GOLD globals (d2_GoldWindowDragActive and others).
- The meaning of g_100f1e8 and g_100f1ec (cursor position restored on release) is not named in the data tables.
- The code name io_MiddleButtonHeld is misleading: io_UpdateMouseClickState sets it when the right button stays down for more than 0xf ticks or moves more than 3 pixels.

### [Window smooth scroll step](machines/ui/ui-window-scroll.md)

- The C body is NEAR_MATCHING in GOLDTL and GOLDDETL and SIZE_MISMATCH in GOLD. The transitions were read from the GOLDTL bytes at 0x0046c310 and agree with the C text. The C names the +0x258 pair x and the +0x268 pair y. The model names them by use: d2_PositionControl receives +0x268 as the X delta and +0x258 as the Y delta.
- With a positive horizontal distance that is not a multiple of the step, the pending value goes negative on the last step and the next call corrects it on the negative branch.
- The writers of the pending distances (+0x260, +0x264) and of the limit (+0x254) are in other functions and were not traced here.
- GOLD (0x0046f830) adds a scroll bar sync before the relayout: when window control slot 0 is not -1 it reads the bar value with d2_GetControlValue, sets the vertical offset to (limit - height) * (100 - value) / 100 when bit 0 of the bar's +0x88 byte is set, disables the bar when limit < height, and clamps the offset to 0. This part comes from the GOLD C text, whose status is SIZE_MISMATCH, and was not checked against GOLD bytes.

### [Windows and controls](machines/ui/map-ui-widgets.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [Wine cellar dialog in the residence](machines/ui/ui-d2-wohnsitz-weinkeller-dialog.md)

- gm_ApplyEntityHealthDelta changes the real health, not the action points. The texts 0x42cf and 0x42d1 were not read.
- GOLD uses button action 0 for confirm (272 bytes against 277).
- ui-d2-weinkeller-dialog documents a different function, d2_RunWeinkellerDialog.

### [Wirtshaus (tavern) contact menu](machines/ui/ui-d2-wirtshaus-contact-menu.md)

- d2_OpenContactEinkaufPanel(target) runs at the top of every frame.

### [Wirtshaus (tavern) table menu](machines/ui/ui-d2-wirtshaus-table-menu.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- Setup (lines 51 to 82): both ob_KARTENTISCH_germ and ob_KARTENTISCH are hidden, then language 0 shows ob_KARTENTISCH_germ (falling back to ob_KARTENTISCH) and other languages show ob_KARTENTISCH.
- GOLDDETL registers the fourth hotspot with the literal ob_KARTENTISCH; GOLDTL passes the name copied for the current language. GOLDTL native size is 530 bytes, GOLDDETL 426.

### [Worker equipment dialog](machines/ui/ui-d2-equipment-dialog.md)

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The worker rows and display counters are shared with the Diebesgilde training dialog (d2_TrainingRows, d2_UpdateTrainingRows).
- The trade cart slots are scanned after the store slots with the same rules, except that the armed check is skipped (lines 174 to 206).
- Whether the store grid or the ware grid is drawn depends on the container type and the item definition class 0x11 or 0x05 (lines 118 to 127).
- Loop flags are 0x7d6c6 when bit 0x10000 of main_LoopFlags is set, otherwise 0x677c7. GoldTL and GoldDETL only.

### [Worker roster book (GOLD)](machines/ui/ui-d2-worker-roster-book.md)

- GOLD only (Europa1400Gold.exe, 5520 bytes). The C body is truncated and has status SIZE_MISMATCH, so this machine is read from native code.
- Verified natively: the loop frame 0x005ab218 to 0x005ac1b4 (right button test with d2_CanCloseWindowDuringTutorial, the calls fcn.005aaaf0, d2_UpdatePagedPanel and d2_HandleBookPageButton, scancodes 0xcd and 0xcb, the button action global 0xf8a668 and current element 0x5fe710), the call of d2_PromptSoeldnerAmountDialog at 0x005ab4f7, the calls of d2_PopulateBookActionGauge at 0x005abb12 and 0x005abb33, and the exit sequence from 0x005ac1ba to the tail jump into d3_EndCameraAndUiMode after d2_CloseBook at 0x005ac247.
- Unverified remainder: the set up code 0x005aacd0 to 0x005ab218 (form and page creation), and the branch conditions of the button handlers between 0x005ab275 and 0x005ac16d. For that range only the call sites named above are known. Which element id triggers which request, the guards on money and worker counts, and the use of the mercenary amount are not established.
- The exact instruction addresses of the key tests inside the loop were not recorded. Those transitions cite the loop start 0x005ab218.

### [Worker training and regeneration dialog](machines/ui/ui-d2-worker-training-dialog.md)

- Transitions were read from the GOLDTL native code (function status NEAR_MATCHING); the C body in the repository agrees with the native control flow where it was compared.
- The limit counter starts as kind 2 plus kind 3 trainings. For rows 0 and 1 a selected worker who is already in action 0x16 lowers the counter by one before the limit test; the guards here ignore that correction.
- The message g_14abc44 is shown only when the counter is 0 after the assignment loop.
- A disabled row has its control disabled by d2_SetElementEnabled; the click guards model that.
- GOLDDETL address is 0x005a9840; GOLD has no entry in functions.tsv.

### [Workshop and guard rooms](machines/ui/map-ui-workshops.md)

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.

### [World HUD chimney smoke phase](machines/ui/ui-d2-world-hud-smoke-phase.md)

- If the loop is entered during opening hours the counter stays at 0 until the first closing time, so the sequence seen is 0, 1, 2, 3.

### [World HUD loop (town view)](machines/ui/ui-d2-world-hud-loop.md)

- On the pending entry paths that enter an interior or a visit, d2_InsideBuildingActive is left set by this function; whoever clears it is outside this file.
- GOLD is 1445 bytes, GOLDTL and GOLDDETL 1443; GOLD casts the cursor position to short.
- main_BaseFrameLoopDepth is set to main_FrameLoopDepth every frame.

### [Zigeuner (gypsy camp) interior HUD](machines/ui/ui-d2-zigeuner-interior-hud.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- d3_UpdateBuildingInteriorState runs at the end of every frame.
- The storage dialog is called with entity id 0 here.

### [Zigeuner Blutrache (curse) dialog](machines/ui/ui-d2-blutrache-curse-dialog.md)

- Read from GOLDTL native code (status NEAR_MATCHING). Branches and calls of the whole function were read and match the C control flow. The transfer amount max(level, 1) * 32000 is taken from the C body at d2_RunBlutracheDialog.c:170, the native code at 0x005e5d37 shows the same compare and an 8 bit shift.
- The sound name is built from the string WAHRSAGERIN_FLUCH with the level.
- The target picker state links to ui-d2-target-picker, which keeps its own parent.

### [Zigeuner Blutrache (gypsy blood feud) dialog](machines/ui/ui-d2-zigeuner-blutrache-dialog.md)

- The picker result is not tracked per card here; victim and helpers must be set by hand in the simulator. A cancelled picker clears the card.
- GOLD reads the window width as a short at stride 964, the other editions as an int at stride 972. GOLD is 1709 bytes, GOLDTL and GOLDDETL 1685.
- The start button is disabled by d2_SetElementEnabled when there is no victim or the cost is 0; the guard models that.

### [Zigeuner contact menu](machines/ui/ui-d2-contact-menu.md)

- GoldTL and GoldDETL only. Loop flags 0x67fff.

### [Zollamt (customs office) menu](machines/ui/ui-d2-zollamt-menu.md)

- Hotspot names are referenced through externs s_6ab3a0, s_6ab394, s_6aa34c, s_6a9924, s_6ab384 and s_6ab368; the labels here come from the text ids and handlers, not from the strings.

### [Zunft (guild) level 2 Aufruhr dialog](machines/ui/ui-d2-zunft-level2-dialog.md)

- The stock check is repeated at the click; if it fails then, the first entry does nothing.
- The function returns 1 whenever the form was shown, also after cancel.

### [Zunft (guild) level 2 menu](machines/ui/ui-d2-zunft-level2-menu.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.

### [Zunft (guild) menu](machines/ui/ui-d2-zunft-menu.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- The loop registers itself under the address of d2_RunZunftLevel2Menu, not its own.

### [Zunft (guild) price manipulation menu](machines/ui/ui-d2-zunft-preismanip-menu.md)

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.

### [Zunft Preismanipulation (guild price manipulation) dialog](machines/ui/ui-d2-zunft-preismanipulation-dialog.md)

- The button texts are macros per edition (ZUNFT_BUTTON1..3); the labels raise and lower are inferred from the direction values 1 and -1, not from the texts.
- GOLD is 998 bytes, GOLDTL and GOLDDETL 982.

