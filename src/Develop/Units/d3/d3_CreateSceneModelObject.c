#ifdef REBREW_GOLD
char* d3_SpawnObject(int type, char* name);
void d3_AttachSceneNode(char* parent, char* child);
int d3_FindCachedModel(char* name);
void d3_LoadModel(char* name, char* path);
void d3_AttachCachedModelParts(char* object, int texture_set_destination, char* asset_name);
void d3_LoadTextureSurface(char* tex, int flags);
void d3_SetNodePosition(char* obj, float* pos);
void d3_SetObjectRotation(char* obj, float* rot);
void d3_RegisterSceneObject(char* obj);
void d3_DisposeObject(char* obj);

/* ADDRESS: GOLD 0x00446e10 */
/* ADDRESS: GOLDDE 0x00446e10 */
char* d3_CreateSceneModelObject(char* parent, float* pos, float* rot, char* name)
{
	char* obj;
	char* model;
	char* mesh;
	char** texList;
	unsigned int i;
	unsigned int j;
	unsigned int count;

	obj = d3_SpawnObject(4, name);
	if (obj == 0) {
		return 0;
	}
	if (parent != 0) {
		d3_AttachSceneNode(parent, obj);
	}
	if (d3_FindCachedModel(name) == 0) {
		d3_LoadModel(name, name);
	}
	d3_AttachCachedModelParts(obj, 0, name);
	model = *(char**) (obj + 0x1ec);
	if (model == 0 || *(int*) (model + 0x104) == 0) {
		d3_DisposeObject(obj);
		return 0;
	}
	for (i = 0; i < *(unsigned char*) (model + 0x96c); i++) {
		mesh = *(char**) (model + 0x104 + i * 0x198);
		if (mesh != 0) {
			count = *(unsigned int*) (mesh + 0x1e0);
			texList = *(char***) (model + 0x108 + i * 0x198);
			for (j = 0; j < count; j++) {
				if (*texList != 0) {
					d3_LoadTextureSurface(*texList, 0);
				}
				texList++;
			}
		}
		model = *(char**) (obj + 0x1ec);
	}
	d3_SetNodePosition(obj, pos);
	d3_SetObjectRotation(obj, rot);
	if (parent == 0) {
		d3_RegisterSceneObject(obj);
	}
	return obj;
}
#else
/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

typedef struct MODEL_SUBMESH_INFO {
	char pad0[0x1e4];
	unsigned int count;
} MODEL_SUBMESH_INFO;

typedef struct MODEL_LOD_SLOT {
	MODEL_SUBMESH_INFO* inner;
	int** tex;
	char pad8[0x4a4 - 8];
} MODEL_LOD_SLOT;
/* SIZE 0x4a4 */

typedef struct MODEL_LOD_SET {
	char pad0[0x40c];
	MODEL_LOD_SLOT slots[3];
	char pad11f8[0x163c - 0x11f8];
	unsigned char count;
} MODEL_LOD_SET;

typedef struct MODEL_SCENE_OBJ {
	char pad0[0x1ec];
	MODEL_LOD_SET* ov;
} MODEL_SCENE_OBJ;

MODEL_SCENE_OBJ* d3_SpawnObject(int kind, int id);
void d3_AttachSceneNode(MODEL_SCENE_OBJ* parent, MODEL_SCENE_OBJ* o);
void d3_LoadModel(int a, int b);
void d3_AttachCachedModelParts(MODEL_SCENE_OBJ* o, int z, int id);
void d3_LoadTextureSurfaceTl(int* t);
void d3_SetNodePosition(MODEL_SCENE_OBJ* o, int a);
void d3_SetObjectRotation(MODEL_SCENE_OBJ* o, int a);
void d3_RegisterSceneObject(MODEL_SCENE_OBJ* o);
void d3_DisposeObject(MODEL_SCENE_OBJ* o);

/* ADDRESS: GOLDDETL 0x0043ad60 */
MODEL_SCENE_OBJ* d3_CreateSceneModelObject(MODEL_SCENE_OBJ* parent, int a, int b, int id)
{
	MODEL_SCENE_OBJ* o;
	MODEL_LOD_SET* ov;
	int** t;
	unsigned int n;
	unsigned int i;

	o = d3_SpawnObject(4, id);
	if (o == 0) {
		return 0;
	}
	if (parent != 0) {
		d3_AttachSceneNode(parent, o);
	}
	if (d3_FindCachedModel(id) == 0) {
		d3_LoadModel(id, id);
	}
	d3_AttachCachedModelParts(o, 0, id);
	ov = o->ov;
	if (ov != 0 && ov->slots[0].inner != 0) {
		for (i = 0; i < ov->count; i++) {
			if (ov->slots[i].inner != 0) {
				n = ov->slots[i].inner->count;
				t = ov->slots[i].tex;
				for (; n > 0; n--) {
					if (*t != 0) {
						d3_LoadTextureSurfaceTl(*t);
					}
					t++;
				}
			}
			ov = o->ov;
		}
		d3_SetNodePosition(o, a);
		d3_SetObjectRotation(o, b);
		if (parent == 0) {
			d3_RegisterSceneObject(o);
		}
		return o;
	}
	d3_DisposeObject(o);
	return 0;
}
#endif
