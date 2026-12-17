/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern int d2_GroundplanDirtyFlag;
extern int gm_TurnTickCounter;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char gm_RoundSkipPromptFlag;
extern int gm_BookSceneModelId;
extern int d3snd_RainSampleBank;
extern int d3snd_WindSampleBank;
extern int d3snd_ThunderSampleBank;
extern int d3snd_CartSampleBank;
extern int d3snd_FootstepSampleBank;
extern int gm_RoundSummaryShown;
extern char* d2_SelectedBuilding;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void he_TickEventDeals(void);
int d3_AcquireModel(char*, char*);
int sb_LoadSampleBank(char*, int);
void d3_ResetSceneContextIndices(void);

/* ADDRESS: GOLDDETL 0x00526430 */
void gm_InitGameSession(void)
{
	he_InitEventSystem();
	d2_GroundplanDirtyFlag = 1;
	gm_TurnTickCounter = 1;
	(*(int*) &gm_GameTime) = 2;
	main_ExitGameLoopFlag = 0;
	main_QuitAppFlag = 0;
	gm_RoundSkipPromptFlag = 0;
	(*(int*) cm_GameSpeedSetting) = 2;
	tb_OpenFunction(gm_AdvanceGameClock, 0x47);
	tb_SetCallbackPaused(gm_AdvanceGameClock, 1);
	he_TickEventDeals();
	cm_InitCrimeRecords();
	gm_ResetCityStats();
	gm_BookSceneModelId = d3_AcquireModel("Buch", "Buch");
	if (d3snd_SoundEnabled != 0) {
		d3snd_RainSampleBank = sb_LoadSampleBank("natur\\regen.sbf", 0);
		d3snd_WindSampleBank = sb_LoadSampleBank("natur\\wind.sbf", 0);
		d3snd_ThunderSampleBank = sb_LoadSampleBank("natur\\blitzunddonner.sbf", 0);
		d3snd_BookSampleBank = sb_LoadSampleBank("objekte\\buecher.sbf", 0);
		d3snd_DoorRoomSampleBank = sb_LoadSampleBank("objekte\\TuerenUndRaeume.sbf", 0);
		d3snd_CartSampleBank = sb_LoadSampleBank("objekte\\Transporter.sbf", 0);
		d3snd_FootstepSampleBank = sb_LoadSampleBank("Lebewesen\\schritte.sbf", 1);
	}
	msx_SetFadeDuration(3000);
	d2_CreateEventBar();
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	gm_RoundSummaryShown = 0;
	(*(int*) &d2_SelectedBuilding) = 0;
	(*(int*) &sv_SelectedBuilding) = 0;
	(*(int*) &d2_VisitedBuilding) = 0;
	(*(int*) &d2_InteriorBuilding) = 0;
	gm_SessionInitNoop();
	gm_AllocAmbientAnimals();
	ch_ResetGridAndUniverseCache();
	d2_ResetBookmarkSlots();
	d3_ResetSceneContextIndices();
	cut_InitCutsceneRegistry();
}
