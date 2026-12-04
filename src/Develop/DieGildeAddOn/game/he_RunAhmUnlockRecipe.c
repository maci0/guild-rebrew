


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern float gm_BuildingCloseHours[];
extern float gm_BuildingOpenHours[];

int __cdecl gm_GetSeason(pos14_7f4c00*);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_AssignActionSlot(char*, int, int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);

/* ADDRESS: GOLDDE 0x0055b9e0 */
void __cdecl he_RunAhmUnlockRecipe(char* u)
{
	int k;
	char* h;
	char* o;
	int q;
	int t;

	k = gm_GetSeason(&gm_GameTime);
	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0) {
		((HE_ACTION_RECORD*) u)->f_70 = -2;
	}
	if (((HE_ACTION_RECORD*) u)->f_70 != -2 && ((HE_ACTION_RECORD*) u)->f_70 != -1) {
		t = (unsigned short) gm_GameTime.b;
		if (!(t >= gm_BuildingCloseHours[k]) && !(t < gm_BuildingOpenHours[k])) {
			if (((HE_ACTION_RECORD*) u)->f_70 == 1) {
				q = gm_QueryEntities(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
				if (o != 0) {
					he_NotifyDomizil01(o, h, q, ((HE_ACTION_RECORD*) u)->f_b0);
				}
				ahm_UnlockSlotRecipe(h, ((HE_ACTION_RECORD*) u)->f_b0);
				he_AssignActionSlot(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeAction(u);
				return;
			}
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(pos14_7f4c00*) (u + 0xbc) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->f_70 != 0) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b4.s32 -= gm_GetElapsedMinutes((pos14_7f4c00*) (u + 0xbc), &gm_GameTime);
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
			*(pos14_7f4c00*) (u + 0xbc) = gm_GameTime;
			if (((HE_ACTION_RECORD*) u)->f_b4.s32 <= 0) {
				((HE_ACTION_RECORD*) u)->f_70 = 1;
			}
			return;
		}
		*(pos14_7f4c00*) (u + 0xbc) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeAction(u);
}
