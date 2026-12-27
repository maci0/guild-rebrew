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
	float f10;
	float f14;
	int idx;
	int f1c;
	int f20;
	struct AlphaRenderNode* prev;
	struct AlphaRenderNode* next;
} AlphaRenderNode;

void d3_UpdateObjectCameraTransform(void*, char*, int);
Mat* __stdcall D3DXMatrixInverse(Mat*, float*, Mat*);
Mat* __stdcall D3DXMatrixTranspose(Mat*, Mat*);
Plane* __stdcall D3DXPlaneTransform(Plane*, Plane*, Mat*);
Plane* __stdcall D3DXMatrixReflect(void*, Plane*);
void d3_VisitSceneObjects(int scene, int node, int flags, char (*callback)(char*, void*), void* context);

struct D3MeshObject {
	D3MeshObjectVtbl* vtbl;
};

D3MeshObject* d3_GetObjectMesh(char* o, float* r);
unsigned char d3_TestObjectFrustum(char* e, char* o, char* world);
void* m_PoolAlloc(void* pool, int size, int grow);
void __stdcall D3DXMatrixMultiply(void* out, void* a, void* b);
void __stdcall D3DXMatrixTranslation(SceneMatrix* out, float x, float y, float z);
void d3_SelectActiveObjectLights(float a, float b, char* c, SceneMatrix* d, SceneMatrix* e);

/* ADDRESS: GOLDTL 0x00451df0 */
/* ADDRESS: GOLDDETL 0x004476a0 */
void d3_RenderPlanarReflections(Ent* e)
{
	Plane p;
	Mat m;
	Mat big;

	if (e == 0 || e->inst == 0 || e->inst->model == 0 || !(e->inst->model->flags & 4)) {
		return;
	}
	if (!(e->flags & 0x20) || !(e->flags & 0x40)) {
		d3_UpdateObjectCameraTransform(e, d3_ActiveCamera, 0);
	}
	D3DXMatrixInverse(&m, 0, &e->xf->a);
	D3DXMatrixTranspose(&m, &m);
	D3DXPlaneTransform(&p, &e->inst->model->plane, &m);
	D3DXMatrixReflect(&big, &p);
	D3DXMatrixInverse(&m, 0, &e->xf->b);
	D3DXMatrixTranspose(&m, &m);
	D3DXPlaneTransform(&p, &e->inst->model->plane, &m);
	D3DXMatrixReflect((Mat*) d3_mirror_reflection_Storage.d3_ReflectionMatrix, &p);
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
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3_VisitRenderSceneNode, &big);
	d3_ReflectionPassActive = 0;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x16, 3);
}

/* ADDRESS: GOLDDETL 0x00447830 */
/* ADDRESS: GOLDTL 0x00451f80 */
char d3_VisitRenderSceneNode(char* e, void* parent)
{
	char* o;
	unsigned char* mat;
	AlphaRenderNode* node;
	AlphaRenderNode* prev;
	D3MeshObject* mesh;
	SceneMatrix t;
	float f;
	float g;
	int i;
	char set;
	char* detail;

	o = *(char**) (e + 0x1cc);
	if (*(char**) (o + 0x318) != 0 && ((D3_MESH*) *(char**) (o + 0x318))->originalMesh != 0 &&
		*(int*) (e + 0x1ec) != 0) {
		mesh = d3_GetObjectMesh(o, &f);
		prev = 0;
		set = 0;
		if (!(e[0x216] & 0x20)) {
			d3_UpdateObjectCameraTransform(e, d3_ActiveCamera, 0);
		}
		D3DXMatrixMultiply(*(char**) (e + 0x1ec) + 0x15fc, *(char**) (e + 0x1ec) + 8, parent);
		D3DXMatrixTranslation(
			&t,
			-*(float*) (d3_ActiveCamera + 0x4c),
			-*(float*) (d3_ActiveCamera + 0x50),
			-*(float*) (d3_ActiveCamera + 0x54)
		);
		D3DXMatrixMultiply(*(char**) (e + 0x1ec) + 0x15fc, *(char**) (e + 0x1ec) + 0x15fc, &t);
		D3DXMatrixMultiply(*(char**) (e + 0x1ec) + 0x15fc, *(char**) (e + 0x1ec) + 0x15fc, d3_ActiveCamera + 0x18c);
		if (!(d3_TestObjectFrustum(e, o, *(char**) (e + 0x1ec) + 0x15fc) & 0x40)) {
			detail = *(char**) (o + 0x318);
			f += *(float*) (detail + 0x1dc);
			g = *(float*) (*(char**) (e + 0x1ec) + 0x15f8);
			if (((D3_OBJECT*) e)->scene_kind == 1) {
				g = -g;
			}
			for (i = 0; i < *(int*) (detail + 0x1e4); detail = *(char**) (o + 0x318), i++) {
				mat = (*(unsigned char***) (o + 0x31c))[*(int*) (detail + 0x1e4) + i];
				if (mesh != (D3MeshObject*) ((D3_MESH*) detail)->blendedMesh && (mat[0x58] < 0xff || (mat[0x5a] & 1))) {
					node = m_PoolAlloc(&d3_RenderNodePool, 0x2c, 0x10);
					node->e = e;
					node->world = *(char**) (e + 0x1ec) + 0x15fc;
					node->mesh = mesh;
					node->mat = (char*) mat;
					node->f10 = f;
					node->f14 = g;
					node->idx = i | 0x80000000;
					node->f1c = (e[0x215] & 0x20) ? *(int*) (o + 0x49c) : *(int*) (mat + 0x58);
					node->f20 = *(int*) (o + 0x324) | *(int*) (mat + 0x6c);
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
					if (!set) {
						d3_SelectActiveObjectLights(
							f,
							g,
							o + 0x280,
							(SceneMatrix*) d3_mirror_reflection_Storage.d3_ReflectionMatrix,
							(SceneMatrix*) d3_mirror_reflection_Storage.d3_ReflectionNormalMatrix
						);
						((SetTransformFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
							 ->vtbl->SetTransform)(d3_Direct3DDevice8, 0x100, *(char**) (e + 0x1ec) + 0x15fc);
						set = 1;
					}
					((SetTextureFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
						 ->vtbl->before_texture_stage_state[10])(d3_Direct3DDevice8, 0, *(int*) (mat + 0x50));
					d3_SetRenderMaterialState(
						mat[0x58],
						((mat[0x54] & 1) << 1) | (mat[0x5a] & 1),
						*(int*) (mat + 0x6c),
						(mat[0x5a] >> 1) & 1,
						(mat[0x54] >> 3) & 1
					);
					mesh->vtbl->DrawSubset(mesh, i);
				}
			}
		}
	}
	d3_SceneCtxData.d3_RenderedVertexCount += *(int*) (o + 0x310);
	d3_ModelListTables.d3_RenderedFaceCount += *(int*) (o + 0x314);
	return 1;
}

D3_MIRROR_REFLECTION_STORAGE d3_mirror_reflection_Storage;
