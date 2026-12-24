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
/* ADDRESS: GOLDDETL 0x0051afd0 */
void d2_RenderHoverTooltips(void)
{
	int i;
	char* m;
	int r[4];
	int x;
	int y;

	for (i = 0; i < 64; i++) {
		if (d2_HoverTooltipEntries[i].o != 0 &&
			(unsigned int) gm_GameTicks > (unsigned int) (d2_HoverTooltipEntries[i].t + 0x12c)) {
			d2_HoverTooltipEntries[i].o = 0;
		}
	}
	d2_SelectFont(0x54);
	for (i = 0; i < 64; i++) {
		if (d2_HoverTooltipEntries[i].o == 0) {
			continue;
		}
		m = *(char**) (d2_HoverTooltipEntries[i].o + 0x34);
		if (*(int*) (m + 0x20c) != d3_ActiveScene) {
			continue;
		}
		if (*(int*) (m + 0x218) != 1) {
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		else {
			m = *(char**) (d2_HoverTooltipEntries[i].o + 0x22c);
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
		if (d2_HoverTooltipEntries[i].name[0] != 0) {
			d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, d2_HoverTooltipEntries[i].name, 0x28);
		}
		else {
			d2_DrawWordWrappedText(
				x,
				y,
				0xa0,
				0x60,
				d2_ScreenSurface,
				txt_TextEntries[d2_HoverTooltipEntries[i].a],
				0x28
			);
		}
	}
}
