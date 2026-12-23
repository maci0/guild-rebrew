#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
void he_EventCreateHandler34Noop();
void he_EventDispatchHandler34Noop();
void he_RunAction0x2c();
void he_FinishCourtAction();
void he_RunAction0x42EntityMsg();
void he_StartDuellCutscene();
void he_StartRaubritter();
void he_StepActionTimer();
#include "Develop/DieGildeAddOn/command/command.h"
void he_StartSchutzgeldDialog();
void he_FreeActionHandler123StepThunk();
int he_RegisterHandler(int, void*, void*);
int he_RegisterActionMeta(int, char*, int, int, int);
void he_InitializeAction41Time(void);
void he_FreeActionEvent41Thunk(void);
void he_StartElectionCampaign(char* p);
void he_RunPredigt(int action);
void he_StartCourtAction(void);
void he_StartAction0x2e(char* entity);
void he_HandleAction0x2e(void);
void he_StartSkillDuelEvent(void);
void he_RunSkillDuelEvent(char* action_record);
void he_StartFreeAction(void);
void he_UpdateFest(void);
void he_InitInvitation(void);
void he_RunInvitation();
void he_RunAction53(void);
void he_StartRandomEvent(void);
void he_InitStreife(void);
void he_UpdateRobberyAction(void);
void he_InitDuellIntro(void);
void he_RunDuellCutscene();
void he_HandleAction0x4b(void);
void he_InitAction0x52(void);
void he_InitEvent053(void);
void he_RunEvent053(int a);
void he_InitAction0x56(void);
void he_RunGambleBet(void);
void he_RunPeriodicApDrain(void);
void he_RunChildBirth(void);
void he_AllocLevelTraining(void);
void he_RunLevelTraining(char* t);
void he_AllocApTraitAction(void);
void he_AllocTalentBoost(void);
void he_RunTalentBoost(char* actionRecord);
void he_RunPlagueEvent(char* ev);
void he_RunTaschendieb();
void he_InitSchutzgeld(void);
void he_RunSchutzgeld(char* self);
void he_AllocMultiActorAction(void);
void he_RunUmlandPatrol(char* obj);
void he_StartSimUnfall(void);
void he_StartPacht(void);
void he_RunPacht(char* e);
void he_RunTitleGrantEvent(void);
void gm_SimulateWirtshaus(char* action);
void he_InitAction0x6bGedicht(void);
void he_RunBardeEvent(char* obj);
void he_InitAction0x6d(void);
void he_RunCityPopulationEvent(char* p);
void he_RunAction0x6f(char* e);
void he_InitSimKrankheiten(void);
void RunSimKrankheiten(void);
void he_RunDunkleEcke(char* dlg);
void he_AllocUnkendunk(void);
void he_RunUnkendunk(char* obj);
void he_PickNextSensenmannTarget(char* e);
void he_BroadcastLeaderboard(void);
void he_RunPoliticians(void);
void he_FreeActionHandler123InitThunk(void);
void he_InitOfficeAudit(char* action);
void he_RunOfficeAudit(char* action);
void he_StartMeisterpruefungNotice(void);
void he_AllocAction0x7f(char* o);
void he_StartCountdownAction(unsigned char* e);
void he_RunCountdownAction(void);
void he_AllocDailyCouncilEvent(void);
void he_RunDailyCouncilEvent();
void he_StartTutorialEvent(void);
void he_UpdateTutorialEvent(void);
void he_InitTitleAward(char* o);
void d2_ShowTitleAward(char* o);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp();
void he_SetActionDeadlineToCurrentTime(void);
void he_ScheduleActionFromCurrentTime(void);
void he_StepCourtshipAction(char* e);
void he_ResetActionEndTime(char* object);
void he_InitTimedActionState(void);
#define he_EventDispatchHandler34Noop d2_NoOp
#define he_EventCreateHandler34Noop d2_NoOp
#define he_FreeActionEvent41Thunk he_RunFreeAction
#define he_InitializeAction41Time he_SetActionDeadlineToCurrentTime
#define he_FinishCourtAction he_RunFreeAction
#define he_StartCourtAction he_RunFreeAction
#define he_StartSkillDuelEvent he_SetActionDeadlineToCurrentTime
#define he_StartFreeAction he_RunFreeAction
#define he_InitInvitation he_ScheduleActionFromCurrentTime
#define he_RunCourtship he_StepCourtshipAction
#define he_StartRaubritter he_InitAction0x56
#define he_StartMeisterpruefungPrompt he_ResetActionEndTime
#define he_AllocBuildingDamageEvent he_AllocSellObjekt
#define he_StartPeriodicApDrain he_StartPeriodicStipend
#define he_StartSimUnfall he_InitTimedActionState
#define he_InitSimKrankheiten he_InitTimedActionState
#define he_FreeActionHandler123StepThunk he_RunFreeAction
#define he_FreeActionHandler123InitThunk he_RunFreeAction
#define he_StartMeisterpruefungNotice he_ScheduleActionFromCurrentTime
#define he_StartSideChange he_StartCountdownAction
#elif defined(REBREW_GOLDDETL)
void he_FreeActionHandlerThunk(void);
void he_StartFriedhofStealAction(char* object);
#define he_FreeActionEvent41Thunk he_FreeActionHandlerThunk
#define he_InitializeAction41Time he_StartSkillDuelEvent
#define he_FinishCourtAction he_FreeActionHandlerThunk
#define he_StartCourtAction he_FreeActionHandlerThunk
#define he_RunFreeAction he_FreeActionHandlerThunk
#define he_StartFreeAction he_FreeActionHandlerThunk
#define he_StartRaubritter he_InitAction0x56
#define he_StartMeisterpruefungPrompt he_StartFriedhofStealAction
#define he_AllocSellObjekt he_AllocBuildingDamageEvent
#define he_StartPeriodicApDrain he_StartPeriodicStipend
#define he_InitSimKrankheiten he_StartSimUnfall
#define he_FreeActionHandler123StepThunk he_FreeActionHandlerThunk
#define he_FreeActionHandler123InitThunk he_FreeActionHandlerThunk
#define he_StartMeisterpruefungNotice he_InitInvitation
#define he_StartSideChange he_StartCountdownAction
#endif

/* ADDRESS: GOLDTL 0x0055b3e0 */
/* ADDRESS: GOLDDETL 0x00541690 */
/* ADDRESS: GOLDDE 0x00553060 */
int he_RegisterEventHandlers(void)
{
	if (he_RegisterHandler(34, (void*) he_EventCreateHandler34Noop, (void*) he_EventDispatchHandler34Noop) != 0) {
		return 1;
	}
	if (he_RegisterHandler(41, (void*) he_InitializeAction41Time, (void*) he_FreeActionEvent41Thunk) != 0) {
		return 1;
	}
	if (he_RegisterHandler(42, (void*) he_StartElectionCampaign, (void*) he_RunElectionCampaign) != 0) {
		return 1;
	}
	if (he_RegisterHandler(43, (void*) he_AllocPredigt, (void*) he_RunPredigt) != 0) {
		return 1;
	}
	if (he_RegisterHandler(44, (void*) he_StartCourtTrial, (void*) he_RunAction0x2c) != 0) {
		return 1;
	}
	if (he_RegisterHandler(45, (void*) he_StartCourtAction, (void*) he_FinishCourtAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(46, (void*) he_StartAction0x2e, (void*) he_HandleAction0x2e) != 0) {
		return 1;
	}
	if (he_RegisterHandler(47, (void*) he_StartSkillDuelEvent, (void*) he_RunSkillDuelEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(48, (void*) he_StartFreeAction, (void*) he_RunFreeAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(55, (void*) he_StartFest, (void*) he_UpdateFest) != 0) {
		return 1;
	}
	if (he_RegisterHandler(54, (void*) he_InitInvitation, (void*) he_RunInvitation) != 0) {
		return 1;
	}
	if (he_RegisterHandler(53, (void*) he_StartPamphlet, (void*) he_RunAction53) != 0) {
		return 1;
	}
	if (he_RegisterHandler(65, (void*) he_StartCourtship, (void*) he_RunCourtship) != 0) {
		return 1;
	}
	if (he_RegisterHandler(66, (void*) he_StartRandomEvent, (void*) he_RunAction0x42EntityMsg) != 0) {
		return 1;
	}
	if (he_RegisterHandler(67, (void*) he_InitStreife, (void*) he_UpdateRobberyAction) != 0) {
		return 1;
	}
	he_RegisterActionMeta(67, 0, 0, 1287, -1);
	if (he_RegisterHandler(68, (void*) he_StartRazzia, (void*) he_RunRazzia) != 0) {
		return 1;
	}
	if (he_RegisterHandler(69, (void*) he_StartDuellChallenge, (void*) he_RunDuellChallenge) != 0) {
		return 1;
	}
	if (he_RegisterHandler(70, (void*) he_InitDuellIntro, (void*) he_RunDuellIntro) != 0) {
		return 1;
	}
	if (he_RegisterHandler(71, (void*) he_StartDuellCutscene, (void*) he_RunDuellCutscene) != 0) {
		return 1;
	}
	if (he_RegisterHandler(74, (void*) he_AllocRndGeselle, (void*) he_RunHireJourneymanAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(75, (void*) he_StartAction0x4b, (void*) he_HandleAction0x4b) != 0) {
		return 1;
	}
	if (he_RegisterHandler(81, (void*) he_StartRaubritter, (void*) he_StepActionTimer) != 0) {
		return 1;
	}
	if (he_RegisterHandler(82, (void*) he_InitAction0x52, (void*) he_RunAction0x52) != 0) {
		return 1;
	}
	if (he_RegisterHandler(83, (void*) he_InitEvent053, (void*) he_RunEvent053) != 0) {
		return 1;
	}
	if (he_RegisterHandler(84, (void*) he_StartMeisterpruefungPrompt, (void*) he_RunMeisterpruefungPrompt) != 0) {
		return 1;
	}
	if (he_RegisterHandler(85, (void*) he_InitMeisterpruefDialog, (void*) he_RunMeisterpruefungExam) != 0) {
		return 1;
	}
	if (he_RegisterHandler(86, (void*) he_InitAction0x56, (void*) he_RunGambleBet) != 0) {
		return 1;
	}
	if (he_RegisterHandler(87, (void*) he_AllocSellObjekt, (void*) cm_RequestSellObjekt) != 0) {
		return 1;
	}
	if (he_RegisterHandler(88, (void*) he_AllocBuildingDamageEvent, (void*) he_RunBuildingDamageEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(90, (void*) he_ScheduleDelayedAction, (void*) he_RunAction0x5a) != 0) {
		return 1;
	}
	if (he_RegisterHandler(91, (void*) he_StartPeriodicStipend, (void*) he_RunPeriodicStipend) != 0) {
		return 1;
	}
	if (he_RegisterHandler(92, (void*) he_StartPeriodicApDrain, (void*) he_RunPeriodicApDrain) != 0) {
		return 1;
	}
	if (he_RegisterHandler(93, (void*) he_InitAction0x5d, (void*) he_RunChildBirth) != 0) {
		return 1;
	}
	if (he_RegisterHandler(94, (void*) he_AllocLevelTraining, (void*) he_RunLevelTraining) != 0) {
		return 1;
	}
	if (he_RegisterHandler(95, (void*) he_AllocApTraitAction, (void*) he_RunApTraitAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(96, (void*) he_AllocTalentBoost, (void*) he_RunTalentBoost) != 0) {
		return 1;
	}
	if (he_RegisterHandler(89, (void*) he_AllocPlagueEvent, (void*) he_RunPlagueEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(97, (void*) he_StartTaschendieb, (void*) he_RunTaschendieb) != 0) {
		return 1;
	}
	he_RegisterActionMeta(97, 0, 0, 1287, -1);
	if (he_RegisterHandler(99, (void*) he_StartSchutzgeldDialog, (void*) he_RunSchutzgeldDialog) != 0) {
		return 1;
	}
	if (he_RegisterHandler(98, (void*) he_InitSchutzgeld, (void*) he_RunSchutzgeld) != 0) {
		return 1;
	}
	he_RegisterActionMeta(98, 0, 0, 1294, -1);
	if (he_RegisterHandler(100, (void*) he_AllocBetriebsPruefung, (void*) he_RunBetriebsPruefung) != 0) {
		return 1;
	}
	he_RegisterActionMeta(100, 0, 0, 1287, -1);
	if (he_RegisterHandler(101, (void*) he_AllocMultiActorAction, (void*) he_RunUmlandPatrol) != 0) {
		return 1;
	}
	he_RegisterActionMeta(101, 0, 0, 1287, -1);
	if (he_RegisterHandler(102, (void*) he_StartSimUnfall, (void*) RunSimUnfall) != 0) {
		return 1;
	}
	if (he_RegisterHandler(103, (void*) he_StartPacht, (void*) he_RunPacht) != 0) {
		return 1;
	}
	if (he_RegisterHandler(104, (void*) he_InitSimulateWirtshaus, (void*) gm_SimulateWirtshaus) != 0) {
		return 1;
	}
	if (he_RegisterHandler(105, (void*) he_InitAction0x69, (void*) he_RunTitleGrantEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(106, (void*) he_StartTalentLevelAction, (void*) d2_HandleTalentLevelDialog) != 0) {
		return 1;
	}
	if (he_RegisterHandler(107, (void*) he_InitAction0x6bGedicht, (void*) he_RunBardeEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(109, (void*) he_InitAction0x6d, (void*) he_RunCityPopulationEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(111, (void*) he_StartAllocGeliebte, (void*) he_RunAction0x6f) != 0) {
		return 1;
	}
	if (he_RegisterHandler(112, (void*) he_InitSimKrankheiten, (void*) RunSimKrankheiten) != 0) {
		return 1;
	}
	if (he_RegisterHandler(116, (void*) he_InitDunkleEcke, (void*) he_RunDunkleEcke) != 0) {
		return 1;
	}
	if (he_RegisterHandler(118, (void*) he_AllocSmokeEffect, (void*) he_RunTimedEffectAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(119, (void*) he_AllocUnkendunk, (void*) he_RunUnkendunk) != 0) {
		return 1;
	}
	if (he_RegisterHandler(120, (void*) he_PickNextSensenmannTarget, (void*) EvtSensenmann) != 0) {
		return 1;
	}
	if (he_RegisterHandler(121, (void*) he_InitAction0x79Report, (void*) he_BroadcastLeaderboard) != 0) {
		return 1;
	}
	if (he_RegisterHandler(122, (void*) he_InitPoliticians, (void*) he_RunPoliticians) != 0) {
		return 1;
	}
	if (he_RegisterHandler(123, (void*) he_FreeActionHandler123InitThunk, (void*) he_FreeActionHandler123StepThunk) !=
		0) {
		return 1;
	}
	if (he_RegisterHandler(125, (void*) he_InitOfficeAudit, (void*) he_RunOfficeAudit) != 0) {
		return 1;
	}
	if (he_RegisterHandler(126, (void*) he_StartMeisterpruefungNotice, (void*) he_RunMeisterpruefungNoticePrompt) !=
		0) {
		return 1;
	}
	if (he_RegisterHandler(127, (void*) he_AllocAction0x7f, (void*) he_RunAction0x7f) != 0) {
		return 1;
	}
	if (he_RegisterHandler(128, (void*) he_StartCountdownAction, (void*) he_RunCountdownAction) != 0) {
		return 1;
	}
	if (he_RegisterHandler(129, (void*) he_StartSideChange, (void*) he_RunSideChange) != 0) {
		return 1;
	}
	if (he_RegisterHandler(130, (void*) he_StartAction0x82SkillModifier, (void*) he_HandleAction0x82SkillModifier) !=
		0) {
		return 1;
	}
	if (he_RegisterHandler(134, (void*) he_AllocDailyCouncilEvent, (void*) he_RunDailyCouncilEvent) != 0) {
		return 1;
	}
	if (he_RegisterHandler(135, (void*) he_StartTutorialEvent, (void*) he_UpdateTutorialEvent) != 0) {
		return 1;
	}
	return he_RegisterHandler(165, (void*) he_InitTitleAward, (void*) d2_ShowTitleAward) != 0;
}
