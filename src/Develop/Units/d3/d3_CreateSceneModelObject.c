/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

/* Offsets of the levels of detail of a model, their size and number, and of the part count of a mesh. */
#ifdef REBREW_GOLD
#define MODEL_LODS 0x104
#define MODEL_LOD_SIZE 0x198
#define MODEL_LOD_COUNT 0x96c
#define MESH_PART_COUNT 0x1e0
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture, 0)
#else
#define MODEL_LODS 0x40c
#define MODEL_LOD_SIZE 0x4a4
#define MODEL_LOD_COUNT 0x163c
#define MESH_PART_COUNT 0x1e4
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture)
#endif

typedef struct MODEL_MESH {
	char pad0[MESH_PART_COUNT];
	unsigned int part_count;
} MODEL_MESH;

typedef struct MODEL_LOD {
	MODEL_MESH* mesh;
	int** textures;
	char pad8[MODEL_LOD_SIZE - 8];
} MODEL_LOD;

typedef struct MODEL_LOD_SET {
	char pad0[MODEL_LODS];
	MODEL_LOD lods[3];
	char pad1[MODEL_LOD_COUNT - MODEL_LODS - 3 * MODEL_LOD_SIZE];
	unsigned char count;
} MODEL_LOD_SET;

typedef struct MODEL_SCENE_OBJ {
	char pad0[0x1ec];
	MODEL_LOD_SET* model;
} MODEL_SCENE_OBJ;

MODEL_SCENE_OBJ* d3_SpawnObject(int kind, const char* name);
void d3_AttachSceneNode(MODEL_SCENE_OBJ* parent, MODEL_SCENE_OBJ* object);
void d3_LoadModel(const char* name, const char* path);
void d3_AttachCachedModelParts(MODEL_SCENE_OBJ* object, int texture_set_destination, const char* name);
#ifdef REBREW_GOLD
void d3_LoadTextureSurface(int* texture, int flags);
#else
void d3_LoadTextureSurface(int* texture);
#endif
void d3_SetNodePosition(MODEL_SCENE_OBJ* object, float* position);
void d3_SetObjectRotation(MODEL_SCENE_OBJ* object, float* rotation);
void d3_RegisterSceneObject(MODEL_SCENE_OBJ* object);
void d3_DisposeObject(MODEL_SCENE_OBJ* object);

/* ADDRESS: GOLD 0x00446e10 */
/* ADDRESS: GOLDDETL 0x0043ad60 */
/* ADDRESS: GOLDDE 0x00446e10 */
MODEL_SCENE_OBJ* d3_CreateSceneModelObject(MODEL_SCENE_OBJ* parent, float* position, float* rotation, const char* name)
{
	MODEL_SCENE_OBJ* object;
	MODEL_LOD_SET* model;
	int** texture;
	unsigned int n;
	unsigned int i;

	object = d3_SpawnObject(4, name);
	if (object == 0) {
		return 0;
	}
	if (parent != 0) {
		d3_AttachSceneNode(parent, object);
	}
	if (d3_FindCachedModel(name) == 0) {
		d3_LoadModel(name, name);
	}
	d3_AttachCachedModelParts(object, 0, name);
	model = object->model;
	if (model != 0 && model->lods[0].mesh != 0) {
		for (i = 0; i < model->count; i++) {
			if (model->lods[i].mesh != 0) {
				n = model->lods[i].mesh->part_count;
				texture = model->lods[i].textures;
				for (; n > 0; n--) {
					if (*texture != 0) {
						LOAD_TEXTURE_SURFACE(*texture);
					}
					texture++;
				}
			}
			model = object->model;
		}
		d3_SetNodePosition(object, position);
		d3_SetObjectRotation(object, rotation);
		if (parent == 0) {
			d3_RegisterSceneObject(object);
		}
		return object;
	}
	d3_DisposeObject(object);
	return 0;
}
