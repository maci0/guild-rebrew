/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern float d3_ViewportWidthF;
extern float d3_ViewportHeightF;
extern float d3_ViewportX;
extern float d3_ViewportY;
extern float d3_ViewportZFar;
extern float d3_ViewportScreenWidth;
extern float d3_ViewportScreenHeight;
extern float d3_ViewportHalfWidth;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float d3_ViewportHalfHeight;
extern float d3_InvViewportZFar;
extern float d3_ViewportAspectRatio;
extern float d3_FrustumHalfFovY;

void d3_InvalidateSceneRenderCache(unsigned char);

/* Sets the 3D viewport (size, origin, depth range, view distance, screen
 * mode) and rebuilds the projection when anything changed. */
/* ADDRESS: GOLDTL 0x00438da0 */
/* ADDRESS: GOLDDETL 0x00431ee0 */
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
	int left;
	int top;
	int right;
	int bottom;

	if (d3_ViewportWidthF == w && d3_ViewportHeightF == h && d3_ViewportLeft == x && d3_ViewportTop == y &&
		d3_ProjectionDist == dist && d3_ViewportZNear == znear && d3_ViewportZFar == zfar &&
		(*(int*) &d3_ViewportScreenWidth) == sw && (*(int*) &d3_ViewportScreenHeight) == sh) {
		return;
	}
	(*(int*) &d3_ViewportScreenWidth) = sw;
	(*(int*) &d3_ViewportScreenHeight) = sh;
	d3_ViewportWidthF = w;
	d3_ViewportHeightF = h;
	d3_ViewportZNear = znear;
	d3_ViewportZFar = zfar;
	d3_ViewportCenterX = (d3_ViewportHalfWidth = w * 0.5f) + x;
	d3_ViewportX = x;
	d3_ViewportY = y;
	d3_ViewportCenterY = (d3_ViewportHalfHeight = h * 0.5f) + y;
	d3_InvViewportZFar = 1.0f / zfar;
	d3_ViewportAspectRatio = sh * 4.0f / (sw * 3.0f);
	d3_ProjectionDist = dist;
	d3_ProjectionScaleY = d3_ViewportAspectRatio * dist * -1.0f;
	left = (x + 0.5f);
	top = (y + 0.5f);
	right = (w + x);
	bottom = (h + y);
	if (left != d3_ViewportLeft || right != d3_ViewportRight || top != d3_ViewportTop || bottom != d3_ViewportBottom) {
		d3_ViewportLeft = left;
		d3_ViewportTop = top;
		d3_ViewportRight = right;
		d3_ViewportBottom = bottom;
	}
	d3_UpdateViewFrustum();
	d3_SetViewportAndProjection(d3_FrustumHalfFovY + d3_FrustumHalfFovY, w / h, w, h, x, y, znear, zfar);
	d3_InvalidateSceneRenderCache(0);
}
unsigned char _dpad_10529c8[484];
