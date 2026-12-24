/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
#include "Develop/client_types.h"
extern int dd_SurfacePitchPixels;
/* clang-format on */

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

void d2_SetBlitParams(void* dst, void* src, void* buffer, short width, short height, short mode);

/* ADDRESS: GOLD 0x00476100 */
/* ADDRESS: GOLDDE 0x00476110 */
void d2_StepFadeOverlay(FadeOverlay* s)
{
	int row;

	if (s == 0 || s->buf0 == 0) {
		return;
	}
	s->step += 8;
	if (s->step <= 0xff) {
		d2_SetBlitParams(
			(short*) *(int*) (d2_ScreenSurface + 0x1c) + s->y * *(int*) &dd_SurfacePitchPixels + s->x,
			s->src,
			s->buf0,
			s->w,
			s->h,
			s->step
		);
	}
	else {
		for (row = 0; row < s->h; row++) {
			memcpy(
				(short*) *(int*) (d2_ScreenSurface + 0x1c) + (s->y + row) * *(int*) &dd_SurfacePitchPixels + s->x,
				(short*) s->src + row * s->w,
				s->w * 2
			);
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
		d2_DestroyElement(s->gui_id);
		m_FreeTracked(s);
		*(int*) ((char*) d2_DisplayCounters + 0x48) = 0;
	}
}
