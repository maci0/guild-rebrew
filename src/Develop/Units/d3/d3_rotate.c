/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include <math.h>
/* clang-format on */

#if defined(REBREW_GOLD)
/* Flag of an object whose points stay in world space. */
#define OBJECT_FLAGS_OFF 0x210
#define OBJECT_WORLD_SPACE_FLAG 0x80
#endif

#if !defined(REBREW_GOLD)
/* Flag of an object whose points stay in world space. */
#define OBJECT_FLAGS_OFF 0x214
#define OBJECT_WORLD_SPACE_FLAG 0x20
#endif

#if defined(REBREW_GOLD)
#define MORPH_SLOT ((MeshMorphSlot*) (mesh + 0x1c))
#endif

/* GOLD twin of GOLDTL d3_TransformDirection: the parent link sits at 0x1f8, not 0x1fc. */
/* The per-parent temporary is a 16-byte vector; with a 12-byte one or a float
 * array c2 keeps all three results on the x87 stack and drops the frame. */
typedef struct D3_XFORM_NODE {
	char pad0[0x18c];
	float m[3][4];
	char pad1bc[0x1f8 - 0x1bc];
	struct D3_XFORM_NODE* parent;
} D3_XFORM_NODE;

/* SIZE 0x1fc */
typedef struct D3_DIR_XFORM_NODE {
	char pad0[0x18c];
	float m[3][4];
	char pad1bc[0x1fc - 0x1bc];
	struct D3_DIR_XFORM_NODE* parent;
} D3_DIR_XFORM_NODE;

/* SIZE 0x200 */
typedef struct D3_XFORM_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_XFORM_VEC4;

/* GOLD twin of GOLDTL d3_TransformDirectionToRef: the flag byte is 0x210 and the bit is 0x80
 * (GOLDTL: 0x214, bit 0x20). */
/* SIZE 0xc */
typedef struct Vec3 {
	float x;
	float y;
	float z;
} Vec3;

typedef struct Node Node;

/* SIZE 0x200 */
struct Node {
	char p0[0x4c];
	float off[3];
	char p58[0x14];
	float pivot[3];
	float pos[3];
	char p84[0x108];
	float m[4][4];
	char p1cc[0x30];
	Node* parent;
};

struct Node;

#if defined(REBREW_GOLD)
/* SIZE 0x7c */
typedef struct MeshMorphSlot {
	int cur;  /* +0x00 */
	int next; /* +0x04 */
	char pad08[0x38];
	float amount; /* +0x40 */
	char pad44[0x24];
	char* anim; /* +0x68 */
	char pad6c[0x10];
} MeshMorphSlot;

/* SIZE 0x50 */
typedef struct D3_LIT_VERTEX {
	char pad00[0x20];
	float nx;
	float ny;
	float nz;
	char pad2c[0x24];
} D3_LIT_VERTEX;

#endif
typedef struct {
	float x, y, z;
} D3_BOUNDS_VEC3;

typedef struct {
	float x, y, z, w;
} D3_BOUNDS_VEC4;

typedef struct {
	D3_BOUNDS_VEC4 lo;
	D3_BOUNDS_VEC4 hi;
} D3_BOUNDS_BOX;

#if defined(REBREW_GOLD)
/* SIZE 0x50 */
typedef struct {
	float x, y, z;
	char pad_0c[0x3c];
	D3_BOUNDS_VEC3* point;
	char pad_4c[4];
} D3_BOUNDS_VERTEX;

#endif
/* SIZE 0xc0 */
typedef struct {
	char pad_00[0x3c];
	D3_BOUNDS_VEC3 lo;
	D3_BOUNDS_VEC3 hi;
	char pad_54[0x6c];
} D3_BOUNDS_FRAME;

typedef struct {
	char pad_00[0x15c];
	D3_BOUNDS_FRAME* frames;
} D3_BOUNDS_ANIM;

/* SIZE 0x7c */
typedef struct {
	int frame_a;
	int frame_b;
	char pad_08[0x60];
	D3_BOUNDS_ANIM* anim;
	char pad_6c[0x10];
} D3_BOUNDS_CHANNEL;

#if defined(REBREW_GOLD)
/* The eight bounds corners follow the vertex_count vertices. */
typedef struct {
	D3_BOUNDS_VERTEX* vertices;
	int pad_04;
	int vertex_count;
	char pad_0c[0x10];
	D3_BOUNDS_CHANNEL channels[3];
	int pad_190;
	char animated;
} D3_BOUNDS_MESH;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	float m[4][4];
} D3_MAT4X4;

typedef struct {
	float x, y, z;
	char pad_0c[0x44];
} D3_BOUNDS_VERTEX;

typedef struct {
	char pad_00[0x204];
	D3_BOUNDS_VEC3 corners[8];
} D3_BOUNDS_MESH;

typedef struct {
	D3_BOUNDS_VERTEX vertices[8];
	char pad_280[0x90];
	int has_mesh;
	int pad_314;
	D3_BOUNDS_MESH* mesh;
	char pad_31c[0xc];
	D3_BOUNDS_CHANNEL channels[3];
	int pad_49c;
	char animated;
} D3_BOUNDS_NODE;

#endif

#if !defined(REBREW_GOLD)
void d3_ComposeNodeMatrix(int, int, float*, float*);
#endif
float* __stdcall D3DXMatrixMultiply(float*, float*, float*);

#if !defined(REBREW_GOLD)
void d3_TransformDirection(D3_DIR_XFORM_NODE* node, float* in, float* out);
void d3_TransformPoint(char* object, float* in, float* out);
#endif

#if defined(REBREW_GOLD)
void d3_BuildViewMatrix(int source, char* view, int flags, float* out);
#endif

#if !defined(REBREW_GOLD)
void d3_BuildViewMatrix(D3_OBJECT_VIEW_TL* node, char flag, float* mat, float* out);
void d3_ComposeObserverMatrix(char* node, char* observer, int flag, D3_MAT4X4* out);
int d3_ComputeNodeBoundsBox(int unused, int node, float* matrix);
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00458800 */
/* ADDRESS: GOLDDE 0x00458810 */
void d3_TransformDirection(D3_XFORM_NODE* n, float* in, float* out)
{
	D3_XFORM_NODE* p;
	D3_XFORM_VEC4 t;

	p = n->parent;
	out[0] = n->m[1][0] * in[1] + n->m[0][0] * in[0] + n->m[2][0] * in[2];
	out[1] = n->m[1][1] * in[1] + n->m[0][1] * in[0] + n->m[2][1] * in[2];
	out[2] = n->m[1][2] * in[1] + n->m[0][2] * in[0] + n->m[2][2] * in[2];
	while (p != 0) {
		t.x = p->m[0][0] * out[0] + p->m[2][0] * out[2] + p->m[1][0] * out[1];
		t.y = p->m[0][1] * out[0] + p->m[2][1] * out[2] + p->m[1][1] * out[1];
		t.z = p->m[0][2] * out[0] + p->m[2][2] * out[2] + p->m[1][2] * out[1];
		out[0] = t.x;
		out[1] = t.y;
		out[2] = t.z;
		p = p->parent;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00455140 */
/* ADDRESS: GOLDDETL 0x0044a9f0 */
void d3_TransformDirection(D3_DIR_XFORM_NODE* node, float* in, float* out)
{
	D3_DIR_XFORM_NODE* p;
	D3_XFORM_VEC4 t;

	p = node->parent;
	out[0] = node->m[1][0] * in[1] + node->m[0][0] * in[0] + node->m[2][0] * in[2];
	out[1] = node->m[1][1] * in[1] + node->m[0][1] * in[0] + node->m[2][1] * in[2];
	out[2] = node->m[1][2] * in[1] + node->m[0][2] * in[0] + node->m[2][2] * in[2];
	while (p != 0) {
		t.x = p->m[0][0] * out[0] + p->m[2][0] * out[2] + p->m[1][0] * out[1];
		t.y = p->m[0][1] * out[0] + p->m[2][1] * out[2] + p->m[1][1] * out[1];
		t.z = p->m[0][2] * out[0] + p->m[2][2] * out[2] + p->m[1][2] * out[1];
		out[0] = t.x;
		out[1] = t.y;
		out[2] = t.z;
		p = p->parent;
	}
}

#endif

#if defined(REBREW_GOLD)
#define d3_BuildViewMatrix ((void (*)(void*, char*, int, void*)) d3_BuildViewMatrix)
#define d3_MatrixToEulerAngles ((void (*)(void*, int)) d3_MatrixToEulerAngles)
/* ADDRESS: GOLD 0x00458900 */
/* ADDRESS: GOLDDE 0x00458910 */
void d3_GetObjectEulerRotation(void* obj, int out_angles)
{
	char view_matrix[0x40];

	d3_BuildViewMatrix(obj, (*(unsigned char*) ((char*) obj + 0x210) & 0x80) ? 0 : d3_ActiveCamera, 1, view_matrix);
	d3_MatrixToEulerAngles(view_matrix, out_angles);
}
#undef d3_MatrixToEulerAngles
#undef d3_BuildViewMatrix

#endif

#if !defined(REBREW_GOLD)
#define d3_ComposeObserverMatrix ((void (*)(void*, char*, int, void*)) d3_ComposeObserverMatrix)
#define d3_MatrixToEulerAngles ((void (*)(void*, int)) d3_MatrixToEulerAngles)
/* ADDRESS: GOLDDETL 0x0044aaf0 */
void d3_GetObjectEulerRotation(void* obj, int out_angles)
{
	char view_matrix[0x40];

	d3_ComposeObserverMatrix(
		obj,
		(*(unsigned char*) ((char*) obj + 0x214) & 0x20) ? 0 : d3_ActiveCamera,
		1,
		view_matrix
	);
	d3_MatrixToEulerAngles(view_matrix, out_angles);
}
#undef d3_MatrixToEulerAngles
#undef d3_ComposeObserverMatrix

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00458950 */
void d3_TransformDirectionToView(char* o, char* ref, Vec3* v, Vec3* out)
{
	float t[4];

	if ((o[0x210] & 0x80) == 0 && ref != 0) {
		d3_TransformDirection(o, v, (Vec3*) t);
		out->x = t[0] * *(float*) (ref + 0x18c) + t[1] * *(float*) (ref + 0x19c) + t[2] * *(float*) (ref + 0x1ac);
		out->y = t[0] * *(float*) (ref + 0x190) + t[1] * *(float*) (ref + 0x1a0) + t[2] * *(float*) (ref + 0x1b0);
		out->z = t[0] * *(float*) (ref + 0x194) + t[1] * *(float*) (ref + 0x1a4) + t[2] * *(float*) (ref + 0x1b4);
	}
	else {
		d3_TransformDirection(o, v, out);
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0044ab30 */
void d3_TransformDirectionToRef(char* node, char* ref, Vec3* dir, Vec3* out)
{
	float t[4];

	if ((node[0x214] & 0x20) == 0 && ref != 0) {
		d3_TransformDirection(node, dir, (Vec3*) t);
		out->x = t[0] * *(float*) (ref + 0x18c) + t[1] * *(float*) (ref + 0x19c) + t[2] * *(float*) (ref + 0x1ac);
		out->y = t[0] * *(float*) (ref + 0x190) + t[1] * *(float*) (ref + 0x1a0) + t[2] * *(float*) (ref + 0x1b0);
		out->z = t[0] * *(float*) (ref + 0x194) + t[1] * *(float*) (ref + 0x1a4) + t[2] * *(float*) (ref + 0x1b4);
	}
	else {
		d3_TransformDirection(node, dir, out);
	}
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00458a10 */
/* ADDRESS: GOLDDE 0x00458a20 */
void d3_TransformPoint(D3_OBJECT_VIEW_GOLD* obj, const float* in, float* out)
{
	float x;
	float y;
	float z;

	out[0] = obj->positionOffsetX.f32 + in[0];
	out[1] = obj->positionOffsetY.f32 + in[1];
	out[2] = obj->positionOffsetZ.f32 + in[2];
	obj = (D3_OBJECT_VIEW_GOLD*) obj->parent.p;
	while (obj != 0) {
		x = obj->transformOffsetX.f32 + out[0];
		y = obj->transformOffsetY.f32 + out[1];
		z = obj->transformOffsetZ.f32 + out[2];
		out[0] = z * obj->transformZX + y * obj->transformYX + x * obj->transformXX;
		out[1] = z * obj->transformZY + y * obj->transformYY + x * obj->transformXY;
		out[2] = z * obj->transformZZ + y * obj->transformYZ + x * obj->transformXZ;
		out[0] -= obj->transformOffsetX.f32;
		out[1] -= obj->transformOffsetY.f32;
		out[2] -= obj->transformOffsetZ.f32;
		out[0] += obj->positionX.f32;
		out[1] += obj->positionY.f32;
		out[2] += obj->positionZ.f32;
		out[0] += obj->positionOffsetX.f32;
		out[1] += obj->positionOffsetY.f32;
		out[2] += obj->positionOffsetZ.f32;
		obj = (D3_OBJECT_VIEW_GOLD*) obj->parent.p;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00455350 */
/* ADDRESS: GOLDDETL 0x0044ac00 */
void d3_TransformPoint(char* object, float* in, float* out)
{
	Node* n;
	float x;
	float y;
	float z;

	n = (Node*) object;
	out[0] = n->pos[0] + in[0];
	out[1] = n->pos[1] + in[1];
	out[2] = n->pos[2] + in[2];
	n = n->parent;
	while (n != 0) {
		x = n->pivot[0] + out[0];
		y = n->pivot[1] + out[1];
		z = n->pivot[2] + out[2];
		out[0] = z * n->m[2][0] + y * n->m[1][0] + x * n->m[0][0];
		out[1] = z * n->m[2][1] + y * n->m[1][1] + x * n->m[0][1];
		out[2] = z * n->m[2][2] + y * n->m[1][2] + x * n->m[0][2];
		out[0] -= n->pivot[0];
		out[1] -= n->pivot[1];
		out[2] -= n->pivot[2];
		out[0] += n->off[0];
		out[1] += n->off[1];
		out[2] += n->off[2];
		out[0] += n->pos[0];
		out[1] += n->pos[1];
		out[2] += n->pos[2];
		n = n->parent;
	}
}

#endif
/* ADDRESS: GOLD 0x00458b10 */
/* ADDRESS: GOLDDETL 0x0044ad00 */
/* ADDRESS: GOLDDE 0x00458b20 */
void d3_TransformPointToRef(char* node, char* ref, Vec3* point, Vec3* out)
{
	float t[4];

	if ((node[OBJECT_FLAGS_OFF] & OBJECT_WORLD_SPACE_FLAG) == 0 && ref != 0) {
		d3_TransformPoint(node, point, (Vec3*) t);
		t[0] -= *(float*) (ref + 0x4c);
		t[1] -= *(float*) (ref + 0x50);
		t[2] -= *(float*) (ref + 0x54);
		t[0] -= *(float*) (ref + 0x78);
		t[1] -= *(float*) (ref + 0x7c);
		t[2] -= *(float*) (ref + 0x80);
		out->x = t[0] * *(float*) (ref + 0x18c) + t[1] * *(float*) (ref + 0x19c) + t[2] * *(float*) (ref + 0x1ac);
		out->y = t[0] * *(float*) (ref + 0x190) + t[1] * *(float*) (ref + 0x1a0) + t[2] * *(float*) (ref + 0x1b0);
		out->z = t[0] * *(float*) (ref + 0x194) + t[1] * *(float*) (ref + 0x1a4) + t[2] * *(float*) (ref + 0x1b4);
	}
	else {
		d3_TransformPoint(node, point, out);
	}
}

/* ADDRESS: GOLDDETL 0x0044adf0 */
/* ADDRESS: GOLDDE 0x00458c10 */
void d3_TransformToObjectSpace(char* o, float* v, float* out)
{
	float t[4];
	float a;
	float b;
	float c;

	a = v[0] + *(float*) (o + 0x6c);
	b = v[1] + *(float*) (o + 0x70);
	c = v[2] + *(float*) (o + 0x74);
	t[0] = a * *(float*) (o + 0x18c) + b * *(float*) (o + 0x19c) + c * *(float*) (o + 0x1ac);
	t[1] = a * *(float*) (o + 0x190) + b * *(float*) (o + 0x1a0) + c * *(float*) (o + 0x1b0);
	t[2] = a * *(float*) (o + 0x194) + b * *(float*) (o + 0x1a4) + c * *(float*) (o + 0x1b4);
	t[0] -= *(float*) (o + 0x6c);
	t[1] -= *(float*) (o + 0x70);
	t[2] -= *(float*) (o + 0x74);
	t[0] += *(float*) (o + 0x4c);
	t[1] += *(float*) (o + 0x50);
	t[2] += *(float*) (o + 0x54);
	d3_TransformPoint((struct Node*) o, t, out);
}

#if defined(REBREW_GOLD)
/* Composes the object's matrix (+0x18c) with m and recurses up the parent
 * chain (+0x1f8). Unless flags is set, the +0x6c offset is added to the
 * translation of m and the pivot (+0x1bc) is position - offset + base. */
/* ADDRESS: GOLD 0x00458cd0 */
/* ADDRESS: GOLDDE 0x00458ce0 */
void d3_ComposeNodeMatrix(D3_OBJECT_VIEW_GOLD* o, int flags, float* m, float* out)
{
	float t[16];
	char* parent;

	parent = o->parent.p;
	if ((char) flags) {
		o->matrixTranslationX.s32 = 0;
		o->matrixTranslationY.s32 = 0;
		o->matrixTranslationZ.s32 = 0;
	}
	else {
		m[12] += o->transformOffsetX.f32;
		m[13] += o->transformOffsetY.f32;
		m[14] += o->transformOffsetZ.f32;
		o->matrixTranslationX.f32 = o->positionX.f32 - o->transformOffsetX.f32 + o->positionOffsetX.f32;
		o->matrixTranslationY.f32 = o->positionY.f32 - o->transformOffsetY.f32 + o->positionOffsetY.f32;
		o->matrixTranslationZ.f32 = o->positionZ.f32 - o->transformOffsetZ.f32 + o->positionOffsetZ.f32;
	}
	if (parent != 0) {
		d3_MultiplyAffineMatrices(m, (float*) (((char*) o) + 0x18c), t);
		d3_ComposeNodeMatrix(parent, flags, t, out);
	}
	else {
		d3_MultiplyAffineMatrices(m, (float*) (((char*) o) + 0x18c), out);
	}
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_TransformWorldPointToRef(char* node, D3_OBJECT_VIEW_TL* ref, float* point, float* out)
{
	float t[4];

	if ((node[0x214] & 0x20) == 0 && ref != 0) {
		d3_TransformToObjectSpace(node, point, t);
		t[0] -= ref->positionX.f32;
		t[1] -= ref->positionY.f32;
		t[2] -= ref->positionZ.f32;
		t[0] -= ref->positionOffsetX.f32;
		t[1] -= ref->positionOffsetY.f32;
		t[2] -= ref->positionOffsetZ.f32;
		out[0] = t[0] * ref->transformXX + t[1] * ref->transformYX + t[2] * ref->transformZX;
		out[1] = t[0] * ref->transformXY + t[1] * ref->transformYY + t[2] * ref->transformZY;
		out[2] = t[0] * ref->transformXZ + t[1] * ref->transformYZ + t[2] * ref->transformZZ;
	}
	else {
		d3_TransformToObjectSpace(node, point, out);
	}
}

#endif

#if defined(REBREW_GOLD)
#define d3_ComposeNodeMatrix ((void (*)(int, int, float*, float*)) d3_ComposeNodeMatrix)
/* ADDRESS: GOLD 0x00458d90 */
/* ADDRESS: GOLDDE 0x00458da0 */
void d3_BuildViewMatrix(int source, char* view, int flags, float* out)
{
	float identity[16];
	float transform[16];

	d3_SetIdentityMatrix4x4(identity);
	if (view != 0) {
		d3_ComposeNodeMatrix(source, flags, identity, transform);
		transform[12] -= *(float*) (view + 0x4c);
		transform[13] -= *(float*) (view + 0x50);
		transform[14] -= *(float*) (view + 0x54);
		transform[12] -= *(float*) (view + 0x78);
		transform[13] -= *(float*) (view + 0x7c);
		transform[14] -= *(float*) (view + 0x80);
		d3_MultiplyAffineMatrices(transform, (float*) (view + 0x18c), out);
	}
	else {
		d3_ComposeNodeMatrix(source, flags, identity, out);
	}
}
#undef d3_ComposeNodeMatrix

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00455700 */
/* ADDRESS: GOLDDETL 0x0044aec0 */
void d3_BuildViewMatrix(D3_OBJECT_VIEW_TL* node, char flag, float* mat, float* out)
{
	float tmp[16];
	char* parent;

	parent = node->eltern.p;
	if (flag != 0) {
		node->matrixTranslationX = 0.0f;
		node->matrixTranslationY = 0.0f;
		node->matrixTranslationZ = 0.0f;
	}
	else {
		mat[12] += node->transformOffsetX.f32;
		mat[13] += node->transformOffsetY.f32;
		mat[14] += node->transformOffsetZ.f32;
		node->matrixTranslationX = node->positionX.f32 - node->transformOffsetX.f32 + node->positionOffsetX.f32;
		node->matrixTranslationY = node->positionY.f32 - node->transformOffsetY.f32 + node->positionOffsetY.f32;
		node->matrixTranslationZ = node->positionZ.f32 - node->transformOffsetZ.f32 + node->positionOffsetZ.f32;
	}
	if (parent != 0) {
		D3DXMatrixMultiply(tmp, mat, (float*) (((char*) node) + 0x18c));
		d3_BuildViewMatrix(parent, flag, tmp, out);
	}
	else {
		D3DXMatrixMultiply(out, mat, (float*) (((char*) node) + 0x18c));
	}
}

#endif

#if defined(REBREW_GOLD)
/* Inferred name: environment UVs from static or active morph normals. */
/* ADDRESS: GOLD 0x00458e60 */
/* ADDRESS: GOLDDE 0x00458e70 */
void d3_GenerateEnvironmentTexCoords(char* object, char* mesh)
{
	float matrix[16];
	float viewNormal[4];
	char* frame;
	float factor;
	char* model;
	char* slot;
	float reflected[4];
	char* vertex;
	float* normal;
	char* texture;
	register int count;
	int i;

	if (object == 0 || mesh == 0 || (model = *(char**) (mesh + 0x10)) == 0) {
		return;
	}
	count = *(int*) (model + 0x1e0);
	if (count <= 0) {
		return;
	}
	for (i = 0; !(i >= count); i++) {
		texture = (*(char***) (mesh + 0x14))[i];
		if (texture != 0 && (texture[0x68] & 1)) {
			break;
		}
	}
	if (i >= count) {
		return;
	}
	d3_BuildViewMatrix(object, (char*) (object[0x210] & 0x80 ? 0 : d3_ActiveCamera), 1, matrix);
	slot = d3_SelectBaseMorphSlot(mesh);
	if (slot != 0) {
		frame = *(char**) (*(char**) (slot + 0x68) + 0x15c) + *(int*) slot * 0xc0;
		if (frame != 0) {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				if (vertex[0x4d] != 0) {
					reflected[0] = ((float) (*(unsigned char**) (frame + 0xb8))[i * 3] - 128.0f) * 0.007843138f;
					reflected[1] = ((float) (*(unsigned char**) (frame + 0xb8))[i * 3 + 1] - 128.0f) * 0.007843138f;
					reflected[2] = ((float) (*(unsigned char**) (frame + 0xb8))[i * 3 + 2] - 128.0f) * 0.007843138f;
					viewNormal[0] = (matrix[8] * reflected[2] + matrix[4] * reflected[1]) + matrix[0] * reflected[0];
					viewNormal[1] = matrix[9] * reflected[2] + matrix[5] * reflected[1] + matrix[1] * reflected[0];
					viewNormal[2] = matrix[10] * reflected[2] + matrix[6] * reflected[1] + matrix[2] * reflected[0];
					factor = ((viewNormal[1] * *(float*) (vertex + 4) + viewNormal[2] * *(float*) (8 + vertex)) +
							  (viewNormal[0] * *(float*) vertex)) *
							 -2.0f;
					reflected[0] = factor * viewNormal[0] + *(float*) vertex;
					reflected[1] = factor * viewNormal[1] + *(float*) (vertex + 4);
					reflected[2] = factor * viewNormal[2] + *(float*) (vertex + 8);
					d3_NormalizeVector(reflected);
					*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
					*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
				}
			}
			return;
		}
	}
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
		if (vertex[0x4d] != 0) {
			normal = *(float**) (vertex + 0x48);
			viewNormal[0] = (matrix[0] * normal[3] + matrix[8] * normal[5]) + matrix[4] * normal[4];
			viewNormal[1] = (matrix[1] * normal[3] + matrix[9] * normal[5]) + matrix[5] * normal[4];
			viewNormal[2] = matrix[2] * normal[3] + matrix[10] * normal[5] + matrix[6] * normal[4];
			factor = (viewNormal[0] * *(float*) vertex + viewNormal[1] * *(float*) (vertex + 4) +
					  viewNormal[2] * *(float*) (vertex + 8)) *
					 -2.0f;
			reflected[0] = factor * viewNormal[0] + *(float*) vertex;
			reflected[1] = factor * viewNormal[1] + *(float*) (vertex + 4);
			reflected[2] = factor * viewNormal[2] + *(float*) (vertex + 8);
			d3_NormalizeVector(reflected);
			*(float*) (vertex + 0x20) = (reflected[0] + 1.0f) * 0.5f;
			*(float*) (vertex + 0x24) = (reflected[1] + 1.0f) * 0.5f;
		}
	}
}

#if defined(REBREW_GOLD)
/* SIZE 0xc0 */
typedef struct MORPH_FRAME {
	char unbekannt_00[4];
	int length;      /* 0x04 */
	float offset[3]; /* 0x08 */
	float scale[3];  /* 0x14 */
	char unbekannt_20[0x18];
	float radius; /* 0x38 */
	char unbekannt_3c[0x78];
	unsigned char* positions; /* 0xb4 */
	unsigned char* normals;   /* 0xb8 */
	char unbekannt_bc[4];
} MORPH_FRAME;

typedef struct MORPH_ANIM {
	char unbekannt_000[0x148];
	int count; /* 0x148 */
	char unbekannt_14c[0x10];
	MORPH_FRAME* frames; /* 0x15c */
} MORPH_ANIM;

/* SIZE 0x7c */
typedef struct MORPH_LAYER {
	int frame;      /* 0x00 */
	int next_frame; /* 0x04 */
	int time;       /* 0x08 */
	char unbekannt_0c[0x34];
	float weight; /* 0x40 */
	char unbekannt_44[0x20];
	float time_rest;  /* 0x64 */
	MORPH_ANIM* anim; /* 0x68 */
	char unbekannt_6c;
	unsigned char flags; /* 0x6d */
	char unbekannt_6e[0xe];
} MORPH_LAYER;

/* ADDRESS: GOLD 0x00459190 */
/* ADDRESS: GOLDDE 0x004591a0 */
void d3_CalcMorphFrameWeights(MORPH_LAYER* layer, float* next_weight, float* weight)
{
	MORPH_ANIM* an;
	float step;
	float f;
	float a;
	float c;

	an = layer->anim;
	if (layer->flags & 2) {
		step = 1.0f / an->frames[layer->next_frame].length;
		f = layer->time * step;
		if (layer->flags & 4) {
			if (an->count <= 2) {
				if (layer->next_frame <= 0) {
					f = 1.0f - ((float) cos(f * 3.1415927f) + 1.0f) * 0.5f;
				}
				else if (layer->frame >= an->count - 1) {
					f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
				}
			}
			else {
				if (layer->next_frame <= 0) {
					f = 1.0f - (float) cos(f * 1.5707964f);
				}
				else if (layer->frame >= an->count - 1) {
					f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
				}
			}
		}
		c = f - step * layer->time_rest;
		a = 1.0f - c;
	}
	else {
		step = 1.0f / an->frames[layer->frame].length;
		f = layer->time * step;
		if (layer->flags & 4) {
			if (an->count <= 2 && layer->frame + 1 >= an->count - 1) {
				f = 1.0f - ((float) cos(f * 3.1415927f) + 1.0f) * 0.5f;
			}
			else if (layer->next_frame >= an->count - 1) {
				f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
			}
			else if (layer->frame <= 0) {
				f = 1.0f - (float) cos(f * 1.5707964f);
			}
		}
		a = f + step * layer->time_rest;
		c = 1.0f - a;
	}
	*next_weight = a;
	*weight = c;
}
#endif

/* Inferred name: blend position deltas, transform, then generate environment UVs. */
/* ADDRESS: GOLD 0x004592f0 */
/* ADDRESS: GOLDDE 0x00459300 */
void d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix)
{
	char* current;
	char* next;
	unsigned char* currentBytes;
	unsigned char* nextBytes;
	char* vertex;
	float* base;
	float scale0[4];
	float bias0[4];
	float scale1[4];
	float bias1[4];
	float currentWeight;
	float nextWeight;
	float nxt[4];
	float cur[4];
	float x;
	float y;
	float depth;
	float tx;
	float ty;
	float tz;
	float tdepth;
	float depthCopy;
	float f;
	unsigned char first;
	int layer;
	int i;

	if (mesh[0x194] != 0) {
		first = 1;
		for (layer = 0; layer < 3; layer++) {
			if (MORPH_SLOT[layer].anim != 0 && MORPH_SLOT[layer].amount != 0.0f) {
				next = *(char**) (MORPH_SLOT[layer].anim + 0x15c);
				current = next + MORPH_SLOT[layer].cur * 0xc0;
				next += MORPH_SLOT[layer].next * 0xc0;
				currentBytes = *(unsigned char**) (current + 0xb4);
				nextBytes = *(unsigned char**) (next + 0xb4);
				scale0[0] = *(float*) (current + 0x14);
				scale0[1] = *(float*) (current + 0x18);
				scale0[2] = *(float*) (current + 0x1c);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					scale0[0] = f * scale0[0];
					f = MORPH_SLOT[layer].amount;
					scale0[1] = f * scale0[1];
					f = MORPH_SLOT[layer].amount;
					scale0[2] = f * scale0[2];
				}
				bias0[0] = *(float*) (current + 8);
				bias0[1] = *(float*) (current + 0xc);
				bias0[2] = *(float*) (current + 0x10);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					bias0[0] = f * bias0[0];
					f = MORPH_SLOT[layer].amount;
					bias0[1] = f * bias0[1];
					f = MORPH_SLOT[layer].amount;
					bias0[2] = f * bias0[2];
				}
				scale1[0] = *(float*) (next + 0x14);
				scale1[1] = *(float*) (next + 0x18);
				scale1[2] = *(float*) (next + 0x1c);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					scale1[0] = f * scale1[0];
					f = MORPH_SLOT[layer].amount;
					scale1[1] = f * scale1[1];
					f = MORPH_SLOT[layer].amount;
					scale1[2] = f * scale1[2];
				}
				bias1[0] = *(float*) (next + 8);
				bias1[1] = *(float*) (next + 0xc);
				bias1[2] = *(float*) (next + 0x10);
				{
					float f;

					f = MORPH_SLOT[layer].amount;
					bias1[0] = f * bias1[0];
					f = MORPH_SLOT[layer].amount;
					bias1[1] = f * bias1[1];
					f = MORPH_SLOT[layer].amount;
					bias1[2] = f * bias1[2];
				}
				d3_CalcMorphFrameWeights((MORPH_LAYER*) &MORPH_SLOT[layer], &nextWeight, &currentWeight);
				if (first) {
					vertex = *(char**) mesh;
					for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						cur[0] = (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
						cur[1] = (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
						cur[2] = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
						nxt[0] = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight;
						nxt[1] = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
						nxt[2] = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						*(float*) vertex = nxt[0] + cur[0];
						*(float*) (vertex + 4) = nxt[1] + cur[1];
						*(float*) (vertex + 8) = nxt[2] + cur[2];
					}
					first = 0;
				}
				else {
					vertex = *(char**) mesh;
					for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
						cur[0] = (currentBytes[0] * scale0[0] + bias0[0]) * currentWeight;
						cur[1] = (currentBytes[1] * scale0[1] + bias0[1]) * currentWeight;
						cur[2] = (currentBytes[2] * scale0[2] + bias0[2]) * currentWeight;
						nxt[0] = (nextBytes[0] * scale1[0] + bias1[0]) * nextWeight;
						nxt[1] = (nextBytes[1] * scale1[1] + bias1[1]) * nextWeight;
						nxt[2] = (nextBytes[2] * scale1[2] + bias1[2]) * nextWeight;
						currentBytes += 3;
						nextBytes += 3;
						cur[0] = nxt[0] + cur[0];
						cur[1] = nxt[1] + cur[1];
						cur[2] = nxt[2] + cur[2];
						*(float*) vertex = cur[0] + *(float*) vertex;
						*(float*) (vertex + 4) = cur[1] + *(float*) (vertex + 4);
						*(float*) (vertex + 8) = cur[2] + *(float*) (vertex + 8);
					}
				}
			}
		}
		if (object[0x211] & 0x20) {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				f = (*(float**) (vertex + 0x48))[0];
				tx = f + *(float*) vertex;
				ty = (*(float**) (vertex + 0x48))[1] + *(float*) (vertex + 4);
				tz = (*(float**) (vertex + 0x48))[2] + *(float*) (vertex + 8);
				x = tx * matrix[0];
				x += tz * matrix[8];
				x += ty * matrix[4];
				x += matrix[12];
				*(float*) vertex = x;
				y = tz * matrix[9];
				y += ty * matrix[5];
				y += tx * matrix[1];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				tdepth = tz * matrix[10];
				tdepth += ty * matrix[6];
				tdepth += tx * matrix[2];
				tdepth += matrix[14];
				*(float*) (vertex + 8) = tdepth;
				if (!(d3_FrameMinDepth < tdepth)) {
					d3_FrameMinDepth = tdepth;
				}
				if (!(*(float*) (vertex + 8) < d3_FrameMaxDepth)) {
					depthCopy = *(float*) (vertex + 8);
					d3_FrameMaxDepth = depthCopy;
				}
			}
		}
		else {
			vertex = *(char**) mesh;
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				f = (*(float**) (vertex + 0x48))[0];
				tx = f + *(float*) vertex;
				ty = (*(float**) (vertex + 0x48))[1] + *(float*) (vertex + 4);
				tz = (*(float**) (vertex + 0x48))[2] + *(float*) (vertex + 8);
				x = tx * matrix[0];
				x += tz * matrix[8];
				x += ty * matrix[4];
				x += matrix[12];
				*(float*) vertex = x;
				y = tz * matrix[9];
				y += ty * matrix[5];
				y += tx * matrix[1];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				tdepth = tz * matrix[10];
				tdepth += ty * matrix[6];
				tdepth += tx * matrix[2];
				tdepth += matrix[14];
				*(float*) (vertex + 8) = tdepth;
			}
		}
	}
	else {
		vertex = *(char**) mesh;
		if (object[0x211] & 0x20) {
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				f = base[2];
				x = f * matrix[8];
				f = base[1];
				x += f * matrix[4];
				f = base[0];
				x += f * matrix[0];
				x += matrix[12];
				*(float*) vertex = x;
				f = base[0];
				y = f * matrix[1];
				f = matrix[5];
				y += f * base[1];
				f = base[2];
				y += f * matrix[9];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				f = matrix[10];
				depth = f * base[2];
				f = matrix[6];
				depth += f * base[1];
				f = base[0];
				depth += f * matrix[2];
				depth += matrix[14];
				*(float*) (vertex + 8) = depth;
				if (!(d3_FrameMinDepth < depth)) {
					d3_FrameMinDepth = depth;
				}
				if (!(*(float*) (vertex + 8) < d3_FrameMaxDepth)) {
					depthCopy = *(float*) (vertex + 8);
					d3_FrameMaxDepth = depthCopy;
				}
			}
		}
		else {
			for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
				base = *(float**) (vertex + 0x48);
				f = base[2];
				x = f * matrix[8];
				f = base[1];
				x += f * matrix[4];
				f = base[0];
				x += f * matrix[0];
				x += matrix[12];
				*(float*) vertex = x;
				f = base[0];
				y = f * matrix[1];
				f = matrix[5];
				y += f * base[1];
				f = base[2];
				y += f * matrix[9];
				y += matrix[13];
				*(float*) (vertex + 4) = y;
				f = matrix[10];
				depth = f * base[2];
				f = matrix[6];
				depth += f * base[1];
				f = base[0];
				depth += f * matrix[2];
				depth += matrix[14];
				*(float*) (vertex + 8) = depth;
			}
		}
	}
	d3_GenerateEnvironmentTexCoords(object, mesh);
}

/* Inferred name: view-space normals in native 0x50-byte vertex records. */
/* ADDRESS: GOLD 0x004598c0 */
/* ADDRESS: GOLDDE 0x004598d0 */
void d3_TransformMeshNormalsToView(char* object, char* mesh)
{
	float matrix[16];
	char* vertex;
	float* source;
	int i;

	d3_BuildViewMatrix(object, (*(unsigned char*) (object + 0x210) & 0x80) ? 0 : d3_ActiveCamera, 0, matrix);
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++, vertex += 0x50) {
		source = *(float**) (vertex + 0x48);
		*(float*) (vertex + 0x20) = matrix[0] * source[3] + matrix[4] * source[4] + matrix[8] * source[5];
		*(float*) (vertex + 0x24) = matrix[1] * source[3] + matrix[5] * source[4] + matrix[9] * source[5];
		*(float*) (vertex + 0x28) = matrix[2] * source[3] + matrix[6] * source[4] + matrix[10] * source[5];
	}
}

/* Writes the view-space vertex normals of mesh from the packed normals of morph_frame,
 * or through the model's own routine when there is no morph frame. */
/* ADDRESS: GOLD 0x00459970 */
/* ADDRESS: GOLDDE 0x00459980 */
void d3_TransformMorphNormalsToView(char* object, char* mesh, char* morph_frame)
{
	D3_LIT_VERTEX* vertex;
	float x;
	float y;
	float z;
	int i;
	float m[16];

	if (morph_frame == 0) {
		(*(void (**)(char*, char*))(*(char**) (mesh + 0x10) + 0x1ec))(object, mesh);
		return;
	}
	d3_BuildViewMatrix(object, (object[0x210] & 0x80) ? 0 : d3_ActiveCamera, 1, m);
	vertex = *(D3_LIT_VERTEX**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); i++) {
		x = ((*(unsigned char**) (morph_frame + 0xb8))[3 * i] - 128.0f) * (1.0f / 127.5f);
		y = ((*(unsigned char**) (morph_frame + 0xb8))[3 * i + 1] - 128.0f) * (1.0f / 127.5f);
		z = ((*(unsigned char**) (morph_frame + 0xb8))[3 * i + 2] - 128.0f) * (1.0f / 127.5f);
		vertex->nx = x * m[0] + y * m[4] + z * m[8];
		vertex->ny = x * m[1] + y * m[5] + z * m[9];
		vertex->nz = x * m[2] + y * m[6] + z * m[10];
		vertex++;
	}
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* Transforms the eight bounds corners of the mesh and returns the first. */
/* ADDRESS: GOLD 0x00459aa0 */
/* ADDRESS: GOLDDE 0x00459ab0 */
D3_BOUNDS_VERTEX* d3_ComputeNodeBoundsBox(char* object, D3_BOUNDS_MESH* n, float* matrix)
{
	float corners[8][4];
	D3_BOUNDS_BOX box;
	D3_BOUNDS_FRAME* frame;
	D3_BOUNDS_VERTEX* vertex;
	int i;

	if (n->vertex_count == 0) {
		return 0;
	}
	if (n->animated) {
		box.lo.x = 1e10f;
		box.lo.y = 1e10f;
		box.lo.z = 1e10f;
		box.hi.x = -1e10f;
		box.hi.y = -1e10f;
		box.hi.z = -1e10f;
		for (i = 0; i < 3; i++) {
			if (n->channels[i].anim != 0) {
				frame = &n->channels[i].anim->frames[n->channels[i].frame_a];
				box.lo.x = MIN(box.lo.x, frame->lo.x);
				box.lo.y = MIN(box.lo.y, frame->lo.y);
				box.lo.z = MIN(box.lo.z, frame->lo.z);
				box.hi.x = MAX(box.hi.x, frame->hi.x);
				box.hi.y = MAX(box.hi.y, frame->hi.y);
				box.hi.z = MAX(box.hi.z, frame->hi.z);
			}
		}
		corners[0][0] = box.lo.x;
		corners[0][1] = box.lo.y;
		corners[0][2] = box.lo.z;
		corners[1][0] = box.hi.x;
		corners[1][1] = box.lo.y;
		corners[1][2] = box.lo.z;
		corners[2][0] = box.lo.x;
		corners[2][1] = box.hi.y;
		corners[2][2] = box.lo.z;
		corners[3][0] = box.hi.x;
		corners[3][1] = box.hi.y;
		corners[3][2] = box.lo.z;
		corners[4][0] = box.lo.x;
		corners[4][1] = box.lo.y;
		corners[4][2] = box.hi.z;
		corners[5][0] = box.hi.x;
		corners[5][1] = box.lo.y;
		corners[5][2] = box.hi.z;
		corners[6][0] = box.lo.x;
		corners[6][1] = box.hi.y;
		corners[6][2] = box.hi.z;
		corners[7][0] = box.hi.x;
		corners[7][1] = box.hi.y;
		corners[7][2] = box.hi.z;
		vertex = n->vertices + n->vertex_count;
		for (i = 0; i < 8; i++, vertex++) {
			vertex->x = corners[i][0] * matrix[0] + corners[i][1] * matrix[4] + corners[i][2] * matrix[8] + matrix[12];
			vertex->y = corners[i][0] * matrix[1] + corners[i][1] * matrix[5] + corners[i][2] * matrix[9] + matrix[13];
			vertex->z =
				corners[i][0] * matrix[2] + (corners[i][1] * matrix[6] + corners[i][2] * matrix[10]) + matrix[14];
		}
	}
	else {
		vertex = n->vertices + n->vertex_count;
		for (i = 0; i < 8; i++, vertex++) {
			float sum;
			float factor;

			factor = vertex->point->y;
			sum = factor * matrix[4];
			factor = matrix[0];
			sum += factor * vertex->point->x;
			factor = matrix[8];
			sum += factor * vertex->point->z;
			sum += matrix[12];
			vertex->x = sum;
			factor = vertex->point->z;
			sum = factor * matrix[9];
			factor = vertex->point->y;
			sum += factor * matrix[5];
			factor = matrix[1];
			sum += factor * vertex->point->x;
			sum += matrix[13];
			vertex->y = sum;
			sum = vertex->point->z * matrix[10];
			sum += vertex->point->y * matrix[6];
			sum += vertex->point->x * matrix[2];
			sum += matrix[14];
			vertex->z = sum;
		}
	}
	return n->vertices + n->vertex_count;
}
#undef MAX
#undef MIN

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004557c0 */
/* ADDRESS: GOLDDETL 0x0044af80 */
void d3_ComposeObserverMatrix(char* node, char* observer, int flag, D3_MAT4X4* out)
{
	D3_MAT4X4 id;
	D3_MAT4X4 tmp;

	id.m[0][1] = id.m[0][2] = id.m[0][3] = id.m[1][0] = id.m[1][2] = id.m[1][3] = id.m[2][0] = id.m[2][1] = id.m[2][3] =
		id.m[3][0] = id.m[3][1] = id.m[3][2] = 0.0f;
	id.m[0][0] = id.m[1][1] = id.m[2][2] = id.m[3][3] = 1.0f;
	if (observer != 0) {
		((void (*)(char*, int, D3_MAT4X4*, D3_MAT4X4*)) d3_BuildViewMatrix)(node, flag, &id, &tmp);
		tmp.m[3][0] -= *(float*) (observer + 0x4c);
		tmp.m[3][1] -= *(float*) (observer + 0x50);
		tmp.m[3][2] -= *(float*) (observer + 0x54);
		tmp.m[3][0] -= *(float*) (observer + 0x78);
		tmp.m[3][1] -= *(float*) (observer + 0x7c);
		tmp.m[3][2] -= *(float*) (observer + 0x80);
		D3DXMatrixMultiply(out, &tmp, (D3_MAT4X4*) (observer + 0x18c));
	}
	else {
		((void (*)(char*, int, D3_MAT4X4*, D3_MAT4X4*)) d3_BuildViewMatrix)(node, flag, &id, out);
	}
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* ADDRESS: GOLDTL 0x00455910 */
/* ADDRESS: GOLDDETL 0x0044b0d0 */
int d3_ComputeNodeBoundsBox(int unused, int node, float* matrix)
{
	D3_BOUNDS_VEC4 corners[8];
	D3_BOUNDS_BOX box;
	D3_BOUNDS_FRAME* frame;
	D3_BOUNDS_NODE* n;
	D3_BOUNDS_VERTEX* vertex;
	int i;

	n = (D3_BOUNDS_NODE*) node;
	if (n->has_mesh == 0) {
		return 0;
	}
	if (n->animated) {
		box.lo.x = 1e10f;
		box.lo.y = 1e10f;
		box.lo.z = 1e10f;
		box.hi.x = -1e10f;
		box.hi.y = -1e10f;
		box.hi.z = -1e10f;
		for (i = 0; i < 3; i++) {
			if (n->channels[i].anim != 0) {
				frame = &n->channels[i].anim->frames[n->channels[i].frame_a];
				box.lo.x = MIN(box.lo.x, frame->lo.x);
				box.lo.y = MIN(box.lo.y, frame->lo.y);
				box.lo.z = MIN(box.lo.z, frame->lo.z);
				box.hi.x = MAX(box.hi.x, frame->hi.x);
				box.hi.y = MAX(box.hi.y, frame->hi.y);
				box.hi.z = MAX(box.hi.z, frame->hi.z);
				frame = &n->channels[i].anim->frames[n->channels[i].frame_b];
				box.lo.x = MIN(box.lo.x, frame->lo.x);
				box.lo.y = MIN(box.lo.y, frame->lo.y);
				box.lo.z = MIN(box.lo.z, frame->lo.z);
				box.hi.x = MAX(box.hi.x, frame->hi.x);
				box.hi.y = MAX(box.hi.y, frame->hi.y);
				box.hi.z = MAX(box.hi.z, frame->hi.z);
			}
		}
		corners[0].x = box.lo.x;
		corners[0].y = box.lo.y;
		corners[0].z = box.lo.z;
		corners[1].x = box.hi.x;
		corners[1].y = box.lo.y;
		corners[1].z = box.lo.z;
		corners[2].x = box.lo.x;
		corners[2].y = box.hi.y;
		corners[2].z = box.lo.z;
		corners[3].x = box.hi.x;
		corners[3].y = box.hi.y;
		corners[3].z = box.lo.z;
		corners[4].x = box.lo.x;
		corners[4].y = box.lo.y;
		corners[4].z = box.hi.z;
		corners[5].x = box.hi.x;
		corners[5].y = box.lo.y;
		corners[5].z = box.hi.z;
		corners[6].x = box.lo.x;
		corners[6].y = box.hi.y;
		corners[6].z = box.hi.z;
		corners[7].x = box.hi.x;
		corners[7].y = box.hi.y;
		corners[7].z = box.hi.z;
		vertex = n->vertices;
		for (i = 0; i < 8; i++, vertex++) {
			vertex->x = corners[i].x * matrix[0] + corners[i].y * matrix[4] + corners[i].z * matrix[8] + matrix[12];
			vertex->y = corners[i].x * matrix[1] + corners[i].y * matrix[5] + corners[i].z * matrix[9] + matrix[13];
			vertex->z = corners[i].x * matrix[2] + corners[i].y * matrix[6] + corners[i].z * matrix[10] + matrix[14];
		}
	}
	else {
		vertex = n->vertices;
		for (i = 0; i < 8; i++, vertex++) {
			vertex->x = n->mesh->corners[i].x * matrix[0] + n->mesh->corners[i].y * matrix[4] +
						n->mesh->corners[i].z * matrix[8] + matrix[12];
			vertex->y = n->mesh->corners[i].x * matrix[1] + n->mesh->corners[i].y * matrix[5] +
						n->mesh->corners[i].z * matrix[9] + matrix[13];
			vertex->z = n->mesh->corners[i].x * matrix[2] + n->mesh->corners[i].y * matrix[6] +
						n->mesh->corners[i].z * matrix[10] + matrix[14];
		}
	}
	return node;
}
#undef MAX
#undef MIN

#endif
