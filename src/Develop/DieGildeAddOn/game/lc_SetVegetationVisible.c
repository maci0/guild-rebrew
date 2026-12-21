#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

extern int d3_GfxDetails;

#ifdef REBREW_GOLD
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);
#define lc_Collect lc_CollectVegetationObjects
#define lc_WalkScene d3_VisitSceneObjectsUntilStopped
#else
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
#define lc_Collect lc_CollectVegetationObjects
#define lc_WalkScene d3_VisitSceneObjects
#endif
/* 0x442d50 / Gold 0x447300 keeps a numeric object context. */
char d3_SetSubtreeVisible(int, unsigned char);

/* ADDRESS: GOLDDETL 0x0057dae0 */
/* ADDRESS: GOLDDE 0x0058f980 */
void lc_SetVegetationVisible(char* node, int flag)
{
	LC_OBJECT_LIST list;
	int i;
	char* object;

	memset(&list, 0, sizeof(list));
	lc_WalkScene((char*) d3_ActiveScene, node, 0x2c0, lc_Collect, &list);
	for (i = 0; i < list.count; i++) {
		object = list.objects[i];
		if (flag != 0 && (i < (d3_GfxDetails & 0xff) || (char) d3_GfxDetails == 2)) {
			d3_SetSubtreeVisible((int) object, 1);
		}
		else {
			d3_SetSubtreeVisible((int) object, 0);
		}
	}
}
