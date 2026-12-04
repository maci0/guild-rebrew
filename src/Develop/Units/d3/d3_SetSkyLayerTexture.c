#include "Develop/Units/d3/d3_object.h"
int __cdecl d3_LoadOrReuseTexture(int, int, int, int);
void __cdecl d3_LoadTextureSurfaceTl(int);

/* ADDRESS: GOLDDE 0x0044f190 */
void __cdecl d3_SetSkyLayerTexture(void* a1, int assetName)
{
	int asset;

	d3_ReleaseTexture(*(int*) ((char*) a1 + 0x1c));
	asset = d3_LoadOrReuseTexture(assetName, *(int*) ((char*) a1 + 0x24), 0, 0);
	*(int*) ((char*) a1 + 0x1c) = asset;
	if (asset != 0) {
		d3_LoadTextureSurfaceTl(asset);
	}
}
