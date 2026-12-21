#include <string.h>
typedef struct Slot {
	char pad0[0x10];
	int x;
	int y;
	int w;
	int h;
	char pad20[0x8c - 0x20];
	char* surf;
	char pad90[0x2f4 - 0x90];
} Slot;
/* SIZE 0x2f4 */

typedef struct Rect4 {
	int left;
	int top;
	int right;
	int bottom;
} Rect4;
/* SIZE 0x10 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

void* d2_QueueTexturedQuad(int x, int y, int w, int h, int tex, Rect4* r);
void d2_SetQuadVertexColor(void* p, int r, int g, int b);
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#endif

/* ADDRESS: GOLDTL 0x00469320 */
/* ADDRESS: GOLDDETL 0x0045cca0 */
/* ADDRESS: GOLD 0x0046c3e0 */
/* ADDRESS: GOLDDE 0x0046c3f0 */
void d2_DrawBitmapElement(int slot, int surface)
{
#if defined(REBREW_GOLD)
	char* e;
	int y0;
	int y1;
	int i;

	e = (char*) &d2_Controls[slot];
	y0 = 0;
	y1 = *(short*) (e + 0x16);
	if (*(short*) (e + 0x12) + y1 > *(short*) (e + 0x24)) {
		y1 = *(short*) (e + 0x24) - *(short*) (e + 0x12);
	}
	else if (*(short*) (e + 0x12) < *(short*) (e + 0x22)) {
		y0 = *(short*) (e + 0x22) - *(short*) (e + 0x12);
	}
	for (i = y0; i < y1; i++) {
		memcpy(
			*(short**) ((char*) surface + 0x1c) + (*(short*) (e + 0x12) + i) * *(int*) ((char*) surface + 0x10) +
				*(short*) (e + 0x10),
			*(short**) (e + 0x7c) + *(short*) (e + 0x14) * i,
			*(short*) (e + 0x14) * 2
		);
	}
#else
	Rect4 rc;
	void* p;

	rc.left = 0;
	rc.right = *(int*) (((Slot*) d2_Controls)[slot].surf + 0x54);
	rc.top = 0;
	rc.bottom = *(int*) (((Slot*) d2_Controls)[slot].surf + 0x58);
	p = d2_QueueTexturedQuad(
		((Slot*) d2_Controls)[slot].x,
		((Slot*) d2_Controls)[slot].y,
		((Slot*) d2_Controls)[slot].w,
		((Slot*) d2_Controls)[slot].h,
		*(int*) (((Slot*) d2_Controls)[slot].surf + 0x20),
		&rc
	);
	if (p) {
		d2_SetQuadVertexColor(p, 0xff, 0xff, 0xff);
	}
#endif
}
