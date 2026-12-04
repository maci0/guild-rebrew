


#include <string.h>

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"








#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_GetEntityRelation(int, int);
char* __cdecl gm_QueryEntities();
OBJECT_INSTANCE* __cdecl gm_FindBuildingPrimarySlot(char*);
char* __cdecl gm_NextEntityQueryMatch(void);
unsigned short __cdecl gm_RandomMod(int);
float __cdecl gm_GetSeasonPrice(int, unsigned char);
int __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void __cdecl he_FreeAction(char*);
int __cdecl main_GetLanguage(void);

/* ADDRESS: GOLDDE 0x00561600 */
void __cdecl he_RunFriedhofStealAction(char* e)
{
	char* q;
	ENTITY_SLOT* o;
	char* list[32];
	char buf[0x400];
	BUILDING_RECORD* p;
	char* r;
	char* c;
	char* sel;
	int n;

	switch (((HE_ACTION_RECORD*) e)->f_70) {
	case -2:
	case -1:
		he_FreeAction(e);
		return;
	case 0:
		break;
	default:
		return;
	}
	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	if (o == 0 || (p = (BUILDING_RECORD*) o->home_building.p) == 0
	    || gm_GetEntityRelation(p->slot_index.u16, o->entity_index.u16) > -26) {
		he_FreeAction(e);
		return;
	}
	r = gm_QueryEntities(p->f_5d.s32, 2, 6, 0, 0x2a);
	if (r == 0) {
		r = gm_QueryEntities(p->f_5d.s32, 2, 6, r, 0x116);
	}
	q = gm_FindBuildingPrimarySlot((char *) p);
	if (r != 0) {
		n = 0;
		memset(list, 0, sizeof(list));
		for (c = gm_QueryEntities(((OBJECT_INSTANCE*) r)->children, 1, 5); c != 0; c = gm_NextEntityQueryMatch()) {
			list[n++] = c;
		}
		if (n != 0) {
			sel = list[gm_RandomMod(n)];
			if (sel != 0) {
				gm_GetSeasonPrice(*(unsigned short*) sel, gm_ActiveTownIndex);
				cm_SendSellObjekt(-1, ((OBJECT_INSTANCE*) r)->entity_id.s32, *(unsigned short*) sel, 1, gm_ActiveTownIndex, 0);
				switch (main_GetLanguage()) {
				case 0:
				case 2:
					io_FormatTextBuffer(buf, 0x414b, 0x229, o->home_building.s32, *(unsigned short*) sel * 2 + 0x9a8);
					break;
				case 1:
					io_FormatTextBuffer(buf, 0x414b, 0x229, *(unsigned short*) sel * 2 + 0x9a8, o->home_building.s32);
					break;
				}
				he_MessageBoxQuickjump(((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id, -1, buf, 0, 0x5f2, p->entity_id.s32,
				    ((OBJECT_INSTANCE*) q)->entity_id.s32, 0, "_NACHRICHTEN_FRIEDHOF_06");
			}
		}
	}
	he_FreeAction(e);
}
