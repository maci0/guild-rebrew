#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#include <string.h>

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

/* ADDRESS: GOLDTL 0x0049ab50 */
/* ADDRESS: GOLD 0x0049b110 */
/* ADDRESS: GOLDDETL 0x00489590 */
/* ADDRESS: GOLDDE 0x0049b120 */
int ai_StartUseObjectUnversehrtheit(int kind, char* entity, int busy, Msg* out1, Msg* out2)
{
	Counts cnt;
	Slot slot;
	Msg a;
	Msg b;
	int r;

	if (kind == 0) {
		kind = 0x1f;
	}
	if (busy == 0) {
		memset(&slot, 0, sizeof(slot));
		if (*(int*) (entity + 0x2c) != 0) {
			slot.special_object_id = 0x17e;
		}
		else if (gm_RandomMod(3) == 0) {
			slot.special_object_id = 0x175;
		}
		else {
			return 0;
		}
		gm_CheckEntityObjectSlots(entity, 1, &slot, &cnt);
		if ((cnt.total != 6 || cnt.free != 0) && cnt.blocked != 1) {
			if (cnt.total < 6 && cnt.free == 0) {
				a.type = 2;
				a.a = slot.special_object_id;
				a.b = 1;
				a.f = 0.05f;
				b.type = 7;
				b.a = *(int*) (entity + 4);
				b.b = 1;
				r = ai_SelectBestMethod(kind, *(unsigned short*) entity, 2, &a, &b);
				if (r != 0) {
					*out1 = a;
					*out2 = b;
				}
				return r;
			}
			if (cnt.free != 0) {
				a.a = -1;
				a.b = -1;
				b.a = slot.object_entity_id;
				b.type = 1;
				b.b = 1;
				a.type = 0;
				a.d = 0x1f;
				r = ai_SelectBestMethod(kind, *(unsigned short*) entity, 4, &b, &a);
				if (r != 0) {
					*out1 = b;
					*out2 = a;
				}
				return r;
			}
		}
	}
	return 0;
}
