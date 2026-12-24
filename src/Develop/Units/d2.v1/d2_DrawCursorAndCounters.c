/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* SIZE 0xc */
typedef struct {
	int id;
	int value;
	int p8;
} Item;

/* SIZE 0x14 */
typedef struct {
	char p0[0xe];
	short x;
	short y;
	char p12[2];
} Slot;

/* SIZE 0x54 */
typedef struct {
	char p0[0x50];
	short x50;
	char p52[2];
} Cls;

/* SIZE 0xc */
typedef struct {
	char p0[4];
	int w;
	int h;
} Ctx;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_OverlayAnimSlotId;
extern char* d2_CursorShapeBank;
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Anim_100e7a0 d2_AnimationSlots[0x30];

extern int d2_MouseCursorResourceId;
extern int d2_ResourceOffset;
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_SetClipRect(int, int, int, int);
void d2_DrawSpriteFromSet(int, int, Ctx*, int, int);
void d2_DrawAnimationSlot(int, Ctx*);
void d2_SelectFont(int);
int d2_GetResourceData(int);
int d2_DrawScaledSpriteQuad(int, int, Ctx*, int, int, float, int);
void d2_DrawWordWrappedText(int, int, int, int, Ctx*, char*, int);

/* ADDRESS: GOLDTL 0x00473800 */
/* ADDRESS: GOLDDETL 0x00466500 */
void d2_DrawCursorAndCounters(Ctx* c, int x, int y)
{
	Item* p;
	int old;
	int y1;
	int x1;
	int y0;
	int x0;
	char buf[0x40];
	int k;
	int i;
	int px;
	int py;
	int h;
	int id;
	int v;

	if (d2_SuppressOverlay != 0) {
		return;
	}
	x0 = d2_ClipLeft;
	y0 = d2_ClipTop;
	x1 = d2_ClipRight;
	y1 = d2_ClipBottom;
	d2_SetClipRect(0, 0, c->w, c->h);
	if (d2_OverlayAnimSlotId == -1) {
		d2_DrawSpriteFromSet(x, y, c, (*(int*) &d2_CursorShapeBank), (*(int*) &d2_CursorStateId) & 0xffff);
	}
	else {
		((Slot*) d2_AnimationSlots)[d2_OverlayAnimSlotId].x = x;
		((Slot*) d2_AnimationSlots)[d2_OverlayAnimSlotId].y = y;
		d2_DrawAnimationSlot(d2_OverlayAnimSlotId, c);
	}
	old = d2_CurrentFont;
	d2_SelectFont(d2_DefaultFontId + 1);
	k = 0;
	for (i = 0; i < 6; i++) {
		p = &((Item*) d2_DisplayCounters)[i];
		if (p->id != -1) {
			px = x + ((Cls*) d2_FileObjTable)[d2_MouseCursorResourceId].x50 + k % 3 * 0x1a;
			py = (d2_FontHeight + 0x1a) * (k / 3) + y;
			h = d2_GetResourceData(p->id);
			if (d2_DrawScaledSpriteQuad(px, py, c, h, d2_ResourceOffset, 0.5f, 0)) {
				v = p->value;
				id = p->id;
				if (id >= 0xdf && id < 0x3bb) {
					if (v != -1) {
						sprintf(buf, "%i", v);
					}
					else {
						strcpy(buf, txt_TextEntries[215]);
					}
				}
				else {
					sprintf(buf, "%i", v);
				}
				d2_DrawWordWrappedText(px - 8, py + 0x18, 0x28, d2_FontHeight, c, buf, 8);
			}
			k++;
		}
	}
	d2_SelectFont(old);
	d2_SetClipRect(x0, y0, x1, y1);
}
