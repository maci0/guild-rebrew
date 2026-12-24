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
/* SIZE 0x2c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/cutscene_clock.h"
/* clang-format on */
extern int d2_CombatTurnTimerGaugeId;
/* clang-format off */
extern int cut_CombatCancelledEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_CombatSpecialActionBtnId;
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"

#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
/* clang-format on */
void d3_UpdateCameraAtScreenEdges(void);
int cut_UpdateActiveBombs(void);
int d3_UpdateMineExplosions(void);
ent2c* gm_FindOrCreateEntitySlot(char*, char*);
int cm_SendUpdateCutsceneEntitySlot(int, ent2c*);

/* ADDRESS: GOLDDETL 0x004c4cc0 */
/* ADDRESS: GOLDDE 0x004d6970 */
void d2_UpdateCombatFrame(char* rec)
{
	ent2c l;

	d2_SetElementValue(d2_CombatTurnTimerGaugeId, 0, cut_TurnDurationTicks, cut_ClockDeadline - cut_CurrentTick + 1);
	d3_UpdateCameraAtScreenEdges();
	d2_UpdateCombatUnitHud();
	cut_UpdateCombatHoverTarget();
	d2_SelectClickedCombatWorker();
	cut_UpdateCombatSelectionBox((int) rec);
	cut_UpdateCombatEffects();
	d2_UpdateEntityOverlays((int) rec);
	cut_UpdateActiveBombs();
	d3_UpdateMineExplosions();
	if (cut_ClockExpired != 0 || cut_CombatCancelledEntity != 0) {
		d2_DialogCloseRequested = 1;
		return;
	}
	if (d2_DialogButtonAction == -1 || d2_CurrentElementId != d2_CombatSpecialActionBtnId) {
		return;
	}
	l = *gm_FindOrCreateEntitySlot(rec, ((char*) cut_ActivePlayerEntity));
	l.id = *(int*) (((char*) cut_ActivePlayerEntity) + 4);
	l.f4 = 5;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}
