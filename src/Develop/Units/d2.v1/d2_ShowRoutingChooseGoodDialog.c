typedef struct Control {
    unsigned char pad_0[0x4c];
    int f_4c;
    unsigned char pad_50[0x6c];
    char name[0x104];
    int f_1c0;
    unsigned char pad_1c4[8];
    int f_1cc;
    int f_1d0;
    int f_1d4;
    unsigned char pad_1d8[0x114];
} Control;
extern unsigned char *g_7e3f30;
extern int d2_CurrentWindowId;
extern Control *d2_Controls;
extern int g_889400[];
extern unsigned short gm_CollectedTradeItemCount;
extern char *g_143c860[];
extern int io_RightButtonReleased;
extern int d2_DialogCloseRequested;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
int d2_LoadForm(short x, short y, char *name);
void d2_CenterDialogWindows(int k);
int d2_SetForm(int k, int i);
int io_AppendText(char *format_selector, ...);
int d2_GetWindowListItem(int group, int item, int index);
unsigned short *gm_QueryEntities(int container_id, int arg_count, ...);
int d2_AddElementToWindow(short x, short y, int image, int window);
void *gm_NextEntityQueryMatch(void);
int gm_CollectTradeItemsByKind(unsigned char *p);
int sprintf(char *buffer, const char *format, ...);
int main_RunFrameLoop(int a0, unsigned int flags);
void d2_DestroyForm(int index);
void io_ClearInputState(void);
/* ADDRESS: GOLDTL 0x004be560 */
/* ADDRESS: GOLDDETL 0x004ac0e0 */
/* ADDRESS: GOLDDE 0x004bdcd0 */
/* ADDRESS: GOLD 0x004bdcd0 */
unsigned int d2_ShowRoutingChooseGoodDialog(unsigned char *building, int a1, unsigned int a2)
{
    unsigned char *src;
    int k;
    unsigned short *q;
    unsigned short *e;
    int t;
    int n;
    int i;
    unsigned int ret;
    int items[10];
    ret = a2;
    src = g_7e3f30 + (unsigned char)*building * 0x24d;
    k = d2_LoadForm(0, 0, "misc\\routing_choose_good_enhanced");
    d2_CenterDialogWindows(k);
    d2_SetForm(k, 4);
    d2_GetWindowListItem(k, 4, io_AppendText((char *)0x7d));
    d2_SetForm(k, 2);
    if (*src == 0x1c) {
        q = gm_QueryEntities(*(int *)(building + 0x5d), 2, 0, 0x1dc, 6);
        n = 0;
        if (q) {
        e = gm_QueryEntities(*(int *)((unsigned char *)q + 0x14), 1, 5);
        while (e) {
            if (*(int *)((unsigned char *)e + 0xe) > 1) {
                t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, *e + 0xdf, d2_CurrentWindowId);
                items[n] = t;
                d2_Controls[t].f_4c = 1;
                d2_Controls[t].f_1c0 = 3;
                d2_Controls[t].f_1d4 = 0x525;
                g_889400[n] = *e;
                n++;
            }
            e = (unsigned short *)gm_NextEntityQueryMatch();
        }
        }
        gm_CollectedTradeItemCount = n;
    } else if (*src == 9) {
        q = gm_QueryEntities(*(int *)(building + 0x5d), 2, 0, 0x116, 6);
        n = 0;
        if (q) {
        e = gm_QueryEntities(*(int *)((unsigned char *)q + 0x14), 1, 5);
        while (e) {
            if (*(int *)((unsigned char *)e + 0xe) >= 1) {
                t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, *e + 0xdf, d2_CurrentWindowId);
                items[n] = t;
                d2_Controls[t].f_4c = 1;
                d2_Controls[t].f_1c0 = 3;
                d2_Controls[t].f_1d4 = 0x525;
                g_889400[n] = *e;
                n++;
            }
            e = (unsigned short *)gm_NextEntityQueryMatch();
        }
        }
        gm_CollectedTradeItemCount = n;
    } else {
        gm_CollectTradeItemsByKind(building);
        q = gm_QueryEntities(*(int *)(building + 0x5d), 2, 0, 0xff, 6);
        n = 0;
        for (i = 0; i < gm_CollectedTradeItemCount; i++) {
            e = gm_QueryEntities(*(int *)((unsigned char *)q + 0x14), 1, 0, g_889400[n]);
            if (e && *(int *)((unsigned char *)e + 0xe) > 1) {
                t = d2_AddElementToWindow((n % 4) * 0x40, (n / 4) * 0x40, g_889400[n] + 0xdf, d2_CurrentWindowId);
                items[n] = t;
                d2_Controls[t].f_4c = 1;
                d2_Controls[t].f_1c0 = 0x23;
                d2_Controls[t].f_1d4 = 0x525;
                d2_Controls[t].f_1cc = 4;
                d2_Controls[t].f_1d0 = 15;
                sprintf(d2_Controls[t].name, "%s", g_143c860[g_889400[n] * 2]);
                n++;
            }
        }
        gm_CollectedTradeItemCount = n;
    }
    g_889400[n] = 0;
    t = d2_AddElementToWindow((n % 4) * 0x40 + 7, (n / 4) * 0x40 + 7, 0x527, d2_CurrentWindowId);
    items[n] = t;
    d2_Controls[t].f_4c = 1;
    d2_Controls[t].f_1c0 = 3;
    while (main_RunFrameLoop(0x4bdcd0, 0x657c7)) {
        if (io_RightButtonReleased) {
            d2_DialogCloseRequested = 1;
        }
        if (d2_DialogButtonAction != -1) {
            for (t = 0; t < gm_CollectedTradeItemCount + 1; t++) {
                if (d2_CurrentElementId == items[t]) {
                    ret = g_889400[t];
                    d2_DialogCloseRequested = 1;
                    break;
                }
            }
        }
    }
    d2_DestroyForm(k);
    io_ClearInputState();
    return ret;
}
