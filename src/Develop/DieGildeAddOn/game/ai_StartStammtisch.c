#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#pragma pack(1)
typedef struct Rec {
	unsigned char type;
	int id;
	char pad5[0x22];
	unsigned short owner;
	char pad29[0x34];
	int x5d;
	char pad61[0x48];
} Rec;
/* SIZE 0xa9 */
#pragma pack()

typedef struct Act {
	unsigned char record_type;
	char pad[3];
	int entity_id;
	int operation_code;
} Act;
/* SIZE 0xc */

extern unsigned char* lpGebaeudeINST;
extern const int ai_SmallCellSearchSteps[];
extern int gm_EntityIdField[];

unsigned short gm_RandomMod(int n);
float gm_RandomFloat01(void);
char* gm_QueryEntities(int id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
unsigned short* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDDETL 0x0048dcc0 */
/* ADDRESS: GOLD 0x0049f850 */
/* ADDRESS: GOLDTL 0x0049f290 */
/* ADDRESS: GOLDDE 0x0049f850 */
int ai_StartStammtisch(int busy, unsigned short* self, int pending, Act* out, Act* out2)
{
	int sel;
	int step;
	Rec* cand[4];
	char* res[4];
	int flag[4];
	int n;
	int idx;
	int count;
	int i;
	int k;
	int* p;
	int cnt;
	float sum;
	unsigned short* o;
	Rec* e;
	char* r;

	step = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	sel = -1;
	if ((*(int*) ((char*) self + 0x1c8) & 0x2000000) != 0) {
		return 0;
	}
	if (busy != 0) {
		return 0;
	}
	if (pending != 0) {
		return 0;
	}
	n = 0x100;
	count = 0;
	idx = gm_RandomMod(n);
	while (count < 4 && n != 0) {
		e = (Rec*) (lpGebaeudeINST + idx * sizeof(Rec));
		if (e->type == 0x37 && e->owner != 0xffff && e->owner != *self) {
			r = gm_QueryEntities(e->x5d, 2, 6, 0, 0x12d);
			if (r != 0) {
				cand[count] = e;
				res[count] = r;
				count++;
			}
		}
		n--;
		idx = (idx + step) % 256;
	}
	if (count == 0) {
		if (gm_RandomFloat01() > 0.33f) {
			goto noop;
		}
		return 0;
	}
	for (i = 0; i < count; i++) {
		flag[i] = 0;
		p = (int*) (res[i] + 0x1c);
		for (k = 4; k != 0; k--) {
			flag[i] |= *p == -1;
			if (sel == -1) {
				sel = *p == *(int*) (self + 2) ? i : -1;
			}
			p++;
		}
	}
	if (sel != -1) {
		sum = 0.0f;
		cnt = 0;
		p = (int*) (res[sel] + 0x1c);
		for (k = 4; k != 0; k--) {
			o = gm_LookupEntityRecordById(*p);
			if (o != 0 && o != self) {
				cnt++;
				sum += gm_CalcEntityFavor(*self, *o, 1);
			}
			p++;
		}
		if (cnt == 0 && gm_RandomMod(4) == 0) {
			out->record_type = 4;
			out->entity_id = cand[sel]->id;
			out->operation_code = 0x6c656176;
			return 0x35;
		}
		sum = sum / (float) (cnt * 100);
		if (sum > 0.666f) {
			if (gm_RandomFloat01() + 0.166667f < sum) {
				out->record_type = 4;
				out->entity_id = cand[sel]->id;
				out->operation_code = 0x6c656176;
				return 0x35;
			}
			out->record_type = 0;
			out->entity_id = -1;
			out->operation_code = 0x6e6f6f70;
			return 0x35;
		}
		return 0;
	}
	idx = gm_RandomMod(count);
	sel = -1;
	k = count;
	do {
		if (flag[idx] == 1) {
			sel = idx;
			break;
		}
		k--;
		idx = (idx + 1) % count;
	} while (k != 0);
	if (sel == -1) {
		return 0;
	}
	if (gm_RandomFloat01() > 0.75f) {
		out->record_type = 4;
		out->entity_id = cand[sel]->id;
		out->operation_code = 0x6a6f696e;
		out2->record_type = 0x12;
		out2->entity_id = gm_EntityIdField[cand[sel]->owner * 135];
		out2->operation_code = 0;
		return 0x35;
	}
noop:
	out->record_type = 0;
	out->entity_id = -1;
	out->operation_code = 0x6e6f6f70;
	return 0x35;
}
