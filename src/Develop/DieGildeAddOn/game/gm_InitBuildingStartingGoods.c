


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#pragma pack(push, 1)
typedef Rec15_699058 Rec15;
// SIZE 0x15
#pragma pack(pop)

extern Rec15_699058 g_699058[37];

OBJECT_INSTANCE* __cdecl gm_QueryEntities(int list, int a, int b, int c, ...);
char* __cdecl gm_AllocObjekt(int a, int b, int c);

/* ADDRESS: GOLDDE 0x004ef5d0 */
void __cdecl gm_InitBuildingStartingGoods(BUILDING_RECORD* e)
{
	OBJECT_INSTANCE* o;
	int i;
	int j;

	for (i = 0; i < 37; i++) {
		if (e->type.u8 == g_699058[i].k) {
			o = gm_QueryEntities(e->f_5d.s32, 2, 6, 0, 0xff);
			if (o == 0) {
				o = (OBJECT_INSTANCE*) gm_AllocObjekt(e->entity_id.s32, 0xff, 1);
				if (o == 0) {
					continue;
				}
			}
			for (j = 0; j < 10; j++) {
				if (g_699058[i].ids[j] != 0 && !gm_QueryEntities(o->children, 1, 0, g_699058[i].ids[j])) {
					gm_AllocObjekt(o->entity_id.s32, g_699058[i].ids[j], 2);
				}
			}
		}
	}
}
