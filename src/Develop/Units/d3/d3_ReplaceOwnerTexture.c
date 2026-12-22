/* clang-format off */
#include "client_scene_resources.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0045d9e0 */
/* ADDRESS: GOLDDE 0x0045d9f0 */
void d3_SetSkyLayerTexture(char* owner, const char* name)
{
	SCENE_RESOURCE* resource;
	d3_ReleaseTexture(*(SCENE_RESOURCE**) (owner + 0x1c));
	resource = d3_LoadOrReuseTexture(name, *(unsigned int*) (owner + 0x20), 0, 0);
	*(SCENE_RESOURCE**) (owner + 0x1c) = resource;
	if (resource != 0) {
		d3_LoadTextureSurface(resource, 0);
	}
}
