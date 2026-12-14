extern void d3_DisposeObject(int);
extern int d3_GetNextSceneNode(int);
extern void d3_CleanupObjectDrawData(int);
extern void d3_LoadModel(int, int);
void d3_AssignObjectMesh(char *object, int unused, char *name);
extern void d3_ReloadAllTextures(int, int);
extern void d3_UpdateObjectLighting(int);
/* ADDRESS: GOLD 0x00447340 */
unsigned char d3_ReloadObjectModel(int object, int name)
{
    int iVar1;
    int iVar2;
    int uVar2;

    if (object != 0) {
        if (*(int *)(object + 0x1fc) != 0) {
            d3_DisposeObject(*(int *)(object + 0x1fc));
            *(int *)(object + 0x1fc) = 0;
        }
        iVar1 = *(int *)(object + 0x1f0);
        if (iVar1 != 0 && (*(unsigned char *)(iVar1 + 0x210) & 1) == 0) {
            uVar2 = d3_GetNextSceneNode(object);
            d3_DisposeObject(iVar1);
            *(int *)(object + 0x1f0) = uVar2;
        }
        d3_CleanupObjectDrawData(object);
        d3_LoadModel(name, name);
        d3_AssignObjectMesh((char *)object, 0, (char *)name);
        d3_ReloadAllTextures(0, 0);
        iVar2 = *(int *)(object + 0x1ec);
        if (iVar2 != 0 && *(int *)(iVar2 + 0x104) != 0) {
            d3_UpdateObjectLighting(object);
            return 1;
        }
    }
    return 0;
}
