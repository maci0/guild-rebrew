#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/plant_record.h"
extern pos14_7f4c00 gm_GameTime;

void __cdecl gm_AddTime(char* dst, int a, int b, int c);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);
PLANT_RECORD* __cdecl plt_FindRecordById(int a, int b);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl gm_QueryEntities(int a, int b, int c, int d);
void __cdecl he_AssignActionSlot(char* obj, int a, int id, int b);
int __cdecl cm_SendChainRecordLookup(int a, char b, char c, int d, char e, int f);
void __cdecl he_FreeAction(char* obj);

/* ADDRESS: GOLDTL 0x00565980 */
void __cdecl he_StartErnten(char* obj)
{
	BUILDING_RECORD* e;
	PLANT_RECORD* t;
	ENTITY_SLOT* pal;
	int v;
	int recordKey;

	*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
	gm_AddTime(obj + 0x52, 0, 0, 1);
	*(int*) (obj + 0x70) = 0;
	e = gm_StartFilteredEntitySearch(1, 1, *(int*) (obj + 0xac));
	if (e != 0) {
		recordKey = e->f_71.s32;
		t = plt_FindRecordById(recordKey, *(int*) (obj + 0xb8));
		pal = gm_LookupEntityRecordById(*(int*) (obj + 0xb0));
		if (t != 0 && t->f_10 == -1) {
			if (pal != 0) {
				if (pal->task_state != 0x28) {
					v = gm_QueryEntities(e->f_5d.s32, 1, 0, 0xfd);
					he_AssignActionSlot((char *) e, v, (int) pal->entity_index.u16, (int) obj);
					*(int*) (obj + 0xc0) = cm_SendChainRecordLookup(*(int*) (obj + 0xac),
						t->f_8.c,
						t->f_9.c,
						t->f_a.u16, 1, *(int*) (obj + 4));
					*(unsigned short*) (obj + 0xbc) = t->f_a.u16;
					*(int*) (obj + 0xb4) = -1;
					return;
				}
			}
		}
		else if (pal != 0) {
			he_AssignActionSlot((char *) e, 0, (int) pal->entity_index.u16, 0);
		}
	}
	he_FreeAction(obj);
}
