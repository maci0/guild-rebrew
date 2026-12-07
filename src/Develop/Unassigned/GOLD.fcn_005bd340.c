extern int g_6ed938;
extern char *d2_Controls;

int __cdecl d2_ShowTxt(int a, int b, int c, int d);
void __cdecl d2_AssignElementFont(int a, int b);
/* ADDRESS: GOLD 0x005bd340 */
void __cdecl d2_ShowTxtLeftAligned(int param_1, int param_2, int param_3, unsigned short param_4, int param_5)
{
    int element;

    element = d2_ShowTxt(param_2, param_3, param_1, g_6ed938);
    *(int *)(((unsigned char*) d2_Controls) + element * 0x2ec + 0x60) = 0;
    *(unsigned short *)(((unsigned char*) d2_Controls) + element * 0x2ec + 0x14) = param_4;
    d2_AssignElementFont(element, param_5);
}
