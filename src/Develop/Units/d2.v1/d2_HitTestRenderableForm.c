/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#ifndef REBREW_GOLD
extern int d2_SliderCaptureX, d2_SliderCaptureY, d2_HitWindowResult, d2_CurrentElementId;
#endif
char* d3_FindTextureByName(char*);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SliderCaptureX;
extern int d2_SliderCaptureY;
/* clang-format on */
#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */
#else
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
#endif
#if defined(REBREW_GOLD)
#define HIT_TEXTURE_NAME 0xf8ef00
#define HIT_FORM_BEGIN 0xfb11b8
#define HIT_FORM_END 0xfb91f8
#define HIT_FORM_STRIDE 0x2ac
#define HIT_NAME_OFFSET 0x14
#define HIT_WINDOW_STRIDE 0x3c4
#define HIT_WINDOW_COUNT(t) (*(short*) ((t) + 0x1c))
#define HIT_WINDOW_LIST(t) (*(int**) ((t) + 0x18))
#define HIT_ITEM(id) ((char*) &d2_Controls[id])
#define HIT_COORD(o, old_offset, gold_offset) (*(short*) ((o) + (gold_offset)))
#define HIT_KIND_OFFSET 0x18
#define HIT_RESULT_OFFSET 0x78
#define HIT_LINK_OFFSET 0x30
#define HIT_TEXTURE_SIZE_OFFSET 0x74
#define HIT_PICK_Y(y) ((float) (y) + 5.0f)
#define HIT_PX (d2_SliderCaptureX)
#define HIT_PY (d2_SliderCaptureY)
#define HIT_RESULT d2_HitWindowResult
#else
#define HIT_FORM_STRIDE 0x2bc
#define HIT_NAME_OFFSET 0x1c
#define HIT_WINDOW_STRIDE 0x3cc
#define HIT_WINDOW_COUNT(t) (*(int*) ((t) + 0x2c))
#define HIT_WINDOW_LIST(t) (*(int**) ((t) + 0x28))
#define HIT_ITEM(id) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id])
#define HIT_COORD(o, old_offset, gold_offset) (*(int*) ((o) + (old_offset)))
#define HIT_KIND_OFFSET 0x20
#define HIT_RESULT_OFFSET 0x88
#define HIT_LINK_OFFSET 0x40
#define HIT_TEXTURE_SIZE_OFFSET 0x64
#define HIT_PICK_Y(y) ((float) (y))
#define HIT_PX d2_SliderCaptureX
#define HIT_PY d2_SliderCaptureY
#define HIT_RESULT d2_HitWindowResult
#if defined(REBREW_GOLDDETL)
#define HIT_TEXTURE_NAME 0xfbb180
#define HIT_FORM_BEGIN 0xfdd738
#define HIT_FORM_END 0xfe5a78
#else
#define HIT_TEXTURE_NAME 0x1015d00
#define HIT_FORM_BEGIN 0x10382d8
#define HIT_FORM_END 0x1040618
#endif
#endif

#if defined(REBREW_GOLD)
extern int d2_HitWindowResult;
#endif

/* ADDRESS: GOLDTL 0x0046acf0 */
/* ADDRESS: GOLDDETL 0x0045e4e0 */
/* ADDRESS: GOLDDE 0x0046e260 */
int d2_HitTestRenderableForm(int screenX, int screenY, int unused2, int unused3, int unused4)
{
	char* q;
	char* name;
	char* p;
	char* obj;
	char* t;

	int* list;
	int i;
	int j;
	int cnt;
	int px;
	int windowIndex;
	float f1;
	float f2;

	HIT_PX = 0;
	HIT_PY = 0;
	*(char*) HIT_TEXTURE_NAME = 0;
	for (q = (char*) HIT_FORM_BEGIN; (int) q < HIT_FORM_END; q += HIT_FORM_STRIDE) {
		if (!*(int*) (q - 8)) {
			continue;
		}
		if (!*(int*) q) {
			continue;
		}
		if (!*(int*) (q + 4)) {
			continue;
		}
		for (i = 0; i < 2; i++) {
			if (i == 0) {
				name = q + HIT_NAME_OFFSET;
			}
			else if (i == 1) {
				name = q + HIT_NAME_OFFSET + 0x40;
			}
			else {
				continue;
			}
			if (!*name) {
				continue;
			}
			obj = d3_FindTextureByName(name);
			if (!obj) {
				continue;
			}
			if (!d3_PickObjectSurfaceUV((float) screenX, HIT_PICK_Y(screenY), 0, obj, &f1, &f2)) {
				continue;
			}
			goto found;
		}
	}
	return -1;
found:
	px = (*(unsigned int*) (obj + HIT_TEXTURE_SIZE_OFFSET) * f1);
	screenY = (*(unsigned int*) (obj + HIT_TEXTURE_SIZE_OFFSET) * f2);
	if (i == 1) {
		screenY += 0x100;
	}
	HIT_PX = px;
	HIT_PY = screenY;
	strcpy((char*) HIT_TEXTURE_NAME, obj);

	windowIndex = *(int*) (q - 0x14) - 1;
	if (windowIndex >= 0) {
		p = q - 0x194 + windowIndex * 4;
		do {
			t = (char*) d2_Windows + *(int*) p * HIT_WINDOW_STRIDE;
			cnt = HIT_WINDOW_COUNT(t);
			j = 0;
			if (cnt > 0) {
				list = HIT_WINDOW_LIST(t);
				do {
					obj = HIT_ITEM(*list);
					if (px < HIT_COORD(obj, 0x10, 0x10)) {
						goto next_j;
					}
					if (px > HIT_COORD(obj, 0x10, 0x10) + HIT_COORD(obj, 0x18, 0x14)) {
						goto next_j;
					}
					if (screenY < HIT_COORD(obj, 0x14, 0x12)) {
						goto next_j;
					}
					if (screenY > HIT_COORD(obj, 0x14, 0x12) + HIT_COORD(obj, 0x1c, 0x16)) {
						goto next_j;
					}
					if (*(int*) (obj + HIT_KIND_OFFSET) == 0x40) {
						HIT_RESULT = *(int*) (obj + HIT_RESULT_OFFSET);
						goto next_j;
					}
					d2_CurrentElementId = HIT_WINDOW_LIST(t)[j];
					if (*(int*) (obj + HIT_LINK_OFFSET)) {
						HIT_RESULT = **(int**) (obj + HIT_LINK_OFFSET);
					}
					return *(int*) (obj + 8);
				next_j:
					j++;
					list++;
				} while (j < cnt);
			}
			windowIndex--;
			p -= 4;
		} while (windowIndex >= 0);
	}
	d2_CurrentElementId = -1;
	return -1;
}
