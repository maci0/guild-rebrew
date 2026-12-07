#include <string.h>

extern int g_fc4c40;
extern int g_fc4a40;

char * __cdecl d3_AppendVfsAssetPath(int, char *);
void __cdecl d3_LoadTextureSetGold(int, int *, int *, int *);
int __cdecl fcn_0044d330(char *, int, int, int, int);
void __cdecl m_FreeTracked(int);
/* ADDRESS: GOLD 0x0044df40 */
int __cdecl d3_LoadModelTemplate(int param_1, int param_2)
{
    int iVar2;
    char *pcVar3;
    int iVar4;
    int local_10c;
    int local_108;
    int local_104;
    char local_100[256];

    iVar4 = 0;
    pcVar3 = d3_AppendVfsAssetPath(param_1, ".bgf");
    if (pcVar3 != (char *)0) {
        local_104 = 0;
        local_108 = 0;
        local_10c = 0;
        strcpy(local_100, pcVar3);
        d3_LoadTextureSetGold(param_2, &local_10c, &local_104, &local_108);
        if (local_10c == 0) {
            d3_LoadTextureSetGold(param_1, &local_10c, &local_104, &local_108);
        }
        iVar2 = local_10c;
        iVar4 = fcn_0044d330(local_100, param_2, local_10c, local_104, local_108);
        if (iVar4 != 0) {
            if ((iVar2 != 0) && (*(int *)(iVar4 + 0x204) != iVar2)) {
                m_FreeTracked(iVar2);
            }
            *(int *)(iVar4 + 0x1e8) = 0x44cd40;
            *(int *)(iVar4 + 0x1ec) = 0x4598c0;
            *(int *)(iVar4 + 0x1f0) = 0x4592f0;
            *(int *)(iVar4 + 0x1f4) = 0x459aa0;
            *(int *)(iVar4 + 0x1f8) = 0x44df20;
        } else {
            if (iVar2 != 0) {
                m_FreeTracked(iVar2);
            }
        }
        if (iVar4 != 0) {
            *(int *)(iVar4 + 0x200) = g_fc4c40;
            g_fc4c40 = iVar4;
            *(int *)(iVar4 + 0x1fc) = (int)&g_fc4a40;
            *(int *)(*(int *)(iVar4 + 0x200) + 0x1fc) = iVar4;
        }
    }
    return iVar4;
}
