/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* SIZE 0x2f4 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
struct rec {
	unsigned short v;
	char pad2[0x2f2];
};

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

#include "Develop/DieGildeAddOn/game/game_data.h"

void gm_AddTime(pos14_7f4c00*, int, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void gm_TryRecordCrime(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0054ab80 */
/* ADDRESS: GOLDDE 0x0055c540 */
void he_AllocKredit(char* e)
{
	ENTITY_SLOT* o;
	char buf[0x200];
	BUILDING_RECORD* q;
	ENTITY_RECORD* h;
	OBJECT_INSTANCE* r;
	int v;

	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (e + 0xc4) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0xc4), *(int*) (e + 0xb8) * 24, 0, 0);
	*(short*) (e + 0xc8) = 8;
	*(int*) (e + 0xca) = 0;
	*(int*) (e + 0xce) = 0;
	*(int*) (e + 0xbc) = *(int*) (e + 0xb8);
	q = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xac));
	if (q == 0 || (e[0x78] & 2) == 0) {
		return;
	}
	h = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[q->slot_index.u16]);
	o = gm_LookupEntityRecordById(*(int*) (e + 0xb0));
	if (h->entity_state != 6 && h->entity_state != 7) {
		return;
	}
	v = 0;
	r = gm_QueryEntities(q->object_list_head.s32, 1, 0, ((struct rec*) gm_TownRegionTable)[gm_ActiveTownIndex].v);
	if (r != 0) {
		v = r->quantity;
	}
	io_FormatTextBuffer(
		buf,
		0x18d7,
		o->entity_index.u16,
		q,
		*(int*) (e + 0xb4),
		*(int*) (e + 0xc0),
		*(int*) (e + 0xb8),
		0x5d,
		v
	);
	he_MessageBoxQuickjump(h->entity_id, -1, buf, 0, 0x5ec, q->entity_id.s32, -1, 0, 0);
	gm_TryRecordCrime(0xe, *(int*) (e + 0xc0), h->entity_id, *(int*) (e + 0xb0), q->entity_id.s32);
}
