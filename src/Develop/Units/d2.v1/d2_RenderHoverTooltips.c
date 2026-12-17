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
	char** s;
	char* e;
	char* m;
	char* name;
	int r[4];
	int x, y;
	int one;

	for (s = &d2_HoverTooltipEntries[0].o; (int) s < (int) &d2_HoverTooltipEntries[64].o;
		 s = (char**) ((char*) s + sizeof(struct s_7e6060))) {
		if (*s != 0 && (unsigned int) gm_GameTicks > (unsigned int) (((int*) s)[-1] + 0x12c)) {
			*s = 0;
		}
	}
	d2_SelectFont(0x54);
	one = 1;
	for (e = (char*) &d2_HoverTooltipEntries[0].o; (int) e < (int) &d2_HoverTooltipEntries[64].o;
		 e += sizeof(struct s_7e6060)) {
		if (*(char**) e == 0) {
			continue;
		}
		m = *(char**) (*(char**) e + 0x34);
		if (*(int*) (m + 0x20c) != d3_ActiveScene) {
			continue;
		}
		if (*(int*) (m + 0x218) != one) {
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		else {
			m = *(char**) (*(char**) e + 0x22c);
			if (m == 0) {
				continue;
			}
			if (*(int*) (m + 0x218) == one) {
				continue;
			}
			if (!d3_GetObjectScreenRect(m, r)) {
				continue;
			}
		}
		name = e + 4;
		x = (r[2] - r[0]) / 2 + r[0] - 0x50;
		y = r[1] - 0x40;
		if (*name == 0) {
			name = txt_TextEntries[*(int*) (e - 8)];
		}
		d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, name, 0x28);
	}
}
