/* ADDRESS: GOLD 0x00476890 */
int d2_DrawAnimatedSprite(void)
{
	int* sprite;
	int flags;
	int x, y;
	int has_frame;
	int minX;
	__int64 tmp;
	int* tp;

	tp = (int*) &tmp;
	sprite = (int*) tp[3];
	has_frame = 0;
	minX = *(int*) ((char*) sprite + 0x58);
	tmp = (unsigned int) (*(volatile unsigned int*) 0x6333d8 - (unsigned int) minX);
	((float*) tp)[3] = (float) tmp;
	if ((unsigned int) (*(volatile unsigned int*) 0x6333d8 - *(unsigned int*) ((char*) sprite + 0x5c)) > 3) {
		tp[3] = *(int*) ((char*) sprite + 0x5c) - minX + 3;
		((float*) tp)[3] = (float) tp[3];
	}
	flags = *sprite;
	if (flags & 1) {
		((float*) tp)[3] = (float) tmp / (float) *(int*) ((char*) sprite + 0x54);
	}
	else if (flags & 2) {
		((float*) tp)[3] = 1.0f - (float) tmp / (float) *(int*) ((char*) sprite + 0x54);
	}
	if (!(((float*) tp)[3] > 0.0f)) {
		((float*) tp)[3] = 0.0f;
	}
	else if (!(((float*) tp)[3] < 1.0f)) {
		((float*) tp)[3] = 1.0f;
	}
	x = *(int*) ((char*) sprite + 0x4c) / 2 + *(int*) ((char*) sprite + 0x44);
	y = *(int*) ((char*) sprite + 0x50) / 2 + *(int*) ((char*) sprite + 0x48);
	if (*(int*) ((char*) tp[4] + 0x34)) {
		((void (*)(int*)) 0x4790d0)((int*) tp[4]);
		has_frame = 1;
	}
	flags = tp[3];
	tmp = (unsigned int) *(int*) ((char*) *(int*) ((char*) sprite + 0x60) + 0x74);
	((void (*)(int, int, int, int, float, float, int)) 0x448270)(
		*(int*) ((char*) sprite + 0x60),
		x,
		y,
		0,
		(float) *(int*) ((char*) sprite + 0x4c) / (float) tmp,
		(float) *(int*) ((char*) sprite + 0x50) / (float) tmp,
		flags
	);
	if (has_frame) {
		((void (*)(int*)) 0x479010)((int*) tp[4]);
	}
	flags = *sprite;
	if ((flags & 4) && (flags & 8)) {
		minX = *(int*) 0xfb9068;
		if (*(int*) ((char*) sprite + 0x4c) + *(int*) ((char*) sprite + 0x44) > minX) {
			((void (*)(int, int, int, int)
			) 0x468ea0)(minX, 0, (short) *(short*) 0xfb9072 - minX, (short) *(short*) 0xfb9070);
		}
		minX = *(int*) 0xfb9068;
		if (*(int*) ((char*) sprite + 0x48) < *(int*) 0xfb9064) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				minX,
				*(int*) ((char*) sprite + 0x48),
				(short) *(short*) 0xfb9072 - minX,
				*(int*) 0xfb9064 - *(int*) ((char*) sprite + 0x48)
			);
		}
		minX = *(int*) 0xfb9068;
		if (*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				minX,
				*(int*) 0xfb906c,
				(short) *(short*) 0xfb9072 - minX,
				*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) - *(int*) 0xfb906c
			);
		}
		((void (*)(int*)) 0x476850)(sprite);
	}
	else {
		if ((flags & 1) && ((float*) tp)[3] == *(double*) 0x5eb8a8) {
			*sprite = flags | 4;
		}
		else if ((flags & 2) && ((float*) tp)[3] == *(double*) 0x5eb830) {
			*sprite = flags | 4;
		}
		if (*(int*) ((char*) sprite + 0x4c) + *(int*) ((char*) sprite + 0x44) > *(int*) 0xfb9068) {
			((void (*)(int, int, int, int)
			) 0x468ea0)(*(int*) 0xfb9068, 0, (short) *(short*) 0xfb9072 - *(int*) 0xfb9068, (short) *(short*) 0xfb9070);
		}
		if (*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) > *(int*) 0xfb906c) {
			((void (*)(int, int, int, int)) 0x468ea0)(
				0,
				*(int*) 0xfb906c,
				(short) *(short*) 0xfb9072,
				*(int*) ((char*) sprite + 0x50) + *(int*) ((char*) sprite + 0x48) - *(int*) 0xfb906c
			);
		}
		*(int*) ((char*) sprite + 0x5c) = *(volatile int*) 0x6333d8;
	}
}
