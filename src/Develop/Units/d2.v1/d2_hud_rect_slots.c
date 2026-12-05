#include "Develop/Units/d2.v1/d2_hud_rect_slot.h"

extern int d2_HudRectSlotCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern D2_HUD_RECT_SLOT d2_HudRectSlots[];
#include <string.h>

#if defined(REBREW_GOLD)
typedef struct {
	short a;
	short b;
	short c;
	short d;
	int e;
	int used;
} GoldHudRectSlot;
#define HUD_RECT_SLOT GoldHudRectSlot
#define HUD_RECT_TABLE ((GoldHudRectSlot*) 0xf8a680)
#define HUD_RECT_COUNT (*(int*) 0xf8aa84)
#define HUD_RECT_HOVERED (*(int*) 0x5febb4)
#else
#define HUD_RECT_SLOT D2_HUD_RECT_SLOT
#define HUD_RECT_TABLE d2_HudRectSlots
#define HUD_RECT_COUNT d2_HudRectSlotCount
#define HUD_RECT_HOVERED sv_ActiveSceneDialogId
#endif

/* ADDRESS: GOLD 0x00478880 */
/* ADDRESS: GOLDTL 0x00475290 */
/* ADDRESS: GOLDDE 0x00467f40 */
int d2_AllocHudRectSlot(int a, int b, int c, int d, int e)
{
	int n;
	HUD_RECT_SLOT* p;

	n = HUD_RECT_COUNT + 1;
	HUD_RECT_COUNT = n;
	HUD_RECT_HOVERED = n;
	if (n > 0x40)
		return 0;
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
/* ADDRESS: GOLDDE 0x00467f90 */
void d2_FreeHudRectSlot(int i)
{
	if (HUD_RECT_COUNT >= 1 && i >= 0) {
#if defined(REBREW_GOLD)
		int* p = (int*) &HUD_RECT_TABLE[i];
		p[0] = 0;
		p[1] = 0;
		p[2] = 0;
		p[3] = 0;
#else
		memset(&HUD_RECT_TABLE[i], 0, sizeof(HUD_RECT_TABLE[i]));
#endif
		HUD_RECT_COUNT--;
	}
}
