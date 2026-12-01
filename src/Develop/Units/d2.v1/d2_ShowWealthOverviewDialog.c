#if defined(REBREW_GOLDDE)
#define WEALTH_VA(tl, de) (de)
#else
#define WEALTH_VA(tl, de) (tl)
#endif
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
int __cdecl gm_CalcPersonWealth(unsigned short);
int __cdecl gm_AccumulateTyped2(int);
int __cdecl d2_LoadForm(int, int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_GetFormWindow(int, int);
int __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_CloseWindow(int);
int __cdecl d2_DestroyElement(int);
void __cdecl d2_ClearPaintbox(void);
int __cdecl d2_ClearWindowChildren(int, int);
int __cdecl d2_PopulateOwnerBuildingList(int, int, int);
int __cdecl d2_PopulateKreditCards(int, int, int, int, int);
int __cdecl main_RunFrameLoop(int, int);
int __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005a6e90 */
/* ADDRESS: GOLDDE 0x0058bba0 */
int __cdecl d2_ShowWealthOverviewDialog(unsigned short *subjectRecord)
{
    int activeTab, refreshNeeded;
    int s18, s1c, s20, s24;
    int arr[9][3];
    int i;
    int edi, ebx, dialogWindow, r;
    int q1, q2;
    int g;
    int *p;

    refreshNeeded = 1;
    activeTab = 1;

    if (subjectRecord == 0)
        return 1;

    for (i = 0; i < 9; i++)
    {
        arr[i][0] = -1;
        arr[i][1] = -1;
        arr[i][2] = 0;
    }

    edi = gm_CalcPersonWealth(*subjectRecord);
    r = gm_AccumulateTyped2((int)subjectRecord);
    dialogWindow = d2_LoadForm(0, 0, WEALTH_VA(0x6aad0c, 0x654e84));
    d2_SetForm(dialogWindow, 0);

    g = d2_CurrentWindowId;
    *(int *)(WEALTH_VA(0x10162e8, 0xfbb748) + g * 0x3cc) = 0xc;
    *(int *)(WEALTH_VA(0x10162ec, 0xfbb74c) + g * 0x3cc) = 0x14;
    *(int *)(WEALTH_VA(0x10162f0, 0xfbb750) + g * 0x3cc) = 0xc;
    *(int *)(WEALTH_VA(0x10162f4, 0xfbb754) + g * 0x3cc) = 0xc;

    d2_SetForm(dialogWindow, 1);
    io_AppendText((char*) (0x18ed));
    d2_SetForm(dialogWindow, 4);
    io_AppendText((char*) (0x18ee), *subjectRecord);
    io_AppendText((char*) (0x18ef), edi, r);

    d2_SetForm(dialogWindow, 3);
    q1 = d2_GetWindowListItem(dialogWindow, 3, io_AppendText((char*) (0x18f0)));
    d2_SetForm(dialogWindow, 5);
    q2 = d2_GetWindowListItem(dialogWindow, 5, io_AppendText((char*) (0x18f1)));
    d2_SetForm(dialogWindow, 0);

    d2_CreateWindowScrollbar(0x206, 0x167, d2_CurrentWindowId,
        d2_GetFormWindow(dialogWindow, 2), 0x100, &s20, &s24, &s1c);
    d2_CenterDialogWindows(dialogWindow);

    d2_DialogButtonAction = -1;
    d2_CurrentElementId = -1;

    while (1)
    {
        int k;
        if (refreshNeeded != 0) {
        refreshNeeded = 0;

        for (k = 0; k < 9; k++)
        {
            if (activeTab != 1)
                break;
            p = &arr[k][0];
            if (*p != -1)
            {
                d2_CloseWindow(*p);
                d2_DestroyElement(p[1]);
                p[0] = -1;
                p[1] = -1;
                p[2] = 0;
            }

        }

        d2_SetForm(dialogWindow, 2);
        d2_ClearPaintbox();
        d2_ClearWindowChildren(d2_CurrentWindowId, 1);

        edi = activeTab;
        if (edi == 1)
        {
            if (d2_PopulateOwnerBuildingList((int)subjectRecord, 0, 0) <= 0)
                io_AppendText((char*) (0x18f2), *subjectRecord);
        }
        else if (edi == 2)
        {
            r = d2_PopulateKreditCards((int)subjectRecord, 9, (int)arr, dialogWindow, edi);
            if (r == 0)
                io_AppendText((char*) (0x18f3), *subjectRecord);
        }

        }
        edi = activeTab;
        if (d2_DialogButtonAction != -1)
        {
            int eax = d2_CurrentElementId;
            if (eax == q1)
            {
                if (edi != 1)
                {
                    activeTab = 1;
                    refreshNeeded = 1;
                }
            }
            else if (eax == q2)
            {
                if (edi != 2)
                {
                    activeTab = 2;
                    refreshNeeded = 1;
                }
            }
        }

        if (io_RightButtonReleased != 0)
            d2_DialogCloseRequested = 1;

        if (main_RunFrameLoop(WEALTH_VA(0x5a6e90, 0x58bba0), 0x677c7) != 0)
            continue;

        for (i = 0; i < 9; i++)
        {
            p = &arr[i][0];
            if (*p != -1)
            {
                d2_CloseWindow(*p);
                d2_DestroyElement(p[1]);
                p[0] = -1;
                p[1] = -1;
                p[2] = 0;
            }
        }

        return d2_DestroyForm(dialogWindow);
    }

done:
    return 0;
}
