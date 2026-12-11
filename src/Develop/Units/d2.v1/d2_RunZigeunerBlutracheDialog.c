#include <string.h>
#include <stddef.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* Private inferred views; only the accessed offsets and extents are known. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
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

typedef char item_size_check[sizeof(ITEM) == 0x38 ? 1 : -1];
typedef char item_control_check[offsetof(ITEM, control) == 4 ? 1 : -1];
typedef char item_position_check[offsetof(ITEM, x) == 0x10 && offsetof(ITEM, y) == 0x14 ? 1 : -1];
typedef char request_size_check[sizeof(REQUEST) == 0x50 ? 1 : -1];
typedef char request_excluded_check[offsetof(REQUEST, excluded) == 0x1c ? 1 : -1];

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d3/d3_object.h"
extern int d2_CurrentWindowId, io_RightButtonReleased;
#ifdef REBREW_GOLD
#include "Develop/Units/vfs/txt_text_entries.h"
#define g_14b59e8 ((int) txt_TextEntries[0x41b2])
#define g_14b59ec ((int) txt_TextEntries[0x41b3])
#define g_14b59f0 (&txt_TextEntries[0x41b4])
#define g_14b59fc ((int) txt_TextEntries[0x41b7])
#define g_14b5a00 ((int) txt_TextEntries[0x41b8])
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_InitWindowBounds d2_UpdateWindowSpriteBounds
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#define d2_DestroyForm d2_FreeWindowSlot
#else
extern int g_14b59e8, g_14b59ec, g_14b59fc, g_14b5a00;
extern char *g_14b59f0[2];
#endif
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction, d2_CurrentElementId, gm_TargetPersonTypeMask, gm_TargetPersonFilter;
extern volatile unsigned int gm_GameTicks;
#ifndef REBREW_GOLD
extern char *d2_FileObjTable, *d2_Controls;
#endif
extern char d2_WindowMetricsView[], str_dollar_C[];

void d2_ShowGreenMessageBox(int, int, int);
int d2_LoadForm(int, int, char *);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_CreateButtonRow(int, int, int *, int, ...);
int gm_CountBuildingExtensions(char *);
int io_AppendText(char*, ...);
void d2_BuildPersonStatusDesc(ITEM *);
void d2_DrawPersonCard(int, int, int, int, ITEM *, int);
void d2_SetElementEnabled(int, int);
int amt_GetRoleLevel(int);
int d2_CheckActionBlocker(char *, int);
int io_FormatTextBuffer(char *, int, ...);
float gm_CalcSkillDuelScore(char *, char *, int);
void cm_RequestCopyEntityData(int, int, int, int);
void gm_ModifyHealth(int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void he_ShowZigeunerGroupMessage(unsigned short *, int, char **);
void d2_ShowModalMessageBox(char *, int);
char *d2_OpenTargetPicker(REQUEST *, char *, int, int);
int main_RunFrameLoop(void (*)(void *), int);
void d2_DestroyForm(int);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x005e53b0 */
/* ADDRESS: GOLDDE 0x005c6670 */
/* ADDRESS: GOLD 0x005d8730 */
void d2_RunZigeunerBlutracheDialog(void *arg)
{
    ITEM items[5];
    REQUEST request;
    int cache[5], buttons[2];
    char *selected[4];
    char text[0x800];
    char *house, *p;
    int window, cost, count, i, n, j;
    int refresh;
    unsigned int last;

    refresh = 1;
    cost = 0;
    last = 0;
    memset(items, 0, sizeof(items));
    for (i = 0; i < 5; ++i) cache[i] = -1;
    house = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot];
    if (house[0x1cc] & 8) {
        d2_ShowGreenMessageBox(g_14b59e8, g_14b59ec, 0);
        return;
    }
    window = d2_LoadForm(0, 0, "Locations\\zigeuner\\blutrache");
    d2_SetOverlayAnimation(0, 0);
    d2_CenterDialogWindows(window);
    d2_SetForm(window, 0);
    d2_InitWindowBounds(d2_CurrentWindowId);
    d2_SetForm(window, 1);
#ifdef REBREW_GOLD
#define WINDOW_WIDTH (*(short *)(d2_WindowMetricsView + d2_CurrentWindowId * 964))
#else
#define WINDOW_WIDTH (*(int *)(d2_WindowMetricsView + d2_CurrentWindowId * 972))
#endif
    items[0].x = (WINDOW_WIDTH - *(short *)(d2_FileObjTable + 0x1ebd8)) / 2;
    items[0].y = 30;
    items[1].x = (WINDOW_WIDTH - *(short *)(d2_FileObjTable + 0x1ebd8)) / 3 - 10;
    items[1].y = 125;
    items[2].x = (WINDOW_WIDTH - *(short *)(d2_FileObjTable + 0x1ebd8)) * 2 / 3 + 10;
    items[2].y = 125;
    items[3].x = (WINDOW_WIDTH - *(short *)(d2_FileObjTable + 0x1ebd8)) / 3 - 100;
    items[3].y = 220;
    items[4].x = (WINDOW_WIDTH - *(short *)(d2_FileObjTable + 0x1ebd8)) * 2 / 3 + 100;
#undef WINDOW_WIDTH
    items[4].y = 220;
    d2_SetForm(window, 3);
    d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 2, g_14b59fc, g_14b5a00);
    do {
        if (refresh) {
            count = gm_CountBuildingExtensions(arg) + 1;
            last = gm_GameTicks;
            refresh = 0;
            d2_SetForm(window, 1);
            io_AppendText((char*) ((int)str_dollar_C));
            io_AppendText((char*) (0x41b2));
            cost = 0;
            for (i = 0; i < 5; ++i) {
                if (i >= count) { items[i].entity = 0; cache[i] = -1; }
                d2_BuildPersonStatusDesc(&items[i]);
                d2_DrawPersonCard(items[i].x, items[i].y, d2_CurrentWindowId, 0x54, &items[i], 1);
                if (i < count) {
                    d2_SetElementEnabled(items[i].control, 1);
#ifdef REBREW_GOLD
                    d2_Controls[items[i].control].f4c = 1;
                    d2_Controls[items[i].control].flags = 3;
                    *(char**) ((char*) &d2_Controls[items[i].control] + 0x2e8) = items[i].entity;
                    *(int*) ((char*) &d2_Controls[items[i].control] + 0x50) = 0;
                } else {
                    *(int*) ((char*) &d2_Controls[items[i].control] + 0x50) = 1;
#else
                    ((D2_CONTROL_TL*) d2_Controls)[items[i].control].value_05c = 1;
                    ((D2_CONTROL_TL*) d2_Controls)[items[i].control].flags_1d0 = 3;
                    *(char**) (&((D2_CONTROL_TL*) d2_Controls)[items[i].control].associated_object) = items[i].entity;
                    ((D2_CONTROL_TL*) d2_Controls)[items[i].control].value_060 = 0;
                } else {
                    ((D2_CONTROL_TL*) d2_Controls)[items[i].control].value_060 = 1;
#endif
                }
                cost += (items[i].entity && i) ? (amt_GetRoleLevel((unsigned char)items[i].entity[0x166]) / 3 + 2) : 0;
            }
            d2_SetForm(window, 2);
            io_AppendText((char*) ((int)str_dollar_C), cost);
            io_AppendText((char*) (0x41b6), cost);
            d2_SetElementEnabled(buttons[0], items[0].entity != 0 && cost != 0);
        }
        if (io_RightButtonReleased) d2_DialogCloseRequested = 1;
        else if (d2_DialogButtonAction != -1) {
            if (d2_CurrentElementId == buttons[0]) {
                if (d2_CheckActionBlocker((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], cost) == 1) {
                    p = items[0].entity;
                    io_FormatTextBuffer(text, 0x41bf, ((ENTITY_SLOT*) p)->entity_index.u16);
                    n = 0;
                    for (i = 1; i < 5; ++i) {
                        if (items[i].entity) {
                            j = 50 - (int)(gm_CalcSkillDuelScore((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot], items[i].entity, 4) * -50.0f);
                            cm_RequestCopyEntityData(*(unsigned short *)items[0].entity, *(unsigned short *)items[i].entity, -j, 1);
                            selected[n++] = items[i].entity;
                        }
                    }
                    gm_ModifyHealth(*(int *)((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot] + 4), -cost);
                    cm_RequestChangeBits(*(int *)((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[gm_LocalPlayerSlot] + 4), 0x1cc, 4, 8, 0);
                    he_ShowZigeunerGroupMessage((unsigned short *)p, n, selected);
                    io_FormatTextBuffer(text, 0x41b9, 0x41b2);
                    d2_ShowModalMessageBox(text, 0);
                    d2_DialogCloseRequested = 1;
                }
            } else if (d2_CurrentElementId == buttons[1]) d2_DialogCloseRequested = 1;
            else {
                for (i = 0; i < 5; ++i) {
                    if (d2_CurrentElementId == items[i].control) {
                        memset(&request, 0, sizeof(request));
                        n = 0;
                        for (j = 0; j < 5; ++j) {
                            if (j != i) request.excluded[n++] = items[j].entity ? *(unsigned short *)items[j].entity : 0xffff;
                        }
                        request.field8 = gm_TargetPersonTypeMask; request.fieldc = gm_TargetPersonFilter;
                        request.field14 = 2;
                        request.enabled = 1; request.size = 0x400;
                        request.kind = 6;
                        p = d2_OpenTargetPicker(&request, g_14b59f0[i != 0], 0, 0);
                        items[i].entity = p;
                        cache[i] = p ? ((ENTITY_SLOT*) p)->entity_id.s32 : -1;
                        refresh = 1;
                        break;
                    }
                }
            }
        } else if (gm_GameTicks > last + 140u) {
            for (i = 0; i < 5; ++i) {
                p = items[i].entity;
                if (p && (((ENTITY_SLOT*) p)->entity_index.u16 == 0xffff || ((ENTITY_SLOT*) p)->entity_id.s32 != cache[i])) {
                    items[i].entity = 0;
                    cache[i] = -1;
                }
            }
            refresh = 1;
        }
    } while (main_RunFrameLoop(d2_RunZigeunerBlutracheDialog, 0x677c7));
    d2_DestroyForm(window);
    d3_EndCameraAndUiMode();
}
