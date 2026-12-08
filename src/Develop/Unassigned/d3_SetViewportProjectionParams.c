extern float d3_ViewportWidthF;
extern float d3_ViewportHeightF;
extern int d3_ViewportRect[4];
extern float d3_ProjectionDist;
extern float d3_ViewportZNear;
extern float d3_ViewportZFar;
extern int d3_ViewportScreenWidth;
extern int d3_ViewportScreenHeight;
extern char g_63345c;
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
extern float g_5ebaa0;
extern float flt_1;

void d3d_SetViewportProjection(float, float, float, float, float, float);
void d3_UpdateViewFrustum(void);
void d3_InvalidateSceneRenderCache(int);
/* ADDRESS: GOLD 0x0043b950 */
void d3_SetViewportProjectionParams(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
    int left;
    int top;
    int right;
    int bottom;

    if (d3_ViewportWidthF == w && d3_ViewportHeightF == h && d3_ViewportRect[0] == x && d3_ViewportRect[1] == y
        && d3_ProjectionDist == dist && d3_ViewportZNear == znear && d3_ViewportZFar == zfar
        && d3_ViewportScreenWidth == sw && d3_ViewportScreenHeight == sh)
        return;

    if (g_63345c)
        d3d_SetViewportProjection(w, h, x, y, znear, zfar);

    d3_ViewportScreenWidth = sw;
    d3_ViewportScreenHeight = sh;
    d3_ViewportWidthF = w;
    d3_ViewportHeightF = h;
    d3_ViewportCenterX = (d3_ViewportHalfWidth = w * 0.5f) + x;
    g_fe73a4 = (int)((h + y) * g_5ebaa0);
    d3_ViewportZNear = znear;
    d3_ViewportZFar = zfar;
    d3_ViewportCenterY = (d3_ViewportHalfHeight = h * 0.5f) + y;
    d3_InvViewportZFar = flt_1 / zfar;
    left = (int)(x + 0.5f);
    top = (int)(y + 0.5f);
    right = (int)(w + x);
    bottom = (int)(h + y);
    if (left != d3_ViewportRect[0] || right != d3_ViewportRect[2] || top != d3_ViewportRect[1] || bottom != d3_ViewportRect[3]) {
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
