/* SIZE 0x24c */
typedef struct Kind {
	unsigned char type;
	char pad1[0x246];
	unsigned char cap;
	char pad248[0x24d - 0x248];
} Kind;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

char* gm_QueryEntities(int, int, int, int, int);
int he_HasActiveAction0xa0(unsigned char*);
unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLD 0x004abac0 */
/* ADDRESS: GOLDTL 0x004abbe0 */
/* ADDRESS: GOLDDETL 0x00499f20 */
/* ADDRESS: GOLDDE 0x004abac0 */
int ai_StartTheater(int a1, unsigned short* entity, int a3, char* action)
{
	int lvl;
	int best;
	int v;
	int r;
	int t;
	unsigned char* e;
	unsigned char* found;
	BUILDING_PROTOTYPE* kind;

	lvl = gm_CheckStatLevel(*entity, 0xe);
	best = 0;
	if ((a1 != 0x46 && a1 != 0) || a3 != 0 || lvl == 0 || *((unsigned char*) entity + 2) == 3 ||
		*(int*) ((char*) entity + 0x194) < 2) {
		return 0;
	}
	e = lpGebaeudeINST;
	found = 0;
	for (a1 = 0x100; a1 != 0; a1--, e += 0xa9) {
		if (e[0] == 0 || *(unsigned short*) (e + 0x27) != *entity) {
			continue;
		}
		kind = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e[0]];
		if (kind->category != 0x1f) {
			continue;
		}
		if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x27f) == 0) {
			continue;
		}
		if (he_HasActiveAction0xa0(e) != 0) {
			continue;
		}
		if (found == 0) {
			best = kind->level == 2 ? 7 : 4;
			found = e;
		}
		else {
			v = kind->level == 2 ? 7 : 4;
			if (v > best) {
				best = v;
				found = e;
			}
		}
	}
	if (found == 0 || best == 0) {
		return 0;
	}
	if (*(int*) ((char*) entity + 0x194) >= 4) {
		if (best >= 10) {
			best = 10;
		}
	}
	else if (*(int*) ((char*) entity + 0x194) >= 3) {
		if (best >= 7) {
			best = 7;
		}
	}
	else if (best >= 4) {
		best = 4;
	}
	r = gm_RandomMod(best);
	if (r < 4) {
		t = 2;
	}
	else {
		t = (r >= 7) + 3;
	}
	*(int*) (action + 4) = *(int*) (found + 1);
	*(int*) (action + 0xc) = r;
	*(int*) (action + 0x10) = t;
	action[0] = 7;
	return 0x46;
}
