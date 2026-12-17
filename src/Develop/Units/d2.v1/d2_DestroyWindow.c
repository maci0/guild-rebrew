/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	int i[0x3cc / 4];
} D2_WINDOW_REC;
/* SIZE 0x3cc */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern int d2_OpenWindowCount;

void d2_DestroyElement(int id);
void m_FreeTracked(int p);
void d2_ReleaseSurface(int surf);

/* ADDRESS: GOLDTL 0x0046f390 */
/* ADDRESS: GOLDDETL 0x00462920 */
int d2_DestroyWindow(int win)
{
	D2_WINDOW_REC* w;

	if (win > 0x60) {
		return 0;
	}
	w = &((D2_WINDOW_REC*) d2_Windows)[win];
	if (w->i[0x290 / 4] == 0) {
		return 0;
	}
	while (w->i[0x2c / 4] != 0) {
		d2_DestroyElement(*(int*) w->i[0x28 / 4]);
	}
	if (w->i[0x28 / 4] != 0) {
		m_FreeTracked(w->i[0x28 / 4]);
		w->i[0x28 / 4] = 0;
	}
	if (w->i[0x30 / 4] != 0) {
		d2_ReleaseSurface(w->i[0x30 / 4]);
	}
	if (w->i[0x34 / 4] != 0) {
		d2_ReleaseSurface(w->i[0x34 / 4]);
	}
	if (w->i[0x38 / 4] != 0) {
		d2_ReleaseSurface(w->i[0x38 / 4]);
	}
	if (w->i[0x3a0 / 4] != 0) {
		d3_SafeReleaseSceneResource(w->i[0x3a0 / 4]);
	}
	if (w->i[0x398 / 4] != -1) {
		d2_SubRefcount(w->i[0x398 / 4]);
	}
	if (w->i[0x3c / 4] != 0) {
		m_FreeTracked(w->i[0x3c / 4]);
		w->i[0x3c / 4] = 0;
	}
	memset(w, 0, sizeof(D2_WINDOW_REC));
	w->i[0] = win;
	w->i[0x3c0 / 4] = -1;
	d2_OpenWindowCount--;
	return 1;
}
