extern float g_fb9918;
extern float g_fb9920;
extern float g_fb991c;
extern float g_fb9924;
extern float g_5eb998;
extern float g_5eb780;
extern float g_fc5348;
extern float g_fe75fc;
extern float g_fc2944;
extern float g_fe7604;
/* ADDRESS: GOLD 0x00454eb0 */
void __cdecl d3_ProjectPointsToScreen(float *param_1, int param_2)
{
    float fVar1;

    if (param_2 <= 0)
        return;

    do {
        fVar1 = (g_fb991c * param_1[1] + g_fb9920 * param_1[2] + g_fb9918 * param_1[0] - g_fb9924) * g_5eb998;
        param_1[0] = g_fb9918 * fVar1 + param_1[0];
        param_1[1] = g_fb991c * fVar1 + param_1[1];
        param_1[2] = g_fb9920 * fVar1 + param_1[2];
        param_1[7] = fVar1;
        fVar1 = g_5eb780 / param_1[2];
        param_1[4] = g_fc5348 * param_1[0] * fVar1 + g_fe75fc;
        param_1[5] = g_fc2944 * param_1[1] * fVar1 + g_fe7604;
        param_1 += 20;
        param_2--;
    } while (param_2 != 0);
}
