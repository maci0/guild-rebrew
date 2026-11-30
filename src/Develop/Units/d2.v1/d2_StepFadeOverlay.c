#include <string.h>

typedef struct {
	void* buf0;
	void* src;
	int x;
	int y;
	int w;
	int h;
	int gui_id;
	int step;
} FadeOverlay;

extern int g_77250c;

void __cdecl fcn_0047cec0(void*, void*, void*, short, short, short);
void __cdecl m_FreeTracked(void*);
void __cdecl d2_DestroyGuiElement(int);

/* ADDRESS: GOLD 0x00476100 */
void __cdecl d2_StepFadeOverlay(FadeOverlay* s)
{
	int row;

	if (s == 0 || s->buf0 == 0) {
		return;
	}
	s->step += 8;
	if (s->step <= 0xff) {
		fcn_0047cec0(
			(short*) *(int*) (g_77250c + 0x1c) + s->y * *(int*) 0x14661a0 + s->x,
			s->src,
			s->buf0,
			(short) s->w,
			(short) s->h,
			(short) s->step);
	} else {
		for (row = 0; row < s->h; row++) {
			memcpy(
				(short*) *(int*) (g_77250c + 0x1c) + (s->y + row) * *(int*) 0x14661a0 + s->x,
				(short*) s->src + row * s->w,
				s->w * 2);
		}
	}
	if (s->step > 0x120) {
		if (s->buf0 != 0) {
			m_FreeTracked(s->buf0);
			s->buf0 = 0;
		}
		if (s->src != 0) {
			m_FreeTracked(s->src);
			s->src = 0;
		}
		d2_DestroyGuiElement(s->gui_id);
		m_FreeTracked(s);
		*(int*) 0xf8abc8 = 0;
	}
}
