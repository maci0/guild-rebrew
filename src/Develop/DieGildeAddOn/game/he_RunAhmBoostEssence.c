


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern float gm_BuildingCloseHours[];
extern float gm_BuildingOpenHours[];

int __cdecl gm_GetSeason(pos14_7f4c00*);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_NotifyAlchemistEssence(char*, char*, int, int);
float __cdecl ahm_GetEssenceValue(char*, int);
int __cdecl ahm_RequestApplyColorComponent(char*, int, float);
void __cdecl he_AssignActionSlot(char*, int, int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);

/* ADDRESS: GOLDDE 0x0055c0b0 */
void __cdecl he_RunAhmBoostEssence(char* u)
{
	int k;
	char* h;
	char* o;
	int q;
	int t;
	float f;

	k = gm_GetSeason(&gm_GameTime);
	f = 0.0f;
	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0 || (f = ahm_GetEssenceValue(h, ((HE_ACTION_RECORD*) u)->f_b0)) <= 0.0f) {
		((HE_ACTION_RECORD*) u)->f_70 = -2;
	}
	if (((HE_ACTION_RECORD*) u)->f_70 != -2 && ((HE_ACTION_RECORD*) u)->f_70 != -1) {
		t = (unsigned short) gm_GameTime.b;
		if (!(t >= gm_BuildingCloseHours[k]) && !(t < gm_BuildingOpenHours[k])) {
			if (((HE_ACTION_RECORD*) u)->f_70 == 1) {
				q = gm_QueryEntities(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
				if (o != 0) {
					he_NotifyAlchemistEssence(o, h, q, ((HE_ACTION_RECORD*) u)->f_b0);
				}
				ahm_RequestApplyColorComponent(h, ((HE_ACTION_RECORD*) u)->f_b0, f + ((HE_ACTION_RECORD*) u)->f_b4.f32);
				he_AssignActionSlot(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeAction(u);
				return;
			}
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0xf, 0);
				return;
			}
			if (((HE_ACTION_RECORD*) u)->f_70 != 0) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b8 -= gm_GetElapsedMinutes((pos14_7f4c00*) (u + 0xc0), &gm_GameTime);
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
			*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
			if (((HE_ACTION_RECORD*) u)->f_b8 <= 0) {
				((HE_ACTION_RECORD*) u)->f_70 = 1;
			}
			return;
		}
		*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 1, 0, 0);
		return;
	}
	he_FreeAction(u);
}
