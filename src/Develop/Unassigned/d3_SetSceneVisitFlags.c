extern int d3_CurrentTick;
extern int d3_CurrentContextIndex;
extern int d3_UniverseStateFlags;
extern int d3_ActiveScene;
extern int d3_CurrentFloor;

int sprintf(char *buf, const char *fmt, ...);
void d3_ReleaseFloorGeometryBuffers(int p);
void d3_VisitSceneNodes(int scene, int a, int b, int cb);
void d3_FreeObjectInflatedBanks(char* object);
/* ADDRESS: GOLD 0x0043db30 */
char d3_SetSceneVisitFlags(int param_1)
{
    char buf[256];

    sprintf(buf, "du %i %s (%i df: %i) -> %i", d3_CurrentTick, d3_ActiveScene, d3_CurrentContextIndex, d3_UniverseStateFlags, param_1);
    if ((param_1 & 2) != 0 && d3_CurrentFloor != 0)
    {
        d3_ReleaseFloorGeometryBuffers(d3_CurrentFloor);
    }
    if ((param_1 & 1) != 0)
    {
        d3_VisitSceneNodes(d3_ActiveScene, 0, 0x1ff, (int)d3_FreeObjectInflatedBanks);
    }
    d3_UniverseStateFlags = param_1;
    return 1;
}
