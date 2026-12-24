#ifdef REBREW_GOLD
extern float d3_ViewportWidthF;
extern float d3_ViewportHeightF;
extern int d3_ViewportRect[4];
extern float d3_ProjectionDist;
extern float d3_ViewportZNear;
extern float d3_ViewportZFar;
extern int d3_ViewportScreenWidth;
extern int d3_ViewportScreenHeight;
extern char d3_HardwareAvailable;
extern float d3_ViewportHalfWidth;
extern float d3_ViewportCenterX;
extern int g_fe73a4;
extern float d3_ViewportHalfHeight;
extern float d3_ViewportCenterY;
extern float d3_InvViewportZFar;
extern char g_631222;
extern char g_631223;
extern float d3_ProjectionScaleY;
extern float d3_ViewportX;
extern float d3_ViewportY;
extern float g_fc2ddc;

void d3d_SetViewportProjection(float, float, float, float, float, float);
void d3_UpdateViewFrustum(void);
void d3_InvalidateSceneRenderCache(int);
/* ADDRESS: GOLD 0x0043b950 */
/* ADDRESS: GOLDDE 0x0043b950 */
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
	int left;
	int top;
	int right;
	int bottom;

	if (d3_ViewportWidthF == w && d3_ViewportHeightF == h && d3_ViewportRect[0] == x && d3_ViewportRect[1] == y &&
		d3_ProjectionDist == dist && d3_ViewportZNear == znear && d3_ViewportZFar == zfar &&
		d3_ViewportScreenWidth == sw && d3_ViewportScreenHeight == sh) {
		return;
	}

	if (d3_HardwareAvailable) {
		d3d_SetViewportProjection(w, h, x, y, znear, zfar);
	}

	d3_ViewportScreenWidth = sw;
	d3_ViewportScreenHeight = sh;
	d3_ViewportWidthF = w;
	d3_ViewportHeightF = h;
	d3_ViewportCenterX = (d3_ViewportHalfWidth = w * 0.5f) + x;
	g_fe73a4 = (int) ((h + y) * 65536.0f);
	d3_ViewportZNear = znear;
	d3_ViewportZFar = zfar;
	d3_ViewportCenterY = (d3_ViewportHalfHeight = h * 0.5f) + y;
	d3_InvViewportZFar = 1.0f / zfar;
	left = (int) (x + 0.5f);
	top = (int) (y + 0.5f);
	right = (int) (w + x);
	bottom = (int) (h + y);
	if (left != d3_ViewportRect[0] || right != d3_ViewportRect[2] || top != d3_ViewportRect[1] ||
		bottom != d3_ViewportRect[3]) {
		d3_ViewportRect[0] = left;
		d3_ViewportRect[1] = top;
		d3_ViewportRect[2] = right;
		d3_ViewportRect[3] = bottom;
		g_631222 = 0;
		g_631223 = 0;
	}
	d3_ViewportX = x;
	d3_ViewportY = y;
	g_fc2ddc = 1.0f;
	d3_ProjectionScaleY = dist * -1.0f;
	d3_ProjectionDist = dist;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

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
#endif
