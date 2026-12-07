#include <string.h>

void __cdecl d3_CleanupObjectResources(char *o);
int __cdecl d3_LoadModel(int baseName, int altName);
void __cdecl d3_AssignObjectMesh(char *o, int a, char *b);
void __cdecl d3_InvalidateSubTreeFlags(char *o, int flag);
/* ADDRESS: GOLD 0x0043df60 */
char __cdecl d3_RefreshObjectMesh(char *param_1, int *param_2)
{
    char acStack_100[256];
    char *pcVar5;
    int len;
    int index;

    if (*(int *)(param_1 + 0x1ec) == 0)
        return 1;

    if (*(int *)(*(int *)(param_1 + 0x1ec) + 0x104) == 0)
        return 1;

    if (*(int *)(param_1 + 0x220) != param_2[1])
        return 1;

    if (*(char *)((char *)param_2 + 0x10) != 0) {
        param_2[2] = param_2[2] + 1;
        return 1;
    }

    if (param_2[0] != 0) {
        index = param_2[3];
        param_2[3] = index + 1;
        ((void (__cdecl *)(int, int, int))param_2[0])(0, index, param_2[2]);
    }

    strcpy(acStack_100, *(char **)(*(int *)(param_1 + 0x1ec) + 0x104));

    len = (int)strlen(acStack_100);
    if (len > 2) {
        pcVar5 = acStack_100 + len - 2;
        if (strcmp(pcVar5, "3D") == 0 ||
            strcmp(pcVar5, "3d") == 0 ||
            _strcmpi(pcVar5, "LW") == 0)
            *pcVar5 = '\0';
    }

    d3_CleanupObjectResources(param_1);

    if (d3_LoadModel((int)acStack_100, (int)acStack_100) != 0)
        d3_AssignObjectMesh(param_1, 0, acStack_100);

    d3_InvalidateSubTreeFlags(param_1, 1);

    return 1;
}
