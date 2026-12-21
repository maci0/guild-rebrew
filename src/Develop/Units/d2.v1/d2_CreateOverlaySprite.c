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

#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d2.v1/d2_gui.h"

void* m_alloc(int size, const char* tag);
void* d3_CreateSceneResource(int name, int top);

/* GOLD twin of GOLDTL d2_StartScreenFade: passes 1, not 0, as the second
 * argument of the texture load. */
/* ADDRESS: GOLD 0x004767c0 */
/* ADDRESS: GOLDDE 0x004767d0 */
Sprite* d2_CreateOverlaySprite(int x, int y, int w, int h, int textureName, int duration, int flags)
{
	int i;
	Sprite* p;

	for (i = 0; i < 0x20; i++) {
		if (((Sprite**) d2_OverlaySprites)[i] == 0) {
			break;
		}
	}
	if (i >= 0x20) {
		return 0;
	}
	p = m_alloc(100, str_d2_fadeinfo);
	p->left = x;
	p->top = y;
	p->width = w;
	p->height = h;
	p->fade_flags = flags;
	p->duration_ticks = duration;
	p->texture = d3_CreateSceneResource(textureName, 1);
	p->start_tick = tb_TimerTicks;
	p->last_update_tick = tb_TimerTicks;
	((Sprite**) d2_OverlaySprites)[i] = p;
	return p;
}
