#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
extern unsigned char g_entity_base[];

void cm_SendCopyEntityData(int packet);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);

/* ADDRESS: GOLDTL 0x00488e10 */
/* ADDRESS: GOLDDETL 0x00477ce0 */
/* ADDRESS: GOLDDE 0x00489870 */
void ai_SendAction0x8f(char* e)
{
	char s[0xf8];
	char* p;
	char* q;
	OBJECT_INSTANCE* r;
	char* o;
	ENTITY_RECORD* rec;
	unsigned int f;
	int cnt;

	cnt = 1;
	rec = (ENTITY_RECORD*) gm_EntitySlotTable;
	do {
		if (rec->entity_index != 0xffff && *(int*) &rec->home_building_ptr == ((ENTITY_SLOT*) e)->home_building.s32 &&
			rec->role_flags[0] != 0 && (q = *(char**) rec->unk_17c) != 0 && *(unsigned char*) q == 0x8f) {
			cnt--;
		}
		rec++;
	} while ((int) &rec->home_building_ptr < ((int) g_entity_base + 0x16c));
	if (cnt <= 0) {
		return;
	}
	q = ((ENTITY_SLOT*) e)->home_building.p;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) q].category != 0x1d) {
		return;
	}
	r = gm_QueryEntities(*(int*) (q + 0x5d), 2, 6, 0, 0x211);
	if (r == 0) {
		return;
	}
	memset(s, 0, 0xf8);
	q = ((ENTITY_SLOT*) e)->home_building.p;
	s[4] = 0x8f;
	((HE_MESSAGE_HEADER*) s)->f_8.s32 = *(int*) (*(unsigned short*) (q + 0x27) * 0x21c + gm_EntityIdField);
	((HE_MESSAGE_HEADER*) s)->f_c.s32 = *(int*) (q + 1);
	{
		*(pos14_7f4c00*) (s + 0x28) = gm_GameTime;
		s[0x36] = 1;
	}
	*(int*) (s + 0x60) = r->entity_id.s32;
#if defined(REBREW_GOLD)
	p = ((char*) gm_EntitySlotTable);
#elif defined(REBREW_GOLDDETL)
	p = gm_EntitySlotTable;
#else
	p = gm_EntitySlotTable;
#endif
	do {
		if ((int) (p + 0x17c) >= ((int) g_entity_base + 0x17c)) {
			break;
		}
		if (*(unsigned short*) p == 0xffff) {
			goto next;
		}
		if (*(int*) (p + 0x16c) != ((ENTITY_SLOT*) e)->home_building.s32) {
			goto next;
		}
		if (p[0x165] == 0) {
			goto next;
		}
		f = *(unsigned int*) (p + 0x1b4);
		if ((0x10 & f) == 0) {
			goto next;
		}
		o = *(char**) (p + 0x17c);
		if (o != 0) {
			if (*(unsigned char*) o != 0x8f) {
				goto next;
			}
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			goto next;
		}
		o = *(char**) (p + 0x184);
		if (o == 0) {
			goto next;
		}
		if (*(int*) (o + 0x2c) != *(int*) (*(char**) (0x16c + p) + 1)) {
			goto next;
		}
		if (*(unsigned char*) (p + 0x81) < *(unsigned char*) (p + 0x82)) {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 1;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData((int) s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
		else if (*(unsigned char*) (p + 0x82) < *(unsigned char*) (p + 0x84)) {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 2;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData((int) s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
		else {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 4;
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			cm_SendCopyEntityData((int) s);
			cnt--;
			*(int*) (p + 0x1c8) |= 4;
		}
	next:
		p += 0x21c;
	} while (cnt > 0);
}
