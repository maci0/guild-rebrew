extern int d3_CurrentTick;
extern int g_633444;
extern int g_63349c;
extern int d3_ActiveScene;
extern int d3_CurrentFloor;

void __cdecl fcn_005de7a2(char *buf, const char *fmt, ...);
void __cdecl d3_ReleaseFloorGeometryBuffers(int p);
void __cdecl d3_VisitSceneNodes(int scene, int a, int b, int cb);
void d3_FreeObjectInflatedBanks(char* object);
/* ADDRESS: GOLD 0x0043db30 */
char __cdecl d3_SetSceneVisitFlags(int param_1)
{
    char buf[256];

    fcn_005de7a2(buf, "du %i %s (%i df: %i) -> %i", d3_CurrentTick, d3_ActiveScene, g_633444, g_63349c, param_1);
    if ((param_1 & 2) != 0 && d3_CurrentFloor != 0)
    {
        d3_ReleaseFloorGeometryBuffers(d3_CurrentFloor);
    }
    if ((param_1 & 1) != 0)
    {
        d3_VisitSceneNodes(d3_ActiveScene, 0, 0x1ff, (int)d3_FreeObjectInflatedBanks);
    }
    g_63349c = param_1;
    return 1;
}
