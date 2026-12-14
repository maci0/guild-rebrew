extern float g_fb9918;
extern float g_fb9920;
extern float g_fb991c;
extern float g_fb9924;
extern float g_5eb998;
extern float flt_1;
extern float d3_ProjectionDist;
extern float d3_ViewportCenterX;
extern float d3_ProjectionScaleY;
extern float d3_ViewportCenterY;
/* ADDRESS: GOLD 0x00454eb0 */
void d3_ProjectPointsToScreen(float *points, int count)
{
    float fVar1;

    if (count <= 0)
        return;

    do {
        fVar1 = (g_fb991c * points[1] + g_fb9920 * points[2] + g_fb9918 * points[0] - g_fb9924) * g_5eb998;
        points[0] = g_fb9918 * fVar1 + points[0];
        points[1] = g_fb991c * fVar1 + points[1];
        points[2] = g_fb9920 * fVar1 + points[2];
        points[7] = fVar1;
        fVar1 = flt_1 / points[2];
        points[4] = d3_ProjectionDist * points[0] * fVar1 + d3_ViewportCenterX;
        points[5] = d3_ProjectionScaleY * points[1] * fVar1 + d3_ViewportCenterY;
        points += 20;
        count--;
    } while (count != 0);
}
