/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

/* Offsets of the sibling, flags and child of an object and of the first mesh of a model. */
#ifdef REBREW_GOLD
#define OBJECT_SIBLING 0x1f0
#define OBJECT_FLAGS 0x210
#define OBJECT_CHILD 0x1fc
#define MODEL_FIRST_MESH 0x104
#define RELOAD_TEXTURES() d3_ReloadAllTextures(0, 0)
#else
#define OBJECT_SIBLING 0x1f4
#define OBJECT_FLAGS 0x214
#define OBJECT_CHILD 0x200
#define MODEL_FIRST_MESH 0x40c
#define RELOAD_TEXTURES() d3_ReloadAllTextures(0)
#endif

void d3_DisposeObject(char* object);
char* d3_GetNextSceneNode(char* object);
void d3_LoadModel(int name, int path);
void d3_AttachCachedModelParts(char* object, int texture_set_destination, char* name);

/* ADDRESS: GOLD 0x00447340 */
/* ADDRESS: GOLDDETL 0x0043b1e0 */
/* ADDRESS: GOLDDE 0x00447340 */
char d3_ReplaceObjectModel(char* object, int name)
{
	char* sibling;
	char* model;
	char* next;

	if (object == 0) {
		return 0;
	}
	if (*(char**) (object + OBJECT_CHILD) != 0) {
		d3_DisposeObject(*(char**) (object + OBJECT_CHILD));
		*(char**) (object + OBJECT_CHILD) = 0;
	}
	sibling = *(char**) (object + OBJECT_SIBLING);
	if (sibling != 0 && (sibling[OBJECT_FLAGS] & 1) == 0) {
		next = d3_GetNextSceneNode(object);
		d3_DisposeObject(sibling);
		*(char**) (object + OBJECT_SIBLING) = next;
	}
	d3_CleanupObjectDrawData((void*) object);
	d3_LoadModel(name, name);
	d3_AttachCachedModelParts(object, 0, (char*) name);
	RELOAD_TEXTURES();
	model = *(char**) (object + 0x1ec);
	if (model != 0 && *(int*) (model + MODEL_FIRST_MESH) != 0) {
#ifdef REBREW_GOLD
		d3_UpdateObjectLighting((void*) object);
#endif
		return 1;
	}
	return 0;
}
