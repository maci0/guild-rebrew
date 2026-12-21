#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern int gm_GameTime;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_GetElapsedMinutes(void*, void*);
void gm_AdjustGebaeudeCondition(void*, int);
char* gm_FindBuildingOwner(void*);
void gm_AddTime(void*, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, void*);
void cm_RequestChangeBits(int, int, int, int, int);
void he_FreeAction(void*);

/* ADDRESS: GOLD 0x0055b780 */
/* ADDRESS: GOLDTL 0x005639a0 */
/* ADDRESS: GOLDDETL 0x00549b70 */
/* ADDRESS: GOLDDE 0x0055b530 */
void he_RunGebaeudeReparieren(int a)
{
	char buf[0x100];
	BUILDING_RECORD* r;
	char* q;
	int t;
	int id;
	int ofs;

	if (((HE_ACTION_RECORD*) a)->action_state < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) a)->action_state >= 0) {
		if (((HE_ACTION_RECORD*) a)->action_state != 0) {
			return;
		}
		r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) a)->f_ac.s32);
		if (r == 0) {
			he_FreeAction((void*) a);
			return;
		}
		t = gm_GetElapsedMinutes((void*) (a + 0x60), &gm_GameTime);
		t = ((double) t * 0.1 + 0.5);
		((HE_ACTION_RECORD*) a)->f_b0 -= t;
		gm_AdjustGebaeudeCondition(r, t);
		if (((HE_ACTION_RECORD*) a)->f_b0 > 0) {
			*(pos14_7f4c00*) (a + 0x60) = *(pos14_7f4c00*) &gm_GameTime;
			*(pos14_7f4c00*) (a + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
			gm_AddTime((void*) (a + 0x52), 0, 0xa, 0);
			return;
		}
		id = 0x5f6;
		q = gm_FindBuildingOwner(r);
		if (q != 0 && q[2] == 1 && (((ENTITY_SLOT*) q)->f_1b4.u8 & 1)) {
			id = 0x60b;
		}
		io_FormatTextBuffer(buf, 0x17cb, (int) (unsigned char) r->type.c * 0xe + 0x48e);
		if (((HE_ACTION_RECORD*) a)->house != 0xffff) {
			ofs = ((HE_ACTION_RECORD*) a)->house * 0x21c;
			if (*(gm_EntitySlotTable + ofs + 2) == 6 || *(gm_EntitySlotTable + ofs + 2) == 7) {
				he_MessageBoxQuickjump(
					*(int*) (gm_EntitySlotTable + ofs + 4),
					-1,
					buf,
					0,
					id,
					r->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_68"
				);
			}
		}
		((HE_ACTION_RECORD*) a)->action_state = -1;
		return;
	}
	r = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) a)->f_ac.s32);
	if (r != 0) {
		cm_RequestChangeBits(r->entity_id.s32, 0x5a, 2, 0, 4);
	}
	he_FreeAction((void*) a);
}
