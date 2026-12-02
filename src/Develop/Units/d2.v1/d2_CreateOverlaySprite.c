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
// SIZE 0x64

#include "Develop/Units/d2.v1/client_sprites.h"
extern volatile int tb_TimerTicks;
extern char s_67d8b0[];

void* __cdecl m_alloc(int size, const char* tag);
void* __cdecl d3_CreateSceneResource(int name, int a2);

/* GOLD twin of GOLDTL d2_StartScreenFade: passes 1, not 0, as the second
 * argument of the texture load. */
/* ADDRESS: GOLD 0x004767c0 */
Sprite* __cdecl d2_CreateOverlaySprite(int x, int y, int w, int h, int textureName, int duration, int flags)
{
	int i;
	Sprite* p;

	for (i = 0; i < 0x20; i++) {
		if (((Sprite**)d2_OverlaySprites)[i] == 0) {
			break;
		}
	}
	if (i >= 0x20) {
		return 0;
	}
	p = (Sprite*) m_alloc(100, s_67d8b0);
	p->a1 = x;
	p->a2 = y;
	p->a3 = w;
	p->a4 = h;
	p->a7 = flags;
	p->a6 = duration;
	p->tex = d3_CreateSceneResource(textureName, 1);
	p->t0 = tb_TimerTicks;
	p->t1 = tb_TimerTicks;
	((Sprite**)d2_OverlaySprites)[i] = p;
	return p;
}
