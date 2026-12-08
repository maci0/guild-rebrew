extern float g_fe73c8;
extern float g_fe73c4;
extern int d3_ViewportRect[4];
extern float g_fc5348;
extern float g_fe73b4;
extern float g_fc2564;
extern int g_fc2df4;
extern int g_fc2df0;
extern char g_63345c;
extern float g_fe75f8;
extern float g_fe75fc;
extern int g_fe73a4;
extern float g_fe75b8;
extern float g_fe7604;
extern float g_fc2dd4;
extern char g_631222;
extern char g_631223;
extern float g_fc2944;
extern float g_fe73a8;
extern float g_fc5328;
extern float g_fc2ddc;
extern float g_5ebaa0;
extern float g_5eb780;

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

    if (g_fe73c8 == w && g_fe73c4 == h && d3_ViewportRect[0] == x && d3_ViewportRect[1] == y
        && g_fc5348 == dist && g_fe73b4 == znear && g_fc2564 == zfar
        && g_fc2df4 == sw && g_fc2df0 == sh)
        return;

    if (g_63345c)
        d3d_SetViewportProjection(w, h, x, y, znear, zfar);

    g_fc2df4 = sw;
    g_fc2df0 = sh;
    g_fe73c8 = w;
    g_fe73c4 = h;
    g_fe75fc = (g_fe75f8 = w * 0.5f) + x;
    g_fe73a4 = (int)((h + y) * g_5ebaa0);
    g_fe73b4 = znear;
    g_fc2564 = zfar;
    g_fe7604 = (g_fe75b8 = h * 0.5f) + y;
    g_fc2dd4 = g_5eb780 / zfar;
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
    g_fe73a8 = x;
    g_fc5328 = y;
    g_fc2ddc = 1.0f;
    g_fc2944 = dist * -1.0f;
    g_fc5348 = dist;
    d3_UpdateViewFrustum();
    d3_InvalidateSceneRenderCache(0);
}
