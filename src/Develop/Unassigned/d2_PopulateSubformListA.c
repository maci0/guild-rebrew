extern int d2_CurrentWindowId;
extern char *g_143fc38;
extern int g_143fc3c[];
extern short g_f8f128[];
extern char g_f8f368[];
extern int g_f8f384[];

int d2_ClearAndScrollSubform(int, int, int);
void d2_EnableDialogItems(unsigned int, int *);
void io_FormatTextBuffer(char *, const char *, ...);
void d2_ShowCenteredTxt(char *, int, int, int, int);
int d2_DrawPersonCard(int, int, int, int, int *, int);
void d2_ShowRightAlignedTxt(int, int, int, int, int);
/* ADDRESS: GOLD 0x005c0530 */
int d2_PopulateSubformListA(int param_1, int param_2, int param_3, unsigned int param_4, int *param_5)
{
    char buf[256];
    int saved;
    int half;
    int dbl;
    int y;
    int *p;
    unsigned int i;

    if (param_4 == 0) {
        return 0;
    }
    saved = d2_ClearAndScrollSubform(param_1, param_2, param_3);
    half = *(short *)((char *)g_f8f128 + d2_CurrentWindowId * 0x3c4) / 2;
    io_FormatTextBuffer(buf, "%1N3", (int)*(unsigned short *)*param_5);
    dbl = half + half;
    d2_ShowCenteredTxt(buf, half, 8, dbl, 0x55);
    d2_ShowCenteredTxt(g_143fc38, half, 0x20, dbl, 0x55);
    io_FormatTextBuffer(buf, "%1N3", (int)*(unsigned short *)param_5[14]);
    d2_ShowCenteredTxt(buf, half, 0x38, dbl, 0x55);
    if (param_4 > 0) {
        y = 0x52;
        p = param_5 + 5;
        i = param_4;
        do {
            p[-1] = 0x4b;
            *p = y;
            d2_DrawPersonCard(0x4b, y, d2_CurrentWindowId, 0x56, p - 5, 1);
            d2_ShowRightAlignedTxt(g_143fc3c[p[6]], 0x14a, y + 0x1e, 0xc8, 0x55);
            y += 0x70;
            p += 14;
        } while (--i);
    }
    d2_EnableDialogItems(param_4, param_5);
    *(int *)(g_f8f368 + d2_CurrentWindowId * 0x3c4) = saved;
    *(int *)((char*) g_f8f384 + d2_CurrentWindowId * 0x3c4) = 0x70;
    return 1;
}
