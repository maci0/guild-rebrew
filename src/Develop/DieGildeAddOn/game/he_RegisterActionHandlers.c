void he_StartUpgradeDummy();
void he_RunUpgradeDummy();
void he_RunHireWorkerJob();
void he_InitAction0x07Kugel();
void he_AllocTransport();
void he_RunTransport();
void he_StartReparatur();
void he_StartEventMessagebox();
void he_RunEventMessagebox();
void he_RunBuildingExpansion();
void he_StartLagerErweitern();
void he_RunLagerErweitern();
void he_StartKraeuter();
void he_RunKraeuter();
void he_StartGetier();
void he_RunGetier();
void he_RunTrainierenSkill();
void he_InitAction0x17();
void he_ScheduleSabotage();
void he_RunSabotage();
void he_InitSpionage();
void he_RunSpionage();
void he_AllocPruegelAction();
void he_RunPruegel();
void he_RunBuildingOfferAction();
void he_StartGebaeudeReparieren();
void he_RunGebaeudeReparieren();
void he_StartAction0x1e();
void he_RunSetGebUpgrade();
void he_StartGebAbreissen();
void he_UpdateGebAbreissen();
void he_StartGebaeudeKaufangebot();
void he_RunSellGebaeudeObjekt();
void he_AllocKredit();
void he_RunKredit();
void he_ResetActionEndTime();
void he_RunMeisterpruefungFinish();
void he_InitMeisterpruefungNotice();
void he_RunMeisterpruefungNotice();
void he_InitMeisterpruefungPassed();
void he_RunMeisterpruefungPassed();
void he_StartAction0x27();
void he_RunAction0x27();
void he_StartErnten();
void he_UpdateErnten();
void he_InitEntlassen();
void he_HandleEntlassen();
void he_StartBefoerdern();
void he_RunBefoerdern();
void he_RunWorkerQuitAction();
void he_StartWorkerQuitAction(char* h);
void he_StartSimPersonal(char* h);
void he_StartNightWatchmanAnnouncements(char* h);
void he_RunRouteSupervisor(char* h);
void he_StartWorkerStealAction();
void he_RunWorkerBonus();
void he_StartCaptiveReleaseOffer();
void he_RunCaptiveReleaseOffer();
void he_RunDailyRoutine();
void he_StartMarktSupervisor();
void he_RunMarktSupervisor();
void he_RunEntfuehren();
void he_InitAction0x3d();
void he_RunEntfuehrungHostage();
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void he_StartEinbruch();
void he_RunEinbruch();
void he_InitGebSpionage();
void he_RunGebSpionage();
void he_InitAngriff();
void he_RunAngriff();
void he_StartFireEvent();
void he_StartHausbrand();
void he_StartWeatherStorm();
void he_RunWeatherStorm();
void he_StartHeilen();
void he_RunHeilen();
void he_StartInitBetrieb();
void he_RunInitBetrieb();
void he_AllocDiePlayer();
void he_RunNightWatchmanAnnouncements();
void he_InitRaubzug();
void he_RunRaubzug();
void he_InitAction0x7c();
void he_RunEntityFatigue();
void he_OpenProfessionHelpEvents();
void he_RunEvent0x84Rumors();
void he_StartEvent0x85();
void he_RunEvent0x85();
void he_StartTradeCartRoutes();
extern char he_RumorMessageOrder[];

unsigned int he_RegisterHandler(int, unsigned int, unsigned int);
unsigned int he_RegisterActionMeta(unsigned int, char*, unsigned int, unsigned int, unsigned int);
void gm_GenerateShuffledIndices(unsigned int, unsigned int);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void he_SetActionDeadlineToCurrentTime();
#define he_StartHireWorkerJob he_InitAction0x07Kugel
#define he_StartBuildingExpansion he_StartLagerErweitern
#define he_InitMeisterpruefungNotice he_SetActionDeadlineToCurrentTime
#define he_InitEntlassen he_InitGebSpionage
#define he_StartWorkerStealAction he_ResetActionEndTime
#define he_StartLoesegeld he_StartCaptiveReleaseOffer
#define he_InitAngriff he_InitGebSpionage
#define he_InitRaubzug he_InitGebSpionage
#elif defined(REBREW_GOLDDETL)
void he_StartFriedhofStealAction();
void he_StartSkillDuelEvent();
#define he_StartHireWorkerJob he_InitAction0x07Kugel
#define he_StartBuildingExpansion he_StartLagerErweitern
#define he_ResetActionEndTime he_StartFriedhofStealAction
#define he_InitMeisterpruefungNotice he_StartSkillDuelEvent
#define he_InitEntlassen he_InitAngriff
#define he_StartWorkerStealAction he_StartFriedhofStealAction
#define he_StartCaptiveReleaseOffer he_StartLoesegeld
#define he_InitGebSpionage he_InitAngriff
#define he_InitRaubzug he_InitAngriff
#endif

/* ADDRESS: GOLDTL 0x00570960 */
/* ADDRESS: GOLDDETL 0x00556920 */
/* ADDRESS: GOLDDE 0x00568310 */
unsigned int he_RegisterActionHandlers(void)
{
	if (he_RegisterHandler(2, (int) he_StartUpgradeDummy, (int) he_RunUpgradeDummy)) {
		return 1;
	}
	if (he_RegisterHandler(6, (int) he_StartHireWorkerJob, (int) he_RunHireWorkerJob)) {
		return 1;
	}
	if (he_RegisterHandler(7, (int) he_InitAction0x07Kugel, (int) he_RunHireMasterJob)) {
		return 1;
	}
	if (he_RegisterHandler(0xf, (int) he_AllocTransport, (int) he_RunTransport)) {
		return 1;
	}
	if (he_RegisterHandler(0x10, (int) he_StartReparatur, (int) he_RunObjektReparatur)) {
		return 1;
	}
	if (he_RegisterHandler(0x11, (int) he_StartEventMessagebox, (int) he_RunEventMessagebox)) {
		return 1;
	}
	if (he_RegisterHandler(0x12, (int) he_StartBuildingExpansion, (int) he_RunBuildingExpansion)) {
		return 1;
	}
	if (he_RegisterHandler(0x13, (int) he_StartLagerErweitern, (int) he_RunLagerErweitern)) {
		return 1;
	}
	if (he_RegisterHandler(0x14, (int) he_StartKraeuter, (int) he_RunKraeuter)) {
		return 1;
	}
	he_RegisterActionMeta(0x14, 0, 1, 0x500, 0xae);
	if (he_RegisterHandler(0x15, (int) he_StartGetier, (int) he_RunGetier)) {
		return 1;
	}
	he_RegisterActionMeta(0x15, "Getier", 1, 0x500, 0xae);
	if (he_RegisterHandler(0x16, (int) he_InitTrainieren, (int) he_RunTrainierenSkill)) {
		return 1;
	}
	he_RegisterActionMeta(0x16, "Trainieren", 0, 0x509, -1);
	if (he_RegisterHandler(0x17, (int) he_InitAction0x17, (int) he_RunAction0x17)) {
		return 1;
	}
	if (he_RegisterHandler(0x19, (int) he_ScheduleSabotage, (int) he_RunSabotage)) {
		return 1;
	}
	if (he_RegisterHandler(0x18, (int) he_InitSpionage, (int) he_RunSpionage)) {
		return 1;
	}
	if (he_RegisterHandler(0x1a, (int) he_AllocPruegelAction, (int) he_RunPruegel)) {
		return 1;
	}
	if (he_RegisterHandler(0x1b, (int) he_StartGebVerkaufen, (int) he_RunBuildingOfferAction)) {
		return 1;
	}
	if (he_RegisterHandler(0x1c, (int) he_StartGebaeudeReparieren, (int) he_RunGebaeudeReparieren)) {
		return 1;
	}
	if (he_RegisterHandler(0x1e, (int) he_StartAction0x1e, (int) he_RunSetGebUpgrade)) {
		return 1;
	}
	if (he_RegisterHandler(0x20, (int) he_StartGebAbreissen, (int) he_UpdateGebAbreissen)) {
		return 1;
	}
	if (he_RegisterHandler(0x21, (int) he_StartGebaeudeKaufangebot, (int) he_RunGebaeudeKaufangebot)) {
		return 1;
	}
	if (he_RegisterHandler(0x1f, (int) he_StartSellGebaeudeObjekt, (int) he_RunSellGebaeudeObjekt)) {
		return 1;
	}
	if (he_RegisterHandler(0x23, (int) he_AllocKredit, (int) he_RunKredit)) {
		return 1;
	}
	if (he_RegisterHandler(0x24, (int) he_ResetActionEndTime, (int) he_RunMeisterpruefungFinish)) {
		return 1;
	}
	if (he_RegisterHandler(0x25, (int) he_InitMeisterpruefungNotice, (int) he_RunMeisterpruefungNotice)) {
		return 1;
	}
	if (he_RegisterHandler(0x26, (int) he_InitMeisterpruefungPassed, (int) he_RunMeisterpruefungPassed)) {
		return 1;
	}
	if (he_RegisterHandler(0x27, (int) he_StartAction0x27, (int) he_RunAction0x27)) {
		return 1;
	}
	if (he_RegisterHandler(0x28, (int) he_StartErnten, (int) he_UpdateErnten)) {
		return 1;
	}
	he_RegisterActionMeta(0x28, 0, 1, 0x4ff, 0xbc);
	if (he_RegisterHandler(0x31, (int) he_InitEntlassen, (int) he_HandleEntlassen)) {
		return 1;
	}
	if (he_RegisterHandler(0x32, (int) he_StartBefoerdern, (int) he_RunBefoerdern)) {
		return 1;
	}
	if (he_RegisterHandler(0x33, (int) he_StartWorkerQuitAction, (int) he_RunWorkerQuitAction)) {
		return 1;
	}
	if (he_RegisterHandler(0x34, (int) he_StartWorkerStealAction, (int) he_RunWorkerStealAction)) {
		return 1;
	}
	if (he_RegisterHandler(0x38, (int) he_InitAction0x38, (int) he_RunWorkerBonus)) {
		return 1;
	}
	if (he_RegisterHandler(0x39, (int) he_StartCaptiveReleaseOffer, (int) he_RunCaptiveReleaseOffer)) {
		return 1;
	}
	if (he_RegisterHandler(0x3a, (int) he_StartSimPersonal, (int) he_RunDailyRoutine)) {
		return 1;
	}
	if (he_RegisterHandler(0x3b, (int) he_StartMarktSupervisor, (int) he_RunMarktSupervisor)) {
		return 1;
	}
	if (he_RegisterHandler(0x3c, (int) he_StartEntfuehren, (int) he_RunEntfuehren)) {
		return 1;
	}
	he_RegisterActionMeta(0x3c, 0, 0, 0x504, -1);
	if (he_RegisterHandler(0x3d, (int) he_InitAction0x3d, (int) he_RunEntfuehrungHostage)) {
		return 1;
	}
	if (he_RegisterHandler(0x3e, (int) he_StartLoesegeld, (int) gm_HandleLoesegeld)) {
		return 1;
	}
	if (he_RegisterHandler(0x3f, (int) he_StartEinbruch, (int) he_RunEinbruch)) {
		return 1;
	}
	he_RegisterActionMeta(0x3f, 0, 0, 0x50a, -1);
	if (he_RegisterHandler(0x40, (int) he_InitGebSpionage, (int) he_RunGebSpionage)) {
		return 1;
	}
	he_RegisterActionMeta(0x40, 0, 0, 0x503, -1);
	if (he_RegisterHandler(0x48, (int) he_StartUeberfall, (int) he_RunUeberfall)) {
		return 1;
	}
	he_RegisterActionMeta(0x48, 0, 0, 0x502, -1);
	if (he_RegisterHandler(0x49, (int) he_InitAngriff, (int) he_RunAngriff)) {
		return 1;
	}
	he_RegisterActionMeta(0x49, 0, 0, 0x50a, -1);
	if (he_RegisterHandler(0x4e, (int) he_StartFireEvent, (int) he_RunFireEvent)) {
		return 1;
	}
	if (he_RegisterHandler(0x4f, (int) he_StartHausbrand, (int) he_RunHausbrand)) {
		return 1;
	}
	if (he_RegisterHandler(0x50, (int) he_StartWeatherStorm, (int) he_RunWeatherStorm)) {
		return 1;
	}
	if (he_RegisterHandler(0x6c, (int) he_StartHeilen, (int) he_RunHeilen)) {
		return 1;
	}
	he_RegisterActionMeta(0x6c, "Heilen", 0, 0x505, -1);
	if (he_RegisterHandler(0x6e, (int) he_StartInitBetrieb, (int) he_RunInitBetrieb)) {
		return 1;
	}
	if (he_RegisterHandler(0x71, (int) he_AllocDiePlayer, (int) he_RunDeathAnimation)) {
		return 1;
	}
	if (he_RegisterHandler(0x72, (int) he_AllocKillPlayer, (int) he_RunCharacterDeath)) {
		return 1;
	}
	if (he_RegisterHandler(0x73, (int) he_StartNightWatchmanAnnouncements, (int) he_RunNightWatchmanAnnouncements)) {
		return 1;
	}
	if (he_RegisterHandler(0x75, (int) he_InitRaubzug, (int) he_RunRaubzug)) {
		return 1;
	}
	he_RegisterActionMeta(0x75, 0, 0, 0x502, -1);
	if (he_RegisterHandler(0x7c, (int) he_InitAction0x7c, (int) he_RunEntityFatigue)) {
		return 1;
	}
	if (he_RegisterHandler(0x83, (int) he_OpenProfessionHelpEvents, (int) he_RunEvent0x83TextQueue)) {
		return 1;
	}
	if (he_RegisterHandler(0x84, (int) he_InitEvent0x84Rumors, (int) he_RunEvent0x84Rumors)) {
		return 1;
	}
	if (he_RegisterHandler(0x85, (int) he_StartEvent0x85, (int) he_RunEvent0x85)) {
		return 1;
	}
	if (he_RegisterHandler(0xa6, (int) he_StartTradeCartRoutes, (int) he_RunRouteSupervisor)) {
		return 1;
	}
	gm_GenerateShuffledIndices(0x1a, (int) &he_RumorMessageOrder);
	return 0;
}
