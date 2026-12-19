#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/object_kinds.h"

#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif
int sprintf(char*, const char*, ...);
void d3_SetSubtreeVisible(char*, int);

/* ADDRESS: GOLD 0x0050d380 */
/* ADDRESS: GOLDDETL 0x004fb4f0 */
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind)
{
	unsigned char* t;
	void** p;

	switch (kind) {
	case 2:
		t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*ent];
		sprintf(obj, "gb_%s", t + 1);
		*(char**) (ent + 0x61) = obj;
		if ((((BUILDING_PROTOTYPE*) t)->category) != 10) {
			((D3_OBJECT*) obj)->scene_kind = 3;
			if (*(int*) (obj + 0x218) == d3_OBJECT_HIDDEN && (ent[0x5a] & 1) == 0) {
				d3_SetSubtreeVisible(obj, 1);
			}
		}
		else {
			((D3_OBJECT*) obj)->scene_kind = 0;
			((D3_OBJECT*) obj)->pick_mask = 0;
		}
		break;
	case 1:
		sprintf(obj, "ob_%s", ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) ent]) + 1);
		((D3_OBJECT*) obj)->scene_kind = 4;
		break;
	}
	d3_ResolveSceneObjectProtoId(obj);
#if defined(REBREW_GOLD)
	*(unsigned char**) (obj + 0x200) = ent;
#else
	*(unsigned char**) (obj + 0x204) = ent;
#endif
	p = *(void***) (obj + 0x1ec);
	if (p != 0) {
		*p = (void*) d3_DetachEntitySceneSubtree;
	}
}
