#include "Develop/DieGildeAddOn/game/building_record.h"
extern char gm_EntitySlotTable[];
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/entity_record.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, ...);
int __cdecl gm_ConvertUnitsToAmount(int a, unsigned char k);
void __cdecl cm_RequestCopyEntityData(int a1, int a2, int a3, int a4);
void __cdecl io_FormatTextBuffer(char* buf, int text, ...);
void __cdecl he_FreeAction(char* u);
int __cdecl he_MessageBoxQuickjump(int id, int arg, char* text1, unsigned char flags, int value, int x, int y, char* name, char* text2);

/* ADDRESS: GOLDTL 0x00566b80 */
/* ADDRESS: GOLDDE 0x0054cc10 */
void __cdecl he_RunWorkerBonus(char* obj)
{
	char buf[0x100];
	BUILDING_RECORD* e;
	int n;
	int step;
	int i;
	int v;
	int id;

	v = *(int*) (obj + 0x70);
	if (v < -2) {
		return;
	}
	if (v >= 0) {
		if (v != 0) {
			return;
		}
		e = gm_StartFilteredEntitySearch(1, 1, *(int*) (obj + 0x10));
		if (e != 0) {
			n = gm_ConvertUnitsToAmount(1000, gm_ActiveTownIndex);
			step = (*(int*) (obj + 0xac) / n) * 0x14;
			for (i = 0; i < 768; i++) {
				if (*(unsigned short*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i])) != 0xffff && *(char**) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i]) + 0x16c) == ((char *) e)) {
					id = *(int*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(unsigned int) *(unsigned short*) (obj + 8)]) + 4);
					cm_RequestCopyEntityData(id, *(int*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i]) + 4), step, 0);
				}
			}
			if (*(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(unsigned int) *(unsigned short*) (obj + 8)].entity_state) == 6
			    || *(unsigned char*) ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(unsigned int) *(unsigned short*) (obj + 8)].entity_state) == 7) {
				io_FormatTextBuffer(buf, 0x19ab, e);
				id = *(int*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(unsigned int) *(unsigned short*) (obj + 8)]) + 4);
				he_MessageBoxQuickjump(id, id, buf, 0, 0x5ec, e->entity_id.s32, -1, 0, 0);
			}
		}
	}
	he_FreeAction(obj);
}
