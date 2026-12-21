#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"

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
