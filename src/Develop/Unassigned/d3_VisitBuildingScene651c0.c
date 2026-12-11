extern int d3_ActiveScene;
extern char gm_SlotTableKindView[];
void d3_VisitSceneObjectsUntilStopped(int, int, int, int, int);
/* ADDRESS: GOLD 0x00528330 */
void d3_VisitBuildingScene651c0(int param_1)
{
    unsigned short idx;
    char kind;
    int saved;

    if (*(int *)(param_1 + 0x61) != 0)
    {
        idx = *(unsigned short *)(param_1 + 0x27);
        if (idx != 0xffff)
        {
            kind = gm_SlotTableKindView[idx * 0x21c];
            if (kind == 6 || kind == 7 || kind == 5)
            {
                if ((*(unsigned char *)(*(int *)(param_1 + 0x61) + 0x210) & 1) == 0)
                {
                    saved = *(int *)(*(int *)(param_1 + 0x61) + 0x1f0);
                    *(int *)(*(int *)(param_1 + 0x61) + 0x1f0) = 0;
                    d3_VisitSceneObjectsUntilStopped(d3_ActiveScene, *(int *)(param_1 + 0x61), 0x100, 0x5281c0, param_1);
                    *(int *)(*(int *)(param_1 + 0x61) + 0x1f0) = saved;
                    return;
                }
                d3_VisitSceneObjectsUntilStopped(d3_ActiveScene, *(int *)(param_1 + 0x61), 0x100, 0x5281c0, param_1);
            }
        }
    }
}
