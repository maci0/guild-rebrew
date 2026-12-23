#include "Develop/Units/d2.v1/d2_gui.h"

extern short d2_ScreenHeight;
extern short d2_ViewportWidth;

extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;

typedef struct OVERLAY_SPRITE {
	int flags;        /* 0x00: 1 fades in, 2 fades out, 4 done, 8 released when done */
	int unk_04[0x10]; /* 0x04 */
	int x;            /* 0x44 */
	int y;            /* 0x48 */
	int width;        /* 0x4c */
	int height;       /* 0x50 */
	int duration;     /* 0x54 */
	int start_tick;   /* 0x58 */
	int last_tick;    /* 0x5c */
	char* texture;    /* 0x60 */
} OVERLAY_SPRITE;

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
