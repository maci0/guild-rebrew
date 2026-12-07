extern char g_62dbc8[];
extern int g_6ed938;
typedef struct {
    char pad_00[0x48];
    int flag_48;
    int flag_4c;
    char pad_50[0x174];
    int width;
    char pad_1c8[4];
    int height;
    int style;
    char pad_1d4[0x118];
} Control;

extern char *d2_Controls;
extern char *g_1441500[];
extern int g_14673a0;
extern char io_LastKeyScancode;
extern int g_6f22a0;

extern int __cdecl d2_LoadForm(int, int, char *);
extern void __cdecl d2_CenterTopLevelWindows(int);
extern int __cdecl d2_SetForm(int, int);
extern int __cdecl d2_AddElementToWindow(short, short, int, int);
extern void __cdecl d2_AssignElementFont(int, int);
extern void __cdecl d2_SetControlText(int, char *);
extern int __cdecl d2_TestTutorialFlag0x6f263c(int);
extern void __cdecl d2_SetElementValue(int, int);
extern int __cdecl main_RunFrameLoop(void (__cdecl *)(void), int);
extern int __cdecl d2_GetControlValue(int);
extern void __cdecl d2_ToggleMessageFilterFlag(int, int);
extern void __cdecl d2_FreeWindowSlot(int);

/* ADDRESS: GOLD 0x005d8060 */
void __cdecl d2_ShowTutorialOptionsDialog(void)
{
    int window;
    int i;
    int control;
    int slots[16];

    window = d2_LoadForm(0, 0, g_62dbc8);
    d2_CenterTopLevelWindows(window);
    d2_SetForm(window, 2);
    i = 0;
    do {
        control = d2_AddElementToWindow(8, (short)(i * 28 + 10),
                                        i + 0x605, g_6ed938);
        slots[i] = control;
        ((Control*) d2_Controls)[control].flag_48 = 1;
        ((Control*) d2_Controls)[control].flag_4c = 1;
        d2_AssignElementFont(control, 0x55);
        d2_SetControlText(control, g_1441500[i]);
        ((Control*) d2_Controls)[control].width = 0x78;
        ((Control*) d2_Controls)[control].height = 0x1e;
        ((Control*) d2_Controls)[control].style = 3;
        d2_SetElementValue(control, d2_TestTutorialFlag0x6f263c(i + 0x605) == 0);
        ++i;
    } while (i < 9);

    while (main_RunFrameLoop(d2_ShowTutorialOptionsDialog, 0x677c7) != 0) {
        if (g_14673a0 != 0 || io_LastKeyScancode == 1) {
            g_6f22a0 = 1;
            i = 0;
            do {
                d2_ToggleMessageFilterFlag(i + 0x605, d2_GetControlValue(slots[i]) == 0);
                ++i;
            } while (i < 9);
        }
    }
    d2_FreeWindowSlot(window);
}
