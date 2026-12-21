#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

void* gm_SearchTable67(int id);
double gm_RandomFloat01(void);
unsigned short* sim_StartEntityQueryByType(unsigned char* arg1);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void gm_AddTime(void* clock, int arg2, int arg3, int arg4);
int gm_CompareGameTime(void* first_time, void* second_time);
void he_FreeAction(char* u);

/* ADDRESS: GOLDTL 0x00558220 */
/* ADDRESS: GOLD 0x00550170 */
/* ADDRESS: GOLDDETL 0x0053e580 */
/* ADDRESS: GOLDDE 0x0054ff20 */
void he_RunUnkendunk(char* obj)
{
	ENTITY_SLOT* slot;
	char* e;
	void* q;
	int v;
	int i;
	int* id;

	v = ((HE_ACTION_RECORD*) obj)->action_state;
	if (v < -2) {
		return;
	}
	if (v < 0) {
		he_FreeAction(obj);
		return;
	}
	if (v != 0) {
		return;
	}
	q = gm_SearchTable67(((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (q == 0) {
		he_FreeAction(obj);
		return;
	}
	for (i = 0; i < 768; i++) {
		slot = &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
		id = &slot->entity_id.s32;
		if (slot->health.u8 > 0 && slot->character_instance.s32 != 0 && slot->home_building.vp == q &&
			slot->current_building.s32 != 0 && gm_RandomFloat01() > 0.5 &&
			*(int*) (slot->character_instance.p + 0x2c) == ((HE_ACTION_RECORD*) obj)->f_ac.s32) {
			e = (char*) sim_StartEntityQueryByType(slot->current_building.up);
			cm_RequestChangePlayerHe(*id, 0, 0);
			cm_RequestCancelEntityEvent(*id);
			if (e != 0) {
				ch_StartMovement(
					*id,
					*(int*) (slot->current_building.p + 1),
					*(int*) (e + 2),
					0,
					0,
					"Unkendunk"
				);
			}
		}
	}
	*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
	gm_AddTime(obj + 0x52, 0, 0x1e, 0);
	if (gm_CompareGameTime(&gm_GameTime, obj + 0xb0) == 1) {
		he_FreeAction(obj);
	}
}
