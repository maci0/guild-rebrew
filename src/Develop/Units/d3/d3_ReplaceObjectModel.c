#include "Develop/Units/d3/d3_object.h"

void d3_DisposeObject(char*);
char* d3_NextVisibleSceneNode(char*);

void d3_LoadModel(int, int);
void d3_AttachCachedModelParts(char*, int, int);
#include "Develop/Units/d3/client_scene_loader.h"

/* ADDRESS: GOLDDETL 0x0043b1e0 */
char d3_ReplaceObjectModel(char* o, int model_name)
{
	char* p;
	char* n;

	if (o == 0) {
		return 0;
	}
	if (*(char**) (o + 0x200) != 0) {
		d3_DisposeObject(*(char**) (o + 0x200));
		*(char**) (o + 0x200) = 0;
	}
	p = *(char**) (o + 0x1f4);
	if (p != 0 && (p[0x214] & 1) == 0) {
		n = d3_NextVisibleSceneNode(o);
		d3_DisposeObject(p);
		*(char**) (o + 0x1f4) = n;
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) (o));
	d3_LoadModel(model_name, model_name);
	d3_AttachCachedModelParts(o, 0, model_name);
	d3_ReloadSceneTextureSurfaces(0);
	p = *(char**) (o + 0x1ec);
	if (p != 0 && *(int*) (p + 0x40c) != 0) {
		return 1;
	}
	return 0;
}
