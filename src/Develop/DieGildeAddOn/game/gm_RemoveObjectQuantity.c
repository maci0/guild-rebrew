#include "Develop/DieGildeAddOn/game/spiel.h"



#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_gm_AddObjekt_Parent_not_found_ObjProt_i_Meng[];


OBJECT_INSTANCE* __cdecl gm_QueryEntities(int list, int a, int b, int c);
OBJECT_INSTANCE* __cdecl gm_AllocObjekt(int a, int b, int c);
int __cdecl gm_RemoveObjectByType(char* list, int b);
int __cdecl sprintf(char* buf, const char* fmt, ...);

/* ADDRESS: GOLDDE 0x004eec10 */
int __cdecl gm_RemoveObjectQuantity(int a, int b, int c)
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
	} else if (exi != 0) {
		list_head = (char*) exi + 0x14;
	} else if (sta != 0) {
		list_head = (char*) sta + 0x178;
	} else {
		return 0;
	}
	r = gm_QueryEntities(*(int*) list_head, 1, 0, b);
	if (r == 0) {
		return 0;
	}
	if (r->f_e < c) {
		return 0;
	}
	r->f_e -= c;
	if (r->f_e <= 0) {
		gm_RemoveObjectByType(list_head, b);
	}
	return 1;
}
