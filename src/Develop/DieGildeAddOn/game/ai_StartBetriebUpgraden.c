#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Blk24;

typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
void gm_ResolveEntityById(void** out, int, int, int id);

float flt_0_44 = 0.44f;

/* ADDRESS: GOLDTL 0x00498e20 */
/* ADDRESS: GOLDDETL 0x00487870 */
/* ADDRESS: GOLDDE 0x00499400 */
/* ADDRESS: GOLD 0x004993f0 */
int ai_StartBetriebUpgraden(int actionKind, char* actor, int busy, Blk24* out1, Blk24* out2)
{
	Blk24 b2;
	Blk24 b1;
	int found;
	char* building;
	int upgrade_container_id;
	int upgrade_item_id;
	register int one;
	F8 f;

	if (actionKind != 0 || actor[2] == 3) {
		return 0;
	}
	if (busy == 0 && out1->kind != 0) {
		return 0;
	}
	if (busy != 0 && out1->kind != 0) {
		return 0;
	}
	one = 1;
	f.mask = 0xa07d7bb0;
	f.b = one;
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(actor, 4, f, 0, 100.0f, &found) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&building), 0, 0, found);
	if (((int (*)(int* a, int* b, char* q, int c))
			 ai_FindMissingBuildingUpgrade)(&upgrade_item_id, &upgrade_container_id, building, 0) == 0) {
		return 0;
	}
	b1.kind = 2;
	b1.a = upgrade_item_id;
	b1.b = one;
	b1.f = flt_0_44;
	if (upgrade_container_id != -1) {
		b2.kind = one;
		b2.a = upgrade_container_id;
		b2.b = one;
	}
	else {
		b2.kind = 4;
		b2.a = ((BUILDING_RECORD*) building)->entity_id.s32;
		b2.b = one;
	}
	b2.f = b1.f;
	found = ai_SelectBestMethod(0x15, *(unsigned short*) actor, one, &b1, &b2);
	if (found == 0) {
		return 0;
	}
	*out1 = b1;
	*out2 = b2;
	return found;
}
