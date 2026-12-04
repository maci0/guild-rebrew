extern char str_Cutscenes_combat_cmd[21];
extern int d2_CombatCommandFormId;
int __cdecl d2_DestroyForm(int);
char __cdecl d3_GetObjectScreenRect(char*, int*);
int __cdecl d2_LoadForm(int, int, char*);

/* ADDRESS: GOLDTL 0x004cffe0 */
void __cdecl d2_ShowCombatCommandForm(int unused, void* object)
{
    int info[4];
    int cx;
    int cy;

    if (d2_CombatCommandFormId != -1) {
        d2_DestroyForm(d2_CombatCommandFormId);
        d2_CombatCommandFormId = -1;
    }
    if (d3_GetObjectScreenRect((char*) *(int*)((char*) *(int*)((char*) object + 0x184) + 0x34), info) != 0) {
        cx = info[0] + 0x30;
        cy = info[1] - 0x1e;
        d2_CombatCommandFormId = d2_LoadForm(cx, cy, str_Cutscenes_combat_cmd);
    }
}
