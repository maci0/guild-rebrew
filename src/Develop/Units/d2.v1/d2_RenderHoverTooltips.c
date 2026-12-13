#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x10c */
struct s_7e6060 {
	int a;
	int t;
	char* o;
	char name[0x100];
};

extern struct s_7e6060 d2_HoverTooltipEntries[64];

void d2_SelectFont(int);
char d3_GetObjectScreenRect(void*, int*);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);

/* ADDRESS: GOLDTL 0x00532650 */
/* ADDRESS: GOLDDE 0x0051afd0 */
void d2_RenderHoverTooltips(void)
{
	struct s_7e6060* q;
	struct s_7e6060* s;
	char* e;
	char* m;
	char* name;
	int r[4];
	int y, x;

	for (q = &d2_HoverTooltipEntries[0]; (int) q < (int) &d2_HoverTooltipEntries[64]; ++q) {
		if (q->o != 0 && (unsigned int) gm_GameTicks > (unsigned int) (q->t + 0x12c)) {
			q->o = 0;
		}
	}
	d2_SelectFont(0x54);
	for (s = &d2_HoverTooltipEntries[0]; (int) s < (int) &d2_HoverTooltipEntries[64]; ++s) {
		e = s->o;
		if (e == 0) {
			continue;
		}
		m = *(char**) (e + 0x34);
		if (*(int*) (m + 0x20c) != d3_ActiveScene) {
			continue;
		}
		if (*(int*) (m + 0x218) != 1) {
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		else {
			m = *(char**) (e + 0x22c);
			if (m == 0) {
				continue;
			}
			if (*(int*) (m + 0x218) == 1) {
				continue;
			}
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		y = r[1] - 0x40;
		x = (r[2] - r[0]) / 2 + r[0] - 0x50;
		name = s->name[0] ? s->name : txt_TextEntries[s->a];
		if (0) {
			name = txt_TextEntries[*(int*) (s - 8)];
		}
		else {
			name = s->name;
		}
		d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, name, 0x28);
	}
}
