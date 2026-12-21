/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct Node {
	char pad0[0x52];
	char f52[0x1e];
	int f70;
	char pad74[0x38];
	int fac;
	int fb0;
} Node;
/* SIZE 0xb4 */

ENTITY_SLOT* gm_LookupEntityRecordById(int a);
void gm_ModifyHealth(int a, int b);
void gm_AddTime(char* p, int a, int b, int c);
void he_FreeAction(Node* n);

/* ADDRESS: GOLDTL 0x0057c7b0 */
/* ADDRESS: GOLD 0x00574270 */
/* ADDRESS: GOLDDETL 0x005625e0 */
/* ADDRESS: GOLDDE 0x00573fb0 */
void he_UpdateEvent09e(Node* o)
{
	int n;
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int h;
	int m;

	n = o->f70;
	if (n == -1 || n == -2) {
		goto cleanup;
	}
	o->f70 = n + 1;
	a = gm_LookupEntityRecordById(o->fb0);
	b = gm_LookupEntityRecordById(o->fac);
	if (a == 0) {
		goto cleanup;
	}
	h = a->f_194.s32;
	if (h != 0) {
		gm_ModifyHealth(a->entity_id.s32, -h);
		m = h / 2;
		if (m <= 2) {
			m = 2;
		}
		if (b != 0) {
			gm_ModifyHealth(b->entity_id.s32, m);
		}
	}
	if (o->f70 < 2) {
		gm_AddTime(o->f52, 0x18, 0, 0);
		return;
	}
cleanup:
	he_FreeAction(o);
}
