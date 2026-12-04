typedef struct {
	int id;
	int f4;
	int f8;
	char fc;
	char padd[3];
	char name[0x10];
	int f20;
	int f24;
	int f28;
} ent2c;
// SIZE 0x2c

#include "Develop/DieGildeAddOn/game/cutscene_clock.h"
extern int cut_TurnDurationTicks;
extern int d2_CombatTurnTimerGaugeId;
extern int cut_CombatCancelledEntity;
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_CombatSpecialActionBtnId;
#include "Develop/Units/d2.v1/client_dialog_state.h"

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
void __cdecl d3_UpdateCameraAtScreenEdges(void);
void __cdecl cut_UpdateActiveBombs(void);
void __cdecl d3_UpdateMineExplosions(void);
ent2c* __cdecl gm_FindOrCreateEntitySlot(char*, char*);
int __cdecl cm_SendUpdateCutsceneEntitySlot(int, ent2c*);

/* ADDRESS: GOLDDE 0x004c4cc0 */
void __cdecl d2_UpdateCombatFrame(char* rec)
{
	ent2c l;

	d2_SetElementValue(d2_CombatTurnTimerGaugeId, 0, cut_TurnDurationTicks, cut_ClockDeadline - cut_CurrentTick + 1);
	d3_UpdateCameraAtScreenEdges();
	d2_UpdateCombatUnitHud();
	cut_UpdateCombatHoverTarget();
	d2_SelectClickedCombatWorker();
	cut_UpdateCombatSelectionBox(rec);
	cut_UpdateCombatEffects();
	d2_UpdateEntityOverlays(rec);
	cut_UpdateActiveBombs();
	d3_UpdateMineExplosions();
	if (cut_ClockExpired != 0 || cut_CombatCancelledEntity != 0) {
		d2_DialogCloseRequested = 1;
		return;
	}
	if (d2_DialogButtonAction == -1 || d2_CurrentElementId != d2_CombatSpecialActionBtnId)
		return;
	l = *gm_FindOrCreateEntitySlot(rec, ((char*)cut_ActivePlayerEntity));
	l.id = *(int*) (((char*)cut_ActivePlayerEntity) + 4);
	l.f4 = 5;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}
