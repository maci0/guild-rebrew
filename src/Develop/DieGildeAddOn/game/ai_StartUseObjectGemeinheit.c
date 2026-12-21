#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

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

typedef struct ENTITY_FAVOR_FILTER {
	unsigned int filterLo;
	int filterHi;
} ENTITY_FAVOR_FILTER;
/* SIZE 0x8 */

extern char* ai_FeudTargetEntity;

int gm_RandomMod(int n);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
int ai_SelectRankedCandidates(char* e, int a, unsigned int* colors, int c, float r, unsigned short* ids);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"

/* ADDRESS: GOLDTL 0x0049b1f0 */
/* ADDRESS: GOLD 0x0049b7b0 */
/* ADDRESS: GOLDDETL 0x00489c30 */
/* ADDRESS: GOLDDE 0x0049b7c0 */
int ai_StartUseObjectGemeinheit(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	Slot slot[12];
	Counts cnt;
	Slot* sv;
	Msg a;
	unsigned int colors[2];
	Msg b;
	ENTITY_FAVOR_FILTER f;
	unsigned short ids[2];
	int found;
	int k;
	int ncolors;
	int r;
	int i;

	k = kind;
	if (kind == 0) {
		k = 0x1c;
	}
	if (busy != 0 || kind != 0) {
		return 0;
	}
	memset(slot, 0, sizeof(slot));
	slot[0].special_object_id = 0x169;
	slot[1].special_object_id = 0x16a;
	slot[2].special_object_id = 0x177;
	slot[3].special_object_id = 0x178;
	slot[4].special_object_id = 0x17d;
	slot[5].special_object_id = 0x16d;
	slot[6].special_object_id = 0x17b;
	slot[7].special_object_id = 0x22c;
	slot[8].special_object_id = 0x22b;
	slot[9].special_object_id = 0x22d;
	slot[10].special_object_id = 0x29a;
	slot[11].special_object_id = 0x29c;
	gm_CheckEntityObjectSlots(e, 12, slot, &cnt);
	if (cnt.total == 6 && cnt.free == 0) {
		return 0;
	}
	if (cnt.blocked == 0xc) {
		return 0;
	}
	if (cnt.total < 6) {
		if (cnt.free != 0) {
			goto occupied;
		}
		i = gm_RandomMod(0xc) & 0xffff;
		while (slot[i].availability_value != 0) {
			i = (i + 1) % 12;
		}
		r = *(int*) (e + 4);
		a.object = slot[i].special_object_id;
		a.b = 1;
		b.b = 1;
		a.type = 2;
		a.f = 0.05f;
		b.type = 7;
		b.object = r;
		goto sel2;
	}
	if (cnt.free == 0) {
		return 0;
	}
occupied:
	i = (ids[0] = gm_RandomMod(0xc), ids[0]);
	if (slot[i].availability_value >= 1) {
		goto occdone;
	}
occagain:
	i = (i + 1) % 12;
	if (slot[i].availability_value < 1) {
		goto occagain;
	}
occdone:
	a.f = 0.05f;
	a.b = 1;
	a.type = 1;
	a.object = slot[i].object_entity_id;
	sv = &slot[i];
	if (sv->special_object_id != 0x169 && sv->special_object_id != 0x16d) {
		ncolors = 1;
		if (sv->special_object_id == 0x29a) {
			goto cred;
		}
		colors[0] = 0xf00500;
		goto cdone;
	cred:
		colors[0] = 0xf00d00;
	cdone:;
	}
	else {
		ncolors = 2;
		colors[0] = 0xf00500;
		colors[1] = 0xf00500;
	}
	if (sv->special_object_id == 0x177) {
		colors[0] |= 0x10000;
	}
	if (sv->special_object_id == 0x178) {
		f.filterLo = 0xa07c4390;
		f.filterHi = 1;
		found = -1;
		if (ai_FeudTargetEntity == 0 || (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
											  ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &found),
										 found == -1)) {
			if (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
					 ai_FindEntityInFavorRange)(e, 6, f, 0, (gm_RandomMod(0x40) & 0xffff), &found) == 0) {
				return 0;
			}
		}
	}
	else {
		if (ai_SelectRankedCandidates(e, ncolors, colors, 0, (gm_RandomMod(0x40) & 0xffff), ids) == 0) {
			return 0;
		}
	}
	switch (sv->special_object_id) {
	case 0x169:
	case 0x16d:
		b.type = 7;
		b.object = *(int*) (gm_EntityIdField + (ids[0] & 0xffff) * 540);
		b.b = *(int*) (gm_EntityIdField + (ids[1] & 0xffff) * 540);
		break;
	case 0x16a:
	case 0x17b:
	case 0x17d:
	case 0x22b:
	case 0x22c:
	case 0x22d:
	case 0x29a:
	case 0x29c:
		b.type = 7;
		b.b = -1;
		b.object = *(int*) (gm_EntityIdField + (ids[0] & 0xffff) * 540);
		break;
	case 0x177:
		b.type = 4;
		found = *(int*) (*(char**) (gm_EntityIdField + (ids[0] & 0xffff) * 540 + 0x16c) + 1);
		b.b = -1;
		b.object = found;
		break;
	case 0x178:
		b.type = 4;
		b.object = found;
		b.b = -1;
		break;
	default:
		return 0;
	}
	b.d = 0x21;
	r = 0x21;
	if (i > 1) {
		goto sel4;
	}
	goto copyout;
sel2:
	r = ai_SelectBestMethod(k, *(unsigned short*) e, 2, &a, &b);
	goto selcheck;
sel4:
	r = ai_SelectBestMethod(k, *(unsigned short*) e, 4, &a, &b);
selcheck:
	if (r == 0) {
		return 0;
	}
copyout:
	*out1 = a;
	*out2 = b;
	return r;
}
