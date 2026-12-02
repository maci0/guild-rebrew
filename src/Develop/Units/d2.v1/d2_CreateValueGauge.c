#include <string.h>
extern char* d2_FileObjTable;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_ScreenHeight;
extern int g_1040494;

int __cdecl d2_AllocateElement(void);
void* __cdecl d2_GetResourceData(int);
#if defined(REBREW_GOLD)
#include "Develop/Units/Error/error_message.h"
extern short g_00fb9070;
extern short g_00fb9072;
int __cdecl d2_AllocGuiElement(void);
void* __cdecl gfx_CreateSurface(int* desc, int mode);
void __cdecl d2_ClearSurface(void* surf);
void __cdecl d2_LockSurface(void* surf);
void __cdecl d2_DrawShapeFrame(int x, int y, void* surf, void* res, int frame);
void __cdecl d3_UnlockSurfaceHandle(void* surf);
#endif

/* ADDRESS: GOLDTL 0x004675f0 */
/* ADDRESS: GOLDDE 0x0045b020 */
/* ADDRESS: GOLD 0x0046a4b0 */
int __cdecl d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags)
{
#if defined(REBREW_GOLD)
	int id;
	char* p0;
	char* p1;
	char* p3;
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
	p1 = d2_FileObjTable + (resourceId + 1) * 0x54;
	p0 = d2_FileObjTable + resourceId * 0x54;
	p3 = d2_FileObjTable + (resourceId + 3) * 0x54;
	if (flags & 1) {
		segs = barLength / *(short*) (p1 + 0x52);
		if (barLength % *(short*) (p1 + 0x52) != 0) {
			segs++;
		}
		surfH = *(short*) (p1 + 0x52) * segs + *(short*) (p0 + 0x52) * 2;
		f2 = *(short*) (p1 + 0x50);
		f3 = *(short*) (p0 + 0x50);
		surfW = f2 > f3 ? f2 : f3;
		f1 = *(short*) (p3 + 0x50);
		if (surfW <= f1) {
			surfW = f1;
		}
		*(short*) ((char*) &g_00f8f080[id] + 0x14) = (short) surfW;
		*(short*) ((char*) &g_00f8f080[id] + 0x16) = (short) (barLength + *(short*) (p0 + 0x52) * 2);
	} else if (flags & 2) {
		segs = barLength / *(short*) (p1 + 0x50);
		if (barLength % *(short*) (p1 + 0x50) != 0) {
			segs++;
		}
		surfW = *(short*) (p1 + 0x50) * segs + *(short*) (p0 + 0x50) * 2;
		f2 = *(short*) (p1 + 0x52);
		f3 = *(short*) (p0 + 0x52);
		surfH = f2 > f3 ? f2 : f3;
		f1 = *(short*) (p3 + 0x52);
		if (surfH <= f1) {
			surfH = f1;
		}
		*(short*) ((char*) &g_00f8f080[id] + 0x14) = (short) (barLength + *(short*) (p0 + 0x50) * 2);
		*(short*) ((char*) &g_00f8f080[id] + 0x16) = (short) surfH;
	}
	*(int*) ((char*) &g_00f8f080[id] + 0x18) = 0x45;
	*(int*) ((char*) &g_00f8f080[id] + 0x4c) = 1;
	*(short*) ((char*) &g_00f8f080[id] + 0x10) = (short) x;
	*(short*) ((char*) &g_00f8f080[id] + 0x12) = (short) y;
	*(int*) ((char*) &g_00f8f080[id] + 0x08) = 0;
	*(int*) ((char*) &g_00f8f080[id] + 0x7c) = value;
	*(int*) ((char*) &g_00f8f080[id] + 0x84) = maxValue;
	*(int*) ((char*) &g_00f8f080[id] + 0x88) = flags;
	*(int*) ((char*) &g_00f8f080[id] + 0x80) = value;
	*(int*) ((char*) &g_00f8f080[id] + 0x8c) = barLength;
	*(int*) ((char*) &g_00f8f080[id] + 0x90) = maxValue / 2;
	*(int*) ((char*) &g_00f8f080[id] + 0x94) = resourceId;
	*(int*) ((char*) &g_00f8f080[id] + 0x2e4) = 1;
	*(short*) ((char*) &g_00f8f080[id] + 0x22) = 0;
	*(short*) ((char*) &g_00f8f080[id] + 0x24) = g_00fb9070;
	*(short*) ((char*) &g_00f8f080[id] + 0x1e) = 0;
	*(short*) ((char*) &g_00f8f080[id] + 0x20) = g_00fb9072;
	memset(desc, 0, sizeof(desc));
	desc[1] = surfW * 3;
	desc[2] = surfH * 3;
	*(void**) ((char*) &g_00f8f080[id] + 0x98) = gfx_CreateSurface(desc, 0xb);
	if (*(void**) ((char*) &g_00f8f080[id] + 0x98) == 0) {
		ReportClientMessage((char*) 0x5fe83c);
		return -1;
	}
	res = d2_GetResourceData(resourceId);
	*(void**) ((char*) &g_00f8f080[id] + 0x0c) = res;
	d2_ClearSurface(*(void**) ((char*) &g_00f8f080[id] + 0x98));
	d2_LockSurface(*(void**) ((char*) &g_00f8f080[id] + 0x98));
	for (i = 0; i < segs; i++) {
		if (flags & 2) {
			d2_DrawShapeFrame(*(short*) (p1 + 0x50) * i, 0, *(void**) ((char*) &g_00f8f080[id] + 0x98), res, 2);
			d2_DrawShapeFrame(*(short*) (p1 + 0x50) * i, *(short*) (p1 + 0x52), *(void**) ((char*) &g_00f8f080[id] + 0x98), res, 1);
			d2_DrawShapeFrame(*(short*) (p1 + 0x50) * i, *(short*) (p1 + 0x52) * 2, *(void**) ((char*) &g_00f8f080[id] + 0x98), res, 4);
		} else if (flags & 1) {
			d2_DrawShapeFrame(0, *(short*) (p1 + 0x52) * i, *(void**) ((char*) &g_00f8f080[id] + 0x98), res, 2);
			d2_DrawShapeFrame(*(short*) (p1 + 0x50), *(short*) (p1 + 0x52) * i, *(void**) ((char*) &g_00f8f080[id] + 0x98), res, 1);
			d2_DrawShapeFrame(*(short*) (p1 + 0x50) * 2, *(short*) (p1 + 0x52) * i, *(void**) ((char*) &g_00f8f080[id] + 0x98), res, 4);
		}
	}
	d3_UnlockSurfaceHandle(*(void**) ((char*) &g_00f8f080[id] + 0x98));
	return id;
#else
	int id;
	char* p0;
	char* p1;
	char* p3;
	int f1;
	short f2;
	short f3;
	int m;
	int v;

	id = d2_AllocateElement();
	p1 = d2_FileObjTable + (resourceId + 1) * 0x54;
	p0 = d2_FileObjTable + resourceId * 0x54;
	p3 = d2_FileObjTable + (resourceId + 3) * 0x54;
	if (flags & 1) {
		f2 = *(short*) (p1 + 0x50);
		f3 = *(short*) (p0 + 0x50);
		m = f2 > f3 ? f2 : f3;
		f1 = *(short*) (p3 + 0x50);
		if (m <= f1)
			m = f1;
		*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].width)) = m;
		v = barLength + *(short*) (p0 + 0x52) * 2;
		*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].height)) = v;
	} else if (flags & 2) {
		f2 = *(short*) (p1 + 0x52);
		f3 = *(short*) (p0 + 0x52);
		m = f2 > f3 ? f2 : f3;
		f1 = *(short*) (p3 + 0x52);
		if (m <= f1)
			m = f1;
		*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].width)) = barLength + *(short*) (p0 + 0x50) * 2;
		v = m;
		*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].height)) = v;
	}
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].kind)) = 0x45;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].value_05c)) = 1;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].x)) = x;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].y)) = y;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].value_008)) = 0;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id] + 0x08c)) = value;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].payload.fields.value_094)) = maxValue;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].payload.fields.value_098)) = flags;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id] + 0x090)) = value;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].payload.fields.value_09c)) = barLength;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].payload.fields.value_0a0)) = maxValue / 2;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].payload.fields.value_0a4)) = resourceId;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].clip_top)) = 0;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].clip_bottom)) = d2_ScreenHeight;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].clip_left)) = 0;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].clip_right)) = g_1040494;
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].data)) = (int) d2_GetResourceData(resourceId);
	return id;
#endif
}
