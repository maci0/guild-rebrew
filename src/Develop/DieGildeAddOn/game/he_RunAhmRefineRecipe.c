#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern float gm_BuildingCloseHours[];
extern float gm_BuildingOpenHours[];

int gm_GetSeason(pos14_7f4c00*);
char* gm_LookupEntityRecordById(int);
int ahm_CheckFlag(char*);
char* ahm_FindRecipeSlot(char*, int);
int gm_QueryEntities(int, int, int, int, int);
void he_NotifyDomizil03(void* recipient, void* subject, void* targetObj, int recipeId);
void ahm_RequestSetMatchingSlotValue(char*, int, float);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);

/* ADDRESS: GOLDDETL 0x0055bd40 */
/* ADDRESS: GOLDDE 0x0056d730 */
void he_RunAhmRefineRecipe(char* u)
{
	int k;
	char* h;
	char* o;
	char* s;
	int q;
	int t;

	k = gm_GetSeason(&gm_GameTime);
	s = 0;
	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0 || (s = ahm_FindRecipeSlot(h, ((HE_ACTION_RECORD*) u)->f_b0)) == 0) {
		((HE_ACTION_RECORD*) u)->action_state = -2;
	}
	if (((HE_ACTION_RECORD*) u)->action_state != -2) {
		t = (unsigned short) gm_GameTime.b;
		if (!(t >= gm_BuildingCloseHours[k]) && !(t < gm_BuildingOpenHours[k])) {
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->action_state == 1) {
				q = gm_QueryEntities(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
				if (o != 0) {
					he_NotifyDomizil03(o, h, q, ((HE_ACTION_RECORD*) u)->f_b0);
				}
				ahm_RequestSetMatchingSlotValue(
					h,
					((HE_ACTION_RECORD*) u)->f_b0,
					((HE_ACTION_RECORD*) u)->f_b4.f32 + *(float*) (s + 4)
				);
				((void (*)(char*, int, int, char*)) he_AssignActionSlot)(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeAction(u);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->action_state != 0) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b8 -= gm_GetElapsedMinutes((pos14_7f4c00*) (u + 0xc0), &gm_GameTime);
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
			*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
			if (((HE_ACTION_RECORD*) u)->f_b8 <= 0) {
				((HE_ACTION_RECORD*) u)->action_state = 1;
			}
			return;
		}
		*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeAction(u);
}
