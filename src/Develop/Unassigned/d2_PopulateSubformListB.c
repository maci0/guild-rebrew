typedef struct {
    short field_00;
    char  pad_02[0x23e];
    int   field_240;
    char  pad_244[0x18];
    int   field_25c;
    char  pad_260[0x164];
} SubformRow;

extern short g_f8f128[];
extern int d2_CurrentWindowId;
extern int g_143fc50;
extern int g_143fc54[];

int d2_ClearAndScrollSubform(int, int, int);
int d2_ShowCenteredTxt(int, int, int, int, int);
int d2_DrawPersonCard(int, int, int, int, int *, int);
int d2_ShowRightAlignedTxt(int, int, int, int, int);
void d2_EnableDialogItems(unsigned int, int);
/* ADDRESS: GOLD 0x005c06a0 */
int d2_PopulateSubformListB(int param_1, int param_2, int param_3, unsigned int param_4, int param_5)
{
    int result;

    if (param_4 == 0)
        return 0;

    result = d2_ClearAndScrollSubform(param_1, param_2, param_3);

    d2_ShowCenteredTxt(g_143fc50,
                 (int)((SubformRow*) g_f8f128)[d2_CurrentWindowId].field_00 / 2,
                 8,
                 ((int)((SubformRow*) g_f8f128)[d2_CurrentWindowId].field_00 / 2) * 2,
                 0x55);

    if (param_4 > 0) {
        int y;
        int *p;
        unsigned int n;

        y = 0x28;
        p = (int *)(param_5 + 0x14);
        n = param_4;

        do {
            p[-1] = 0x4b;
            *p = y;
            d2_DrawPersonCard(0x4b, y, d2_CurrentWindowId, 0x56, p - 5, 1);
            d2_ShowRightAlignedTxt(g_143fc54[p[6]], 0x14a, y + 0x1e, 0xc8, 0x55);
            y += 0x70;
            p += 0xe;
        } while (--n);
    }

    d2_EnableDialogItems(param_4, param_5);

    ((SubformRow*) g_f8f128)[d2_CurrentWindowId].field_240 = result;
    ((SubformRow*) g_f8f128)[d2_CurrentWindowId].field_25c = 0x70;

    return 1;
}
