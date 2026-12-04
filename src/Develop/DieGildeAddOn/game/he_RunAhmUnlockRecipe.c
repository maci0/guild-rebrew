


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;
extern float g_696550[];
extern float g_696540[];

int __cdecl gm_GetSeason(pos14_7f4c00*);
char* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_AssignActionSlot(char*, int, int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl gm_GetElapsedMinutes(pos14_7f4c00*, pos14_7f4c00*);

/* ADDRESS: GOLDDE 0x0055b9e0 */
void __cdecl he_RunAhmUnlockRecipe(HE_ACTION_RECORD* u)
{
	int k;
	char* h;
	char* o;
	int q;
	int t;

	k = gm_GetSeason(&gm_GameTime);
	h = gm_LookupEntityRecordById(u->f_ac.s32);
	if (h == 0 || ahm_CheckFlag(h) == 0) {
		u->f_70 = -2;
	}
	if (u->f_70 != -2 && u->f_70 != -1) {
		t = (unsigned short) gm_GameTime.b;
		if (!(t >= g_696550[k]) && !(t < g_696540[k])) {
			if (u->f_70 == 1) {
				q = gm_QueryEntities(*(int*) (((ENTITY_SLOT*) h)->home_building.p + 0x5d), 2, 6, 0, 0x24b);
				o = gm_LookupEntityRecordById(u->owner);
				if (o != 0) {
					he_NotifyDomizil01(o, h, q, u->f_b0);
				}
				ahm_UnlockSlotRecipe(h, u->f_b0);
				he_AssignActionSlot(0, 0, ((ENTITY_SLOT*) h)->entity_index.u16, 0);
				he_FreeAction((char *) u);
				return;
			}
			if (ahm_HasActiveLabFeature(((ENTITY_SLOT*) h)->home_building.p, 0x24b) != 0) {
				*(pos14_7f4c00*) (((char *) u) + 0xbc) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 0, 0xf, 0);
				return;
			}
			if (u->f_70 != 0) {
				return;
			}
			u->f_b4.s32 -= gm_GetElapsedMinutes((pos14_7f4c00*) (((char *) u) + 0xbc), &gm_GameTime);
			*(pos14_7f4c00*) (((char *) u) + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 0, 5, 0);
			*(pos14_7f4c00*) (((char *) u) + 0xbc) = gm_GameTime;
			if (u->f_b4.s32 <= 0) {
				u->f_70 = 1;
			}
			return;
		}
		*(pos14_7f4c00*) (((char *) u) + 0xbc) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 1, 0, 0);
		return;
	}
	he_FreeAction((char *) u);
}
