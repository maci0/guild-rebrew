#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct OVERLAY_SPRITE {
	int flags;
	int unk_04[0x10];
	int x;
	int y;
	int width;
	int height;
	int duration;
	int start_tick;
	int last_tick;
	char* texture;
} OVERLAY_SPRITE;

extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;

int d2_LockSurface(char* surface);
void d2_UnlockSurface(char* surface);
char d3_DrawRotatedTextureQuad(char* texture, int x, int y, int a4, float sx, float sy, float alpha);

/* ADDRESS: GOLD 0x00476890 */
/* ADDRESS: GOLDDE 0x004768a0 */
int d2_DrawAnimatedSprite(void* spriteArg, char* surface)
{
	OVERLAY_SPRITE* sprite = (OVERLAY_SPRITE*) spriteArg;
	float elapsed;
	float alpha;
	int x;
	int y;
	int unlocked;

	unlocked = 0;
	elapsed = (float) (unsigned int) (tb_TimerTicks - sprite->start_tick);
	if ((unsigned int) (tb_TimerTicks - sprite->last_tick) > 3) {
		elapsed = (float) (sprite->last_tick - sprite->start_tick + 3);
	}
	if (sprite->flags & 1) {
		alpha = elapsed / sprite->duration;
	}
	else if (sprite->flags & 2) {
		alpha = 1.0f - elapsed / sprite->duration;
	}
	if (!(alpha > 0.0f)) {
		alpha = 0.0f;
	}
	else if (!(alpha < 1.0f)) {
		alpha = 1.0f;
	}
	x = sprite->width / 2 + sprite->x;
	y = sprite->height / 2 + sprite->y;
	if (*(int*) (surface + 0x34)) {
		d2_UnlockSurface(surface);
		unlocked = 1;
	}
	d3_DrawRotatedTextureQuad(
		sprite->texture,
		x,
		y,
		0,
		(float) sprite->width / *(unsigned int*) (sprite->texture + 0x74),
		(float) sprite->height / *(unsigned int*) (sprite->texture + 0x74),
		alpha
	);
	if (unlocked) {
		d2_LockSurface(surface);
	}
	if ((sprite->flags & 4) && (sprite->flags & 8)) {
		if (sprite->x + sprite->width > d2_DirtyMinX) {
			d2_AddDirtyRect(d2_DirtyMinX, 0, d2_ViewportWidth - d2_DirtyMinX, d2_ScreenHeight);
		}
		if (sprite->y < d2_DirtyMaxY) {
			d2_AddDirtyRect(d2_DirtyMinX, sprite->y, d2_ViewportWidth - d2_DirtyMinX, d2_DirtyMaxY - sprite->y);
		}
		if (sprite->y + sprite->height > d2_DirtyMinY) {
			d2_AddDirtyRect(
				d2_DirtyMinX,
				d2_DirtyMinY,
				d2_ViewportWidth - d2_DirtyMinX,
				sprite->y + sprite->height - d2_DirtyMinY
			);
		}
		d2_ReleaseOverlaySprite(sprite);
	}
	else {
		if (((sprite->flags & 1) && alpha == 1.0) || ((sprite->flags & 2) && alpha == 0.0)) {
			sprite->flags |= 4;
		}
		if (sprite->x + sprite->width > d2_DirtyMinX) {
			d2_AddDirtyRect(d2_DirtyMinX, 0, d2_ViewportWidth - d2_DirtyMinX, d2_ScreenHeight);
		}
		if (sprite->y + sprite->height > d2_DirtyMinY) {
			d2_AddDirtyRect(0, d2_DirtyMinY, d2_ViewportWidth, sprite->y + sprite->height - d2_DirtyMinY);
		}
		sprite->last_tick = tb_TimerTicks;
	}
}

/* ADDRESS: GOLDDE 0x00476b10 */
/* ADDRESS: GOLD 0x00476b00 */
void d2_DrawAllSprites(void)
{
	int p;
	for (p = (int) d2_OverlaySprites; p < ((int) d2_OverlaySprites + 0x80); p += 4) {
		if (*(int*) p != 0) {
			d2_DrawAnimatedSprite(*(void**) p, (char*) d2_ScreenSurface);
		}
	}
}

/* clang-format on */

/* ADDRESS: GOLDDE 0x00476b40 */
/* ADDRESS: GOLD 0x00476b30 */
void d2_ClearOverlaySprites(void)
{
	char** p;
	/* Native comparison treats the cursor addresses as signed 32-bit values. */
	for (p = d2_OverlaySprites; (int) p < (int) (d2_OverlaySprites + 32); p++) {
		if (*p != 0) {
			d2_ReleaseOverlaySprite(*p);
			*p = 0;
		}
	}
}
