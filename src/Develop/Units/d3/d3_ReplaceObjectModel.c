#ifdef REBREW_GOLD
extern void d3_DisposeObject(int);
extern int d3_GetNextSceneNode(int);
extern void d3_CleanupObjectDrawData(int);
extern void d3_LoadModel(int, int);
void d3_AttachCachedModelParts(char* object, int texture_set_destination, char* asset_name);
extern void d3_ReloadAllTextures(int, int);
extern void d3_UpdateObjectLighting(int);
/* ADDRESS: GOLD 0x00447340 */
/* ADDRESS: GOLDDE 0x00447340 */
unsigned char d3_ReplaceObjectModel(int object, int name)
{
	int iVar1;
	int iVar2;
	int uVar2;

	if (object != 0) {
		if (*(int*) (object + 0x1fc) != 0) {
			d3_DisposeObject(*(int*) (object + 0x1fc));
			*(int*) (object + 0x1fc) = 0;
		}
		iVar1 = *(int*) (object + 0x1f0);
		if (iVar1 != 0 && (*(unsigned char*) (iVar1 + 0x210) & 1) == 0) {
			uVar2 = d3_GetNextSceneNode(object);
			d3_DisposeObject(iVar1);
			*(int*) (object + 0x1f0) = uVar2;
		}
		d3_CleanupObjectDrawData(object);
		d3_LoadModel(name, name);
		d3_AttachCachedModelParts((char*) object, 0, (char*) name);
		d3_ReloadAllTextures(0, 0);
		iVar2 = *(int*) (object + 0x1ec);
		if (iVar2 != 0 && *(int*) (iVar2 + 0x104) != 0) {
			d3_UpdateObjectLighting(object);
			return 1;
		}
	}
	return 0;
}
#else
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
#endif
