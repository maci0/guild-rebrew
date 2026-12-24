#ifdef REBREW_GOLD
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
#else
#include "Develop/Units/d3/d3_object.h"
int d3_LoadOrReuseTexture(int name, int style, int flags, int control);
void d3_LoadTextureSurfaceTl(int texture);

/* ADDRESS: GOLDDETL 0x0044f190 */
void d3_SetSkyLayerTexture(void* skyLayer, int assetName)
{
	int asset;

	d3_ReleaseTexture(*(int*) ((char*) skyLayer + 0x1c));
	asset = d3_LoadOrReuseTexture(assetName, *(int*) ((char*) skyLayer + 0x24), 0, 0);
	*(int*) ((char*) skyLayer + 0x1c) = asset;
	if (asset != 0) {
		d3_LoadTextureSurfaceTl(asset);
	}
}
#endif
