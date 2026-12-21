/* Draws a two-colour bar: the current value (gm_GetScaledEntitySkill) against the */
/* stored one at p[idx + 0x80], one segment image per 21 units and a half */
/* segment for an odd count. Values within 1% draw as one plain bar. When */
/* cur > max the odd stored-value segment reuses image `bar`, not `bar + 1`; */
/* the binary does this (its tail is cross-jumped with the other arm). */

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <math.h>
/* clang-format on */

typedef struct BarImg {
	char pad0[0x50];
	short w;
	char pad52[2];
} BarImg;
/* SIZE 0x54 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
#ifdef REBREW_GOLD
int d2_AddElementToWindow(short x, short y, int a3, int win);
#else
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif

/* ADDRESS: GOLDDETL 0x0051cb00 */
/* ADDRESS: GOLDDE 0x0052eb50 */
void d2_DrawSkillBar(int x, int y, char* entity, int skillIndex, int bar)
{
	int w;
	int cur;
	int max;
	int m;
	int d;
	int n;
	int r;
	int half;
	int i;

	w = ((BarImg*) d2_FileObjTable)[bar].w + 2;
	cur = gm_GetScaledEntitySkill(entity, skillIndex);
	max = (unsigned char) entity[skillIndex + 0x80];
	if (cur > max) {
		m = cur;
	}
	else {
		m = max;
	}
	d = cur - max;
	if (fabs(d) / m > 0.01f) {
		if (cur < max) {
			n = (max * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar + 2, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar + 3, d2_CurrentWindowId);
			}
			n = (cur * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar + 1, d2_CurrentWindowId);
			}
		}
		else if (cur > max) {
			n = (cur * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar + 4, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar + 5, d2_CurrentWindowId);
			}
			n = (max * 0.0476190485f);
			r = n % 2;
			half = n / 2;
			for (i = 0; i < half; i++) {
				d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
			}
			if (r) {
				d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
			}
		}
	}
	else {
		n = (max * 0.0476190485f);
		r = n % 2;
		half = n / 2;
		for (i = 0; i < half; i++) {
			d2_AddElementToWindow(x + i * w, y, bar, d2_CurrentWindowId);
		}
		if (r) {
			d2_AddElementToWindow(x + i * w, y, bar + 1, d2_CurrentWindowId);
		}
	}
}
