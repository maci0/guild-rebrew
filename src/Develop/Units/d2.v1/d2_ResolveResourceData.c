/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct VfsEntry {
	char name[0x30];
	int offset;
	void* data;
	int size;
	int kind;
	int refs;
	int flags;
	int stamp;
	int link;
	int pad;
} VfsEntry;
/* SIZE 0x54 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_Show(int resource_id, int arg);

/* ADDRESS: GOLD 0x00469170 */
/* ADDRESS: GOLDDE 0x00469180 */
int d2_ResolveResourceData(int resource_id, void** out_data, int* out_id)
{
	int resolved_id;

	d2_ResourceOffset = 0;
	resolved_id = resource_id;
	if (((VfsEntry*) d2_FileObjTable)[resource_id].flags & 2) {
		resource_id += d2_ResourceResolutionTier;
	}
	if ((((VfsEntry*) d2_FileObjTable)[resource_id].kind == 5 ||
		 ((VfsEntry*) d2_FileObjTable)[resource_id].kind == 8) &&
		((VfsEntry*) d2_FileObjTable)[resource_id].offset == 0) {
		if (((VfsEntry*) d2_FileObjTable)[((VfsEntry*) d2_FileObjTable)[resource_id].link].data == 0) {
			d2_Show(((VfsEntry*) d2_FileObjTable)[resource_id].link, 0);
		}
		resolved_id = ((VfsEntry*) d2_FileObjTable)[resource_id].link;
		d2_ResourceOffset = resource_id - resolved_id;
	}
	else if (((VfsEntry*) d2_FileObjTable)[resource_id].data == 0) {
		d2_Show(resource_id, 0);
	}
	*out_data = ((VfsEntry*) d2_FileObjTable)[resolved_id].data;
	*out_id = resource_id;
	return 1;
}
