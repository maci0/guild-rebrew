#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char gm_EntitySlotTable[];
extern char gm_LocalPlayerSlot[];
typedef unsigned char u8;
typedef unsigned short u16;

extern int io_RightButtonReleased;
#include "Develop/Units/d2.v1/client_dialog_state.h"

void* d2_LoadForm(int a, int b, char* name);
void d2_SetOverlayAnimation(int a, int b);
void d2_CenterDialogWindows(int dlg);
void d2_SetForm(int dlg, int a);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int dlg, int a, int b);
void d2_CreateGuiWindow(int a, int b, int c, int d);
void io_FormatTextBuffer(char* out, int id, ...);
int d2_ShowModalMessageBox(char* buf, int a);
int main_RunFrameLoop(void* fn, int msg);
int d2_DestroyForm(int dlg);
int d2_GetControlValue(int h);
int d2_CheckActionBlocker(void* tbl, int player);
int gm_CalcBecircenFavor(void* tbl, int a0, int player);
void cm_RequestCopyEntityData(int a, int b, int c, int d);

#if defined(REBREW_GOLD)
#define BECIRCEN_ACCEPT 0
#define BECIRCEN_FORM ((char*) 0x62d554)
extern char g_slot_table[];
void fcn_00521180(char* buf, int a);   /* GOLD 0x00521180: modal message box (unnamed) */
#else
#define BECIRCEN_ACCEPT 2
#define BECIRCEN_FORM "privillegien\\becircen"
#endif

/* ADDRESS: GOLDTL 0x005d6ea0 */
/* ADDRESS: GOLDDE 0x005b8700 */
/* ADDRESS: GOLD 0x005cac00 */
int d2_ShowBecircenDialog(unsigned short* target)
{
#if defined(REBREW_GOLD)
    int dlg;
    int wnd;
    char buf[0x100];
    int player;
    int result;
    int t;
    u8 v;

    result = 0;
    v = *(u8*) (g_slot_table + 540 * *(u16*) gm_LocalPlayerSlot + 9);
    if (v == *(u8*) ((char*) target + 9)) {
        if (v == 0)
            io_FormatTextBuffer(buf, 0x1db1, 0x1db2);
        else
            io_FormatTextBuffer(buf, 0x1db1, 0x1db3);
        fcn_00521180(buf, 0);
        return 0;
    }
    dlg = (int) d2_LoadForm(0, 0, BECIRCEN_FORM);
    d2_SetOverlayAnimation(0, 0);
    d2_CenterTopLevelWindows(dlg);
    d2_SetForm(dlg, 1);
    wnd = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1db4), *target, *target));
    d2_SetElementValue(wnd, 1, 5, 1);
    d2_DialogButtonAction = -1;
    for (;;) {
        if (d2_DialogButtonAction != -1) {
            if (d2_DialogButtonAction == BECIRCEN_ACCEPT) {
                player = d2_GetControlValue(wnd);
                if (d2_CheckActionBlocker((void*) (g_slot_table + 540 * *(u16*) gm_LocalPlayerSlot), player) != 0) {
                    t = gm_CalcBecircenFavor((void*) (g_slot_table + 540 * *(u16*) gm_LocalPlayerSlot), (int) target,
                                             player);
                    cm_RequestModifyHealth(*(int*) (g_slot_table + 540 * *(u16*) gm_LocalPlayerSlot + 4), -player);
                    cm_RequestCopyEntityData(*(int*) (g_slot_table + 540 * *(u16*) gm_LocalPlayerSlot + 4),
                                             *(int*) ((char*) target + 4), t, 1);
                    io_FormatTextBuffer(buf, 0x1db5, *target, *target);
                    fcn_00521180(buf, 0);
                    d2_DialogCloseRequested = 4;
                    result = 1;
                }
            } else if (d2_DialogButtonAction == 1) {
                d2_DialogCloseRequested = 2;
            }
        }
        if (io_RightButtonReleased != 0)
            d2_DialogCloseRequested = 1;
        if (main_RunFrameLoop((void*) d2_ShowBecircenDialog, 0x657c7) == 0)
            break;
    }
    d2_FreeWindowSlot(dlg);
    return result;
#else
    int entity = (int) target;
    int dlg;
    int wnd;
    char buf[0x100];
    int player;
    int result;
    int t;
    u8 v;

    result = 0;
    v = *(u8*) (((int) &gm_EntitySlotTable + 0x9) + 540 * *(u16*) &gm_LocalPlayerSlot);
    if (v == *(u8*) ((char*) entity + 9)) {
        if (v == 0)
            io_FormatTextBuffer(buf, 0x1db1, 0x1db2);
        else
            io_FormatTextBuffer(buf, 0x1db1, 0x1db3);
        d2_ShowModalMessageBox(buf, 0);
        return 0;
    }
    dlg = (int) d2_LoadForm(0, 0, BECIRCEN_FORM);
    d2_SetOverlayAnimation(0, 0);
    d2_CenterDialogWindows(dlg);
    d2_SetForm(dlg, 1);
    wnd = d2_GetWindowListItem(dlg, 1,
                       io_AppendText((char*) (0x1db4), *(u16*) entity, *(u16*) entity));
    d2_CreateGuiWindow(wnd, 1, 5, 1);
    d2_DialogButtonAction = -1;
    for (;;) {
        if (d2_DialogButtonAction != -1) {
            if (d2_DialogButtonAction == BECIRCEN_ACCEPT) {
                player = d2_GetControlValue(wnd);
                if (d2_CheckActionBlocker((void*) ((int) &gm_EntitySlotTable + 540 * *(u16*) &gm_LocalPlayerSlot),
                                 player) != 0) {
                    t = gm_CalcBecircenFavor((void*) ((int) &gm_EntitySlotTable +
                                              540 * *(u16*) &gm_LocalPlayerSlot),
                                     entity, player);
                    cm_RequestModifyHealth(*(int*) (((int) &gm_EntitySlotTable + 0x4) + 540 * *(u16*) &gm_LocalPlayerSlot),
                                 -player);
                    cm_RequestCopyEntityData(*(int*) (((int) &gm_EntitySlotTable + 0x4) +
                                          540 * *(u16*) &gm_LocalPlayerSlot),
                                 *(int*) ((char*) entity + 4), t, 1);
                    io_FormatTextBuffer(buf, 0x1db5, *(u16*) entity, *(u16*) entity);
                    d2_ShowModalMessageBox(buf, 0);
                    d2_DialogCloseRequested = 4;
                    result = 1;
                }
            } else if (d2_DialogButtonAction == 1) {
                d2_DialogCloseRequested = 2;
            }
        }
        if (io_RightButtonReleased != 0)
            d2_DialogCloseRequested = 1;
        if (main_RunFrameLoop((void*) d2_ShowBecircenDialog, 0x657c7) == 0)
            break;
    }
    d2_DestroyForm(dlg);
    return result;
#endif
}
