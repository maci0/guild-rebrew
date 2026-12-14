#include "Develop/Units/d3/d3_object.h"
#include <stdio.h>
#include <string.h>
extern char str_fmt_i[3];
extern char d2_DisplayCounters[];

int d2_LockSurface(void*);
int d2_SetClipRect(int, int, int, int);
void d2_DrawShapeFrame(int, int, void*, int, unsigned char);
void d2_DrawAnimSlotFrame(int, void*);
void d2_SetCurrentFont(int);
int d2_GetResourceData(int);
int d2_DrawOrMeasureSpriteFrame(int, int, char*, char*, unsigned char, char, int);
void d2_RenderWrappedText(int, int, int, int, void*, char*, int);
void d2_AddSlotDirtyRect(int, int, int, int);

/* ADDRESS: GOLD 0x00476ca0 */
void d2_DrawSpriteGridSlot(char* obj, int x, int y)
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
	char* cur;
	char label[64];

	if (*(int*) 0x6ed9d4 != 0) {
		return;
	}
	had_surface = *(int*) (obj + 0x34);
	if (had_surface == 0 && d2_LockSurface(obj) == 0) {
		return;
	}
	old_x = *(int*) 0x6f0458;
	old_y = *(int*) 0x6f045c;
	old_width = *(int*) 0x5fed5c;
	old_height = *(int*) 0x5fed60;
	d2_SetClipRect(0, 0, *(int*) (obj + 4), *(int*) (obj + 8));
	if (*(int*) 0x5feba8 == -1) {
		d2_DrawShapeFrame(x, y, obj, *(int*) 0x6ed9cc, *(unsigned char*) 0x6ed9d0);
	}
	else {
		index = *(int*) 0x5feba8;
		*(short*) (0xf8a52d + index * 17) = x;
		*(short*) (0xf8a52f + index * 17) = y;
		d2_DrawAnimSlotFrame(index, obj);
	}
	old_font = *(int*) 0x5fe718;
	d2_SetCurrentFont(*(int*) 0x5fe73c + 1);
	index = 0;
	cur = d2_DisplayCounters;
	for (;;) {
		entry = (int*) cur;
		if (*entry != -1) {
			px = x + *(short*) (*(int*) 0x6ed918 + *(int*) 0x5fe750 * 0x54 + 0x50) + index % 3 * 26;
			py = y + (*(int*) 0xf8f084 + 26) * (index / 3);
			if (d2_DrawOrMeasureSpriteFrame(
					px,
					py,
					obj,
					(char*) d2_GetResourceData(*entry),
					*(unsigned char*) 0x6ed98c,
					-2,
					0
				)) {
				font = entry[1];
				if (*entry >= 0xdf && *entry < 0x3bb && font == -1) {
					strcpy(label, *(char**) 0x143a51c);
				}
				else {
					sprintf(label, str_fmt_i, font);
				}
				d2_RenderWrappedText(px - 8, py + 24, 0x28, *(int*) 0xf8f084, obj, label, 8);
			}
			index++;
		}
		cur += 12;
		if ((int) cur >= 0xf8abc8) {
			break;
		}
	}
	d2_AddSlotDirtyRect(x, y, 128, 128);
	d2_SetCurrentFont(old_font);
	d2_SetClipRect(old_x, old_y, old_width, old_height);
	if (had_surface == 0) {
		d3_UnlockSurfaceHandle(obj);
	}
}
