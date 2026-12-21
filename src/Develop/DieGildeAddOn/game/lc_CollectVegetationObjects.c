extern char str_vg[];
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0057da80 */
/* ADDRESS: GOLD 0x0058fa00 */
/* ADDRESS: GOLDDE 0x0058f920 */
char lc_CollectVegetationObjects(char* obj, void* list)
{
	D3_OBJECT* parent;

	if (strstr(obj, (void*) &str_vg) != 0) {
		parent = ((D3_OBJECT*) obj)->eltern;
		if (parent == 0 || parent->scene_kind != 1) {
			((LC_OBJECT_LIST*) list)->objects[((LC_OBJECT_LIST*) list)->count] = obj;
			((LC_OBJECT_LIST*) list)->count = ((LC_OBJECT_LIST*) list)->count + 1;
		}
	}
	return ((LC_OBJECT_LIST*) list)->count < 0x20;
}
