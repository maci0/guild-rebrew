#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/cm_assign_residence_cmd.h"
typedef struct Kind {
	unsigned char type;
	char pad1[0x24c];
} Kind;
// SIZE 0x24d
#define BUILDING_PROTOTYPE_ENTITY_CHAR
#include "Develop/DieGildeAddOn/game/building_prototype.h"
struct BUILDING_SLOT_LIMITS {
	unsigned short cap;
	short pad2;
	int pad4;
};
// SIZE 0x8

extern unsigned char* lpGebaeudePROT;

unsigned char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_LookupEntityRecordById(int);
void __cdecl gm_GetBuildingSlotLimits(int, struct BUILDING_SLOT_LIMITS*);


#if defined(REBREW_GOLD)
#define lpGebaeudePROT ((unsigned char*) g_entity_type_table)
#endif

/* ADDRESS: GOLD 0x004cab40 */
/* ADDRESS: GOLDTL 0x004cb6f0 */
/* ADDRESS: GOLDDE 0x004b8ed0 */
int __cdecl cm_ExAssignResidence(CM_ASSIGN_RESIDENCE_CMD* a1, char* out)
{
	struct BUILDING_SLOT_LIMITS info;
	unsigned char* e;
	unsigned char* old;
	ENTITY_SLOT* p;

	e = gm_StartFilteredEntitySearch(1, 1, a1->f_10);
	if (e == 0)
		return 1;
	p = (ENTITY_SLOT*) gm_LookupEntityRecordById(a1->f_14);
	if (p == 0 && a1->f_14 != -1)
		return 1;
	if (((BUILDING_PROTOTYPE*)lpGebaeudePROT)[e[0]].category == 1) {
		gm_GetBuildingSlotLimits(e[0], &info);
		if (e[0x65] >= info.cap)
			return 1;
		e[0x65]++;
	}
	old = p->current_building.up;
	if (old != 0 && ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[old[0]].category == 1 && old[0x65] > 0)
		old[0x65]--;
	p->current_building.up = e;
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
