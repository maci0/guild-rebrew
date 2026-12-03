#include <string.h>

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

struct entry_s {
    unsigned char data[0x21c];
};

struct hand_s {
    unsigned char pad[0x16c];
    void* a16c;
    void* a170;
};

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x575360: addresses read from its body (D18) */
#define ADDR_6A96D8 0x65387c
#define ADDR_7F4CA0 0x79cd40
#define ADDR_85A228 0x8022c8
#define ADDR_7F4CA4 0x79cd44
#elif defined(REBREW_GOLD)
#define ADDR_6A96D8 0x62a5bc
#define ADDR_7F4CA0 0x770b80
#define ADDR_85A228 0x7d6108
#define ADDR_7F4CA4 0x770b84
#else
#define ADDR_6A96D8 0x6a96d8
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_85A228 0x85a228
#define ADDR_7F4CA4 0x7f4ca4
#endif
/* ADDRESS: GOLDTL 0x0058f6a0 */
/* ADDRESS: GOLDDE 0x00575360 */
void __cdecl d2_RunAlternLassenDialog(const unsigned char* entity)
{
    unsigned long query[20];
    char msg[0xf8];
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
    dlg = d2_LoadForm(0, 0, (char*) ADDR_6A96D8);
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
                r = d2_CheckActionBlocker(ADDR_7F4CA0 + word_774970 * 0x21c, 4);
                if (r == 0) {
                    denied = 1;
                }
                i = 0;
                pe = byte_7f4e28;
                do {
                    if (*pe != 0) {
                        found = (struct entry_s*) (ADDR_7F4CA0 + i * 0x21c);
                        break;
                    }
                    i++;
                    pe += 0x21c;
                } while ((int) pe < ADDR_85A228);
                if (denied == 0) {
                    if (found == 0) {
                        d2_ShowModalMessageBox((char*) dword_14b556c, 0);
                    } else {
                        memset(msg, 0, sizeof(msg));
                        msg[4] = 0x89;
                        msg[0x36] = 1;
                        *(int*) (msg + 0x64) = 4;
                        *(int*) (msg + 8) = *(int*) (ADDR_7F4CA4 + *(unsigned short*) (entity + 0x27) * 0x21c);
                        *(int*) (msg + 0xc) = *(int*) (entity + 1);
                        *(int*) (msg + 0x28) = dword_7f4c00;
                        *(int*) (msg + 0x30) = dword_7f4c08;
                        *(int*) (msg + 0x2c) = dword_7f4c04;
                        *(int*) (msg + 0x60) = *(int*) (found->data + 4);
                        *(int*) (msg + 0x38) = *(int*) (found->data + 4);
                        *(unsigned short*) (msg + 0x34) = word_7f4c0c;
                        *(int*) (msg + 0x5c) = *(int*) (hdl->pad + 4);
                        if (hdl->a170 != 0) {
                            *(int*) (msg + 0x58) = *(int*) ((char*) hdl->a170 + 1);
                        } else if (hdl->a16c != 0) {
                            *(int*) (msg + 0x58) = *(int*) ((char*) hdl->a16c + 1);
                        } else {
                            selected = -1;
                            f.mask = 0x7b4c4a0;
                            f.b = 0;
                            ai_FindEntityInFavorRange((unsigned short*) (ADDR_7F4CA0 + word_774970 * 0x21c),
                                0, f, 0, 100.0f, &selected);
                            *(int*) (msg + 0x58) = selected;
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
