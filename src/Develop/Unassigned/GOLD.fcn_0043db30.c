extern int d3_CurrentTick;
extern int g_633444;
extern int g_63349c;
extern int g_5fb5b0;
extern int g_633738;

void __cdecl fcn_005de7a2(char *buf, const char *fmt, ...);
void __cdecl d3_ReleaseFloorGeometryBuffers(int p);
void __cdecl d3_VisitSceneNodes(int scene, int a, int b, int cb);
/* ADDRESS: GOLD 0x0043db30 */
char __cdecl fcn_0043db30(int param_1)
{
    char buf[256];

    fcn_005de7a2(buf, "du %i %s (%i df: %i) -> %i", d3_CurrentTick, g_5fb5b0, g_633444, g_63349c, param_1);
    if ((param_1 & 2) != 0 && g_633738 != 0)
    {
        d3_ReleaseFloorGeometryBuffers(g_633738);
    }
    if ((param_1 & 1) != 0)
    {
        d3_VisitSceneNodes(g_5fb5b0, 0, 0x1ff, 0x43da00);
    }
    g_63349c = param_1;
    return 1;
}
