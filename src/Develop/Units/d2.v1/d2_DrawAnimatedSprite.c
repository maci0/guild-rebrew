extern short d2_ScreenHeight;
extern short d2_ViewportWidth;

extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;
extern int tb_TimerTicks;

extern void d2_AddDirtyRect();
extern void d2_FreeOverlaySprite();
extern void d3_UnlockSurfaceHandle();
extern void d2_LockSurface();
/* ADDRESS: GOLD 0x00476890 */
/* ADDRESS: GOLDDE 0x004768a0 */
int d2_DrawAnimatedSprite(void)
{
	int* sprite;
	int* anim;
	int flags;
	float ftmp;
	int x, y;
	int cx;
	int has_frame;
	float alpha;
	__int64 tmp;
	int frame;
	int ticks;

	ticks = *(volatile int*) &tb_TimerTicks;
	sprite = (int*) tb_TimerTicks;
	anim = sprite;
	has_frame = 0;
	tmp = (unsigned int) (ticks - *(int*) ((char*) sprite + 0x58));
	ftmp = (float) tmp;
	if ((unsigned int) (*(volatile int*) &tb_TimerTicks - *(int*) ((char*) sprite + 0x5c)) > 3) {
		frame = *(int*) ((char*) sprite + 0x5c) - *(int*) ((char*) sprite + 0x58) + 3;
		ftmp = (float) frame;
	}
	flags = *sprite;
	if (flags & 1) {
		alpha = ftmp / *(int*) ((char*) sprite + 0x54);
	}
	else if (flags & 2) {
		alpha = 1.0f - ftmp / *(int*) ((char*) sprite + 0x54);
	}
	if (!(alpha > 0.0f)) {
		alpha = 0.0f;
	}
	else if (!(alpha < 1.0f)) {
		alpha = 1.0f;
	}
	x = *(int*) ((char*) sprite + 0x4c) / 2 + *(int*) ((char*) sprite + 0x44);
	y = *(int*) ((char*) sprite + 0x50) / 2 + *(int*) ((char*) sprite + 0x48);
	if (*(int*) ((char*) anim + 0x34)) {
		((void (*)(int*)) d3_UnlockSurfaceHandle)(anim);
		has_frame = 1;
	}
	tmp = *(unsigned int*) ((char*) *(int*) ((char*) sprite + 0x60) + 0x74);
	((void (*)(int*, int, int, int, float, float, float)) 0x448270)(
		*(int*) ((char*) sprite + 0x60),
		x,
		y,
		0,
		(float) *(int*) ((char*) sprite + 0x4c) / (float) tmp,
		(float) *(int*) ((char*) sprite + 0x50) / (float) tmp,
		alpha
	);
	if (has_frame) {
		((void (*)(int*)) d2_LockSurface)(anim);
	}
	flags = *sprite;
	if ((flags & 4) && (flags & 8)) {
		frame = *(int*) ((char*) sprite + 0x4c);
		frame += *(int*) ((char*) sprite + 0x44);
		if (frame > d2_DirtyMinX) {
			((void (*)(int, int, int, int))
				 d2_AddDirtyRect)(d2_DirtyMinX, 0, (short) d2_ViewportWidth - d2_DirtyMinX, (short) d2_ScreenHeight);
			cx = d2_DirtyMinX;
		}
		else {
			cx = d2_DirtyMinX;
		}
		if (*(int*) ((char*) sprite + 0x48) < d2_DirtyMaxY) {
			((void (*)(int, int, int, int)) d2_AddDirtyRect)(
				cx,
				*(int*) ((char*) sprite + 0x48),
				(short) d2_ViewportWidth - cx,
				d2_DirtyMaxY - *(int*) ((char*) sprite + 0x48)
			);
			cx = d2_DirtyMinX;
		}
		frame = *(int*) ((char*) sprite + 0x50);
		frame += *(int*) ((char*) sprite + 0x48);
		if (frame > d2_DirtyMinY) {
			((void (*)(int, int, int, int))
				 d2_AddDirtyRect)(cx, d2_DirtyMinY, (short) d2_ViewportWidth - cx, frame - d2_DirtyMinY);
		}
		((void (*)(int*)) d2_FreeOverlaySprite)(sprite);
	}
	else {
		if ((flags & 1) && alpha == 1.0) {
			*sprite = flags | 4;
		}
		else if ((flags & 2) && alpha == 0.0) {
			*sprite = flags | 4;
		}
		if (*(int*) ((char*) sprite + 0x4c) + *(int*) ((char*) sprite + 0x44) > d2_DirtyMinX) {
			((void (*)(int, int, int, int))
				 d2_AddDirtyRect)(d2_DirtyMinX, 0, (short) d2_ViewportWidth - d2_DirtyMinX, (short) d2_ScreenHeight);
		}
		if (*(int*) ((char*) sprite + 0x48) + *(int*) ((char*) sprite + 0x50) > d2_DirtyMinY) {
			((void (*)(int, int, int, int)) d2_AddDirtyRect)(
				0,
				*(int*) 0xfb906c,
				(short) d2_ViewportWidth,
				*(int*) ((char*) sprite + 0x48) + *(int*) ((char*) sprite + 0x50) - *(int*) 0xfb906c
			);
		}
		*(int*) ((char*) sprite + 0x5c) = tb_TimerTicks;
	};
}
