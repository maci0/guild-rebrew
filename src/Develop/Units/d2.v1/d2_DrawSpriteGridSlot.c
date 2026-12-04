#include <stdio.h>
#include <string.h>
extern char d2_DisplayCounters[];

int __cdecl d2_LockSurface(void*);
int __cdecl d3_UnlockSurfaceHandle(void*);
int __cdecl d2_SetClipRect(int, int, int, int);
void __cdecl d2_DrawShapeFrame(int, int, void*, int, unsigned char);
void __cdecl d2_DrawAnimSlotFrame(int, void*);
void __cdecl d2_SetCurrentFont(int);
int __cdecl d2_GetResourceData(int);
int __cdecl d2_DrawOrMeasureSpriteFrame(int, int, char*, char*, unsigned char, char, int);
void __cdecl d2_RenderWrappedText(int, int, int, int, void*, char*, int);
void __cdecl d2_AddSlotDirtyRect(int, int, int, int);

/* ADDRESS: GOLD 0x00476ca0 */
void __cdecl d2_DrawSpriteGridSlot(char* obj, int x, int y)
{
    int had_surface;
    int old_x;
    int old_y;
    int old_width;
    int old_height;
    int old_font;
    int selected;
    int index;
    int px;
    int py;
    int font;
    int* entry;
    int cur;
    char label[64];

    if (*(int*) 0x6ed9d4 != 0)
        return;
    had_surface = *(int*) (obj + 0x34);
    if (had_surface == 0 && d2_LockSurface(obj) == 0)
        return;
    old_y = *(int*) 0x6f045c;
    old_width = *(int*) 0x5fed5c;
    old_x = *(int*) 0x6f0458;
    old_height = *(int*) 0x5fed60;
    d2_SetClipRect(0, 0, *(int*) (obj + 4), *(int*) (obj + 8));
    if (*(int*) 0x5feba8 == -1) {
        d2_DrawShapeFrame(x, y, obj, *(int*) 0x6ed9cc, *(unsigned char*) 0x6ed9d0);
    } else {
        selected = *(int*) 0x5feba8;
        *(short*) (0xf8a52d + selected * 17) = (short) x;
        *(short*) (0xf8a52f + selected * 17) = (short) y;
        d2_DrawAnimSlotFrame(selected, obj);
    }
    old_font = *(int*) 0x5fe718;
    d2_SetCurrentFont(*(int*) 0x5fe73c + 1);
    index = 0;
    for (cur = (int) d2_DisplayCounters; cur < ((int) d2_DisplayCounters + 0x48); cur += 12) {
        entry = (int*) cur;
        if (*entry == -1)
            continue;
        px = x + *(short*) (*(int*) 0x6ed918 + *(int*) 0x5fe750 * 0x54 + 0x50) + index % 3 * 26;
        py = (*(int*) 0xf8f084 + 26) * (index / 3) + y;
        font = d2_GetResourceData(*entry);
        if (d2_DrawOrMeasureSpriteFrame(px, py, obj, (char*) font, *(unsigned char*) 0x6ed98c, -2, 0)) {
            if (*entry >= 0xdf && *entry < 0x3bb) {
                if (entry[1] == -1)
                    strcpy(label, *(char**) 0x143a51c);
                else
                    sprintf(label, (char*) 0x5fe7d0, entry[1]);
            } else
                sprintf(label, (char*) 0x5fe7d0, entry[1]);
            d2_RenderWrappedText(px - 8, py + 24, 0x28, *(int*) 0xf8f084, obj, label, 8);
        }
        index++;
    }
    d2_AddSlotDirtyRect(x, y, 128, 128);
    d2_SetCurrentFont(old_font);
    d2_SetClipRect(old_x, old_y, old_width, old_height);
    if (had_surface == 0)
        d3_UnlockSurfaceHandle(obj);
}
