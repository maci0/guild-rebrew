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
