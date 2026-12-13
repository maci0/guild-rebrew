/* ADDRESS: GOLD 0x0055ea20 */
int __cdecl he_RunCaptiveReleaseOffer(void)
{
	char buf[0x100];
	int ebx;
	int esi;
	int edi;
	int r;
	extern int gm_CurrentYear;
	extern int he_ActivePromptActorId;
	extern int d2_DialogButtonAction;
	extern char str_Berufe_Messagebox_Meisterpruefung[];
	edi = *(int*) (buf + 0x104);
	esi = ((int(__cdecl*)(int)) 0xfffa73d0)(*(int*) ((char*) edi + 0xac));
	ebx = ((int(__cdecl*)(int)) 0xfffa73d0)(*(int*) ((char*) edi + 0xb0));
	r = 0;
	if (esi == 0 || ebx == 0) {
		goto L_278;
	}
	if (*(unsigned char*) ((char*) ebx + 2) != 6 && *(unsigned char*) ((char*) ebx + 2) != 7) {
		r = ((int(__cdecl*)(int, int)) 0xfff9f7f0)((int) ((char*) edi + 0x52), (int) &gm_CurrentYear);
		if (r > 0) {
			return r;
		}
		*(int*) ((char*) edi + 0x70) = 2;
	}
	r = *(int*) ((char*) edi + 0x70) + 2;
	switch (r) {
	case 0:
	case 1:
		return r;
	case 2:
		((int(__cdecl*)(int, int, int, int, int)
		) 0xfffdef30)(edi, 0, 0, (int) str_Berufe_Messagebox_Meisterpruefung, 0x5ec);
		((int(__cdecl*)(int, int)) 0xfff17540)(*(int*) (*(int*) ((char*) edi + 0x74) + 8), 0);
		((int(__cdecl*)(int, int, int, int, int)) 0xfffb6f70)(
			0x19b2,
			(int) *(unsigned short*) esi,
			*(int*) ((char*) edi + 0xb4),
			(int) *(unsigned short*) esi,
			(int) *(unsigned short*) esi
		);
		r = *(int*) ((char*) edi + 0x70);
		*(int*) ((char*) edi + 0x70) = ++r;
		return r;
	case 3: {
		int action;
		r = *(int*) ((char*) edi + 0x74);
		if (he_ActivePromptActorId != *(int*) (r + 8)) {
			return r;
		}
		action = d2_DialogButtonAction;
		r = action;
		if (action != -1) {
			if (action == 0) {
				((int(__cdecl*)(int, int, int)) 0xfffb8ce0)((int) buf, 0x19b3, (int) *(unsigned short*) ebx);
				((int(__cdecl*)(int, int, int, int, int, int)
				) 0xfffdf5e0)(*(int*) ((char*) esi + 4), *(int*) ((char*) esi + 4), (int) buf, 0, 0x5fa, 0);
				((int(__cdecl*)(int, int, int)
				) 0xfff67580)(*(int*) ((char*) esi + 4), -(int) *(unsigned char*) ((char*) esi + 0x1b1), 0);
				((int(__cdecl*)(int)) 0xfffdf040)(edi);
				r = ((int(__cdecl*)(int)) 0xfffdfa30)(edi);
				return r;
			}
			if (action == 1) {
				((int(__cdecl*)(int, int, int, int)
				) 0xfffb8ce0)((int) buf, 0x19b4, (int) *(unsigned short*) ebx, *(int*) ((char*) edi + 0xb4));
				esi = *(int*) ((char*) esi + 4);
				((int(__cdecl*)(int, int, int, int, int, int)) 0xfffdf5e0)(esi, esi, (int) buf, 0, 0x5fa, 0);
			}
			((int(__cdecl*)(int)) 0xfffdf040)(edi);
			r = ((int(__cdecl*)(int)) 0xfffdfa30)(edi);
			return r;
		}
		goto L_281;
	}
	default:
		return r;
	case 4:
		r = ((int(__cdecl*)(int, int, int, int)) 0xfffac870)(
			(int) *(unsigned short*) esi,
			(int) *(unsigned short*) ebx,
			*(int*) ((char*) edi + 0xb4),
			(int) *(unsigned char*) ((char*) esi + 0x1b1) * 16000
		);
		if (r != 0) {
			((int(__cdecl*)(int, int, int)) 0xfffb8ce0)((int) buf, 0x19b3, (int) *(unsigned short*) ebx);
			((int(__cdecl*)(int, int, int, int, int, int)
			) 0xfffdf5e0)(*(int*) ((char*) esi + 4), *(int*) ((char*) esi + 4), (int) buf, 0, 0x5fa, 0);
			((int(__cdecl*)(int, int, int)
			) 0xfff67580)(*(int*) ((char*) esi + 4), -(int) *(unsigned char*) ((char*) esi + 0x1b1), 0);
			r = ((int(__cdecl*)(int)) 0xfffdfa30)(edi);
			return r;
		}
		((int(__cdecl*)(int, int, int, int)
		) 0xfffb8ce0)((int) buf, 0x19b4, (int) *(unsigned short*) ebx, *(int*) ((char*) edi + 0xb4));
		((int(__cdecl*)(int, int, int, int, int, int)
		) 0xfffdf5e0)(*(int*) ((char*) esi + 4), *(int*) ((char*) esi + 4), (int) buf, 0, 0x5fa, 0);
		((int(__cdecl*)(int, int, int, int)) 0xfff660e0)(*(int*) ((char*) esi + 4), *(int*) ((char*) ebx + 4), 10, 1);
	}
L_278:
	r = ((int(__cdecl*)(int)) 0xfffdfa30)(edi);
L_281:
	return r;
}
