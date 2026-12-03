#include "Develop/Units/d3/d3_object_view_tl.h"
void __cdecl d3_SetIdentityMatrix4x4(float*);
void __cdecl d3_ComposeNodeMatrix(int, int, float*, float*);
void __cdecl d3_MultiplyAffineMatrices(float*, float*, float*);
float* __stdcall fcn_005eb970(float*, float*, float*);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00458d90 */
void __cdecl d3_BuildViewMatrix(int source, char* view, int flags, float* out)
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
    } else {
        d3_ComposeNodeMatrix(source, flags, identity, out);
    }
}
#else
/* ADDRESS: GOLDTL 0x00455700 */
/* ADDRESS: GOLDDE 0x0044aec0 */
void __cdecl d3_BuildViewMatrix(D3_OBJECT_VIEW_TL* node, char flag, float* mat, float* out)
{
	float tmp[16];
	char* parent;

	parent = node->eltern.p;
	if (flag != 0) {
		node->f_1bc = 0.0f;
		node->f_1c0 = 0.0f;
		node->f_1c4 = 0.0f;
	} else {
		mat[12] += node->f_6c.f32;
		mat[13] += node->f_70.f32;
		mat[14] += node->f_74.f32;
		node->f_1bc = node->f_4c.f32 - node->f_6c.f32 + node->f_78.f32;
		node->f_1c0 = node->f_50.f32 - node->f_70.f32 + node->f_7c.f32;
		node->f_1c4 = node->f_54.f32 - node->f_74.f32 + node->f_80.f32;
	}
	if (parent != 0) {
		fcn_005eb970(tmp, mat, (float*) (((char *) node) + 0x18c));
		d3_BuildViewMatrix(parent, flag, tmp, out);
	} else {
		fcn_005eb970(out, mat, (float*) (((char *) node) + 0x18c));
	}
}
#endif
