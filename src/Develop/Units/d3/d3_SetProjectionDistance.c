#include "Develop/Units/d3/d3_object.h"
void d3_InvalidateSceneRenderCache(int a);

extern double dbl_0_0;
extern float flt_neg_1_0;
/* ADDRESS: GOLDTL 0x00438fc0 */
void d3_SetProjectionDistance(float v)
{
	register float t;

	if (!(v > dbl_0_0)) {
		return;
	}
	if (v == d3_ProjectionDist) {
		return;
	}
	t = d3_ViewportAspectRatio;
	d3_ProjectionDist = v;
	t *= v;
	d3_ProjectionScaleY = t * flt_neg_1_0;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
