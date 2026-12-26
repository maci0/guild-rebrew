/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void d2_SelectFont(int);
unsigned char d3_GetObjectScreenRect(char*, int*);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"
extern char d2_HoverTooltipEntries[];
extern int d2_LastTextHeight;
extern int d2_LastTextWidth;
/* clang-format on */
typedef struct {
	int textId;
	unsigned int time;
	char* actor;
	char text[0x100];
} MessageSlot;

extern char* txt_TextEntries[18432];

/* ADDRESS: GOLD 0x0052cf20 */
/* ADDRESS: GOLDDE 0x0052cef0 */
void d2_RenderFloatingMessages(void)
{
	MessageSlot* slots = (MessageSlot*) ((int) &d2_HoverTooltipEntries);
	int i;
	char* entity;
	int rect[4];
	int x;
	int y;

	for (i = 0; i < 0x40; i++) {
		if (slots[i].actor && (unsigned int) gm_GameTicks > slots[i].time + 300u) {
			slots[i].actor = 0;
		}
	}
	d2_SelectFont(0x54);
	for (i = 0; i < 0x40; i++) {
		if (!slots[i].actor) {
			continue;
		}
		entity = *(char**) (slots[i].actor + 0x34);
		if (*(int*) (entity + 0x208) != d3_ActiveScene) {
			continue;
		}
		if (*(int*) (entity + 0x218) != 1) {
			if (!d3_GetObjectScreenRect(entity, rect)) {
				continue;
			}
		}
		else {
			entity = *(char**) (slots[i].actor + 0x22c);
			if (!entity || *(int*) (entity + 0x218) == 1 || !d3_GetObjectScreenRect(entity, rect)) {
				continue;
			}
		}
		y = rect[1] - 0x40;
		x = (rect[2] - rect[0]) / 2 + rect[0] - 0x50;
		if (slots[i].text[0]) {
			d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, slots[i].text, 0x28);
		}
		else {
			d2_DrawWordWrappedText(x, y, 0xa0, 0x60, d2_ScreenSurface, txt_TextEntries[slots[i].textId], 0x28);
		}
		d2_AddDirtyRect(x, y, d2_LastTextWidth, d2_LastTextHeight);
	}
}
