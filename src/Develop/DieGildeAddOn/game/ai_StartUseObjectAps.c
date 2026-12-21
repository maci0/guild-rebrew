#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#include <string.h>

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int object;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

typedef struct Slot {
	int special_object_id;
	int availability_value;
	int object_entity_id;
	char* object_instance;
} Slot;

typedef struct Counts {
	int total;
	int blocked;
	int free;
} Counts;

unsigned short gm_RandomMod(int n);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"

/* ADDRESS: GOLDTL 0x0049a590 */
/* ADDRESS: GOLD 0x0049ab50 */
/* ADDRESS: GOLDDETL 0x00488fd0 */
/* ADDRESS: GOLDDE 0x0049ab60 */
int ai_StartUseObjectAps(int kind, char* actor, int busy, Msg* out1, Msg* out2)
{
	int action = kind;
	Counts cnt;
	Slot slot[2];
	Msg a;
	Msg b;
	int r;
	int i;

	if (action == 0) {
		action = 0x1d;
	}
	if (busy == 0) {
		memset(slot, 0, sizeof(slot));
		slot[0].special_object_id = 0x173;
		slot[1].special_object_id = 0x15b;
		gm_CheckEntityObjectSlots(actor, 2, slot, &cnt);
		if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 2) {
			if (cnt.total < 6 && cnt.free == 0) {
				i = gm_RandomMod(2);
				while (slot[i].availability_value != 0) {
					i = (i + 1) % 2;
				}
				a.type = 2;
				a.object = slot[i].special_object_id;
				a.b = 1;
				a.f = 0.05f;
				b.type = 7;
				b.object = *(int*) (actor + 4);
				b.b = 1;
				r = ai_SelectBestMethod(action, *(unsigned short*) actor, 2, &a, &b);
				if (r != 0) {
					*out1 = a;
					*out2 = b;
				}
				return r;
			}
			if (cnt.free != 0) {
				i = gm_RandomMod(2);
				while (slot[i].availability_value < 1) {
					i = (i + 1) % 2;
				}
				b.object = slot[i].object_entity_id;
				b.type = 1;
				b.b = 1;
				a.type = 0;
				a.object = -1;
				a.b = -1;
				a.d = 0x1d;
				if (i == 0) {
					r = ai_SelectBestMethod(action, *(unsigned short*) actor, 4, &b, &a);
					if (r != 0) {
						*out1 = b;
						*out2 = a;
					}
					return r;
				}
				*out1 = b;
				*out2 = a;
				return 0x1d;
			}
		}
	}
	return 0;
}
