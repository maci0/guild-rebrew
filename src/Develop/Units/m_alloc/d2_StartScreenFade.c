#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct Sprite {
	int fade_flags;
	char pad4[0x44 - 4];
	int left;
	int top;
	int width;
	int height;
	int duration_ticks;
	int start_tick;
	int last_update_tick;
	void* texture;
} Sprite;
/* SIZE 0x64 */

void* d3_LoadTextureWithDefaultTint(int name, int force_full_resolution);

#define OVERLAY_SPRITE_SLOT_COUNT 0x20

/* ADDRESS: GOLDTL 0x004730c0 */
/* ADDRESS: GOLDDETL 0x004660d0 */
Sprite* d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	int textureName,
	int duration_ticks,
	int fade_flags
)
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
	sprite->left = left;
	sprite->top = top;
	sprite->width = width;
	sprite->height = height;
	sprite->fade_flags = fade_flags;
	sprite->duration_ticks = duration_ticks;
	sprite->texture = d3_LoadTextureWithDefaultTint(textureName, 0);
	sprite->start_tick = tb_TimerTicks;
	sprite->last_update_tick = tb_TimerTicks;
	((Sprite**) d2_OverlaySprites)[i] = sprite;
	return sprite;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_f8f0a0[94104];
#endif
