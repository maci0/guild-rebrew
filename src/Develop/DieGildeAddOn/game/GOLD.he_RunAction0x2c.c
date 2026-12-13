/* ADDRESS: GOLD 0x00542da0 */
int __cdecl he_RunAction0x2c(void)
{
	extern int gm_CurrentYear;
	extern int gm_GameTimeHour;
	extern int gm_GameTimeSliceDword;
	extern unsigned short gm_GameTimeTailWord;
	extern unsigned short gm_LocalPlayerSlot;
	extern int gm_EntityIdField[];
	int anchor;
	unsigned char blk[0x114];
	unsigned char strbuf[0x200];
	unsigned char* sb;
	int* s;
	int* v0;
	int* v1;
	int* v2;
	int* v3;
	int* v4;
	int* v5;
	int t;
	int u;
	int i;
	unsigned char bl;
	s = (int*) *(int**) ((unsigned char*) &anchor + 0x338);
	sb = (unsigned char*) s;
	t = *(int*) (sb + 0x70);
	if (t == -1 || t == -2) {
		return ((int(__cdecl*)(int*)) 0x53dff0)(s);
	}
	if (*(unsigned char*) (sb + 0x78) & 4) {
		goto L_4ae;
	}
	u = *(int*) (sb + 0x84);
	if (u == -1) {
		goto L_4d;
	}
	t = (*(int(__cdecl*)(int)) 0x4a3b20)(u);
	if (t == 0) {
		goto L_4ae;
	}
L_4d:
	*(int*) (sb + 0x84) = -1;
	t = *(int*) (sb + 0x70);
	if (t - 0 == 0) {
		goto L_169;
	}
	t--;
	if (t != 0) {
		goto L_4ae;
	}
	if (t == 0) {
		v0 = (int*) *(int*) (sb + 0xac);
		for (i = 0; i < 0x45; i++) {
			((int*) blk)[i] = 0;
		}
		blk[0x74] = *(unsigned char*) (sb + 0xc4);
		*(int*) (blk + 0x38) = *(int*) (sb + 0xb0);
		*(int*) (blk + 0x44) = *(int*) (sb + 0xbc);
		*(int*) (blk + 0x7c) = *(int*) (sb + 4);
		*(int*) (blk + 0x3c) = *(int*) (sb + 0xb4);
		u = *(int*) (sb + 0xc0);
		*(int*) (blk + 0x48) = u;
		blk[0x30] = (unsigned char) ((u != -1) + 5);
		*(int*) (blk + 0x34) = *v0;
		*(int*) (blk + 0x40) = *(int*) (sb + 0xb8);
		*(int*) (blk + 0x18) = gm_CurrentYear;
		blk[8] = 2;
		blk[0x26] = 0xa2;
		*(int*) (blk + 0x14) = -1;
		*(int*) (blk + 0x1c) = gm_GameTimeHour;
		*(int*) (blk + 0xc) = gm_EntityIdField[gm_LocalPlayerSlot * 135];
		*(int*) (blk + 0x24) = gm_GameTimeSliceDword;
		*(short*) (blk + 0x28) = (short) gm_GameTimeTailWord;
		((int(__cdecl*)(unsigned char*, int, int, int)) 0x4fe180)(blk + 0x18, 0, 0x2d, 0);
		((int(__cdecl*)(unsigned char*)) 0x4a4f90)(blk);
		((int(__cdecl*)(unsigned char*, int, int, int)) 0x4fe180)(sb + 0x52, 0, 2, 0);
		t = ((int(__cdecl*)(int, int*)) 0x4a4d80)(-1, s);
		*(int*) (sb + 0x84) = t;
		return t;
	}
L_169:
	t = (*(int(__cdecl*)(int)) 0x4a3b20)(*(int*) (sb + 0xd4));
	bl = (unsigned char) t;
	if (bl == 0) {
		goto L_4ae;
	}
	v0 = (int*) (*(int(__cdecl*)(int)) 0x505f70)(*(int*) (sb + 0xb0));
	v1 = (int*) (*(int(__cdecl*)(int)) 0x505f70)(*(int*) (sb + 0xac));
	v2 = (int*) (*(int(__cdecl*)(int)) 0x505f70)(*(int*) (sb + 0xb4));
	v4 = (int*) (*(int(__cdecl*)(int)) 0x505f70)(*(int*) (sb + 0xb8));
	v3 = (int*) (*(int(__cdecl*)(int)) 0x505f70)(*(int*) (sb + 0xbc));
	v5 = (int*) (*(int(__cdecl*)(int)) 0x505f70)(*(int*) (sb + 0xc0));
	if (bl == 1) {
		s = (int*) (sb + 0xc5);
		*(int*) (sb + 0x52) = *s;
		*(int*) (sb + 0x56) = *(s + 1);
		*(int*) (sb + 0x5a) = *(s + 2);
		*(short*) (sb + 0x5e) = *(short*) ((unsigned char*) s + 0xc);
		s = (int*) sb;
		if (*(unsigned char*) ((unsigned char*) v0 + 2) == 6 || *(unsigned char*) ((unsigned char*) v0 + 2) == 7) {
			((int(__cdecl*)(unsigned char*, int, int, unsigned char*, int, int, int, int)) 0x527960)(
				strbuf,
				0x1bc0,
				*(unsigned short*) v1,
				sb + 0x52,
				*(unsigned short*) (sb + 0x56),
				*(unsigned short*) v2,
				*(unsigned short*) v4,
				*(unsigned short*) v3
			);
			i = *(int*) ((unsigned char*) v0 + 4);
			((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 0, 0x5f5, 0x626998);
		}
		if (*(unsigned char*) ((unsigned char*) v1 + 2) == 6 || *(unsigned char*) ((unsigned char*) v0 + 2) == 7) {
			((int(__cdecl*)(unsigned char*, int, int, unsigned char*, int, int, int, int)) 0x527960)(
				strbuf,
				0x1bbf,
				*(unsigned short*) v0,
				sb + 0x52,
				*(unsigned short*) (sb + 0x56),
				*(unsigned short*) v2,
				*(unsigned short*) v4,
				*(unsigned short*) v3
			);
			i = *(int*) ((unsigned char*) v1 + 4);
			((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 1, 0x5f5, 0x626984);
		}
		((int(__cdecl*)(unsigned char*, int, int, unsigned char*, int, int)) 0x527960)(
			strbuf,
			0x1bc1,
			*(unsigned short*) v1,
			sb + 0x52,
			*(unsigned short*) v0,
			*(unsigned short*) (sb + 0x56)
		);
		if (*(unsigned char*) ((unsigned char*) v4 + 2) == 6 || *(unsigned char*) ((unsigned char*) v4 + 2) == 7) {
			i = *(int*) ((unsigned char*) v4 + 4);
			((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 0, 0x5f5, 0x626970);
		}
		if (*(unsigned char*) ((unsigned char*) v3 + 2) == 6 || *(unsigned char*) ((unsigned char*) v3 + 2) == 7) {
			i = *(int*) ((unsigned char*) v3 + 4);
			((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 0, 0x5f5, 0x626970);
		}
		((int(__cdecl*)(unsigned char*, int, int, unsigned char*, int, int)) 0x527960)(
			strbuf,
			0x1bc2,
			*(unsigned short*) v1,
			sb + 0x52,
			*(unsigned short*) v0,
			*(unsigned short*) (sb + 0x56)
		);
		if (*(unsigned char*) ((unsigned char*) v2 + 2) == 6 || *(unsigned char*) ((unsigned char*) v2 + 2) == 7) {
			i = *(int*) ((unsigned char*) v2 + 4);
			((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 0, 0x5f5, 0x62695c);
		}
		if (v5 != 0 &&
			(*(unsigned char*) ((unsigned char*) v5 + 2) == 6 || *(unsigned char*) ((unsigned char*) v5 + 2) == 7)) {
			i = *(int*) ((unsigned char*) v5 + 4);
			((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 0, 0x5f5, 0x62695c);
		}
		return ((int(__cdecl*)(int, int*)) 0x4a4d80)(1, s);
	}
	if (bl != 2) {
		goto L_4ae;
	}
	if (*(unsigned char*) ((unsigned char*) v1 + 2) == 6 || *(unsigned char*) ((unsigned char*) v0 + 2) == 7) {
		((int(__cdecl*)(unsigned char*, int, int)) 0x527960)(strbuf, 0x1bbe, *(unsigned short*) v0);
		i = *(int*) ((unsigned char*) v1 + 4);
		((int(__cdecl*)(int, int, unsigned char*, int, int, int)) 0x53e290)(i, i, strbuf, 0, 0x5f5, 0);
	}
	s = (int*) (sb + 0x52);
	*s = gm_CurrentYear;
	*(s + 1) = gm_GameTimeHour;
	*(s + 2) = gm_GameTimeSliceDword;
	*(short*) ((unsigned char*) s + 0xc) = (short) gm_GameTimeTailWord;
	*(int*) (sb + 0x58) = *(int*) (sb + 0x58) + 2;
	return ((int(__cdecl*)(int, int*)) 0x4a4d80)(-1, (int*) sb);
L_4ae:;
}
