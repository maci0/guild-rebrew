#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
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

/* ADDRESS: GOLDDETL 0x0048c200 */
/* ADDRESS: GOLDDE 0x0049dd90 */
int ai_StartBuergermeisterUpgrade(int kind, char* e, int busy, Blk24* o1, Blk24* o2)
{
	int v[2];
	Blk24 b2;
	Blk24 b1;
	int found;
	char* target;
	int tries;
	int r;
	F8 f;

	if (busy != 0 || e[0x166] != 0xf || o1->kind != 0) {
		return 0;
	}
	if (kind != 0 && (char) ((const ENTITY_RECORD_VIEW*) e)->current_drive_id != 6 &&
		(char) ((const ENTITY_RECORD_VIEW*) e)->current_drive_id != 9) {
		return 0;
	}
	tries = 4;
	f.mask = 2;
	f.b = 0;
	do {
		if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(e, 2, f, 0, 100.0f, &found) != 0) {
			gm_ResolveEntityById((void**) (&target), 0, 0, found);
			if (target != 0 &&
				((int (*)(int* a, int* b, char* q, int c)) ai_FindMissingBuildingUpgrade)(&v[0], &v[1], target, 0) !=
					0) {
				b1.kind = 2;
				b1.a = v[0];
				b1.b = 1;
				if (v[1] != -1) {
					b2.kind = 1;
					b2.a = v[1];
				}
				else {
					b2.kind = 4;
					b2.a = ((BUILDING_RECORD*) target)->entity_id.s32;
				}
				b2.b = 1;
				b2.f = 0.44f;
				r = ai_SelectBestMethod(0x15, *(unsigned short*) e, 1, &b1, &b2);
				if (r != 0) {
					*o1 = b1;
					*o2 = b2;
					return r;
				}
			}
		}
	} while (--tries);
	return 0;
}
