/* Reset of the render-geometry scratch block. Pointer and counter
   fields are integers (the compiler zeroes them through a shared
   eax), while the unit-scale fields are real floats assigned 1.0f so
   VC6 emits the immediate dword stores instead of caching the bit
   pattern in a register. */
extern char d3_SceneRenderListHeadSentinel[788];
extern char d3_SceneRenderListTailSentinel[];
extern int g_fb98f4;
extern int g_fb9594;
extern int g_fb98f8;
extern char* d3_SceneRenderListTail;
extern int g_fb95a0;
extern int g_fb95a4;
extern float g_fb95a8;
extern float g_fb95ac;
extern int g_fb95b0;
extern float g_fb95b4;
extern int g_fb95c0;
extern int g_fb95c4;
extern float g_fb95c8;
extern int g_fb95cc;
extern float g_fb95d0;
extern float g_fb95d4;
/* ADDRESS: GOLD 0x00455620 */
/* ADDRESS: GOLDDE 0x00455630 */
void d3_ResetRenderGeometryScratch(void)
{
	g_fb98f4 = ((int) d3_SceneRenderListTailSentinel);
	g_fb9594 = 0;
	g_fb98f8 = 0;
	d3_SceneRenderListTail = d3_SceneRenderListHeadSentinel;
	g_fb95a0 = 0;
	g_fb95a4 = 0;
	g_fb95a8 = 1.0f;
	g_fb95ac = 1.0f;
	g_fb95b0 = 0;
	g_fb95b4 = 1.0f;
	g_fb95c0 = 0;
	g_fb95c4 = 0;
	g_fb95c8 = 1.0f;
	g_fb95cc = 0;
	g_fb95d0 = 1.0f;
	g_fb95d4 = 1.0f;
}
