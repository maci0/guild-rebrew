


// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"





#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;

extern int he_Event0x85Enabled;
extern char gm_InWorldHud;
extern char* gm_MarketEntity;
extern char str_empty[];

char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_AddObjekt(void);
char* __cdecl gm_FindNextFilteredEntity(void);
unsigned short __cdecl gm_RandomMod(int);
char* __cdecl gm_FindBuildingPrimarySlot(char*);
char* __cdecl gm_SetupEntityQuery(char*);
void __cdecl d2_EnterBuildingObjekt(char*, int, char*);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00556370 */
void __cdecl he_RunEvent0x85(char* u)
{
	char* list[0x40];
	int n;
	char* e;
	char* p;

	n = 0;
	if (he_Event0x85Enabled == 0) {
		((HE_ACTION_RECORD*) u)->f_70 = -1;
	}
	switch (((HE_ACTION_RECORD*) u)->f_70) {
	case 0:
		if (gm_InWorldHud != 0) {
			((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_type = 5;
			(((HE_ACTION_RECORD*) u)->f_70)++;
		}
		break;
	case 1:
		if (gm_GameTimeHour >= 0x16) {
			(((HE_ACTION_RECORD*) u)->f_70)++;
			break;
		}
		for (e = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) u)->house); e != 0 && n < 0x40; e = gm_FindNextFilteredEntity()) {
			list[n++] = e;
		}
		list[n++] = gm_MarketEntity;
		if (n != 0) {
			p = list[gm_RandomMod(n)];
			if (gm_RandomMod(4) != 0 && p != gm_MarketEntity && ((e = gm_FindBuildingPrimarySlot(p)) != 0 || (e = gm_SetupEntityQuery(p)) != 0)) {
				d2_EnterBuildingObjekt(p, *(int*) (e + 2), str_empty);
			} else {
				d2_EnterBuildingObjekt(p, -1, str_empty);
			}
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) u)->f_56.s16 += gm_RandomMod(2);
		((HE_ACTION_RECORD*) u)->f_58 = gm_RandomMod(0x3c);
		break;
	case 2:
		((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_type = 6;
	case -2:
	case -1:
		he_FreeAction(u);
		break;
	}
}
