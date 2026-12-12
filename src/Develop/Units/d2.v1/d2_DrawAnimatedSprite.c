/* ADDRESS: GOLD 0x00476890 */
int d2_DrawAnimatedSprite(void)
{
	int has_frame;
	int frame;
	int x, y;
	int cx, cy, cw, ch;
	int scale_num;
	int flags;
	float alpha;
	__int64 tmp;
	int* sprite;
	int* anim;

	sprite = (int*) *(int*) 0x6333d8;
	anim = (int*) *(int*) 0x6333d8;
	has_frame = 0;
	frame = 0;
	tmp = (int) anim - *(int*) ((char*) sprite + 0x58);
	alpha = (float) tmp;
	if ((unsigned int) ((int) anim - *(int*) ((char*) sprite + 0x5c)) > 3) {
		frame = *(int*) ((char*) sprite + 0x5c) - *(int*) ((char*) sprite + 0x58) + 3;
		alpha = (float) frame;
	}
	flags = *sprite;
	if (flags & 1) {
		alpha = (float) *(int*) ((char*) sprite + 0x54) / alpha;
	}
	else if (flags & 2) {
		alpha = (float) *(int*) ((char*) sprite + 0x54) / alpha;
		alpha = *(float*) 0x5eb780 - alpha;
	}
	if (alpha < *(float*) 0x5eb788) {
		alpha = 0.0f;
	}
	else if (alpha == *(float*) 0x5eb780) {
		alpha = 1.0f;
	}
	cx = *(int*) ((char*) sprite + 0x4c);
	cy = *(int*) ((char*) sprite + 0x44);
	cw = *(int*) ((char*) sprite + 0x50);
	ch = *(int*) ((char*) sprite + 0x48);
	x = cx / 2 + cy;
	y = cw / 2 + ch;
	if (*(int*) ((char*) *(int*) 0x6333d8 + 0x34)) {
		((void (*)(int*)) 0x4790d0)(*(int*) 0x6333d8);
		has_frame = 1;
	}
	scale_num = *(int*) (*(int*) ((char*) sprite + 0x60) + 0x74);
	((void (*)(int, int, int, int, float, float, int)) 0x448270)(
		*(int*) ((char*) sprite + 0x60),
		x,
		y,
		0,
		(float) (cx / (double) ((__int64) scale_num)),
		(float) (cw / (double) ((__int64) scale_num)),
		*(int*) &alpha
	);
	if (has_frame) {
		((void (*)(int*)) 0x479010)(*(int*) 0x6333d8);
	}
	flags = *sprite;
	if ((flags & 4) && (flags & 8)) {
		if (cx + cy > *(int*) 0xfb9068) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070, 0);
		}
		if (ch < *(int*) 0xfb9064) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, ch, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, *(int*) 0xfb9064 - ch);
		}
		if (cw + ch > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				*(int*) 0xfb9068,
				*(int*) 0xfb906c,
				(short) *(short*) 0xfb9072 - *(int*) 0xfb9068,
				cw + ch - *(int*) 0xfb906c
			);
		}
		((void (*)(int*)) 0x476850)(sprite);
	}
	else {
		if ((flags & 1) && alpha < *(double*) 0x5eb8a8) {
			*sprite = flags | 4;
		}
		else if ((flags & 2) && alpha >= *(double*) 0x5eb830) {
			*sprite = flags | 4;
		}
		if (cx + cy > *(int*) 0xfb9068) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070, 0);
		}
		if (cw + ch > *(int*) 0xfb906c) {
			((
				void (*)(int, int, int, int)
			) 0x468ea0)(0, *(int*) 0xfb906c, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, cw + ch - *(int*) 0xfb906c);
		}
		*(int*) ((char*) sprite + 0x5c) = *(int*) 0x6333d8;
	}
	return 0;
}
