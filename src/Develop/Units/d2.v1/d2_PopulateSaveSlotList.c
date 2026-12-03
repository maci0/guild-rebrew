#include <string.h>
#include <stdio.h>

typedef struct {
    unsigned char pad0[0x14];
    int state;
    unsigned char pad1[0x268];
    int font;
    unsigned char pad2[0x148];
} SaveListWindowSlot;

typedef struct {
    char pad0[4];
    int txt_id;
    int win_id;
    char used;
    char pad1[0x0c];
    char label[0x80];
    char title[0x187];
} SaveSlotItem;

typedef struct {
    char pad0[0x109];
    char filename[0x107];
} SaveFileRec;

extern int vfs_RootDir;
extern int d2_CurrentWindowId;
extern char *d2_Controls, *d2_CurrentWindow;
extern int ls_SaveVersion;
extern unsigned short ls_SavePreviewPixels[];
extern SaveListWindowSlot d2_WindowMetricsView[];
extern char *txt_TextEntries[];
int __cdecl vfs_ListFilesByExtension(char *, char *, void *);
int __cdecl vfs_Tfopen(char *, char *, int);
int __cdecl ls_LoadSavegameHeader(int, char *);
int __cdecl CloseVfsStream(int);
int __cdecl ls_AssignSavegameSlot(int, void *, int, void *);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_CreateChildWindow(int, int, int, int, int, int);
int __cdecl d2_ShowTxt(int, int, char *, int);
int __cdecl d2_SetElementFont(int, int);
int __cdecl d2_AddWindowBitmapElement(int, int, int, int, void *, int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl io_AppendText(char*, ...);

/* ADDRESS: GOLDTL 0x005e0140 */
/* ADDRESS: GOLDDE 0x005c16a0 */
void __cdecl d2_PopulateSaveSlotList(int a, int b, SaveSlotItem *items, SaveFileRec *records, char *path, int mode)
{
    int i, count, file, index, element, x;
    char header[0xfc], empty[0x210], text[64];

    memset(items, 0, 0x2100);
    for (i = 0; i < 16; i++) {
        items[i].txt_id = -1;
        items[i].win_id = -1;
    }
    count = vfs_ListFilesByExtension(path, ".SAV", records);
    if (count > 16) count = 16;
    for (i = 0; i < count; i++) {
        file = vfs_Tfopen(records[i].filename, "rb", vfs_RootDir);
        if (!file) continue;
        if (!ls_LoadSavegameHeader(file, header) || (header[4] & 2)) {
            CloseVfsStream(file);
            continue;
        }
        CloseVfsStream(file);
        index = ls_AssignSavegameSlot(16, items, (unsigned char)header[0x6d], &records[i]);
        if (index == -1) continue;
        d2_SetForm(a, b);
        element = d2_CreateChildWindow(0, (short)(index * 130), (short)(*(short *)((int)d2_CurrentWindow + 0xc) - 16), 0x82, 16, d2_CurrentWindowId);
        items[index].win_id = element;
        d2_WindowMetricsView[element].font = 0x54;
        element = d2_ShowTxt(0xa8, -2, header + 0x9c, d2_CurrentWindowId);
        items[index].txt_id = element;
        d2_SetElementFont(element, 0x53);
        strcpy(items[index].title, header + 0x9c);
        items[index].used = 1;
        if (ls_SaveVersion >= 0x10028) {
            for (x = 0; x < 120; x++) {
                ls_SavePreviewPixels[x * 160] = 0;
                ls_SavePreviewPixels[x * 160 + 159] = 0;
            }
            for (x = 0; x < 160; x++) {
                ls_SavePreviewPixels[x] = 0;
                ls_SavePreviewPixels[119 * 160 + x] = 0;
            }
            d2_AddWindowBitmapElement(0, 0, 160, 120, ls_SavePreviewPixels, d2_CurrentWindowId);
        }
        *(int *)(d2_Controls + items[index].txt_id * 0x2f4 + 0x5c) = 1;
        *(int *)(d2_Controls + items[index].txt_id * 0x2f4 + 0x18) = *(int *)((int)d2_CurrentWindow + 0xc) - 0xa0;
        *(int *)(d2_Controls + items[index].txt_id * 0x2f4 + 0x1d0) = 3;
        d2_CreateChildWindow(0xa4, 0x12, (short)(*(short *)((int)d2_CurrentWindow + 0xc) - 0xb0), 0x6e, 16, d2_CurrentWindowId);
        d2_WindowMetricsView[d2_CurrentWindowId].font = 0x54;
        d2_WindowMetricsView[d2_CurrentWindowId].state = 0;
        sprintf(text, "%i%c", *(int *)(header + 0x68), 0x11);
        io_AppendText((char*) (0x1cc5), header + 5, *(int *)(header + 0x32) + 0x578,
                      *(unsigned short *)(header + 0x36), *(int *)(header + 0x38) % 60);
        io_AppendText((char*) (0x1cc6), (header[0x6c] ? 0x11e : 0x114) + (unsigned char)header[0x62], header + 0x40,
                      (header[0x6c] ? 0x18f : 0x130) + (unsigned char)header[0x60],
                      (header[0x6c] ? 0x27b : 0x253) + (unsigned char)header[0x61], text,
                      txt_TextEntries[0x1c8c + *(int *)(header + 0x98)]);
    }
    memset(ls_SavePreviewPixels, 0, 0x9600);
    for (i = 0; i < 16; i++) {
        if (items[i].win_id != -1) continue;
        memset(empty, 0, sizeof(empty));
        sprintf(empty + 9, txt_TextEntries[0x1cc8], i);
        index = ls_AssignSavegameSlot(16, items, i, empty);
        if (index == -1) continue;
        d2_SetForm(a, b);
        items[index].used = 0;
        element = d2_CreateChildWindow(0, (short)(index * 130), (short)(*(short *)((int)d2_CurrentWindow + 0xc) - 16), 0x78, 16, d2_CurrentWindowId);
        items[index].win_id = element;
        d2_WindowMetricsView[element].font = 0x54;
        element = d2_ShowTxt(0xa8, 0, items[index].label, d2_CurrentWindowId);
        items[index].txt_id = element;
        d2_SetElementFont(element, 0x53);
        d2_AddWindowBitmapElement(0, 0, 160, 120, ls_SavePreviewPixels, d2_CurrentWindowId);
        d2_AddElementToWindow(0x3c, 0x20, 0x4fb, d2_CurrentWindowId);
        *(int *)(d2_Controls + items[index].txt_id * 0x2f4 + 0x5c) = 1;
        *(int *)(d2_Controls + items[index].txt_id * 0x2f4 + 0x18) = *(int *)((int)d2_CurrentWindow + 0xc) - 0xa0;
        *(int *)(d2_Controls + items[index].txt_id * 0x2f4 + 0x1d0) = 3;
        d2_CreateChildWindow(0xa4, 0x18, (short)(*(short *)((int)d2_CurrentWindow + 0xc) - 0xb0), 0x60, 16, d2_CurrentWindowId);
        d2_WindowMetricsView[d2_CurrentWindowId].font = 0x54;
        io_AppendText((char*) (0x1cc7));
    }
}
