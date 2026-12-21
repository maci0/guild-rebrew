/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/d2_file_obj.h"
/* clang-format on */
#ifndef REBREW_GOLD
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* clang-format off */
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

void* gfx_CreateSurface(int* desc, int mode);
void d2_ClearSurface(void* surf);
void d2_LockSurface(void* surf);
void d2_DrawShapeFrame(int x, int y, void* surf, void* res, int frame);
void d3_UnlockSurfaceHandle(void* surf);
#endif

/* ADDRESS: GOLDTL 0x004675f0 */
/* ADDRESS: GOLDDETL 0x0045b020 */
/* ADDRESS: GOLD 0x0046a4b0 */
/* ADDRESS: GOLDDE 0x0046a4c0 */
int d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags)
{
#if defined(REBREW_GOLD)
	int id;
	D2_FILE_OBJ* p0;
	D2_FILE_OBJ* p1;
	D2_FILE_OBJ* p3;
	int segs;
	int surfW;
	int surfH;
	int f1;
	short f2;
	short f3;
	int desc[16];
	void* res;
	int i;

	id = d2_AllocGuiElement();
	p1 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 1) * 0x54);
	p0 = (D2_FILE_OBJ*) (d2_FileObjTable + resourceId * 0x54);
	p3 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 3) * 0x54);
	if (flags & 1) {
		segs = barLength / p1->f_52;
		if (barLength % p1->f_52 != 0) {
			segs++;
		}
		surfH = p1->f_52 * segs + p0->f_52 * 2;
		f2 = p1->f_50;
		f3 = p0->f_50;
		surfW = f2 > f3 ? f2 : f3;
		f1 = p3->f_50;
		if (surfW <= f1) {
			surfW = f1;
		}
		*(short*) ((char*) &d2_Controls[id] + 0x14) = surfW;
		*(short*) ((char*) &d2_Controls[id] + 0x16) = (barLength + p0->f_52 * 2);
	}
	else if (flags & 2) {
		segs = barLength / p1->f_50;
		if (barLength % p1->f_50 != 0) {
			segs++;
		}
		surfW = p1->f_50 * segs + p0->f_50 * 2;
		f2 = p1->f_52;
		f3 = p0->f_52;
		surfH = f2 > f3 ? f2 : f3;
		f1 = p3->f_52;
		if (surfH <= f1) {
			surfH = f1;
		}
		*(short*) ((char*) &d2_Controls[id] + 0x14) = (barLength + p0->f_50 * 2);
		*(short*) ((char*) &d2_Controls[id] + 0x16) = surfH;
	}
	*(int*) ((char*) &d2_Controls[id] + 0x18) = 0x45;
	*(int*) ((char*) &d2_Controls[id] + 0x4c) = 1;
	*(short*) ((char*) &d2_Controls[id] + 0x10) = x;
	*(short*) ((char*) &d2_Controls[id] + 0x12) = y;
	*(int*) ((char*) &d2_Controls[id] + 0x08) = 0;
	*(int*) ((char*) &d2_Controls[id] + 0x7c) = value;
	*(int*) ((char*) &d2_Controls[id] + 0x84) = maxValue;
	*(int*) ((char*) &d2_Controls[id] + 0x88) = flags;
	*(int*) ((char*) &d2_Controls[id] + 0x80) = value;
	*(int*) ((char*) &d2_Controls[id] + 0x8c) = barLength;
	*(int*) ((char*) &d2_Controls[id] + 0x90) = maxValue / 2;
	*(int*) ((char*) &d2_Controls[id] + 0x94) = resourceId;
	*(int*) ((char*) &d2_Controls[id] + 0x2e4) = 1;
	*(short*) ((char*) &d2_Controls[id] + 0x22) = 0;
	*(short*) ((char*) &d2_Controls[id] + 0x24) = d2_ScreenHeight;
	*(short*) ((char*) &d2_Controls[id] + 0x1e) = 0;
	*(short*) ((char*) &d2_Controls[id] + 0x20) = d2_ViewportWidth;
	memset(desc, 0, sizeof(desc));
	desc[1] = surfW * 3;
	desc[2] = surfH * 3;
	*(void**) ((char*) &d2_Controls[id] + 0x98) = gfx_CreateSurface(desc, 0xb);
	if (*(void**) ((char*) &d2_Controls[id] + 0x98) == 0) {
		ReportClientMessage("d2_OpenSlider:Could not create surface...");
		return -1;
	}
	res = d2_GetResourceData(resourceId);
	*(void**) ((char*) &d2_Controls[id] + 0x0c) = res;
	d2_ClearSurface(*(void**) ((char*) &d2_Controls[id] + 0x98));
	d2_LockSurface(*(void**) ((char*) &d2_Controls[id] + 0x98));
	for (i = 0; i < segs; i++) {
		if (flags & 2) {
			d2_DrawShapeFrame(p1->f_50 * i, 0, *(void**) ((char*) &d2_Controls[id] + 0x98), res, 2);
			d2_DrawShapeFrame(p1->f_50 * i, p1->f_52, *(void**) ((char*) &d2_Controls[id] + 0x98), res, 1);
			d2_DrawShapeFrame(p1->f_50 * i, p1->f_52 * 2, *(void**) ((char*) &d2_Controls[id] + 0x98), res, 4);
		}
		else if (flags & 1) {
			d2_DrawShapeFrame(0, p1->f_52 * i, *(void**) ((char*) &d2_Controls[id] + 0x98), res, 2);
			d2_DrawShapeFrame(p1->f_50, p1->f_52 * i, *(void**) ((char*) &d2_Controls[id] + 0x98), res, 1);
			d2_DrawShapeFrame(p1->f_50 * 2, p1->f_52 * i, *(void**) ((char*) &d2_Controls[id] + 0x98), res, 4);
		}
	}
	d3_UnlockSurfaceHandle(*(void**) ((char*) &d2_Controls[id] + 0x98));
	return id;
#else
	int id;
	D2_FILE_OBJ* p0;
	D2_FILE_OBJ* p1;
	D2_FILE_OBJ* p3;
	int f1;
	short f2;
	short f3;
	int m;
	int v;

	id = d2_AllocateElement();
	p1 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 1) * 0x54);
	p0 = (D2_FILE_OBJ*) (d2_FileObjTable + resourceId * 0x54);
	p3 = (D2_FILE_OBJ*) (d2_FileObjTable + (resourceId + 3) * 0x54);
	if (flags & 1) {
		f2 = p1->f_50;
		f3 = p0->f_50;
		m = f2 > f3 ? f2 : f3;
		f1 = p3->f_50;
		if (m <= f1) {
			m = f1;
		}
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].width)) = m;
		v = barLength + p0->f_52 * 2;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].height)) = v;
	}
	else if (flags & 2) {
		f2 = p1->f_52;
		f3 = p0->f_52;
		m = f2 > f3 ? f2 : f3;
		f1 = p3->f_52;
		if (m <= f1) {
			m = f1;
		}
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].width)) = barLength + p0->f_50 * 2;
		v = m;
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].height)) = v;
	}
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].kind)) = 0x45;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_05c)) = 1;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].x)) = x;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].y)) = y;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].value_008)) = 0;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x08c)) = value;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_094)) = maxValue;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_098)) = flags;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x090)) = value;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_09c)) = barLength;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_0a0)) = maxValue / 2;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].payload.fields.value_0a4)) = resourceId;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_top)) = 0;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom)) = d2_ScreenHeight;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_left)) = 0;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].clip_right)) = d2_ViewportWidth;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].data)) = (int) d2_GetResourceData(resourceId);
	return id;
#endif
}
