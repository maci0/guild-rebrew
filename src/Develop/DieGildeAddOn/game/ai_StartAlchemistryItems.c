#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#include <string.h>

typedef struct Slot {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot;
/* SIZE 0x10 */

typedef struct Counts {
	int total;
	int blocked;
	int free;
} Counts;

typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
extern char* ai_FeudTargetEntity;

unsigned short gm_RandomMod(int n);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
int ai_SelectRankedCandidates(char* e, int a, int* b, int c, float r, int* out);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* Slot chooser for the execution scene. A fifteen-entry slot table is matched
 * against the entity's inventory; its total, blocked and free counts
 * select either a pickup or a drop message, and one slot is
 * picked at random. */
/* ADDRESS: GOLDTL 0x0048eba0 */
/* ADDRESS: GOLD 0x0048f5f0 */
/* ADDRESS: GOLDDETL 0x0047da70 */
/* ADDRESS: GOLDDE 0x0048f600 */
int ai_StartAlchemistryItems(int kind, char* e, int busy, Msg* a, Msg* b)
{
	Slot slot[0xf];
	Counts cnt;

	int idx;

	if (busy != 0) {
		return 0;
	}
	if (kind != 0x48 && kind != 0) {
		return 0;
	}
	memset(slot, 0, sizeof slot);
	slot[0].special_object_id = 0x2b8;
	slot[1].special_object_id = 0x2bb;
	slot[2].special_object_id = 0x2bc;
	slot[3].special_object_id = 0x2bf;
	slot[4].special_object_id = 0x2c2;
	slot[5].special_object_id = 0x2c3;
	slot[6].special_object_id = 0x2bd;
	slot[7].special_object_id = 0x2c1;
	slot[8].special_object_id = 0x2c4;
	slot[9].special_object_id = 0x2c5;
	slot[10].special_object_id = 0x2c6;
	slot[11].special_object_id = 0x2ba;
	slot[12].special_object_id = 0x2c0;
	slot[13].special_object_id = 0x2be;
	slot[14].special_object_id = 0x2b9;
	gm_CheckEntityObjectSlots(e, 0xf, slot, &cnt);
	if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 0xf) {
		if (cnt.total < 6) {
			if (cnt.free == 0) {
				if (*(int*) &gm_GameTime < 0x14) {
					return 0;
				}
				if (*(unsigned char*) (e + 0xd) <= 4) {
					return 0;
				}
				if (*(int*) &gm_GameTime % 8 != (*(unsigned int*) (e + 4) & 7)) {
					return 0;
				}
				if (*(unsigned int*) (e + 0x1cc) & 0x40000000) {
					return 0;
				}
				idx = gm_RandomMod(0xf);
				while (slot[idx].availability_value != 0) {
					idx = (idx + 1) % 0xf;
				}
				a->type = 2;
				a->b = 1;
				a->a = slot[idx].special_object_id;
				a->f = 0.05f;
				a->d = 1;
				b->type = 0;
				return 0x48;
			}
		}
		else if (cnt.free == 0) {
			return 0;
		}
		idx = gm_RandomMod(0xf);
		while (slot[idx].availability_value < 1) {
			idx = (idx + 1) % 0xf;
		}
		a->type = 1;
		a->b = 1;
		a->a = slot[idx].object_entity_id;
		a->f = 0.05f;
		a->d = 3;
		b->type = 0;
		b->a = -1;
		b->b = -1;
		if (idx < 6) {
			int picked;
			int mask;
			mask = 0xf00500;
			if (ai_SelectRankedCandidates(e, 1, &mask, 0, (float) gm_RandomMod(0x20) + 10.0f, &picked)) {
				b->type = 7;
				b->a = *(int*) (gm_EntityIdField + (picked & 0xffff) * 0x21c);
				b->b = -1;
				b->d = 0x48;
				return 0x48;
			}
		}
		else {
			if (idx == 6) {
				int out;
				F8 f;
				f.mask = 0xa0744380;
				f.b = 1;
				out = -1;
				if (ai_FeudTargetEntity != 0) {
					((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
						 ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &out);
				}
				if (out != -1 || ((
									 int (*)(char* p, int kind, F8 f, int c, float r, int* out)
								 ) ai_FindEntityInFavorRange)(e, 6, f, 0, (float) gm_RandomMod(0x20) + 16.0f, &out)) {
					b->type = 4;
					b->a = out;
					b->b = -1;
					b->d = 0x48;
					return 0x48;
				}
				return 0;
			}
			if (idx == 7 && *(int*) (e + 0x194) < 3) {
				return 0;
			}
			b->d = 0x48;
			return 0x48;
		}
	}
	return 0;
}
