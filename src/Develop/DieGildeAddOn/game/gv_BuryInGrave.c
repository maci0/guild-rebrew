#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"

#include <string.h>
extern char* lpGebaeudePROT;
extern char* gm_CityEntity;
extern int gm_PowerOfTwoMasks[];
extern int gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"
void gm_ResolveEntityById(void**, void**, void**, int);
int gv_CheckSlotActive(int, int);
GV_SLOT_ENTRY* gv_GetSlotEntry(int, int, char);

#pragma pack(push, 1)
typedef struct PoolEntry5 {
	int a;
	char b;
} PoolEntry5;
#pragma pack(pop)

/* ADDRESS: GOLD 0x004f0240 */
/* ADDRESS: GOLDTL 0x004f2350 */
/* ADDRESS: GOLDDETL 0x004de410 */
/* ADDRESS: GOLDDE 0x004f0240 */
int gv_BuryInGrave(char* e)
{
	BUILDING_RECORD* p;
	ENTITY_SLOT* q;
	ENTITY_SLOT* r;
	char* ent;
	GV_SLOT_ENTRY* slot;
	int* base;
	int* best;
	int* cur;
	int i;
	int n;
	int kind;
	int slot_index;

	gm_ResolveEntityById((void**) &p, 0, 0, *(int*) (e + 8));
	if (p == 0 || p->slot_index.u16 == 0xffff ||
		((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[p->slot_index.u16]) == gm_CityEntity) {
		return -1;
	}
	kind = p->type.u8;
	if (((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[kind].category)) != 0x1d) {
		return -2;
	}
	ent = p->f_65.p;
	if (ent == 0) {
		return -3;
	}
	if (gv_CheckSlotActive((int) ent, *(int*) (e + 0xc)) == 0) {
		return -4;
	}
	gm_ResolveEntityById(0, 0, (void**) &q, *(int*) (e + 4));
	if (q == 0) {
		return -6;
	}
	r = q;
	slot = gv_GetSlotEntry((int) ent, slot_index = *(int*) (e + 0xc), e[0x10]);
	if (slot == 0 || slot->f_8.s16 != r->max_hp.s16) {
		return -7;
	}
	base = (int*) slot->f_10;
	n = gm_PowerOfTwoMasks[slot_index];
	best = base;
	i = 0;
	if (i < n) {
		cur = base;
		for (; i < n; i++, cur += 0x11) {
			if (*best == -1) {
				break;
			}
			if (*cur == -1) {
				best = base + i * 0x11;
				break;
			}
			if (best[0x10] > cur[0x10]) {
				best = cur;
			}
		}
	}
	*best = r->entity_id.s32;
	strcpy((char*) best + 4, ((char*) q) + 0x30);
	strcpy((char*) best + 0x14, ((char*) q) + 0x40);
	*(PoolEntry5*) ((char*) best + 0x24) = *(PoolEntry5*) (((char*) q) + 0x80);
	*(int*) ((char*) best + 0x2c) = q->f_167.u8;
	*(int*) ((char*) best + 0x30) = q->is_active.u8;
	*(int*) ((char*) best + 0x34) = q->occupation_code.u8;
	*(int*) ((char*) best + 0x38) = q->gender.u8;
	*(int*) ((char*) best + 0x40) = gm_GameTime;
	*(int*) ((char*) best + 0x3c) = q->target_id;
	return 0;
}
