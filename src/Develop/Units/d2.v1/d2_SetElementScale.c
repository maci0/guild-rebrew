/* clang-format off */
#include <stdlib.h>
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475e70 */
/* ADDRESS: GOLDDE 0x00475e80 */
void d2_SetElementScale(int id, int scale)
{
	int w;
	int idx;
	int d;
	int cw;
	int ch;

	if (id == -1) {
		return;
	}
	idx = id;
	if (!d2_QueryElementResourceSize(idx, &w, &id)) {
		d2_QueryElementResourceSize(idx, &w, &id);
		return;
	}
	ch = id;
	cw = w;
	*(int*) ((char*) &d2_Controls[idx] + 0x70) = scale;
	if (scale > 1) {
		d2_Controls[idx].w = (cw * scale);
		d2_Controls[idx].f16 = (ch * scale);
	}
	if (scale < -1) {
		d = abs(scale);
		d2_Controls[idx].w = (cw / d);
		d2_Controls[idx].f16 = (ch / d);
	}
}
#else
/* ADDRESS: GOLDTL 0x00472050 */
/* ADDRESS: GOLDDETL 0x00465450 */
int d2_GetElementResourceSize(int slot, int* w, int* h)
{
	D2_CONTROL_TL* s;
	char* f;
	char* g;

	if (slot != -1) {
		s = &((D2_CONTROL_TL*) d2_Controls)[slot];
		if (s->kind == 1 || s->kind == 8 || s->kind == 5) {
			f = d2_GetResourceData(s->value_008);
			if (f) {
				if (s->kind != 8 && s->kind != 5) {
					*w = *(unsigned short*) (f + 6);
					*h = *(unsigned short*) (f + 8);
					return 1;
				}
				g = ((char**) *(char**) (f + 0x18))[s->value_088];
				if (g) {
					*w = *(unsigned short*) (g + 2);
					*h = *(unsigned short*) (g + 6);
				}
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00472680 */
/* ADDRESS: GOLDDETL 0x00465870 */
void d2_SetElementScale(int id, int scale)
{
	int h;
	int w;
	int n;
	int w0;
	int h0;

	if (id == -1) {
		return;
	}
	if (d2_GetElementResourceSize(id, &h, &w) == 0) {
		d2_GetElementResourceSize(id, &h, &w);
		return;
	}
	w0 = w;
	h0 = h;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_080) = scale;
	if (scale > 1) {
		(*&((D2_CONTROL_TL*) d2_Controls)[id].width) = h0 * scale;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = w0 * scale;
	}
	if (scale < -1) {
		n = abs(scale);
		(*&((D2_CONTROL_TL*) d2_Controls)[id].width) = h0 / n;
		(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = w0 / n;
	}
}
#endif
