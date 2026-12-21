/* clang-format off */
#include "Develop/Units/d2.v1/d2_hud_rect_slot.h"
/* clang-format on */

extern int d2_HudRectSlotCount;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

#if defined(REBREW_GOLD)
typedef struct {
	short a;
	short b;
	short c;
	short d;
	int e;
	int used;
} GoldHudRectSlot;
extern GoldHudRectSlot d2_HudRectSlots[];
#define HUD_RECT_SLOT GoldHudRectSlot
#define HUD_RECT_TABLE d2_HudRectSlots
#define HUD_RECT_COUNT d2_HudRectSlotCount
#define HUD_RECT_HOVERED sv_ActiveSceneDialogId
#else
extern D2_HUD_RECT_SLOT d2_HudRectSlots[];
#define HUD_RECT_SLOT D2_HUD_RECT_SLOT
#define HUD_RECT_TABLE d2_HudRectSlots
#define HUD_RECT_COUNT d2_HudRectSlotCount
#define HUD_RECT_HOVERED sv_ActiveSceneDialogId
#endif

/* ADDRESS: GOLD 0x00478880 */
/* ADDRESS: GOLDTL 0x00475290 */
/* ADDRESS: GOLDDETL 0x00467f40 */
/* ADDRESS: GOLDDE 0x00478890 */
int d2_AllocHudRectSlot(int a, int b, int c, int d, int e)
{
	int n;
	HUD_RECT_SLOT* p;

	n = HUD_RECT_COUNT + 1;
	HUD_RECT_COUNT = n;
	HUD_RECT_HOVERED = n;
	if (n > 0x40) {
		return 0;
	}
	p = &HUD_RECT_TABLE[n];
	p->a = a;
	p->b = b;
	p->c = c;
	p->d = d;
	p->e = e;
	p->used = 1;
	return n;
}

/* ADDRESS: GOLD 0x004788e0 */
/* ADDRESS: GOLDTL 0x004752e0 */
/* ADDRESS: GOLDDETL 0x00467f90 */
/* ADDRESS: GOLDDE 0x004788f0 */
void d2_FreeHudRectSlot(int i)
{
	if (HUD_RECT_COUNT >= 1 && i >= 0) {
		memset(&HUD_RECT_TABLE[i], 0, sizeof(HUD_RECT_TABLE[i]));
		HUD_RECT_COUNT--;
	}
}
