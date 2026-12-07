extern int g_63349c;
extern int g_633444;
extern int d3_ActiveScene;
extern int d3_CurrentTick;
extern int d3_CurrentFloor;
extern int g_633df8;

void __cdecl fcn_005de7a2(char *buf, const char *fmt, ...);
void __cdecl fcn_00441ea0(int a);
void __cdecl fcn_00438e60(int a, int b, int c, void *cb);
void __cdecl fcn_0045e610(int a, int b);
/* ADDRESS: GOLD 0x0043deb0 */
char __cdecl d3_RefreshSceneForFlags(int flags)
{
    char buf[256];

    fcn_005de7a2(buf, "iu %i %s (%i df: %i) -> %i",
                 d3_CurrentTick, d3_ActiveScene, g_633444, g_63349c, flags);

    if ((flags & 2) != 0 && d3_CurrentFloor != 0)
        fcn_00441ea0(d3_CurrentFloor);

    if ((flags & 1) != 0)
        fcn_00438e60(d3_ActiveScene, 0, 0x1ff, (void *)0x43dbc0);

    g_63349c = ~flags & 3;

    if (g_63349c == 0 && g_633df8 != 0 && d3_CurrentFloor == 0)
        fcn_0045e610(g_633df8, 0);

    return 1;
}
