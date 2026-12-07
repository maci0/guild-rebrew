typedef struct {
    char pad_000[0x14];
    short width;
    char pad_016[0x46];
    int value_5c;
    char pad_060[0x28c];
} D2_CONTROL_T;

extern int g_6ed938;
extern int g_6ed968;
extern int g_6ed96c;
extern int g_6ed970;
extern int g_6ed974;
extern int g_f8f148[];
extern char *d2_Controls;

void d2_SetCurrentFont(int font);
void d2_RenderWrappedText(int x, int y, int w, int h, int zero, int text, int flags);
void fcn_00476750(int a, int b, int c, int d);
int d2_ShowTxt(short x, short y, char *text, int window);
void d2_AssignElementFont(int elem, int font);

/* ADDRESS: GOLD 0x005bd210 */
void __cdecl d2_ShowCenteredTxt(int text, int x, int y, int w, int font)
{
    int r;

    d2_SetCurrentFont(font);
    if (g_f8f148[g_6ed938 * 241] != 0) {
        d2_RenderWrappedText(x - w / 2, y, w, 0x140, 0, text, 8);
        fcn_00476750(g_6ed970, g_6ed974, g_6ed968, g_6ed96c);
    }
    r = d2_ShowTxt(x - w / 2, y, (char *)text, g_6ed938);
    ((D2_CONTROL_T*) d2_Controls)[r].value_5c = 1;
    ((D2_CONTROL_T*) d2_Controls)[r].width = (short)w;
    d2_AssignElementFont(r, font);
}

/* ADDRESS: GOLD 0x005bd2e0 */
void __cdecl d2_ShowRightAlignedTxt(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int index;

    index = d2_ShowTxt(param_2 - param_4, param_3, param_1, g_6ed938);
    *(int *)(((unsigned char*) d2_Controls) + index * 0x2ec + 0x60) = 1;
    *(short *)(((unsigned char*) d2_Controls) + index * 0x2ec + 0x14) = (short)param_4;
    d2_AssignElementFont(index, param_5);
}

/* ADDRESS: GOLD 0x005bd340 */
void __cdecl d2_ShowTxtLeftAligned(int param_1, int param_2, int param_3, unsigned short param_4, int param_5)
{
    int element;

    element = d2_ShowTxt(param_2, param_3, param_1, g_6ed938);
    *(int *)(((unsigned char*) d2_Controls) + element * 0x2ec + 0x60) = 0;
    *(unsigned short *)(((unsigned char*) d2_Controls) + element * 0x2ec + 0x14) = param_4;
    d2_AssignElementFont(element, param_5);
}
