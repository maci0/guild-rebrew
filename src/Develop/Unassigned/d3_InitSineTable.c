extern int g_5fcc70;
extern int g_5fcc6c;
extern int g_633b0c;
extern int g_633b08;
extern int g_633b10;
extern float g_fb993c[];
extern double __cdecl acos(double);
/* ADDRESS: GOLD 0x00453910 */
void __cdecl d3_InitSineTable(int param_1, int param_2)
{
    int i;

    for (i = 0; i < 0x400; i++)
    {
        g_fb993c[i + 1] = 1.0f - (float)acos((float)i * 0.0009765625f) * 0.636619747f;
    }

    g_5fcc70 = param_1;
    g_5fcc6c = param_2;
    g_633b0c = 0;
    g_633b08 = 0;
    g_633b10 = 0;
}
