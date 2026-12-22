/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int d3_TraverseSceneObjects(int, int, int, void*);
int d3_BuildFloorTileTextures(int);

/* ADDRESS: GOLD 0x00447860 */
/* ADDRESS: GOLDDE 0x00447860 */
void d3_PrecacheAllSceneTextures(char buildFloor)
{
	unsigned int i;
	void* obj;
	typedef void(__stdcall * method_t)(void*);

	for (i = 0; i < d3_TextureBankCount; i++) {
		d3_TextureBank[i].flags &= 0x7f;
	}
	obj = d3d_Device;
	((method_t) (*(void**) (*(char**) obj + 0x24)))(obj);
	d3_TraverseSceneObjects((int) d3_ActiveScene, 0, 0x40, (void*) d3_PrecacheObjectTextures);
	obj = *(void**) &d3_CurrentFloor;
	if (obj != 0 && buildFloor != 0) {
		d3_BuildFloorTileTextures((int) obj);
	}
	obj = d3d_Device;
	((method_t) (*(void**) (*(char**) obj + 0x28)))(obj);
}
