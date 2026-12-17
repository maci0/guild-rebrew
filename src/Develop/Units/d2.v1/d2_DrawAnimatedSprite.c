/* ADDRESS: GOLD 0x00476890 */
int d2_DrawAnimatedSprite(void)
{
	int* sprite;
	int* anim;
	int flags;
	int frame;
	int x, y;
	int cx;
	int has_frame;
	float alpha;
	__int64 tmp;
	float ftmp;
	int ticks;

	ticks = *(volatile int*) 0x6333d8;
	sprite = (int*) *(int*) 0x6333d8;
	anim = sprite;
	has_frame = 0;
	tmp = (unsigned int) (ticks - *(int*) ((char*) sprite + 0x58));
	ftmp = (float) tmp;
	if ((unsigned int) (*(volatile int*) 0x6333d8 - *(int*) ((char*) sprite + 0x5c)) > 3) {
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
		((void (*)(int*)) 0x4790d0)(anim);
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
		((void (*)(int*)) 0x479010)(anim);
	}
	flags = *sprite;
	if ((flags & 4) && (flags & 8)) {
		frame = *(int*) ((char*) sprite + 0x4c);
		frame += *(int*) ((char*) sprite + 0x44);
		if (frame > *(int*) 0xfb9068) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, 0, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070);
			cx = *(int*) 0xfb9068;
		}
		else {
			cx = *(int*) 0xfb9068;
		}
		if (*(int*) ((char*) sprite + 0x48) < *(int*) 0xfb9064) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				cx,
				*(int*) ((char*) sprite + 0x48),
				(short) *(short*) 0xfb9072 - cx,
				*(int*) 0xfb9064 - *(int*) ((char*) sprite + 0x48)
			);
			cx = *(int*) 0xfb9068;
		}
		frame = *(int*) ((char*) sprite + 0x50);
		frame += *(int*) ((char*) sprite + 0x48);
		if (frame > *(int*) 0xfb906c) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(cx, *(int*) 0xfb906c, (short) *(short*) 0xfb9072 - cx, frame - *(int*) 0xfb906c);
		}
		((void (*)(int*)) 0x476850)(sprite);
	}
	else {
		if ((flags & 1) && alpha == 1.0) {
			*sprite = flags | 4;
		}
		else if ((flags & 2) && alpha == 0.0) {
			*sprite = flags | 4;
		}
		if (*(int*) ((char*) sprite + 0x4c) + *(int*) ((char*) sprite + 0x44) > *(int*) 0xfb9068) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, 0, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070);
		}
		if (*(int*) ((char*) sprite + 0x48) + *(int*) ((char*) sprite + 0x50) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				0,
				*(int*) 0xfb906c,
				(short) *(short*) 0xfb9072,
				*(int*) ((char*) sprite + 0x48) + *(int*) ((char*) sprite + 0x50) - *(int*) 0xfb906c
			);
		}
		*(int*) ((char*) sprite + 0x5c) = *(int*) 0x6333d8;
	};
}
