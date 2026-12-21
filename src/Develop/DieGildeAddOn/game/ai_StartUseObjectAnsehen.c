#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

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

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;

typedef struct Ent {
	unsigned short entity_index;
	char pad2[2];
	int entity_id;
	char pad8;
	unsigned char gender;
	char padA[0x15c];
	unsigned char role_template_index;
	char pad167[0xb5];
} Ent;

typedef struct Rec18 {
	char pad0[8];
	unsigned char role_level;
	char pad9[0xf];
} Rec18;

int gm_RandomMod(unsigned short n);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int amt_GetRoleTemplate(int idx, Rec18* out);
int ai_SelectRankedCandidates(char* e, int a, int* b, float c, float r, unsigned short* out);

/* ADDRESS: GOLDTL 0x0049a0c0 */
/* ADDRESS: GOLDDETL 0x00488b00 */
/* ADDRESS: GOLDDE 0x0049a690 */
int ai_StartUseObjectAnsehen(int kind, char* entity, int busy, Msg* out1, Msg* out2)
{
	Slot slot[12];
	Counts cnt;
	Msg a;
	Msg b;
	Rec18 q;
	int r;
	int i;
	int k;
	int total;
	int free;

	k = kind;
	if (k == 0) {
		k = 0x1c;
	}
	if (busy != 0 || kind != 0) {
		return 0;
	}
	memset(slot, 0, sizeof(slot));
	slot[0].special_object_id = 0x155;
	slot[1].special_object_id = 0x15d;
	slot[2].special_object_id = 0x157;
	slot[3].special_object_id = 0x15f;
	slot[4].special_object_id = 0x159;
	slot[5].special_object_id = 0x165;
	slot[6].special_object_id = 0x166;
	slot[7].special_object_id = 0x16b;
	slot[8].special_object_id = 0x170;
	slot[9].special_object_id = 0x167;
	slot[10].special_object_id = 0x229;
	slot[11].special_object_id = 0x2b6;
	gm_CheckEntityObjectSlots(entity, 12, slot, &cnt);
	total = cnt.total;
	free = cnt.free;
	if (total == 6 && free == 0) {
		return 0;
	}
	if (cnt.blocked == 12) {
		return 0;
	}
	if (total < 6) {
		if (free != 0) {
			goto pick_used;
		}
	}
	else {
		if (free != 0) {
			goto pick_used;
		}
		return 0;
	}
	{
		if (!amt_GetRoleTemplate(((Ent*) entity)->role_template_index, &q)) {
			i = 7;
		}
		else {
			if (q.role_level < 4) {
				i = 0;
			}
			else if (q.role_level < 7) {
				i = 2;
			}
			else {
				i = 4;
			}
		}
		while (slot[i].availability_value != 0) {
			i = (i + 1) % 12;
		}
		b.type = 2;
		b.a = slot[i].special_object_id;
		b.b = 1;
		b.f = 0.05f;
		a.type = 7;
		a.a = ((Ent*) entity)->entity_id;
		a.b = 1;
		r = ai_SelectBestMethod(k, ((Ent*) entity)->entity_index, 2, &b, &a);
		if (r != 0) {
			*out1 = b;
			*out2 = a;
		}
		return r;
	}
pick_used:
	i = gm_RandomMod(12) & 0xffff;
	while (slot[i].availability_value < 1) {
		i = (i + 1) % 12;
	}
	a.type = 1;
	a.a = slot[i].object_entity_id;
	a.b = 1;
	b.type = 0;
	b.a = -1;
	b.b = -1;
	b.d = 0x1c;
	if (i == 9) {
		unsigned short picked;
		int mask;
		mask = (((Ent*) entity)->gender ? 1 : 2) | 0xf00500;
		if (ai_SelectRankedCandidates(entity, 1, &mask, 10.0f, (gm_RandomMod(0x20) & 0xffff) + 40.0f, &picked) == 0) {
			return 0;
		}
		b.type = 7;
		b.a = ((Ent*) gm_EntitySlotTable)[picked].entity_id;
		b.b = -1;
	}
	else if (i == 10) {
		int mask;
		unsigned short picked;
		mask = (((Ent*) entity)->gender == 1 ? 2 : 1) | 0xf00500;
		if (ai_SelectRankedCandidates(entity, 1, &mask, 10.0f, (gm_RandomMod(0x20) & 0xffff) + 40.0f, &picked) == 0) {
			return 0;
		}
		b.type = 7;
		b.a = ((Ent*) gm_EntitySlotTable)[picked].entity_id;
		b.b = -1;
	}
	else if (i == 8) {
		r = ai_SelectBestMethod(k, ((Ent*) entity)->entity_index, 3, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	*out1 = a;
	*out2 = b;
	return 0x1c;
}
