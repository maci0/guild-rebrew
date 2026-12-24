/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>
extern void cut_RegisterEventCallbacks( int idx, EVENT_RUN runEvent, void* a3, void* a4, EVENT_CHECK checkEvent, unsigned char a6 );
/* clang-format on */

#ifdef REBREW_GOLD
#define VA_4E7160 ((int) cut_RegisterEventCallbacks)
#else
#define VA_4E7160 ((int) cut_RegisterEventCallbacks)
#endif

struct CUTSCENE_EVENT_SLOT {
	int id;
	char rest[0x110];
};

void cut_HandleOfficeSessionStep(void);
void cut_HandleOfficeSessionEvent(char* obj, int* request);
void cut_SelectDuellResponse(void);
void cut_RunAuctionBidDialog(char* a, int* b);
void cut_HandleAuctionEvent(void);

/* ADDRESS: GOLD 0x004e5730 */
/* ADDRESS: GOLDTL 0x004e7160 */
/* ADDRESS: GOLDDETL 0x004d3900 */
/* ADDRESS: GOLDDE 0x004e5730 */
void cut_RegisterEventCallbacks(
	int idx,
	EVENT_RUN runEvent,
	void* a3,
	void* a4,
	EVENT_CHECK checkEvent,
	unsigned char a6
)
{
	int o;

	o = idx * 20;
	*(EVENT_RUN*) (he_EventCallbacks + o) = runEvent;
	*(void**) (he_EventCallbacks + 4 + o) = a3;
	*(void**) (he_EventCallbacks + 8 + o) = a4;
	*(EVENT_CHECK*) (he_EventCallbacks + 0x10 + o) = checkEvent;
	*(unsigned char*) (he_EventCallbacks + 0xc + o) = a6;
}

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#define cut_NoopTobyCutsceneStep d2_NoOp
#endif

/* ADDRESS: GOLD 0x004e5770 */
/* ADDRESS: GOLDTL 0x004e71a0 */
/* ADDRESS: GOLDDETL 0x004d3940 */
/* ADDRESS: GOLDDE 0x004e5770 */
void cut_InitCutsceneRegistry(void)
{
	int i;

	memset(((struct CUTSCENE_EVENT_SLOT*) cut_Cutscenes), 0, sizeof(struct CUTSCENE_EVENT_SLOT[96]));
	for (i = 0; i < 96; i++) {
		((struct CUTSCENE_EVENT_SLOT*) cut_Cutscenes)[i].id = -1;
	}
	cut_RegisterEventCallbacks(0, cut_RunTobyCutscene, (void*) cut_NoopTobyCutsceneStep, 0, 0, 0);
	cut_RegisterEventCallbacks(
		1,
		cut_RunOfficeSessions,
		(void*) cut_HandleOfficeSessionStep,
		(void*) cut_HandleOfficeSessionEvent,
		0,
		0
	);
	cut_RegisterEventCallbacks(
		2,
		cut_RunProzess,
		(void*) cut_PromptProzessChoice,
		(void*) cut_HandleProzessEvent,
		cut_NotifyProzess,
		0
	);
	cut_RegisterEventCallbacks(
		3,
		cut_RunCombatCutscene,
		(void*) cut_SkipCombatCutscene,
		0,
		cut_NotifyCombatCutscene,
		1
	);
	cut_RegisterEventCallbacks(
		4,
		cut_MainDuell,
		(void*) d2_RunDuellPromptDialog,
		(void*) cut_SelectDuellResponse,
		cut_NotifyDuell,
		0
	);
	cut_RegisterEventCallbacks(5, cut_PlayHinrichtung, 0, 0, cut_NotifyHinrichtung, 0);
	cut_RegisterEventCallbacks(6, cut_PlayHochzeitCutscene, 0, 0, gm_NotifyHochzeit, 0);
	cut_RegisterEventCallbacks(7, cut_PlayBirthCutscene, 0, 0, gm_NotifyGeburt, 0);
	cut_RegisterEventCallbacks(8, cut_PlayDeathCutscene, 0, 0, cut_CheckDeathCutscene, 0);
	cut_RegisterEventCallbacks(9, cut_RunPleiteCutscene, 0, 0, 0, 0);
	cut_RegisterEventCallbacks(
		10,
		cut_RunAuction,
		(void*) cut_RunAuctionBidDialog,
		(void*) cut_HandleAuctionEvent,
		cut_BroadcastCutsceneNotice,
		1
	);
	cut_RegisterEventCallbacks(11, he_RunSalonEvent, 0, 0, 0, 0);
	cut_ResetEventSlots(0);
}
