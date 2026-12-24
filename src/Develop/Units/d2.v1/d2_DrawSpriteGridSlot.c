typedef struct {
	int key;
	int val;
	unsigned char unknown_08[4];
} DISPLAY_COUNTER;

extern int g_6ed9d4;
extern int g_6f045c;
extern int d2_ClipRight;
extern int g_6f0458;
extern int d2_ClipBottom;
extern int d2_OverlayAnimSlotId;
extern char* g_6ed9cc;
extern unsigned char g_6ed9d0;
extern int d2_DefaultFontId;
extern int d2_CurrentFont;
extern DISPLAY_COUNTER d2_DisplayCounters[];
extern int d2_MouseCursorResourceId;
extern char* g_6ed918;
extern int g_f8f084;
extern unsigned char g_6ed98c;
#include "Develop/Units/d2.v1/anim_slot.h"
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_LockSurface(char*);
void d2_SetClipRect(int, int, int, int);
int d2_DrawSpriteFromSet(int, int, int, char*, unsigned char);
void d2_DrawAnimSlotFrame(int, int);
int d2_UnlockSurface(void*);
int d2_SelectFont(int);
void* d2_GetResourceData(int);
int d2_DrawOrMeasureSpriteFrame(int, int, char*, char*, unsigned char, char, int);
int sprintf(char*, const char*, ...);
int d2_DrawWordWrappedText(int, int, int, int, char*, char*, int);
void d2_AddDirtyRect(int, int, int, int);
/* ADDRESS: GOLD 0x00476ca0 */
/* ADDRESS: GOLDDE 0x00476cb0 */
void d2_DrawSpriteGridSlot(char* obj, int x, int y)
{
	int had_surface;
	int old_x;
	int old_y;
	int old_width;
	int old_height;
	int old_font;
	int index;
	int px;
	int py;
	int font;
	char* resource;
	int* entry;
	char* cur;
	char label[64];

	if (g_6ed9d4 != 0) {
		return;
	}
	had_surface = *(int*) (obj + 0x34);
	if (had_surface == 0 && d2_LockSurface(obj) == 0) {
		return;
	}
	old_x = g_6f0458;
	old_y = g_6f045c;
	old_width = d2_ClipRight;
	old_height = d2_ClipBottom;
	d2_SetClipRect(0, 0, *(int*) (obj + 4), *(int*) (obj + 8));
	if (d2_OverlayAnimSlotId == -1) {
		d2_DrawSpriteFromSet(x, y, (int) obj, g_6ed9cc, g_6ed9d0);
	}
	else {
		d2_AnimationSlots[d2_OverlayAnimSlotId].x = x;
		d2_AnimationSlots[d2_OverlayAnimSlotId].y = y;
		d2_DrawAnimSlotFrame(d2_OverlayAnimSlotId, (int) obj);
	}
	old_font = d2_CurrentFont;
	d2_SelectFont(d2_DefaultFontId + 1);
	index = 0;
	cur = (char*) d2_DisplayCounters;
	for (;;) {
		entry = (int*) cur;
		if (*entry != -1) {
			px = x + *(short*) (g_6ed918 + d2_MouseCursorResourceId * 84 + 80) + index % 3 * 26;
			py = (g_f8f084 + 26) * (index / 3) + y;
			resource = (char*) d2_GetResourceData(*entry);
			if (d2_DrawOrMeasureSpriteFrame(px, py, obj, resource, g_6ed98c, -2, 0)) {
				font = entry[1];
				if (*entry >= 0xdf && *entry < 0x3bb) {
					if (font != -1) {
						sprintf(label, "%i", font);
					}
					else {
						char* src;
						char* s;
						char c;
						src = txt_TextEntries[215];
						s = src;
						do {
							c = *s;
							s[label - src] = c;
							s++;
						} while (c != '\0');
					}
				}
				else {
					sprintf(label, "%i", font);
				}
				d2_DrawWordWrappedText(px - 8, py + 24, 40, g_f8f084, obj, label, 8);
			}
			index++;
		}
		cur += 12;
		if ((int) cur >= ((int) &d2_DisplayCounters + 0x48)) {
			break;
		}
	}
	d2_AddDirtyRect(x, y, 128, 128);
	d2_SelectFont(old_font);
	d2_SetClipRect(old_x, old_y, old_width, old_height);
	if (had_surface == 0) {
		d2_UnlockSurface(obj);
	}
}
