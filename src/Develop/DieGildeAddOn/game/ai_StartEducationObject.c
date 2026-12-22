#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>

/* SIZE 0x10 */
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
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

void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
extern AM_METHOD am_Methods[];
int gm_RandomMod(int n);

typedef struct UseObjectQuery {
	char* special_object_slot;
	int callback_arg0;
	int callback_arg1;
	int effect_direction;
	int callback_done;
} UseObjectQuery;

extern float g_1009638;
extern float g_1009658;
extern float flt_0_5;
char* gm_QueryEntities(int, int, int, int);
int gm_LookupSpecialObject(int);

/* Method 0x1d (UseObject) start callback: looks up the target object record and its
 * type entry, queries it, and stores the resulting speed (+/-) in the shared float. */
/* ADDRESS: GOLDTL 0x0049a7b0 */
/* ADDRESS: GOLDDETL 0x004891f0 */
/* ADDRESS: GOLDDE 0x0049ad80 */
/* ADDRESS: GOLD 0x0049ad70 */
int ai_RunUseObjectAps(char* ctx, int* arg)
{
#if defined(REBREW_GOLDDETL)
#define g_1009638 (*(float*) ((char*) am_Methods + 0x10f8))
#define g_1009658 (*(float*) ((char*) am_Methods + 0x1118))
#define AI_USE_OBJECT_NEGATIVE_SCALE flt_0_5
#else
#define AI_USE_OBJECT_NEGATIVE_SCALE (flt_0_5)
#endif
	char* e;
	char* rec;
	int r;
	float t;
	UseObjectQuery q;

	e = gm_QueryEntities(*(int*) (ctx + 0x178), 1, 1, arg[1]);
	r = 0;
	if (!e) {
		return r;
	}
	rec = (char*) gm_LookupSpecialObject(((OBJECT_INSTANCE*) e)->type.u16);
	if (rec) {
		q.special_object_slot = e;
		q.callback_arg0 = -1;
		q.callback_arg1 = -1;
		q.effect_direction = 0;
		q.callback_done = 0;
		if (gm_UseSpecialObject(ctx, &q) == 1) {
			if (q.effect_direction == 1) {
				g_1009658 = g_1009638 * ((SPECIAL_OBJECT_OFFER*) rec)->f_c;
				return 0x1d;
			}
			if (q.effect_direction == -1) {
				t = g_1009638 * ((SPECIAL_OBJECT_OFFER*) rec)->f_c;
				g_1009658 = -(t * AI_USE_OBJECT_NEGATIVE_SCALE);
			}
			return 0x1d;
		}
	}
	return 0;
#undef AI_USE_OBJECT_NEGATIVE_SCALE
#if defined(REBREW_GOLDDETL)
#undef g_1009638
#undef g_1009658
#endif
}

/* ADDRESS: GOLDTL 0x0049a880 */
/* ADDRESS: GOLDDETL 0x004892c0 */
/* ADDRESS: GOLDDE 0x0049ae50 */
int ai_StartEducationObject(int kind, char* e, int busy, Msg* out1, Msg* out2)
{
	Slot slots[4];
	Msg m2;
	Msg m1;
	Counts cnt;
	int idx;
	int result;
	int selection_kind;

	selection_kind = kind != 0 ? kind : 0x1e;
	if (busy == 0) {
		memset(slots, 0, sizeof slots);
		slots[0].special_object_id = 0x168;
		slots[1].special_object_id = 0x16c;
		slots[2].special_object_id = 0x297;
		slots[3].special_object_id = 0x2b7;
		gm_CheckEntityObjectSlots(e, 4, slots, &cnt);
		if (!(cnt.total == 6 && cnt.free == 0) && cnt.blocked != 4) {
			if (cnt.total >= 6 || cnt.free != 0) {
				if (cnt.free != 0) {
					idx = gm_RandomMod(4) & 0xffff;
					while (slots[idx].availability_value < 1) {
						idx = (idx + 1) % 4;
					}
					m1.type = 1;
					m1.b = 1;
					m1.a = slots[idx].object_entity_id;
					*out1 = m1;
					m2.type = 0;
					m2.a = -1;
					m2.b = -1;
					m2.d = 0x1e;
					*out2 = m2;
					return 0x1e;
				}
			}
			else {
				idx = gm_RandomMod(4) & 0xffff;
				while (slots[idx].availability_value != 0) {
					idx = (idx + 1) % 4;
				}
				m1.type = 2;
				m1.b = 1;
				m1.a = slots[idx].special_object_id;
				m1.f = 0.05f;
				m2.type = 7;
				m2.a = *(int*) (e + 4);
				m2.b = 1;
				result = ai_SelectBestMethod(selection_kind, *(unsigned short*) e, 2, &m1, &m2);
				if (result != 0) {
					*out1 = m1;
					*out2 = m2;
				}
				return result;
			}
		}
	}
	return 0;
}
