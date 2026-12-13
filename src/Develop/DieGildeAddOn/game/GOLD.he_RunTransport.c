/* ADDRESS: GOLD 0x00556850 */
int __cdecl he_RunTransport(void)
{
	typedef int(__cdecl * F3)(int, int, int);
	typedef int(__cdecl * F1)(int);
	typedef int(__cdecl * F2)(int, int);
	unsigned char* esi;
	int eax;
	int ecx;
	int edx;
	int edi;
	int ebp;
	int ebx;
	char buf[1156];
	esi = *(unsigned char**) &esi;
	if ((*(unsigned char*) (esi + 0x78) & 2) != 0 && *(int*) (esi + 0x84) != -1) {
		if (((F1) 0x56d290)(*(int*) (esi + 0x84)) == 0) {
			return 0;
		}
		*(int*) (esi + 0x84) = -1;
	}
	edi = ((F3) 0x5aa940)(1, 0, 0x44);
	ebp = ((F3) 0x5aa940)(1, 0, 0x45);
	eax = ((F3) 0x5aa940)(1, 1, *(int*) (esi + 0xb0));
	*(int*) (buf + 0x28) = eax;
	ebx = ((F3) 0x5aa940)(1, 1, *(int*) (esi + 0xb4));
	if (edi == 0) {
		*(int*) (esi + 0x70) = -1;
	}
	else if (*(int*) (buf + 0x28) == 0) {
		*(int*) (esi + 0x70) = -1;
	}
	else if (ebx == 0) {
		*(int*) (esi + 0x70) = -1;
	}
	else if (ebp == 0) {
		*(int*) (esi + 0x70) = -1;
	}
	ebp = ((F1) 0x5a8130)(*(int*) (esi + 0xac));
	if (ebp == 0) {
		((F1) 0x5e7c00)((int) esi);
		return 0;
	}
	switch (*(int*) (esi + 0x70) + 2) {
	case 2:
		if ((*(unsigned char*) (esi + 0x78) & 2) == 0) {
			return 0;
		}
		*(int*) (esi + 0xe8) = -1;
		((int(__cdecl*)(void*, int, int, int)) 0x5a78f0)(esi + 0x52, 0, 0, 1);
		*(int*) (esi + 0x84) = ((F2) 0x56e410)(*(int*) (esi + 0x70) + 1, (int) esi);
		return 0;
	case 3:
		if ((*(unsigned char*) (esi + 0x78) & 2) == 0) {
			return 0;
		}
		if (((F2) 0x5a79c0)((int) (esi + 0x52), *(int*) 0x756210) >= 0) {
			return 0;
		}
		eax = *(int*) (esi + 0xec);
		if (eax != -1 && ((F1) 0x56d290)(eax) == 0) {
			return 0;
		}
		eax = *(int*) (esi + 0xec);
		if (eax == -1 || ((F1) 0x56d290)(eax) == 2) {
			edx = *(int*) (esi + 0xc8);
			*(int*) (esi + 0xec) = -1;
			if (edx == 2) {
				((F1) 0x4fed50)((int) esi);
			}
			else if (edx == 1) {
				((F1) 0x4ff090)((int) esi);
			}
			else if (edx == 3) {
				((F1) 0x4ff560)((int) esi);
			}
			else if (edx == 4) {
				((F1) 0x4ffa80)((int) esi);
			}
			else {
				((F1) 0x47639c)(0x62739c);
			}
			edx = *(int*) (esi + 0xd4) + 1;
			*(int*) (esi + 0xd4) = edx;
			*(int*) (esi + 0x60) = *(int*) 0x756210;
			*(int*) (esi + 0x64) = *(int*) 0x756268;
			*(int*) (esi + 0x68) = *(int*) 0x75626c;
			*(short*) (esi + 0x6c) = *(short*) 0x756270;
			*(int*) (esi + 0x52) = *(int*) 0x756210;
			*(int*) (esi + 0x56) = *(int*) 0x756268;
			*(int*) (esi + 0x5a) = *(int*) 0x75626c;
			*(short*) (esi + 0x5e) = *(short*) 0x756270;
			((int(__cdecl*)(void*, int, int, int)) 0x5a78f0)(esi + 0x60, 0, 5, 0);
			if (*(unsigned char*) (esi + 0xf1) == 0 && *(int*) (esi + 0xd4) >= 5) {
				*(int*) (buf + 8) = 0;
				((int(__cdecl*)(int, void*, int, int)) 0x5a8200)(0, buf + 8, 0, *(int*) (esi + 0xac));
				*(unsigned char*) (esi + 0xf1) = 1;
			}
		}
		return 0;
	case 4:
		if ((*(unsigned char*) (esi + 0x78) & 2) == 0) {
			return 0;
		}
		if (*(unsigned char*) (esi + 0xf2) == 0) {
			*(int*) (esi + 0x84) = ((F2) 0x56e410)(-1, (int) esi);
		}
		else {
			*(int*) (esi + 0x84) = ((F2) 0x56e410)(4, (int) esi);
		}
		return 0;
	case 5:
		eax = ((F3) 0x5aa940)(1, 1, *(int*) (esi + 0xb4));
		if (eax == *(int*) 0x6d2d24 || eax == *(int*) 0x6d2d2c) {
			((int(__cdecl*)(int, int, int, int, int, int, int)
			) 0x4d0750)(*(int*) 0x756300, 0x62738c, 0, 1, 0x3f, 0x7f, 0);
		}
		*(int*) (esi + 0x84) = ((F2) 0x56e410)(3, (int) esi);
		return 0;
	case 6:
		eax = ((F3) 0x5aa940)(1, 1, *(int*) (esi + 0xb4));
		*(int*) (buf + 8) = *(int*) 0x756210;
		if (*(unsigned char*) eax == 0x47) {
			*(int*) (buf + 8) = *(unsigned char*) (eax + 0x65);
		}
		else {
			*(int*) (buf + 8) = *(unsigned char*) 0x756210;
		}
		((F2) 0x691f0)(ebp, *(int*) (buf + 8));
		*(int*) (esi + 0x84) = ((F2) 0x56e410)(5, (int) esi);
		return 0;
	case 7:
		eax = ((F2) 0x567230)(*(int*) (ebp + 0x29), *(int*) (ebp + 0x2d));
		if (eax == 0) {
			*(int*) (esi + 0x84) = ((F2) 0x56e410)(-1, (int) esi);
			return 0;
		}
		edi = ((F1) 0x5ab7d0)(*(int*) (eax + 4));
		if (edi == 0) {
			*(int*) (esi + 0x84) = ((F2) 0x56e410)(-1, (int) esi);
			return 0;
		}
		if (((int(__cdecl*)(int, int, int)) 0x47a70)(edi, 0, 0) == 0) {
			*(int*) (esi + 0x52) = *(int*) 0x756210;
			*(int*) (esi + 0x56) = *(int*) 0x756268;
			*(int*) (esi + 0x5a) = *(int*) 0x75626c;
			*(short*) (esi + 0x5e) = *(short*) 0x756270;
			((int(__cdecl*)(void*, int, int, int)) 0x5a78f0)(esi + 0x52, 0, 0xf, 0);
			return 0;
		}
		*(int*) (buf + 8) = *(int*) 0x756210;
		if (*(unsigned char*) edi == 0x47) {
			*(int*) (buf + 8) = *(unsigned char*) (edi + 0x65);
		}
		((F2) 0x69410)(ebp, *(int*) (buf + 8));
		*(int*) (esi + 0x84) = ((F2) 0x56e410)(-1, (int) esi);
		return 0;
	default:
		return 0;
	case 0:
		edi = ((int(__cdecl*)(int, int, int, int, int)) 0x5a9640)(0, 2, 7, 1, *(int*) (esi + 0xac));
		if ((*(unsigned char*) (esi + 0x78) & 2) != 0 && edi != 0) {
			if (((unsigned short(__cdecl*)(int)) 0x4d83b0)(0x64) > 0x4b) {
				((F2) 0x56b620)(*(int*) (edi + 2), -2);
			}
			if (*(int*) (esi + 0xe8) != -1) {
				((F1) 0x51c480)(*(int*) (esi + 0xe8));
			}
		}
		if (edi != 0) {
			*(int*) (edi + 0x24) = 0;
			*(unsigned char*) (edi + 0x13) = *(unsigned char*) (edi + 0x13) & 0xbf;
		}
		((F1) 0x5e7c00)((int) esi);
		return 0;
	}
}
