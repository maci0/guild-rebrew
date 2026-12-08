extern unsigned int d3_ModelDetailMode;

char * d3_FindModelByName(char *);
char d3_FormatMeshAssetNames(char *, char *, int, char *, char *);
void d3_AddObjectDrawData(char *);
void d3_AttachObjectTextureSet(char *, int, char *);
/* ADDRESS: GOLD 0x0044cbb0 */
void d3_AssignObjectMesh(char *param_1, int param_2, char *param_3)
{
    char local_100[256];
    char cVar1;
    int n;
    int iVar3;

    if (param_2 != 0) {
        if (d3_FindModelByName(param_3) == 0)
            return;
        if (*(int *)(param_1 + 0x1ec) == 0)
            d3_AddObjectDrawData(param_1);
        d3_AttachObjectTextureSet(param_1, param_2, param_3);
        return;
    }

    d3_FormatMeshAssetNames(param_3, (char *)0, 0, local_100, (char *)0);
    if (d3_FindModelByName(local_100) == 0)
        return;

    if (*(int *)(param_1 + 0x1ec) == 0)
        d3_AddObjectDrawData(param_1);
    d3_AttachObjectTextureSet(param_1, *(int *)(param_1 + 0x1ec) + 0xf4, local_100);

    cVar1 = d3_FormatMeshAssetNames(param_3, (char *)0, -1, local_100, (char *)0);
    if (cVar1 != 0) {
        if (d3_FindModelByName(local_100) != 0) {
            d3_AttachObjectTextureSet(param_1, *(int *)(param_1 + 0x1ec) + 0x5bc, local_100);
        }
    }

    if ((d3_ModelDetailMode & 0x7f) == 1) {
        for (n = 1, iVar3 = 0x198; n < 3; n++) {
            if (iVar3 >= 0x4c8)
                return;
            cVar1 = d3_FormatMeshAssetNames(param_3, (char *)0, n, local_100, (char *)0);
            if (cVar1 != 0) {
                if (d3_FindModelByName(local_100) != 0) {
                    d3_AttachObjectTextureSet(param_1, *(int *)(param_1 + 0x1ec) + 0xf4 + iVar3, local_100);
                    iVar3 += 0x198;
                }
            }
        }
    }
}
