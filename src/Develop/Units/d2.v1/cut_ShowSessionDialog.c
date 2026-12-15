extern int *g_77255c;
extern int g_772514;
extern int g_68bfb8;
extern int g_100f1dc;
extern int g_67d370;
extern int g_774654;

int amt_FindOfficeSlotByKey(char *key, void *out);
int amt_GetRoleTemplate(int role, void *out);
int amt_CollectOfficeCandidates(int key, int max, void *out);
char *gm_LookupEntityRecordById(int id);
int ai_SelectOfficeCandidate(char *a0, int a1, int *entityIds, void *out);
int d2_LoadForm(int x, int y, char *name);
void d2_CenterForm(int form, int flags);
void d2_SetForm(int form, int flag);
int io_AppendText(char *fmt, ...);
int d2_GetWindowListItem(int form, int a, int b);
int d2_AddWindowValueGauge(int x, int y, int len, int val, int max, int res, int flags, int id);
int d2_UpdateProgressBar(int h, int total, int reset);
int main_RunFrameLoop(void *callback, int flags);
void d2_DestroyForm(int form);
/* ADDRESS: GOLDTL 0x004dc3a0 */
/* ADDRESS: GOLDDE 0x004c8e70 */
int cut_ShowSessionDialog(char *a0, unsigned short *a1, int *entityIds, int *a3)
{
    char info[0x18];
    char buf[24];
    void *ents[4];
    int handles[4];
    int ret;
    int n;
    int i;
    int found;
    int gui;
    int result;

    *a3 = 0;
    if (amt_FindOfficeSlotByKey(a0, info) == 0) {
        return -1;
    }
    if (amt_GetRoleTemplate(*(int *)(info + 8) & 0xff, buf) == 0) {
        return -1;
    }
    n = amt_CollectOfficeCandidates(*(int *)(info + 8) & 0xff, 2, ents);
    i = 0;
    found = 0;
    for (; i < 4; i++) {
        char *e;

        e = gm_LookupEntityRecordById(entityIds[i]);
        if (e != 0) {
            ents[found] = e;
            found++;
        }
    }
    if (found == 0) {
        return -1;
    }
    result = ai_SelectOfficeCandidate(a0, (int)a1, entityIds, &ret);
    gui = d2_LoadForm(0, 0, "cutscenes\\sitzungen");
    d2_CenterForm(gui, 1);
    d2_SetForm(gui, 0);
    if (n < 2) {
        io_AppendText((char *)0x12dc, a1[0], a1[0], (*(int *)(info + 8) & 0xff) + 0x253);
    } else {
        io_AppendText((char *)0x12dd, a1[0], a1[0], (*(int *)(info + 8) & 0xff) + 0x253);
    }
    for (i = 0; i < found; i++) {
        handles[i] = d2_GetWindowListItem(gui, 0,
            io_AppendText("%ia[%1N3]$A", *(unsigned short *)ents[i]));
    }
    for (i = found; i < 4; i++) {
        handles[i] = -1;
    }
    n = d2_AddWindowValueGauge((g_77255c[3] - 300) / 2 - 8, 8, 300, 0, 100, 0x75, 0x42, g_772514);
    d2_UpdateProgressBar(n, 0x5dc, 1);
    g_100f1dc = -1;
    while (main_RunFrameLoop((void *)0x4dc230, g_68bfb8) != 0) {
        if (d2_UpdateProgressBar(n, 0, 0) == 0) {
            g_774654 = 1;
        } else if (g_100f1dc != -1) {
            for (i = 0; i < found; i++) {
                if (g_67d370 == handles[i]) {
                    result = *(int *)((char *)ents[i] + 4);
                    g_774654 = 1;
                    break;
                }
            }
        }
    }
    d2_DestroyForm(gui);
    return result;
}
