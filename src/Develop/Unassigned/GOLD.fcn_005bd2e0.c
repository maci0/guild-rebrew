extern int g_6ed938;
extern char *d2_Controls;

int __cdecl d2_ShowTxt(int, int, int, int);
void __cdecl d2_AssignElementFont(int, int);
/* ADDRESS: GOLD 0x005bd2e0 */
void __cdecl d2_ShowRightAlignedTxt(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int index;

    index = d2_ShowTxt(param_2 - param_4, param_3, param_1, g_6ed938);
    *(int *)(((unsigned char*) d2_Controls) + index * 0x2ec + 0x60) = 1;
    *(short *)(((unsigned char*) d2_Controls) + index * 0x2ec + 0x14) = (short)param_4;
    d2_AssignElementFont(index, param_5);
}
