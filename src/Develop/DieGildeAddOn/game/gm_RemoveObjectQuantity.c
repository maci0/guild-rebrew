#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

OBJECT_INSTANCE* gm_QueryEntities(int list, int arg_count, int filter_kind, int filter_word_2);
OBJECT_INSTANCE* gm_AllocObjekt(int a, int b, int c);
int gm_RemoveObjectByType(char* list, int b);
int sprintf(char* buf, const char* fmt, ...);

/* ADDRESS: GOLDDETL 0x004eec10 */
/* ADDRESS: GOLDDE 0x00500a40 */
int gm_RemoveObjectQuantity(int a, int b, int c)
{
	char* list_head;
	void* exi;
	void* sta;
	OBJECT_INSTANCE* r;

	if (!gm_ResolveEntityById((void**) &a, (&exi), (&sta), a)) {
		return 0;
	}
	if (a != 0) {
		list_head = (char*) a + 0x5d;
	}
	else if (exi != 0) {
		list_head = (char*) exi + 0x14;
	}
	else if (sta != 0) {
		list_head = (char*) sta + 0x178;
	}
	else {
		return 0;
	}
	r = gm_QueryEntities(*(int*) list_head, 1, 0, b);
	if (r == 0) {
		return 0;
	}
	if (r->quantity < c) {
		return 0;
	}
	r->quantity -= c;
	if (r->quantity <= 0) {
		gm_RemoveObjectByType(list_head, b);
	}
	return 1;
}
