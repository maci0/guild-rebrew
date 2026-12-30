#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Units/d3/d3_storage.h"

typedef struct {
	float m[4][4];
} Mat;
typedef struct {
	float a;
	float b;
	float c;
	float d;
} Plane;
typedef struct {
	char p0[0x26c];
	Plane plane;
	char p27c[0x25];
	unsigned char flags;
} Model;
typedef struct {
	char p0[0x318];
	Model* model;
} Inst;
typedef struct {
	char p0[8];
	Mat a;
	Mat b;
} Xform;
typedef struct {
	char p0[0x1cc];
	Inst* inst;
	char p1d0[0x1c];
	Xform* xf;
	char p1f0[0x26];
	unsigned char flags;
} Ent;
typedef struct SceneMatrix {
	float m[16];
} SceneMatrix;
typedef int(__stdcall* SetTransformFn)(D3D_DEVICE_VIEW*, int, void*);
typedef int(__stdcall* SetTextureFn)(D3D_DEVICE_VIEW*, int, int);
typedef struct D3MeshObject D3MeshObject;
typedef struct D3MeshObjectVtbl {
	void* QueryInterface;
	void* AddRef;
	void* Release;
	int(__stdcall* DrawSubset)(D3MeshObject* self, int i);
} D3MeshObjectVtbl;
typedef struct AlphaRenderNode {
	char* e;
	char* world;
	D3MeshObject* mesh;
	unsigned char* mat;
	float light_radius;
	float light_scale;
	int idx;
	int f1c;
	int f20;
	struct AlphaRenderNode* prev;
	struct AlphaRenderNode* next;
} AlphaRenderNode;

void d3_UpdateObjectMatrices(void*, char*, int);
Mat* __stdcall D3DXMatrixInverse(Mat*, float*, Mat*);
Mat* __stdcall D3DXMatrixTranspose(Mat*, Mat*);
Plane* __stdcall D3DXPlaneTransform(Plane*, Plane*, Mat*);
Plane* __stdcall D3DXMatrixReflect(void*, Plane*);
void d3_EnumObjectsUniverse(int scene, int node, int flags, char (*callback)(char*, void*), void* context);

struct D3MeshObject {
	D3MeshObjectVtbl* vtbl;
};

D3MeshObject* d3_GetObjectMesh(char* o, float* r);
unsigned char ObjectRemove(char* e, char* o, char* world);
void* m_pool_alloc(void* pool, int size, int grow);
void __stdcall D3DXMatrixMultiply(void* out, void* a, void* b);
void __stdcall D3DXMatrixTranslation(SceneMatrix* out, float x, float y, float z);
void d3_SelectActiveObjectLights(float a, float b, char* c, SceneMatrix* d, SceneMatrix* e);

/* ADDRESS: GOLDTL 0x00451df0 */
/* ADDRESS: GOLDDETL 0x004476a0 */
void d3_RenderPlanarReflections(Ent* object)
{
	Plane plane;
	Mat inverse_transpose;
	Mat world_reflection;

	if (object == 0 || object->inst == 0 || object->inst->model == 0 || !(object->inst->model->flags & 4)) {
		return;
	}
	if (!(object->flags & 0x20) || !(object->flags & 0x40)) {
		d3_UpdateObjectMatrices(object, d3_ActiveCamera, 0);
	}
	D3DXMatrixInverse(&inverse_transpose, 0, &object->xf->a);
	D3DXMatrixTranspose(&inverse_transpose, &inverse_transpose);
	D3DXPlaneTransform(&plane, &object->inst->model->plane, &inverse_transpose);
	D3DXMatrixReflect(&world_reflection, &plane);
	D3DXMatrixInverse(&inverse_transpose, 0, &object->xf->b);
	D3DXMatrixTranspose(&inverse_transpose, &inverse_transpose);
	D3DXPlaneTransform(&plane, &object->inst->model->plane, &inverse_transpose);
	D3DXMatrixReflect((Mat*) d3_mirror_reflection_Storage.d3_ReflectionMatrix, &plane);
	D3DXMatrixInverse(
		(Mat*) d3_mirror_reflection_Storage.d3_ReflectionNormalMatrix,
		0,
		(Mat*) d3_mirror_reflection_Storage.d3_ReflectionMatrix
	);
	D3DXMatrixTranspose(
		(Mat*) d3_mirror_reflection_Storage.d3_ReflectionNormalMatrix,
		(Mat*) d3_mirror_reflection_Storage.d3_ReflectionNormalMatrix
	);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x16, 2);
	d3_ReflectionPassActive = 1;
	d3_EnumObjectsUniverse(d3_ActiveScene, 0, 0x40, d3_VisitRenderSceneNode, &world_reflection);
	d3_ReflectionPassActive = 0;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x16, 3);
}

/* ADDRESS: GOLDDETL 0x00447830 */
/* ADDRESS: GOLDTL 0x00451f80 */
char d3_VisitRenderSceneNode(char* object, void* world_reflection)
{
	char* model_instance;
	unsigned char* material;
	AlphaRenderNode* node;
	AlphaRenderNode* prev;
	D3MeshObject* mesh;
	SceneMatrix camera_translation;
	float light_radius;
	float light_scale;
	int subset_index;
	char object_state_set;
	char* detail;

	model_instance = ((D3_OBJECT*) object)->kontext;
	if (*(char**) (model_instance + 0x318) != 0 && ((D3_MESH*) *(char**) (model_instance + 0x318))->originalMesh != 0 &&
		((D3_OBJECT*) object)->zeichendaten != 0) {
		mesh = d3_GetObjectMesh(model_instance, &light_radius);
		prev = 0;
		object_state_set = 0;
		if (!(((D3_OBJECT*) object)->flags2 & 0x20)) {
			d3_UpdateObjectMatrices(object, d3_ActiveCamera, 0);
		}
		D3DXMatrixMultiply(
			(char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc,
			(char*) ((D3_OBJECT*) object)->zeichendaten + 8,
			world_reflection
		);
		D3DXMatrixTranslation(
			&camera_translation,
			-*(float*) (d3_ActiveCamera + 0x4c),
			-*(float*) (d3_ActiveCamera + 0x50),
			-*(float*) (d3_ActiveCamera + 0x54)
		);
		D3DXMatrixMultiply(
			(char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc,
			(char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc,
			&camera_translation
		);
		D3DXMatrixMultiply(
			(char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc,
			(char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc,
			d3_ActiveCamera + 0x18c
		);
		if (!(ObjectRemove(object, model_instance, (char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc) & 0x40)) {
			detail = *(char**) (model_instance + 0x318);
			light_radius += ((D3_MESH*) detail)->f_1dc;
			light_scale = *(float*) ((char*) ((D3_OBJECT*) object)->zeichendaten + 0x15f8);
			if (((D3_OBJECT*) object)->scene_kind == 1) {
				light_scale = -light_scale;
			}
			for (subset_index = 0; subset_index < ((D3_MESH*) detail)->textureCount;
				 detail = *(char**) (model_instance + 0x318), subset_index++) {
				material =
					(*(unsigned char***) (model_instance + 0x31c))[((D3_MESH*) detail)->textureCount + subset_index];
				if (mesh != (D3MeshObject*) ((D3_MESH*) detail)->blendedMesh &&
					(material[0x58] < 0xff || (material[0x5a] & 1))) {
					node = m_pool_alloc(&d3_RenderNodePool, 0x2c, 0x10);
					node->e = object;
					node->world = (char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc;
					node->mesh = mesh;
					node->mat = (char*) material;
					node->light_radius = light_radius;
					node->light_scale = light_scale;
					node->idx = subset_index | 0x80000000;
					node->f1c = (object[0x215] & 0x20) ? *(int*) (model_instance + 0x49c) : *(int*) (material + 0x58);
					node->f20 = *(int*) (model_instance + 0x324) | *(int*) (material + 0x6c);
					node->prev = prev;
					if (prev != 0) {
						node->next = prev->next;
						prev = node;
					}
					else {
						node->next = (AlphaRenderNode*) d3_AlphaRenderListHead;
						d3_AlphaRenderListHead = node;
					}
				}
				else {
					if (!object_state_set) {
						d3_SelectActiveObjectLights(
							light_radius,
							light_scale,
							model_instance + 0x280,
							(SceneMatrix*) d3_mirror_reflection_Storage.d3_ReflectionMatrix,
							(SceneMatrix*) d3_mirror_reflection_Storage.d3_ReflectionNormalMatrix
						);
						((SetTransformFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform)(
							d3_Direct3DDevice8,
							0x100,
							(char*) ((D3_OBJECT*) object)->zeichendaten + 0x15fc
						);
						object_state_set = 1;
					}
					((SetTextureFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
						 ->vtbl->before_texture_stage_state[10])(d3_Direct3DDevice8, 0, *(int*) (material + 0x50));
					d3_SetRenderMaterialState(
						material[0x58],
						((material[0x54] & 1) << 1) | (material[0x5a] & 1),
						*(int*) (material + 0x6c),
						(material[0x5a] >> 1) & 1,
						(material[0x54] >> 3) & 1
					);
					mesh->vtbl->DrawSubset(mesh, subset_index);
				}
			}
		}
	}
	d3_SceneCtxData.d3_RenderedVertexCount += *(int*) (model_instance + 0x310);
	d3_ModelListTables.d3_RenderedFaceCount += *(int*) (model_instance + 0x314);
	return 1;
}

D3_MIRROR_REFLECTION_STORAGE d3_mirror_reflection_Storage;
