/* ADDRESS: GOLD 0x00449de0 */
int d3_BlendLightSet(void)
{
	typedef void(__cdecl * TravFn)(int, int, int, int, int);
	char buf[24];
	int idx;
	int nextIdx;
	float diff0;
	float diff1;
	float diff2;
	unsigned char* srcCur;
	unsigned char* srcNext;
	unsigned char* dst;
	idx = *(int*) (buf + 28);
	if ((unsigned) idx >= 7 || *(float*) (buf + 32) < 0.0f || *(float*) (buf + 32) > 1.0f) {
		return 0;
	}
	*(int*) (buf + 12) = idx;
	*(int*) (buf + 16) = 0;
	*(float*) (buf + 4) = (float) *(__int64*) (buf + 12) + *(float*) (buf + 32);
	((TravFn) (void*) 0x00448da0)(*(int*) 0x005eb9a0, 0, 30, 0x00448d00, (int) (buf + 4));
	if (*(float*) (buf + 36) != 1.0f) {
		((TravFn) (void*) 0x00448da0)(*(int*) 0x005eb9a0, 0, 8, 0x00448d50, (int) (buf + 36));
	}
	nextIdx = ((unsigned) idx + 1) % 7;
	diff0 = *(float*) (0x00fba9c0 + nextIdx * 96) - *(float*) (0x00fba9c0 + idx * 96);
	diff1 = *(float*) (0x00fba9c4 + nextIdx * 96) - *(float*) (0x00fba9c4 + idx * 96);
	diff2 = *(float*) (0x00fba9c8 + nextIdx * 96) - *(float*) (0x00fba9c8 + idx * 96);
	*(float*) 0x00633b10 = (*(float*) (0x00fba9c0 + idx * 96) + diff0 * *(float*) (buf + 32)) * *(float*) (buf + 36);
	*(float*) 0x00633b14 = (*(float*) (0x00fba9c4 + idx * 96) + diff1 * *(float*) (buf + 32)) * *(float*) (buf + 36);
	*(float*) 0x00633b18 = (*(float*) (0x00fba9c8 + idx * 96) + diff2 * *(float*) (buf + 32)) * *(float*) (buf + 36);
	*(float*) 0x005fcc74 =
		*(float*) 0x00633b18 * 0.11f + *(float*) 0x00633b14 * *(float*) 0x005eb99c + *(float*) 0x00633b10 * 0.3f;
	diff0 = *(float*) (0x00fba9cc + nextIdx * 96) - *(float*) (0x00fba9cc + idx * 96);
	diff1 = *(float*) (0x00fba9d0 + nextIdx * 96) - *(float*) (0x00fba9d0 + idx * 96);
	diff2 = *(float*) (0x00fba9d4 + nextIdx * 96) - *(float*) (0x00fba9d4 + idx * 96);
	*(float*) 0x00633b1c = *(float*) (0x00fba9cc + idx * 96) + diff0 * *(float*) (buf + 32);
	*(float*) 0x00633b20 = *(float*) (0x00fba9d0 + idx * 96) + diff1 * *(float*) (buf + 32);
	*(float*) 0x00633b24 = *(float*) (0x00fba9d4 + idx * 96) + diff2 * *(float*) (buf + 32);
	*(float*) buf = 1.0f - *(float*) (buf + 32);
	srcNext = (unsigned char*) 0x00fba9d9 + nextIdx * 96;
	srcCur = (unsigned char*) 0x00fba9d9 + idx * 96;
	dst = (unsigned char*) 0x00fba961;
	do {
		dst[1] = (unsigned char) (int) ((float) srcCur[1] * *(float*) buf + (float) srcNext[1] * *(float*) (buf + 32));
		dst[0] = (unsigned char) (int) ((float) srcCur[0] * *(float*) buf + (float) srcNext[0] * *(float*) (buf + 32));
		dst[-1] =
			(unsigned char) (int) ((float) srcCur[-1] * *(float*) buf + (float) srcNext[-1] * *(float*) (buf + 32));
		dst += 12;
		srcCur += 12;
		srcNext += 12;
		*(float*) (dst - 9) = *(float*) buf * *(float*) (srcCur - 9) + *(float*) (buf + 32) * *(float*) (srcNext - 9);
		*(float*) (dst - 5) = *(float*) buf * *(float*) (srcCur - 5) + *(float*) (buf + 32) * *(float*) (srcNext - 5);
	} while ((int) dst < 0x00fba9a9);
	((void(__cdecl*)(int))(void*) 0x00453c00)(*(int*) (buf + 40));
	*(float*) 0x005fbcfc = *(float*) (buf + 32);
	if (*(int*) 0x005fbc00 != 0) {
		((unsigned char*) (unsigned) *(int*) 0x005fbc00)[0xaa6] =
			(unsigned char) (int) ((float) ((unsigned char*) 0x00fb91c0)[nextIdx * 4 + 2] * *(float*) (buf + 32) +
								   (float) ((unsigned char*) 0x00fb91c0)[idx * 4 + 2] * *(float*) buf);
		((unsigned char*) (unsigned) *(int*) 0x005fbc00)[0xaa5] =
			(unsigned char) (int) ((float) ((unsigned char*) 0x00fb91c0)[nextIdx * 4 + 1] * *(float*) (buf + 32) +
								   (float) ((unsigned char*) 0x00fb91c0)[idx * 4 + 1] * *(float*) buf);
		((unsigned char*) (unsigned) *(int*) 0x005fbc00)[0xaa4] =
			(unsigned char) (int) ((float) ((unsigned char*) 0x00fb91c0)[nextIdx * 4] * *(float*) (buf + 32) +
								   (float) ((unsigned char*) 0x00fb91c0)[idx * 4] * *(float*) buf);
	}
	return 1;
}
