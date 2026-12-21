#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char gm_EntityIdField[];
#define GRABPFLEGE_OWNER_FIELD ((int) gm_EntityIdField)
#define GRABPFLEGE_TABLE_END ((int) (gm_EntityIdField + 0x65578))

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;

struct unit;

struct unit* he_StartHandlungSearch(int n, ...);
int gm_RandomMod(unsigned short n);
unsigned char* gv_FindLowestCostSlot(char* e, unsigned char lim);
int gm_GetEntitySlotIndex(char* a, void* e);
void cm_SendCopyEntityData(int packet);

/* ADDRESS: GOLD 0x00483d20 */
/* ADDRESS: GOLDDE 0x00483d30 */
/* ADDRESS: GOLDTL 0x004831f0 */
/* ADDRESS: GOLDDETL 0x004721a0 */
void ai_StartGrabpflege(char* obj)
{
	char* e;
	char* found;
	ENTITY_RECORD* p;
	char* parent;
	char* q;
	char* r;
	int mode;

	mode = gm_GameTime.b;
	if ((short) mode != 7 && (short) mode != 0xc && (short) mode != 0x12) {
		((ENTITY_SLOT*) obj)->f_1b4.s32 &= ~0x800;
		return;
	}
	if (((ENTITY_SLOT*) obj)->f_1b4.s32 & 0x800) {
		return;
	}
	((ENTITY_SLOT*) obj)->f_1b4.s32 |= 0x800;
	if (he_StartHandlungSearch(2, 0, 0x8d, 3, *(int*) ((char*) ((ENTITY_SLOT*) obj)->home_building.s32 + 1)) != 0) {
		return;
	}
	e = (char*) gv_FindLowestCostSlot((char*) ((ENTITY_SLOT*) obj)->home_building.s32, (gm_RandomMod(0x40) + 0x80));
	if (e == 0) {
		return;
	}
	found = 0;
	p = (ENTITY_RECORD*) gm_EntitySlotTable;
	while (found == 0) {
		if ((int) &p->unk_17c >= GRABPFLEGE_TABLE_END) {
			break;
		}
		if (p->entity_index != 0xffff) {
			parent = p->home_building_ptr;
			if (parent == (char*) ((ENTITY_SLOT*) obj)->home_building.s32) {
				if (p->role_flags[0] != 0) {
					q = *(char**) p->unk_17c;
					if (q == 0 || *(unsigned char*) q == 4 || *(unsigned char*) q == 0x8c) {
						r = *(char**) (p->unk_17c + 8);
						if (r != 0 && *(int*) (r + 0x2c) == *(int*) (parent + 1)) {
							found = (char*) p;
						}
					}
				}
			}
		}
		p++;
	}
	if (found != 0) {
		{
			char s[0xf8];
			BUILDING_RECORD* c;

			memset(s, 0, sizeof(s));
			c = (BUILDING_RECORD*) ((ENTITY_SLOT*) obj)->home_building.s32;
			s[4] = 0x8d;
			((HE_MESSAGE_HEADER*) s)->f_8.s32 = *(int*) (c->slot_index.u16 * 0x21c + GRABPFLEGE_OWNER_FIELD);
			((HE_MESSAGE_HEADER*) s)->f_c.s32 = c->entity_id.s32;
			((HE_MESSAGE_HEADER*) s)->game_time = gm_GameTime.a;
			((HE_MESSAGE_HEADER*) s)->game_time_hour.s32 = gm_GameTime.b;
			((HE_MESSAGE_HEADER*) s)->game_time_slice = gm_GameTime.c;
			((HE_MESSAGE_HEADER*) s)->game_time_tail.u16 = gm_GameTime.d;
			s[0x36] = 1;
			*(int*) (s + 0x5c) = *(int*) e;
			s[0x60] = gm_GetEntitySlotIndex(c->f_65.p, e);
			((HE_MESSAGE_HEADER*) s)->f_38 = *(int*) (found + 4);
			cm_SendCopyEntityData((int) s);
		}
	}
}
