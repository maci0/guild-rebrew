#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;
/* SIZE 0x18 */

typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

unsigned short gm_RandomMod(int n);
int gm_QueryEntities(int, int, int, int, int);
int he_StartHandlungSearch(int, int, int, int, int);
int ai_SelectRankedCandidates(char* e, int a, int* p, int b, float r, unsigned short* out);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLD 0x00490340 */
/* ADDRESS: GOLDTL 0x0048f8f0 */
/* ADDRESS: GOLDDETL 0x0047e7c0 */
/* ADDRESS: GOLDDE 0x00490350 */
int ai_PlanHauchDesVerfalls(char* e, BUILDING_RECORD* q, Blk24* b1, Blk24* b2)
{
	ENTITY_SLOT* p;
	int* h;
	int t;
	int v;
	unsigned short idx;

	t = 0;
	b1->d = 2;
	b1->c = q->entity_id.s32;
	if (gm_QueryEntities(q->object_list_head.s32, 2, 0, 0x204, 6) == 0) {
		return 0;
	}
	h = (int*) ai_PickIdleGraveyardWorker((int) q);
	if (h == 0) {
		return 0;
	}
	if (he_StartHandlungSearch(2, 0, 0x89, 3, q->entity_id.s32) != 0) {
		return 0;
	}
	t = 0xf00500;
	if (ai_SelectRankedCandidates(e, 1, &t, 0, gm_RandomMod(0x20) + 32.0f, &idx) == 0) {
		return 0;
	}
	p = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
	b2->c = p->entity_id.s32;
	b2->a = h[1];
	b2->d = 4;
	v = p->current_building.s32;
	if (v != 0) {
		b2->b = ((BUILDING_RECORD*) v)->entity_id.s32;
		return 1;
	}
	v = p->home_building.s32;
	if (v != 0) {
		b2->b = ((BUILDING_RECORD*) v)->entity_id.s32;
		return 1;
	}
	{
		F8 f;
		int out;

		f.mask = 0x7b4c4a0;
		f.b = 0;
		out = -1;
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out)) ai_FindEntityInFavorRange)(
			((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
			0,
			f,
			0,
			100.0f,
			&out
		);
		if (out == -1) {
			return 0;
		}
		b2->b = out;
	}
	return 1;
}
