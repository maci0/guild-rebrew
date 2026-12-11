extern unsigned char gm_PlayerCount;
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern char io_LastKeyScancode;
extern int d2_DialogCloseRequested;
extern int d2_CurrentElementId;
extern signed char gm_SelectedMissionIndex;
extern int main_LoopFlags;

int d2_RunChooseMissionDialogGold(void);
int d2_LoadForm(int, int, char *);
void d2_CenterTopLevelWindows(int);
void d2_SetForm(int, int);
int io_AppendText();
int d2_GetWindowListItem(int, int, int);
int d2_CreateRadioGroup(int, ...);
void d2_SelectRadioGroup(int, int);
void d2_AddToRadioGroup(int, int);
int main_RunFrameLoop(int (*)(void), int);
void d2_UpdateRadioGroup(int);
int d2_ChooseMission(int);
void d2_ClearRadioGroup(int);
void d2_FreeWindowSlot(int);
/* ADDRESS: GOLD 0x004b4040 */
int d2_RunChooseMissionDialogGold(void)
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
    if (1 < gm_PlayerCount) {
        iVar7 = io_AppendText("%it[%s]", 0, 0x1acd);
        local_8 = d2_GetWindowListItem(k, 0, iVar7);
    }
    iVar7 = d2_CreateRadioGroup(6, iVar2, iVar3, iVar4, iVar5, iVar6, iVar1);
    d2_SelectRadioGroup(iVar7, 0);
    iVar8 = io_AppendText(0x7e);
    iVar8 = d2_GetWindowListItem(k, 0, iVar8);
    d2_AddToRadioGroup(iVar7, iVar8);
    iVar8 = main_RunFrameLoop(d2_RunChooseMissionDialogGold, main_LoopFlags);
    while (iVar8 != 0) {
        d2_UpdateRadioGroup(iVar7);
        if (((io_RightButtonReleased != 0) || (io_LastKeyScancode == 1)) || (d2_DialogButtonAction == 1)) {
            iVar9 = 0xff;
            d2_DialogCloseRequested = 1;
        }
        if (d2_DialogButtonAction == 0) {
            if (d2_CurrentElementId == iVar2) {
                gm_SelectedMissionIndex = -1;
                iVar9 = 0;
            }
            else {
                if (d2_CurrentElementId == iVar3) {
                    gm_SelectedMissionIndex = 0;
                }
                else if (d2_CurrentElementId == iVar4) {
                    gm_SelectedMissionIndex = 1;
                }
                else if (d2_CurrentElementId == iVar5) {
                    gm_SelectedMissionIndex = 2;
                }
                else if (d2_CurrentElementId == iVar6) {
                    gm_SelectedMissionIndex = 3;
                }
                else if (d2_CurrentElementId == iVar1) {
                    gm_SelectedMissionIndex = 4;
                }
                else if (d2_CurrentElementId == local_8) {
                    gm_SelectedMissionIndex = 5;
                }
                d2_SelectRadioGroup(iVar7, 0);
                iVar9 = d2_ChooseMission((int)gm_SelectedMissionIndex);
                if (iVar9 == 0xff) goto LAB_004b4249;
            }
            d2_DialogCloseRequested = 1;
        }
LAB_004b4249:
        iVar8 = main_RunFrameLoop(d2_RunChooseMissionDialogGold, main_LoopFlags);
    }
    d2_ClearRadioGroup(iVar7);
    d2_FreeWindowSlot(k);
    return iVar9;
}
