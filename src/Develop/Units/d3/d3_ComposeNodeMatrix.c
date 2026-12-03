#include "Develop/Units/d3/d3_object_view_gold.h"
void __cdecl d3_MultiplyAffineMatrices(float* a, float* b, float* output);

/* Composes the object's matrix (+0x18c) with m and recurses up the parent
 * chain (+0x1f8). Unless flags is set, the +0x6c offset is added to the
 * translation of m and the pivot (+0x1bc) is position - offset + base. */

/* ADDRESS: GOLD 0x00458cd0 */
void __cdecl d3_ComposeNodeMatrix(D3_OBJECT_VIEW_GOLD* o, int flags, float* m, float* out)
{
	float t[16];
	char* parent;

	parent = o->f_1f8.p;
	if ((char) flags) {
		o->f_1bc.s32 = 0;
		o->f_1c0.s32 = 0;
		o->f_1c4.s32 = 0;
	} else {
		m[12] += o->f_6c.f32;
		m[13] += o->f_70.f32;
		m[14] += o->f_74.f32;
		o->f_1bc.f32 = o->f_4c.f32 - o->f_6c.f32
			+ o->f_78.f32;
		o->f_1c0.f32 = o->f_50.f32 - o->f_70.f32
			+ o->f_7c.f32;
		o->f_1c4.f32 = o->f_54.f32 - o->f_74.f32
			+ o->f_80.f32;
	}
	if (parent != 0) {
		d3_MultiplyAffineMatrices(m, (float*) (((char *) o) + 0x18c), t);
		d3_ComposeNodeMatrix(parent, flags, t, out);
	} else {
		d3_MultiplyAffineMatrices(m, (float*) (((char *) o) + 0x18c), out);
	}
}
