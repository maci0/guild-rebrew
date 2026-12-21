#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
void d3_ComposeNodeMatrix(int, int, float*, float*);
float* __stdcall D3DXMatrixMultiply(float*, float*, float*);

#if defined(REBREW_GOLD)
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
#else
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
