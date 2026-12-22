#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

typedef struct Msg {
	char kind;
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
void cm_RequestChangeBits(int, int, int, int, int);
void cm_SendSlotAddNCta(void*);
int gm_RandomMod(int);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void gm_ResolveEntityById(void**, int, int, int);

/* ADDRESS: GOLD 0x0048f000 */
/* ADDRESS: GOLDTL 0x0048e5b0 */
/* ADDRESS: GOLDDETL 0x0047d480 */
/* ADDRESS: GOLDDE 0x0048f010 */
int ai_StartCannonTower(int a0, char* a1, int a2, char* firstAction, char* a4)
{
	char* p;
	BUILDING_RECORD* e;
	Msg m1;
	Msg m2;
	F8 f;
	int out;
	int r;

	p = a1;
	if (p[2] == 3) {
		return 0;
	}
	if (a0 != 0x42 && a0 != 0) {
		return 0;
	}
	e = gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, *(unsigned short*) p);
	if (e == 0) {
		return 0;
	}
	if (gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0x256) == 0) {
		m1.kind = 2;
		m1.a = 0x256;
		m1.b = 1;
		m1.f = 0.22f;
		m2.kind = 4;
		m2.a = e->entity_id.s32;
		m2.b = 1;
		r = ai_SelectBestMethod(0x42, *(unsigned short*) p, 1, &m1, &m2);
		if (r != 0) {
			memcpy(firstAction, &m1, 24);
			memcpy(a4, &m2, 24);
			return r;
		}
		goto result;
	}
	if (gm_LookupSlot170ByKey(e->entity_id.s32) == 0 && (*(int*) (p + 0x1cc) & 0x80000000) == 0) {
		cm_RequestChangeBits(*(int*) (p + 4), 0x1e8, 4, 0x80000000, 0);
		cm_SendSlotAddNCta(e);
		return 0;
	}

	f.mask = 0xe07c43b4;
	f.b = 1;
	if (((int (*)(char*, int, F8, int, float, int*))
			 ai_FindEntityInFavorRange)(p, 6, f, 0, ((gm_RandomMod(0x20) & 0xffff) + 0x20), &out) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) &a1, 0, 0, out);
	if (a1 == 0) {
		return 0;
	}
	if (gm_ComputeCannonShot(p, (char*) e, (int) a1) == 0) {
		return 0;
	}
	*firstAction = 4;
	*(int*) (firstAction + 4) = e->entity_id.s32;
	*a4 = 4;
	*(int*) (a4 + 4) = *(int*) (a1 + 1);
	r = 0x42;
result:
	return r;
}
