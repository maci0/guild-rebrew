#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#include <string.h>

/* SIZE 0x18 */
typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;

/* SIZE 0x10 */
typedef struct Slot {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot;

/* SIZE 0xc */
typedef struct Counts {
	int total;
	int blocked;
	int free;
} Counts;

unsigned short gm_RandomMod(int n);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"

/* Each arm declares its own message pair (block scope) so the pair lands in
 * the reference slots; every arm keeps its own call-and-copy tail, which c2
 * cross-jumps into one call site as in the reference. */
/* ADDRESS: GOLDDETL 0x0048a200 */
/* ADDRESS: GOLDDE 0x0049bd90 */
int ai_StartUseObjectSicherheit(int kind, char* entity, int busy, Msg* out1, Msg* out2)
{
	Slot slots[10];
	Counts cnt;
	int r;
	int i;

	r = kind;
	if (r == 0) {
		r = 0x22;
	}
	if (busy == 0 && kind == 0) {
		memset(slots, 0, sizeof(slots));
		slots[0].special_object_id = 0x17c;
		slots[1].special_object_id = 0x171;
		slots[2].special_object_id = 0x16f;
		slots[3].special_object_id = 0x15c;
		slots[4].special_object_id = 0x15a;
		slots[5].special_object_id = 0x22e;
		slots[6].special_object_id = 0x22a;
		slots[7].special_object_id = 0x2b4;
		slots[8].special_object_id = 0x2b5;
		slots[9].special_object_id = 0x2b3;
		gm_CheckEntityObjectSlots(entity, 10, slots, &cnt);
		if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 10) {
			if (cnt.total < 6 && cnt.free == 0) {
				Msg a;
				Msg b;

				i = gm_RandomMod(10);
				while (slots[i].availability_value != 0) {
					i = (i + 1) % 10;
				}
				a.type = 2;
				a.a = slots[i].special_object_id;
				a.b = 1;
				a.f = 0.05f;
				b.type = 7;
				b.a = *(int*) (entity + 4);
				b.b = 1;
				r = ai_SelectBestMethod(r, *(unsigned short*) entity, 2, &a, &b);
				if (r != 0) {
					*out1 = a;
					*out2 = b;
				}
				return r;
			}
			if (cnt.free != 0) {
				Msg a;
				Msg b;

				i = gm_RandomMod(10);
				while (slots[i].availability_value < 1) {
					i = (i + 1) % 10;
				}
				a.type = 1;
				a.a = slots[i].object_entity_id;
				a.b = 1;
				b.type = 0;
				b.a = -1;
				b.b = -1;
				b.d = 0x22;
				if (i == 0) {
					r = ai_SelectBestMethod(r, *(unsigned short*) entity, 4, &a, &b);
					if (r != 0) {
						*out1 = a;
						*out2 = b;
					}
					return r;
				}
				if (i < 4) {
					r = ai_SelectBestMethod(r, *(unsigned short*) entity, 3, &a, &b);
					if (r != 0) {
						*out1 = a;
						*out2 = b;
					}
					return r;
				}
				*out1 = a;
				*out2 = b;
				return 0x22;
			}
		}
	}
	return 0;
}
