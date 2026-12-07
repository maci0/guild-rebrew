extern unsigned char g_6248a4;
extern int g_14673a0;
extern int g_f8a668;
extern char io_LastKeyScancode;
extern int g_6f22a0;
extern int g_5fe710;
extern signed char g_624588;
extern int g_760638;

int __cdecl d2_RunChooseMissionDialogGold(void);
int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_CenterTopLevelWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText();
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl fcn_0046c480(int, int, int, int, int, int, int);
void __cdecl d2_SelectRadioGroup(int, int);
void __cdecl d2_AddToRadioGroup(int, int);
int __cdecl main_RunFrameLoop(int (*)(void), int);
void __cdecl d2_UpdateRadioGroup(int);
int __cdecl d2_ChooseMission(int);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_FreeWindowSlot(int);
/* ADDRESS: GOLD 0x004b4040 */
int __cdecl d2_RunChooseMissionDialogGold(void)
{
    int k;
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    int local_8;

    iVar9 = 0;
    local_8 = -1;
    k = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
    d2_CenterTopLevelWindows(k);
    d2_SetForm(k, 0);
    iVar1 = io_AppendText(0x1ac5, 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
    iVar2 = d2_GetWindowListItem(k, 0, iVar1);
    iVar3 = d2_GetWindowListItem(k, 0, iVar1 + 1);
    iVar4 = d2_GetWindowListItem(k, 0, iVar1 + 2);
    iVar5 = d2_GetWindowListItem(k, 0, iVar1 + 3);
    iVar6 = d2_GetWindowListItem(k, 0, iVar1 + 4);
    iVar1 = d2_GetWindowListItem(k, 0, iVar1 + 5);
    if (1 < g_6248a4) {
        iVar7 = io_AppendText("%it[%s]", 0, 0x1acd);
        local_8 = d2_GetWindowListItem(k, 0, iVar7);
    }
    iVar7 = fcn_0046c480(6, iVar2, iVar3, iVar4, iVar5, iVar6, iVar1);
    d2_SelectRadioGroup(iVar7, 0);
    iVar8 = io_AppendText(0x7e);
    iVar8 = d2_GetWindowListItem(k, 0, iVar8);
    d2_AddToRadioGroup(iVar7, iVar8);
    iVar8 = main_RunFrameLoop(d2_RunChooseMissionDialogGold, g_760638);
    while (iVar8 != 0) {
        d2_UpdateRadioGroup(iVar7);
        if (((g_14673a0 != 0) || (io_LastKeyScancode == 1)) || (g_f8a668 == 1)) {
            iVar9 = 0xff;
            g_6f22a0 = 1;
        }
        if (g_f8a668 == 0) {
            if (g_5fe710 == iVar2) {
                g_624588 = -1;
                iVar9 = 0;
            }
            else {
                if (g_5fe710 == iVar3) {
                    g_624588 = 0;
                }
                else if (g_5fe710 == iVar4) {
                    g_624588 = 1;
                }
                else if (g_5fe710 == iVar5) {
                    g_624588 = 2;
                }
                else if (g_5fe710 == iVar6) {
                    g_624588 = 3;
                }
                else if (g_5fe710 == iVar1) {
                    g_624588 = 4;
                }
                else if (g_5fe710 == local_8) {
                    g_624588 = 5;
                }
                d2_SelectRadioGroup(iVar7, 0);
                iVar9 = d2_ChooseMission((int)g_624588);
                if (iVar9 == 0xff) goto LAB_004b4249;
            }
            g_6f22a0 = 1;
        }
LAB_004b4249:
        iVar8 = main_RunFrameLoop(d2_RunChooseMissionDialogGold, g_760638);
    }
    d2_ClearRadioGroup(iVar7);
    d2_FreeWindowSlot(k);
    return iVar9;
}
