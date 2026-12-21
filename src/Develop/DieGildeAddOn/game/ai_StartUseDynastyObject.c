#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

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
	int object_instance_word;
} Slot;
/* SIZE 0x10 */

typedef struct Counts {
	int total;
	int blocked;
	int free;
} Counts;

unsigned short gm_RandomMod(int n);
void* gm_LookupEntityRecordById(int handle);
void* he_StartHandlungSearch(int a, int b, int c);
void* he_fn_Handlung(void);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"

/* ADDRESS: GOLDTL 0x0049adb0 */
/* ADDRESS: GOLD 0x0049b370 */
/* ADDRESS: GOLDDETL 0x004897f0 */
/* ADDRESS: GOLDDE 0x0049b380 */
int ai_StartUseDynastyObject(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	int result;
	Counts cnt;
	Msg b;
	Msg a;
	Slot slots[3];
	ENTITY_SLOT* s;
	ENTITY_SLOT* rec;
	void* o;
	int i;
	int r;
	int n;
	int type;
	int* p;
	int* q;

	type = kind;
	if (type == 0) {
		type = 0x20;
	}
	if (busy != 0) {
		result = 0;
		goto done;
	}
	if (kind != 0) {
		result = 0;
		goto done;
	}
	p = (int*) (e + 0x5c);
	q = p + 3;
	for (i = 3; i < 8; i++, q++) {
		o = gm_LookupEntityRecordById(*q);
		if (o != 0 && *(unsigned short*) ((char*) o + 0xa) < 0x28) {
			break;
		}
	}
	q = p + 3;
	for (i = 3; i < 8; i++, q++) {
		s = gm_LookupEntityRecordById(*q);
		if (s != 0 && s->profession_type < 0x28) {
			break;
		}
	}
	memset(slots, 0, sizeof(slots));
	if (s != 0) {
		slots[0].special_object_id = 0x162;
		slots[1].special_object_id = 0x163;
		slots[2].special_object_id = 0x164;
		n = 3;
	}
	else if (*(int*) (e + 0x5c) == -1) {
		o = he_StartHandlungSearch(1, 0, 0x41);
		while (o != 0) {
			if (*(int*) ((char*) o + 0xac) == *(int*) (e + 4)) {
				rec = gm_LookupEntityRecordById(*(int*) ((char*) o + 0xb0));
				if (rec == 0) {
					return 0;
				}
				slots[0].special_object_id = 0x167;
				slots[1].special_object_id = 0;
				slots[2].special_object_id = 0;
				n = 1;
				goto build;
			}
			o = he_fn_Handlung();
		}
		slots[0].special_object_id = 0x170;
		slots[1].special_object_id = 0;
		slots[2].special_object_id = 0;
		n = 1;
	}
	else {
		result = 0;
		goto done;
	}
build:
	gm_CheckEntityObjectSlots(e, n, slots, &cnt);
	if (cnt.total == 6 && cnt.free == 0) {
		result = 0;
		goto done;
	}
	if (cnt.blocked == n) {
		result = 0;
		goto done;
	}
	if (cnt.total < 6) {
		if (cnt.free == 0) {
			r = gm_RandomMod(n);
			while (slots[r].availability_value != 0) {
				r = (r + 1) % n;
			}
			a.type = 2;
			a.a = slots[r].special_object_id;
			a.b = 1;
			a.f = 0.05f;
			b.type = 7;
			b.a = *(int*) (e + 4);
			b.b = 1;
			r = ai_SelectBestMethod(type, *(unsigned short*) e, 2, &a, &b);
			result = r;
			if (r == 0) {
				goto done;
			}
			*out1 = a;
			*out2 = b;
			goto done;
		}
	}
	else {
		if (cnt.free == 0) {
			result = 0;
			goto done;
		}
	}
	r = gm_RandomMod(n);
	while (slots[r].availability_value < 1) {
		r = (r + 1) % n;
	}
	a.type = 1;
	a.a = slots[r].object_entity_id;
	a.b = 1;
	a.f = 0.05f;
	switch (slots[r].special_object_id) {
	case 0x170:
		b.a = -1;
		b.type = 0;
		b.b = -1;
		break;
	case 0x167:
		b.a = rec->entity_id.s32;
		b.type = 7;
		b.b = -1;
		break;
	case 0x162:
	case 0x163:
	case 0x164:
		b.a = s->entity_id.s32;
		b.type = 7;
		b.b = -1;
		break;
	default:
		result = 0;
		goto done;
	}
	b.d = 0x20;
	if (slots[r].special_object_id == 0x170) {
		r = ai_SelectBestMethod(type, *(unsigned short*) e, 3, &a, &b);
		result = r;
		if (r == 0) {
			goto done;
		}
		*out1 = a;
		*out2 = b;
		goto done;
	}
	*out1 = a;
	*out2 = b;
	result = 0x20;
done:
	return result;
}
