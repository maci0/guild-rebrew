#include <string.h>
#include <stddef.h>

typedef struct {
    char *entity;
    int control;
    char unknown[8];
    int x, y;
    char rest[0x20];
} ITEM;

typedef struct {
    int enabled, size, field8, fieldc, kind, field14;
    char field18[4];
    unsigned short excluded[4];
    char remainder[0x2c];
} REQUEST;

typedef struct {
    char b[0x21c];
} REC;

typedef struct {
    char pad0[0x4c];
    int f4c;
    int f50;
    char pad54[0x1c0 - 0x54];
    int flags;
    char pad1c4[0x2e8 - 0x1c4];
    char *obj;
} CTRL;

extern unsigned short g_6f25b8;
extern REC g_770b80[];
extern int g_144a888, g_144a88c, g_144a89c, g_144a8a0;
extern int g_144a890[];
extern int g_6ed938;
extern char *g_6ed918;
extern char g_f8f128[];
extern CTRL *g_f8f080;
extern unsigned int g_6333cc;
extern char g_602548[];
extern int g_14673a0;
extern int g_6f22a0;
extern int g_f8a668;
extern int g_5fe710;
extern int g_5eed68, g_5eed6c;

void fcn_00521440(int, int, int);
int d2_LoadForm(int, int, char *);
void d2_SetOverlayAnimation(int, int);
void d2_CenterTopLevelWindows(int);
void d2_SetForm(int, int);
void d2_UpdateWindowSpriteBounds(int);
void d2_CreateButtonRow(int, int, int *, int, ...);
int gm_CountBuildingExtensions(char *);
int io_AppendText(char *, ...);
void d2_BuildPersonStatusDesc(ITEM *);
void fcn_005be500(int, int, int, int, ITEM *, int);
void d2_SetElementEnabledVisibility(int, int);
int amt_GetRoleLevel(int);
int d2_CheckActionBlocker(char *, int);
int io_FormatTextBuffer(char *, int, ...);
float gm_CalcSkillDuelScore(char *, char *, int);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_ModifyHealth(int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void he_ShowZigeunerGroupMessage(char *, int, char **);
void fcn_00521180(char *, int);
char *fcn_005c1280(REQUEST *, int, int, int);
int main_RunFrameLoop(void (*)(void *), int);
void d2_FreeWindowSlot(int);
void d3_EndCameraAndUiMode(void);
/* ADDRESS: GOLD 0x005d8730 */
void fcn_005d8730(void *arg)
{
    ITEM items[5];
    REQUEST request;
    int cache[5], buttons[2];
    char *selected[4];
    char text[0x800];
    char *p;
    int window, cost, count, i, n, j;
    int refresh;
    unsigned int last;

    refresh = 1;
    cost = 0;
    last = 0;
    memset(items, 0, sizeof(items));
    for (i = 0; i < 5; ++i) cache[i] = -1;
    if (g_770b80[g_6f25b8].b[0x1cc] & 8) {
        fcn_00521440(g_144a888, g_144a88c, 0);
        return;
    }
    window = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
    d2_SetOverlayAnimation(0, 0);
    d2_CenterTopLevelWindows(window);
    d2_SetForm(window, 0);
    d2_UpdateWindowSpriteBounds(g_6ed938);
    d2_SetForm(window, 1);
#define WINDOW_WIDTH (*(short *)(g_f8f128 + g_6ed938 * 964))
    items[0].x = (WINDOW_WIDTH - *(short *)(g_6ed918 + 0x1ebd8)) / 2;
    items[0].y = 30;
    items[1].x = (WINDOW_WIDTH - *(short *)(g_6ed918 + 0x1ebd8)) / 3 - 10;
    items[1].y = 125;
    items[2].x = (WINDOW_WIDTH - *(short *)(g_6ed918 + 0x1ebd8)) * 2 / 3 + 10;
    items[2].y = 125;
    items[3].x = (WINDOW_WIDTH - *(short *)(g_6ed918 + 0x1ebd8)) / 3 - 100;
    items[3].y = 220;
    items[4].x = (WINDOW_WIDTH - *(short *)(g_6ed918 + 0x1ebd8)) * 2 / 3 + 100;
#undef WINDOW_WIDTH
    items[4].y = 220;
    d2_SetForm(window, 3);
    d2_CreateButtonRow(g_6ed938, 0, buttons, 2, g_144a89c, g_144a8a0);
    do {
        if (refresh) {
            count = gm_CountBuildingExtensions(arg) + 1;
            last = g_6333cc;
            refresh = 0;
            d2_SetForm(window, 1);
            io_AppendText(g_602548);
            io_AppendText((char *)0x41b2);
            cost = 0;
            for (i = 0; i < 5; ++i) {
                if (i >= count) { items[i].entity = 0; cache[i] = -1; }
                d2_BuildPersonStatusDesc(&items[i]);
                fcn_005be500(items[i].x, items[i].y, g_6ed938, 0x54, &items[i], 1);
                if (i < count) {
                    d2_SetElementEnabledVisibility(items[i].control, 1);
                    g_f8f080[items[i].control].f4c = 1;
                    g_f8f080[items[i].control].flags = 3;
                    g_f8f080[items[i].control].obj = items[i].entity;
                    g_f8f080[items[i].control].f50 = 0;
                } else {
                    g_f8f080[items[i].control].f50 = 1;
                }
                cost += (items[i].entity && i) ? (amt_GetRoleLevel((unsigned char)items[i].entity[0x166]) / 3 + 2) : 0;
            }
            d2_SetForm(window, 2);
            io_AppendText(g_602548, cost);
            io_AppendText((char *)0x41b6, cost);
            d2_SetElementEnabledVisibility(buttons[0], items[0].entity != 0 && cost != 0);
        }
        if (g_14673a0) g_6f22a0 = 1;
        else if (g_f8a668 != -1) {
            if (g_5fe710 == buttons[0]) {
                if (d2_CheckActionBlocker(g_770b80[g_6f25b8].b, cost) == 1) {
                    p = items[0].entity;
                    io_FormatTextBuffer(text, 0x41bf, *(unsigned short *)p);
                    n = 0;
                    for (i = 1; i < 5; ++i) {
                        if (items[i].entity) {
                            j = 50 - (int)(gm_CalcSkillDuelScore(g_770b80[g_6f25b8].b, items[i].entity, 4) * -50.0f);
                            cm_RequestCopyEntityData(*(unsigned short *)items[0].entity, *(unsigned short *)items[i].entity, -j, 1);
                            selected[n++] = items[i].entity;
                        }
                    }
                    gm_ModifyHealth(*(int *)(g_770b80[g_6f25b8].b + 4), -cost);
                    cm_RequestChangeBits(*(int *)(g_770b80[g_6f25b8].b + 4), 0x1cc, 4, 8, 0);
                    he_ShowZigeunerGroupMessage(p, n, selected);
                    io_FormatTextBuffer(text, 0x41b9, 0x41b2);
                    fcn_00521180(text, 0);
                    g_6f22a0 = 1;
                }
            } else if (g_5fe710 == buttons[1]) g_6f22a0 = 1;
            else {
                for (i = 0; i < 5; ++i) {
                    if (g_5fe710 == items[i].control) {
                        memset(&request, 0, sizeof(request));
                        n = 0;
                        for (j = 0; j < 5; ++j) {
                            if (j != i) request.excluded[n++] = items[j].entity ? *(unsigned short *)items[j].entity : 0xffff;
                        }
                        request.field8 = g_5eed68; request.fieldc = g_5eed6c;
                        request.field14 = 2;
                        request.enabled = 1; request.size = 0x400;
                        request.kind = 6;
                        p = fcn_005c1280(&request, g_144a890[i != 0], 0, 0);
                        items[i].entity = p;
                        cache[i] = p ? *(int *)(p + 4) : -1;
                        refresh = 1;
                        break;
                    }
                }
            }
        } else if (g_6333cc > last + 140u) {
            for (i = 0; i < 5; ++i) {
                p = items[i].entity;
                if (p && (*(unsigned short *)p == 0xffff || *(int *)(p + 4) != cache[i])) {
                    items[i].entity = 0;
                    cache[i] = -1;
                }
            }
            refresh = 1;
        }
    } while (main_RunFrameLoop(fcn_005d8730, 0x677c7));
    d2_FreeWindowSlot(window);
    d3_EndCameraAndUiMode();
}
