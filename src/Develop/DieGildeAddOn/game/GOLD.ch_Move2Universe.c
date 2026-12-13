/* ADDRESS: GOLD 0x004067f0 */
int __cdecl ch_Move2Universe(void)
{
	extern int d3_CurrentContextIndex;
	extern int ch_RenderSceneId;
	extern int ch_RenderSectorId;
	extern char d3_Universes[];
	extern char str_dummy_EINGANG[];
	char _buf[0x90];
	int p;
	int ctx;
	int v_res;
	p = *(int*) (_buf + 0x9c);
	ctx = *(int*) (p + 0x14);
	if (*(int*) (p + 0x30) < 0) {
		((void(__cdecl*)(char*)) 0x41bac0)((char*) 0x5f19c8);
		return ((int(__cdecl*)(int)) 0x40dfb0)(p);
	}
	if ((*(int*) (p + 0x30) == 0 && *(int*) (p + 0x34) != -1) ||
		(*(int*) (p + 0x30) != 0 && *(int*) (p + 0x34) == -1)) {
		if (*(int*) (p + 0x30) == 0) {
			((void(__cdecl*)(char*)) 0x41bac0)((char*) 0x5f1950);
		}
		else {
			((void(__cdecl*)(char*)) 0x41bac0)((char*) 0x5f18d8);
		}
		return ((int(__cdecl*)(int)) 0x40dfb0)(p);
	}
	if (((int(__cdecl*)(int, int)
		) 0x40cbd0)(ctx, ((*(int*) (p + 0x30) << 5) - *(int*) (p + 0x30) << 5) + (int) d3_Universes) == 0) {
		((void(__cdecl*)(char*)) 0x41bac0)((char*) 0x5f18a0);
		return ((int(__cdecl*)(int)) 0x40dfb0)(p);
	}
	{
		int v_ebp;
		v_ebp = d3_CurrentContextIndex;
		((void(__cdecl*)(int, int)) 0x4410f0)(*(int*) (p + 0x30), 1);
		if (*(int*) (p + 0x30) == 0) {
			if (ch_RenderSceneId == *(int*) (ctx + 0x2c)) {
				((void(__cdecl*)(int, int, int, char)
				) 0x440740)(*(int*) (ctx + 0x34), *(int*) (*(int*) (ctx + 0x34) + 0x1ec) + 0xf4, 0, 0);
			}
		}
		else if (ch_RenderSceneId == *(int*) (ctx + 0x2c)) {
			((void(__cdecl*)(int, int, int, char)) 0x440740)(
				*(int*) (ctx + 0x34),
				*(int*) (*(int*) (ctx + 0x34) + 0x1ec) + 0xf4,
				1,
				*(unsigned char*) (ctx + 0x23a)
			);
		}
		((void(__cdecl*)(int)) 0x40f1d0)(ctx);
		if (*(char*) (p + 0x17c) != 0) {
			((void(__cdecl*)(int, int, int)) 0x40bdd0)(ctx, p + 0x180, 0);
		}
		else {
			if (*(char*) (p + 0xf0) != 0) {
				char* v_src;
				char* v_dst;
				char v_c;
				v_src = (char*) (p + 0xf0);
				v_dst = _buf + 0x10;
				do {
					v_c = *v_src;
					*v_dst = v_c;
					v_src++;
					v_dst++;
				} while (v_c != 0);
			}
			else {
				*(int*) (_buf + 0x10) = *(int*) str_dummy_EINGANG;
				*(int*) (_buf + 0x14) = *(int*) 0x5f1894;
				*(int*) (_buf + 0x18) = *(int*) 0x5f1898;
				*(short*) (_buf + 0x1c) = *(short*) 0x5f189c;
			}
			v_res = ((int(__cdecl*)(int, int, int, char*)) 0x442ea0)(0, 0x100, 0, _buf + 0x10);
			if (v_res == 0) {
				v_res = ((int(__cdecl*)(int, int, int, char*)) 0x442ea0)(0, 0x100, 0, str_dummy_EINGANG);
				if (v_res == 0) {
					v_res = ((int(__cdecl*)(int, int, int, char*)) 0x442ea0)(0, 0x100, 0, str_dummy_EINGANG);
				}
			}
			if (v_res != 0) {
				((void(__cdecl*)(int, int, char*)) 0x452220)(v_res, v_res + 0x4c, _buf);
				((void(__cdecl*)(int, char*, int)) 0x40bdd0)(ctx, _buf, 0);
			}
		}
		*(int*) (ctx + 0x2c) = *(int*) (p + 0x34);
		*(int*) (ctx + 0x30) = *(int*) (p + 0x38);
		*(int*) (ctx + 0x38) = 0;
		*(int*) (ctx + 0x3c) = 0;
		*(int*) (ctx + 0x40) = 0;
		((void(__cdecl*)(int, int)) 0x40bc90)(ctx, 1);
		if (v_ebp == *(int*) (p + 0x30) && ((*(int*) (ctx + 0x2c) != -1 && ch_RenderSceneId != *(int*) (ctx + 0x2c)) ||
											(ch_RenderSectorId != -1 && ch_RenderSectorId != *(int*) (ctx + 0x30)))) {
			((void(__cdecl*)(int, int)) 0x40bc90)(ctx, 0);
		}
		if (*(int*) (p + 0x28) != 0 && *(char*) (*(int*) (p + 0x28) + 9) == 0x38) {
			((void(__cdecl*)(int, int)) 0x40bc90)(ctx, 0);
		}
		((void(__cdecl*)(int, int)) 0x4410f0)(v_ebp, 1);
		return ((int(__cdecl*)(int)) 0x40dfb0)(p);
	}
}
