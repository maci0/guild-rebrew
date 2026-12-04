#include <string.h>
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_89.h"
extern char str_Locations_Friedhof_Friedhof[28];
extern unsigned char g_entity_base[];
extern char gm_EntityIdField[];

extern int d2_AlternLassenTitleTextId;
extern int dword_100f1dc;
extern int dword_14ce8e0;
extern int dword_67d370;
extern unsigned short word_774970;
extern unsigned char byte_7f4e28[];
extern int dword_14b556c;
extern int dword_7f4c00;
extern int dword_7f4c04;
extern int dword_7f4c08;
extern unsigned short word_7f4c0c;
extern unsigned int dword_7e46ac;
extern int dword_774654;
extern int dword_772514;

extern int __cdecl d2_OpenTargetPicker(char*, int, int, void*);
extern void __cdecl d2_InitPlayerBar(int, char);
extern int __cdecl d2_LoadForm(int, int, char*);
extern void __cdecl d2_SetOverlayAnimation(int, int);
extern void __cdecl d2_CenterDialogWindows(int);
extern void __cdecl d2_SetForm(int, int);
extern void __cdecl d2_InitWindowBounds(int);
extern int __cdecl io_AppendText(int, ...);
extern int __cdecl d2_GetWindowListItem(int, int, int);
extern int __cdecl d2_CheckActionBlocker(int, int);
extern int __cdecl d2_ShowModalMessageBox(char*, int);
struct f8_s {
    int mask;
    int b;
};

extern int __cdecl ai_FindEntityInFavorRange(unsigned short*, int, struct f8_s, int, float, int*);
extern int __cdecl cm_SendCopyEntityData(char*);
extern int __cdecl sub_4c4450(int);
extern int __cdecl main_RunFrameLoop(int, int);
extern int __cdecl io_FormatTextBuffer(char*, int, ...);
extern void __cdecl d2_DestroyForm(int);
extern void __cdecl d2_RestoreHudAfterDialog(void);
extern void __cdecl sv_ClearObjectSelection(void);
extern void __cdecl d3_EndCameraAndUiMode(void);
extern char gm_EntitySlotTable[];

struct entry_s {
    unsigned char data[0x21c];
};

struct hand_s {
    unsigned char pad[0x16c];
    void* a16c;
    void* a170;
};

/* ADDRESS: GOLDTL 0x0058f6a0 */
/* ADDRESS: GOLDDE 0x00575360 */
void __cdecl d2_RunAlternLassenDialog(const unsigned char* entity)
{
    unsigned long query[20];
    char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;
    char text[0x1e0];
    struct hand_s* hdl;
    struct entry_s* found;
    int dlg;
    int ok;
    int cancel;
    int selected;
    int r;
    int i;
    int denied;
    unsigned char* pe;
    struct f8_s f;

    memset(query, 0, sizeof(query));
    memset(query + 7, 0xff, 8 * sizeof(*query));
    query[0] = 1;
    query[1] = 0x400;
    query[4] = 6;
    hdl = (struct hand_s*) d2_OpenTargetPicker((char*) query, d2_AlternLassenTitleTextId, 0, 0);
    if (hdl == 0) {
        d3_EndCameraAndUiMode();
        return;
    }
    d2_InitPlayerBar((int) entity, 0);
    dlg = d2_LoadForm(0, 0, str_Locations_Friedhof_Friedhof);
    d2_SetOverlayAnimation(0, 0);
    d2_CenterDialogWindows(dlg);
    d2_SetForm(dlg, 0);
    d2_InitWindowBounds(dword_772514);
    d2_SetForm(dlg, 1);
    io_AppendText(0x40a4, 0x40a3, *(unsigned short*) hdl, 4);
    d2_SetForm(dlg, 2);
    r = io_AppendText(0x40a5);
    ok = d2_GetWindowListItem(dlg, 2, r);
    cancel = d2_GetWindowListItem(dlg, 2, r + 1);
    dword_100f1dc = -1;
    do {
        if (dword_14ce8e0 != 0) {
            dword_774654 = 1;
        } else if (dword_100f1dc != -1) {
            if (dword_67d370 == ok) {
                denied = 0;
                found = 0;
                r = d2_CheckActionBlocker((int) gm_EntitySlotTable + word_774970 * 0x21c, 4);
                if (r == 0) {
                    denied = 1;
                }
                i = 0;
                pe = byte_7f4e28;
                do {
                    if (*pe != 0) {
                        found = (struct entry_s*) ((int) gm_EntitySlotTable + i * 0x21c);
                        break;
                    }
                    i++;
                    pe += 0x21c;
                } while ((int) pe < ((int) g_entity_base + 0x188));
                if (denied == 0) {
                    if (found == 0) {
                        d2_ShowModalMessageBox((char*) dword_14b556c, 0);
                    } else {
                        memset(msg, 0, sizeof(msg));
                        msg[4] = 0x89;
                        msg[0x36] = 1;
                        ((HE_MESSAGE_89*) msg)->f_64 = 4;
                        msg_record->f_8.s32 = *(int*) (gm_EntityIdField + *(unsigned short*) (entity + 0x27) * 0x21c);
                        msg_record->f_c = *(int*) (entity + 1);
                        msg_record->f_28 = dword_7f4c00;
                        msg_record->f_30 = dword_7f4c08;
                        msg_record->f_2c.s32 = dword_7f4c04;
                        ((HE_MESSAGE_89*) msg)->f_60 = *(int*) (found->data + 4);
                        msg_record->f_38 = *(int*) (found->data + 4);
                        msg_record->f_34.u16 = word_7f4c0c;
                        ((HE_MESSAGE_89*) msg)->f_5c = *(int*) (hdl->pad + 4);
                        if (hdl->a170 != 0) {
                            ((HE_MESSAGE_89*) msg)->f_58 = *(int*) ((char*) hdl->a170 + 1);
                        } else if (hdl->a16c != 0) {
                            ((HE_MESSAGE_89*) msg)->f_58 = *(int*) ((char*) hdl->a16c + 1);
                        } else {
                            selected = -1;
                            f.mask = 0x7b4c4a0;
                            f.b = 0;
                            ai_FindEntityInFavorRange((unsigned short*) ((int) gm_EntitySlotTable + word_774970 * 0x21c),
                                0, f, 0, 100.0f, &selected);
                            ((HE_MESSAGE_89*) msg)->f_58 = selected;
                        }
                        r = cm_SendCopyEntityData(msg);
                        while (r != -1 && sub_4c4450(r) == 0) {
                            main_RunFrameLoop(0, 0x20007);
                        }
                        dword_7e46ac = 0x677c7;
                        io_FormatTextBuffer(text, 0x40a7, *(unsigned short*) found->data);
                        d2_ShowModalMessageBox(text, 0);
                        dword_774654 = 1;
                    }
                }
            } else if (dword_67d370 == cancel) {
                dword_774654 = 1;
            }
        }
    } while (main_RunFrameLoop((int) d2_RunAlternLassenDialog, 0x677c7) != 0);
    d2_DestroyForm(dlg);
    d2_RestoreHudAfterDialog();
    sv_ClearObjectSelection();
    d3_EndCameraAndUiMode();
}
