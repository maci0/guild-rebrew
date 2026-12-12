/* ADDRESS: GOLD 0x00476890 */
int d2_DrawAnimatedSprite(void)
{
	int* sprite;
	int* anim;
	int flags;
	int frame;
	int x, y;
	int has_frame;
	float alpha;
	int tmp;
	double ftmp;

	sprite = (int*) *(int*) 0x6333d8;
	anim = (int*) *(int*) 0x6333d8;
	has_frame = 0;
	frame = 0;
	tmp = (int) anim - *(int*) ((char*) sprite + 0x58);
	ftmp = (double) (unsigned int) tmp;
	if ((unsigned int) ((int) anim - *(int*) ((char*) sprite + 0x5c)) > 3) {
		ftmp = (double) (*(int*) ((char*) sprite + 0x5c) - *(int*) ((char*) sprite + 0x58) + 3);
	}
	flags = *sprite;
	if (flags & 1) {
		alpha = (float) ((double) *(int*) ((char*) sprite + 0x54) / ftmp);
		if (flags & 2) {
			alpha = (float) ((double) *(int*) ((char*) sprite + 0x54) / ftmp - 1.0f);
		}
	}
	else if (flags & 2) {
		alpha = (float) ((double) *(int*) ((char*) sprite + 0x54) / ftmp - 1.0f);
	}
	if (alpha <= 0.0f) {
		alpha = 0.0f;
	}
	else if (alpha >= 1.0f) {
		alpha = 1.0f;
	}
	x = *(int*) ((char*) sprite + 0x4c) / 2 + *(int*) ((char*) sprite + 0x44);
	y = *(int*) ((char*) sprite + 0x50) / 2 + *(int*) ((char*) sprite + 0x48);
	if (*(int*) ((char*) *(int*) 0x6333d8 + 0x34)) {
		((void (*)(int*)) 0x4790d0)(*(int*) 0x6333d8);
		has_frame = 1;
	}
	((void (*)(int, int, int, int, float, float, float)) 0x448270)(
		*(int*) ((char*) sprite + 0x60),
		x,
		y,
		0,
		(float) *(int*) ((char*) sprite + 0x4c) / (float) *(int*) ((char*) sprite + 0x50),
		(float) *(int*) ((char*) *(int*) ((char*) sprite + 0x60) + 0x74) / (float) *(int*) ((char*) sprite + 0x50),
		alpha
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
				*(int*) 0xfb9068,
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				*(int*) ((char*) sprite + 0x48),
				*(int*) 0xfb9064 - *(int*) ((char*) sprite + 0x48)
			);
		}
		if (*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				*(int*) 0xfb9068,
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				*(int*) 0xfb906c,
				*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) - *(int*) 0xfb906c
			);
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
			) 0x468ea0)(*(int*) 0xfb9068, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070, 0);
		}
		if (*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				0,
				*(int*) 0xfb906c,
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) - *(int*) 0xfb906c
			);
		}
		*(int*) ((char*) sprite + 0x5c) = *(int*) 0x6333d8;
	}
	return 0;
}
