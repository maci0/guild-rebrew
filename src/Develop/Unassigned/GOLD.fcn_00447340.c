extern void d3_DisposeObject(int);
extern int d3_GetNextSceneNode(int);
extern void d3_CleanupObjectDrawData(int);
extern void d3_LoadModel(int, int);
void __cdecl d3_AssignObjectMesh(char *param_1, int param_2, char *param_3);
extern void d3_ReloadAllTextures(int, int);
extern void d3_UpdateObjectLighting(int);
/* ADDRESS: GOLD 0x00447340 */
unsigned char __cdecl d3_ReloadObjectModel(int param_1, int param_2)
{
    int iVar1;
    int iVar2;
    int uVar2;

    if (param_1 != 0) {
        if (*(int *)(param_1 + 0x1fc) != 0) {
            d3_DisposeObject(*(int *)(param_1 + 0x1fc));
            *(int *)(param_1 + 0x1fc) = 0;
        }
        iVar1 = *(int *)(param_1 + 0x1f0);
        if (iVar1 != 0 && (*(unsigned char *)(iVar1 + 0x210) & 1) == 0) {
            uVar2 = d3_GetNextSceneNode(param_1);
            d3_DisposeObject(iVar1);
            *(int *)(param_1 + 0x1f0) = uVar2;
        }
        d3_CleanupObjectDrawData(param_1);
        d3_LoadModel(param_2, param_2);
        d3_AssignObjectMesh(param_1, 0, param_2);
        d3_ReloadAllTextures(0, 0);
        iVar2 = *(int *)(param_1 + 0x1ec);
        if (iVar2 != 0 && *(int *)(iVar2 + 0x104) != 0) {
            d3_UpdateObjectLighting(param_1);
            return 1;
        }
    }
    return 0;
}
