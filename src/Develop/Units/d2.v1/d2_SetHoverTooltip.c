/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern volatile int gm_GameTicks;

/* SIZE 0x10c */
struct s_7e6060 {
	int a;
	int t;
	char* o;
	char name[0x100];
};

extern struct s_7e6060 d2_HoverTooltipEntries[64];

/* clang-format off */
#include <string.h>
/* clang-format on */

void d2_ClearHoverTooltipSlot(void);

/* ADDRESS: GOLDDETL 0x0051a5c0 */
void d2_SetHoverTooltip(char* obj, int text_id, char* name)
{
	int i;
	int k;
	struct s_7e6060* slot;

	if (obj == 0) {
		return;
	}
	if (*(char**) (obj + 0x88) != ((char*) d3_ActiveScene)) {
		return;
	}
	for (i = 0; i < 64; i++) {
		if (d2_HoverTooltipEntries[i].o == obj) {
			return;
		}
	}
	for (k = 0; k < 64; k++) {
		if (d2_HoverTooltipEntries[k].o == 0) {
			break;
		}
	}
	if (k >= 64) {
		int now;

		now = gm_GameTicks;
		k = -1;
		for (i = 0; i < 64; i++) {
			if (d2_HoverTooltipEntries[i].t < now) {
				k = i;
			}
		}
		if (k == -1) {
			return;
		}
	}
	slot = &d2_HoverTooltipEntries[k];
	slot->t = gm_GameTicks;
	slot->o = obj;
	slot->a = text_id;
	*(void**) (obj + 0x228) = (void*) d2_ClearHoverTooltipSlot;
	if (name != 0) {
		strcpy(slot->name, name);
	}
	else {
		slot->name[0] = 0;
	}
}
