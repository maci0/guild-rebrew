/* ADDRESS: GOLD 0x00476890 */
int d2_DrawAnimatedSprite(void)
{
	int* sprite;
	int flags;
	int frame;
	int x, y;
	int ticks;
	int tmp;
	int end;
	float alpha;
	float denom;
	int has_frame;
	int i;

	sprite = (int*) *(int*) 0x6333d8;
	has_frame = 0;
	ticks = *(int*) 0x6333d8;
	tmp = ticks - *(int*) ((char*) sprite + 0x58);
	end = *(int*) ((char*) sprite + 0x5c);
	denom = (float) (unsigned int) tmp;
	if ((unsigned int) (ticks - end) > 3) {
		frame = end - *(int*) ((char*) sprite + 0x58) + 3;
		denom = (float) frame;
	}
	flags = *sprite;
	if (flags & 1) {
		alpha = (float) *(int*) ((char*) sprite + 0x54) / denom;
	}
	else if (flags & 2) {
		alpha = 1.0f - (float) *(int*) ((char*) sprite + 0x54) / denom;
	}
	if (alpha > 0.0f) {
		if (alpha == 1.0f) {
			alpha = 1.0f;
		}
	}
	else {
		alpha = 0.0f;
	}
	x = *(int*) ((char*) sprite + 0x4c) / 2 + *(int*) ((char*) sprite + 0x44);
	y = *(int*) ((char*) sprite + 0x50) / 2 + *(int*) ((char*) sprite + 0x48);
	if (*(int*) ((char*) *(int*) 0x6333d8 + 0x34)) {
		((void (*)(int*)) 0x4790d0)(*(int*) 0x6333d8);
		has_frame = 1;
	}
	((void (*)(int, float, float, int*, int, int, int)) 0x448270)(
		*(int*) &alpha,
		(float) (*(int*) ((char*) sprite + 0x60) + *(int*) ((char*) sprite + 0x74)) / denom,
		(float) *(int*) ((char*) sprite + 0x4c) / denom,
		(int*) *(int*) ((char*) sprite + 0x60),
		x,
		y,
		0
	);
	if (has_frame) {
		((void (*)(int*)) 0x479010)(*(int*) 0x6333d8);
	}
	flags = *sprite;
	if ((flags & 4) && (flags & 8)) {
		if (*(int*) ((char*) sprite + 0x4c) + *(int*) ((char*) sprite + 0x44) > *(int*) 0xfb9068) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070, 0);
		}
		if (*(int*) ((char*) sprite + 0x48) < *(int*) 0xfb9064) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				*(int*) 0xfb9064,
				*(int*) 0xfb9064 - *(int*) ((char*) sprite + 0x48),
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				*(int*) ((char*) sprite + 0x48)
			);
		}
		if (*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				*(int*) 0xfb906c,
				*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) - *(int*) 0xfb906c,
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				*(int*) 0xfb906c
			);
		}
		((void (*)(int*)) 0x476850)(sprite);
	}
	else {
		if ((flags & 1) && alpha > 1.0) {
			*sprite = flags | 4;
		}
		else if ((flags & 2) && alpha != 0.0) {
			*sprite = flags | 4;
		}
		if (*(int*) ((char*) sprite + 0x4c) + *(int*) ((char*) sprite + 0x44) > *(int*) 0xfb9068) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070, 0);
		}
		if (*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				*(int*) 0xfb906c,
				*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) - *(int*) 0xfb906c,
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				0
			);
		}
		*(int*) ((char*) sprite + 0x5c) = *(int*) 0x6333d8;
	}
	return 0;
}
