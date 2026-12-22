/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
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

unsigned short gm_RandomMod(int n);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

int ai_FindGraveyardTargets(char* e, char* q, Blk24* b1, Blk24* b2);
int ai_PlanGraveyardAction0x90(char* e, char* q, Blk24* b1, Blk24* b2);
int ai_PlanHauchDesVerfalls(char* e, char* q, Blk24* b1, Blk24* b2);

/* ADDRESS: GOLD 0x00490680 */
/* ADDRESS: GOLDDETL 0x0047eb00 */
/* ADDRESS: GOLDDE 0x00490690 */
int ai_StartGraveyardOwner(int a1, char* e, int a3, Blk24* o1, Blk24* o2)
{
	char* target;
	int res[4];
	int targetId;
	Blk24 b1[4];
	Blk24 b2[4];
	int k;
	int n;
	F8 f;

	res[0] = 0;
	res[1] = 0;
	res[2] = 0;
	res[3] = 0;
	f.mask = 0x20000000;
	f.b = 0;
	if (a3 != 0) {
		return 0;
	}
	if (a1 != 0x3d && a1 != 0) {
		return 0;
	}
	if (e[2] == 3) {
		return 0;
	}
	if (gm_CheckStatLevel(((ENTITY_SLOT*) e)->entity_index.u16, 0xd) == 0) {
		return 0;
	}
	if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(e, 4, f, 0, 100.0f, &targetId) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&target), 0, 0, targetId);
	if (target == 0) {
		return 0;
	}
	res[0] = ai_FindGraveyardTargets(e, target, &b1[0], &b2[0]);
	res[1] = ai_PlanGraveyardAction0x90(e, target, &b1[1], &b2[1]);
	res[2] = ai_PlanHauchDesVerfalls(e, target, &b1[2], &b2[2]);
	res[3] = ai_PlanDeathPact(e, target, &b1[3], &b2[3]);
	k = gm_RandomMod(4);
	for (n = 4; n != 0;) {
		if (res[k] != 0) {
			*o1 = b1[k];
			*o2 = b2[k];
			return 0x3d;
		}
		n--;
		k = (k + 1) % 4;
	}
	return 0;
}
