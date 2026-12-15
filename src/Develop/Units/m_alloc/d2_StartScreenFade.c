#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct Sprite {
	int a7;
	char pad4[0x44 - 4];
	int a1;
	int a2;
	int a3;
	int a4;
	int a6;
	int t0;
	int t1;
	void* tex;
} Sprite;
/* SIZE 0x64 */

void* d3_LoadTextureWithDefaultTint(int name, int a2);

#define OVERLAY_SPRITE_SLOT_COUNT 0x20

/* ADDRESS: GOLDTL 0x004730c0 */
/* ADDRESS: GOLDDE 0x004660d0 */
Sprite* d2_StartScreenFade(int a1, int a2, int a3, int a4, int textureName, int a6, int a7)
{
	int i;
	Sprite* sprite;

	for (i = 0; i < OVERLAY_SPRITE_SLOT_COUNT; i++) {
		if (((Sprite**) d2_OverlaySprites)[i] == 0) {
			break;
		}
	}
	if (i >= OVERLAY_SPRITE_SLOT_COUNT) {
		return 0;
	}
	sprite = m_alloc(100, str_d2_fadeinfo);
	sprite->a1 = a1;
	sprite->a2 = a2;
	sprite->a3 = a3;
	sprite->a4 = a4;
	sprite->a7 = a7;
	sprite->a6 = a6;
	sprite->tex = d3_LoadTextureWithDefaultTint(textureName, 0);
	sprite->t0 = tb_TimerTicks;
	sprite->t1 = tb_TimerTicks;
	((Sprite**) d2_OverlaySprites)[i] = sprite;
	return sprite;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_f8f0a0[94104];
#endif
