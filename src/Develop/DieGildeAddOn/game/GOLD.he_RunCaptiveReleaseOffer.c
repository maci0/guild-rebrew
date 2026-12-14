/* ADDRESS: GOLD 0x0055ea20 */
int he_RunCaptiveReleaseOffer(void)
{
	char buf[256];
	int edi;
	int esi;
	int ebx;
	int eax;
	int edx;
	int ecx;
	edi = *(int*) (buf + 256);
	esi = ((int(__cdecl*)(int)) 0x00fa73d0)(*(int*) (edi + 172));
	ebx = ((int(__cdecl*)(int)) 0x00fa73d0)(*(int*) (edi + 176));
	if (esi == 0) {
		goto L_278;
	}
	if (ebx == 0) {
		goto L_278;
	}
	if (*(unsigned char*) (ebx + 2) == 6) {
		goto L_6a;
	}
	if (*(unsigned char*) (ebx + 2) == 7) {
		goto L_6a;
	}
	if (((int(__cdecl*)(void*, int)) 0x00f9f7f0)((void*) (edi + 82), *(int*) 0x005ecaa8) > 0) {
		goto L_281;
	}
	*(int*) (edi + 112) = 2;
L_6a:
	eax = *(int*) (edi + 112);
	switch (eax + 2) {
	case 0:
	case 1:
		return 0;
	case 2:
		((int(__cdecl*)(int, int, int, char*, int)) 0x00fdef30)(edi, 0, 0, "Berufe_Messagebox_Meisterpruefung", 1516);
		((int(__cdecl*)(int, int)) 0x00f17540)(*(int*) (*(int*) (edi + 116) + 8), 0);
		edx = *(int*) (edi + 180);
		eax = *(unsigned short*) esi;
		((int(__cdecl*)(int, int, int, int, int)) 0x00fb6f70)(6578, eax, edx, eax, eax);
		*(int*) (edi + 112) = *(int*) (edi + 112) + 1;
		return 0;
	case 3:
		if (*(int*) 0x005ecab0 != *(int*) (*(int*) (edi + 116) + 8)) {
			return 0;
		}
		eax = *(int*) 0x005ecab4;
		if (eax == -1) {
			return 0;
		}
		edx = *(unsigned short*) ebx;
		if (eax == 0) {
			((int(__cdecl*)(int, int, int)) 0x00fb8ce0)((int) (buf + 12), 6579, edx);
			eax = *(int*) (esi + 4);
			((int(__cdecl*)(int, int, int, char*, int, int)) 0x00fdf5e0)(eax, eax, 0, buf + 32, 1530, 0);
			eax = *(int*) (esi + 4);
			edx = *(unsigned char*) (esi + 433);
			edx = -edx;
			((int(__cdecl*)(int, int, int)) 0x00f67580)(eax, edx, 0);
			((int(__cdecl*)(int)) 0x00fdf040)(edi);
			((int(__cdecl*)(int)) 0x00fdfa30)(edi);
			return 0;
		}
	L_152:
		if (eax == 1) {
			ecx = *(int*) (edi + 180);
			edx = *(unsigned short*) ebx;
			((int(__cdecl*)(int, int, int, int)) 0x00fb8ce0)((int) (buf + 20), 6580, edx, ecx);
			esi = *(int*) (esi + 4);
			((int(__cdecl*)(int, int, int, char*, int, int)) 0x00fdf5e0)(esi, esi, 0, buf + 36, 1530, 0);
		}
		((int(__cdecl*)(int)) 0x00fdf040)(edi);
		((int(__cdecl*)(int)) 0x00fdfa30)(edi);
		return 0;
	case 4:
		eax = *(unsigned char*) (esi + 433);
		eax = eax + eax * 4;
		eax = eax + eax * 4;
		edx = eax + eax * 4;
		eax = *(int*) (edi + 180);
		edx = edx << 7;
		ecx = *(unsigned short*) ebx;
		if (((int(__cdecl*)(int, int, int, int)) 0x00fac870)(*(unsigned short*) esi, ecx, eax, edx) != 0) {
			eax = *(unsigned short*) ebx;
			((int(__cdecl*)(int, int, int)) 0x00fb8ce0)((int) (buf + 12), 6579, eax);
			eax = *(int*) (esi + 4);
			((int(__cdecl*)(int, int, int, char*, int, int)) 0x00fdf5e0)(eax, eax, 0, buf + 32, 1530, 0);
			ecx = *(int*) (esi + 4);
			eax = *(unsigned char*) (esi + 433);
			eax = -eax;
			((int(__cdecl*)(int, int, int)) 0x00f67580)(ecx, eax, 0);
			((int(__cdecl*)(int)) 0x00fdfa30)(edi);
			return 0;
		}
	L_234:
		edx = *(int*) (edi + 180);
		eax = *(unsigned short*) ebx;
		((int(__cdecl*)(int, int, int)) 0x00fb8ce0)((int) (buf + 12), 6580, eax);
		eax = *(int*) (esi + 4);
		((int(__cdecl*)(int, int, int, char*, int, int)) 0x00fdf5e0)(eax, eax, 0, buf + 36, 1530, 0);
		eax = *(int*) (ebx + 4);
		ecx = *(int*) (esi + 4);
		((int(__cdecl*)(int, int, int, int)) 0x00f660e0)(ecx, eax, 10, 1);
		((int(__cdecl*)(int)) 0x00fdfa30)(edi);
		return 0;
	default:
		return 0;
	}
L_278:
	((int(__cdecl*)(int)) 0x00fdfa30)(edi);
L_281:
	return 0;
}
