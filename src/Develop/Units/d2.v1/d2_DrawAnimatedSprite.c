/* ADDRESS: GOLD 0x00476890 */
int d2_DrawAnimatedSprite(void)
{
	int* sprite;
	int* anim;
	int flags;
	int frame;
	int x, y, w, h;
	int cx, cy, cw, ch;
	int scale_num, scale_den;
	int has_frame;
	float alpha;
	int tmp;
	float ftmp;
	int i;

	sprite = (int*) *(int*) 0x6333d8;
	anim = (int*) *(int*) 0x6333d8;
	has_frame = 0;
	frame = 0;
	tmp = sprite - *(int*) ((char*) sprite + 0x58);
	if ((unsigned int) (anim - *(int*) ((char*) sprite + 0x5c)) > 3) {
		frame = *(int*) ((char*) sprite + 0x5c) - *(int*) ((char*) sprite + 0x58) + 3;
	}
	alpha = 1.0f;
	flags = *sprite;
	if (flags & 1) {
		alpha = (float) *(int*) ((char*) sprite + 0x54) / alpha;
		if (flags & 2) {
			alpha = alpha - *(float*) 0x5eb780;
		}
	}
	else if (flags & 2) {
		alpha = (float) *(int*) ((char*) sprite + 0x54) / alpha;
		alpha = alpha - *(float*) 0x5eb780;
	}
	if (alpha <= *(float*) 0x5eb788) {
		alpha = 0.0f;
	}
	else if (alpha >= *(float*) 0x5eb780) {
		alpha = 1.0f;
	}
	x = *(int*) ((char*) sprite + 0x4c) / 2 + *(int*) ((char*) sprite + 0x44);
	y = *(int*) ((char*) sprite + 0x50) / 2 + *(int*) ((char*) sprite + 0x48);
	if (*(int*) ((char*) *(int*) 0x6333d8 + 0x34)) {
		((void (*)(int*)) 0x4790d0)(*(int*) 0x6333d8);
		has_frame = 1;
	}
	scale_num = (int) (*(int*) ((char*) sprite + 0x60) + *(int*) ((char*) sprite + 0x74));
	scale_den = *(int*) ((char*) sprite + 0x50);
	((
		void (*)(int, int, int, int, int, int, int)
	) 0x448270)(*(int*) ((char*) sprite + 0x4c), x, y, *(int*) ((char*) sprite + 0x50), scale_num, scale_den, 0);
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
		if (*(int*) ((char*) sprite + 0x50) < *(int*) 0xfb9064) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				*(int*) 0xfb9064,
				*(int*) 0xfb9064 - *(int*) ((char*) sprite + 0x50),
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				*(int*) ((char*) sprite + 0x50)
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
		if ((flags & 1) && alpha < *(double*) 0x5eb8a8) {
			*sprite = flags | 4;
		}
		else if ((flags & 2) && alpha <= *(double*) 0x5eb830) {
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
