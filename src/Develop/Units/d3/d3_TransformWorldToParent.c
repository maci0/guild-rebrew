typedef struct Mat04497f0 {
	float m[4][4];
} Mat04497f0;
/* SIZE 0x40 */

typedef struct Vec04497f0 {
	float x;
	float y;
	float z;
} Vec04497f0;

typedef struct Obj04497f0 {
	char pad0[0x1f8];
	struct Obj04497f0* parent;
} Obj04497f0;

/* The x/y rows group their first two products in parentheses and the z row */
/* does not; that grouping is what places each faddp as in the reference. */

typedef struct D3_MAT44 {
	float m[4][4];
} D3_MAT44;
/* SIZE 0x40 */

typedef struct D3_VEC3 {
	float x;
	float y;
	float z;
} D3_VEC3;

typedef struct D3_NODE {
	char pad0[0x1fc];
	struct D3_NODE* parent;
} D3_NODE;

void d3_MatrixToEulerAngles(void* matrix, int angleOutput);
void d3_BuildViewMatrix(Obj04497f0* o, int a, int b, Mat04497f0* out);
void d3_InvertMatrix4x4(Mat04497f0*, Mat04497f0*);
void d3_TransposeMatrix4x4(Mat04497f0*, Mat04497f0*);
void d3_MultiplyAffineMatrices(void*, Mat04497f0*, void*);
void d3_ComposeObserverMatrix(D3_NODE* o, char* a, int b, D3_MAT44* out);
D3_MAT44* __stdcall D3DXMatrixInverse(D3_MAT44* out, float* det, D3_MAT44* in);
D3_MAT44* __stdcall D3DXMatrixTranspose(D3_MAT44* out, D3_MAT44* in);
void* __stdcall D3DXMatrixMultiply(void* out, void* in, D3_MAT44* m);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004497f0 */
/* ADDRESS: GOLDDE 0x004497f0 */
void d3_TransformWorldToParent(
	Obj04497f0* object,
	Vec04497f0* worldPosition,
	void* direction,
	Vec04497f0* parentPosition,
	int outAngles
)
{
	Obj04497f0* parentObject;
	Mat04497f0 inv;
	Mat04497f0 m;

	parentObject = object->parent;
	if (parentObject == 0) {
		parentPosition->x = worldPosition->x;
		parentPosition->y = worldPosition->y;
		parentPosition->z = worldPosition->z;
		d3_MatrixToEulerAngles(direction, outAngles);
		return;
	}
	d3_BuildViewMatrix(parentObject, 0, 0, &m);
	d3_InvertMatrix4x4(&m, &inv);
	parentPosition->x =
		inv.m[1][0] * worldPosition->y + inv.m[0][0] * worldPosition->x + inv.m[2][0] * worldPosition->z + inv.m[3][0];
	parentPosition->y =
		inv.m[1][1] * worldPosition->y + inv.m[0][1] * worldPosition->x + inv.m[2][1] * worldPosition->z + inv.m[3][1];
	parentPosition->z =
		inv.m[1][2] * worldPosition->y + inv.m[0][2] * worldPosition->x + inv.m[2][2] * worldPosition->z + inv.m[3][2];
	d3_BuildViewMatrix(parentObject, 0, 1, &m);
	d3_TransposeMatrix4x4(&m, &inv);
	d3_MultiplyAffineMatrices(direction, &inv, &m);
	d3_MatrixToEulerAngles(&m, outAngles);
}
#else
/* ADDRESS: GOLDTL 0x00445760 */
/* ADDRESS: GOLDDETL 0x0043d4f0 */
void d3_TransformWorldToParent(D3_NODE* node, D3_VEC3* in, void* dir, D3_VEC3* out, int outAngles)
{
	D3_NODE* p;
	D3_MAT44 inv;
	D3_MAT44 m;

	p = node->parent;
	if (p == 0) {
		out->x = in->x;
		out->y = in->y;
		out->z = in->z;
		d3_MatrixToEulerAngles(dir, outAngles);
		return;
	}
	d3_ComposeObserverMatrix(p, 0, 0, &m);
	D3DXMatrixInverse(&inv, 0, &m);
	out->x = (inv.m[1][0] * in->y + inv.m[0][0] * in->x) + inv.m[2][0] * in->z + inv.m[3][0];
	out->y = (inv.m[1][1] * in->y + inv.m[0][1] * in->x) + inv.m[2][1] * in->z + inv.m[3][1];
	out->z = inv.m[1][2] * in->y + inv.m[0][2] * in->x + inv.m[2][2] * in->z + inv.m[3][2];
	d3_ComposeObserverMatrix(p, 0, 1, &m);
	D3DXMatrixTranspose(&inv, &m);
	D3DXMatrixMultiply(&m, dir, &inv);
	d3_MatrixToEulerAngles(&m, outAngles);
}
#endif
