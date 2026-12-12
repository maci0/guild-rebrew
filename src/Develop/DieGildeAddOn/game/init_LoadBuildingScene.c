/* ADDRESS: GOLD 0x0050dc30 */
int init_LoadBuildingScene(void)
{
	int v_633444;
	int v_flag;
	int v_ptr;
	int v_arg;
	int v_esi;
	int v_edi;
	int v_ebx;
	int v_eax;
	int v_ecx;
	int v_edx;
	int v_ebp;
	char buf[896];
	char* v_s1;
	char* v_s2;
	char* v_s3;
	char* v_s4;
	v_633444 = *(int*) 0x633444u;
	v_flag = 0;
	v_esi = 0;
	if ((*(unsigned char*) 0x6f23f8u & 8) != 0) {
		if (((int(__cdecl*)(int)) 0x42ea50u)(0x5315f0) == 0) {
			((int(__cdecl*)(int, int)) 0x42ea10u)(0x5315f0, 1);
			v_flag = 1;
		}
	}
	v_arg = *(int*) ((char*) buf + 0x3b4);
	v_ebp = v_arg;
	v_edx = *(int*) 0x7e3f30u + v_ebp;
	v_eax = v_ebp;
	v_ptr = 0x76fa60 + *(unsigned char*) (v_edx + ((v_ebp * 49 * 3) << 2));
	if (*(unsigned char*) v_ptr == 0xff) {
		if (*(unsigned char*) 0x6f25acu != 0) {
			v_eax = *(int*) 0x6f22bcu;
			if (v_eax <= 0) {
				goto L_98;
			}
			if (*(int*) 0x75e8c0u == 0) {
				goto L_f7;
			}
		L_98:
			v_eax = *(short*) 0xfb9070u;
			v_ecx = *(short*) 0xfb9072u;
			v_esi = *(int*) 0x760638u;
			v_esi = (v_esi & 0xfffffff7) | 0x80;
			v_edi =
				((int(__cdecl*)(int, int, int, int, int, int, int)) 0x4767c0u)(0, 0, v_ecx, v_eax, 0x5fea18, 0x32, 1);
			if ((*(unsigned char*) v_edi & 4) == 0) {
			L_d3:
				((int(__cdecl*)(int, int)) 0x5309d0u)(0, v_esi);
				v_eax = *(unsigned char*) v_edi;
				if ((v_eax & 4) == 0) {
					goto L_d3;
				}
			}
			((int(__cdecl*)(void)) 0x46e980u)();
			((int(__cdecl*)(int)) 0x476850u)(v_edi);
			v_esi = 0x521c50;
		}
	L_f7:
		v_ebx = ((int(__cdecl*)(void)) 0x411bb0u)();
		if (v_ebx == -1) {
			((int(__cdecl*)(int)) 0x4222b0u)(0x622f84);
		}
		((int(__cdecl*)(int, int)) 0x4478e0u)(v_ebx, 0);
		v_s1 = buf + 0x1a8;
		((int(__cdecl*)(int, char*)) 0x50dba0u)(v_ebp, v_s1);
		v_s2 = buf + 0x1b0;
		v_s3 = buf + 0x2c;
		((int(__cdecl*)(char*, int, char*)) 0x5de7a2u)(v_s3, 0x622f70, v_s2);
		((int(__cdecl*)(char*)) 0x5eaad6u)(buf + 0x38);
		v_s4 = buf + 0x3c;
		((int(__cdecl*)(char*, int, char*)) 0x5de7a2u)(buf + 0x1c0, 0x622f54, v_s4);
		v_eax = ((int(__cdecl*)(char*, int, int)) 0x44be60u)(buf + 0x4c, 0, v_esi);
		if ((v_eax & 0xff) == 0) {
			goto L_464;
		}
		((int(__cdecl*)(int, int)) 0x4478e0u)(v_ebx, 0);
		v_eax = *(int*) 0x633738u;
		if (v_eax != 0) {
			((int(__cdecl*)(int, int)) 0x5135c0u)(v_eax, 1);
		}
		v_ecx = *(int*) 0x633444u;
		((int(__cdecl*)(int, int)) 0x4478e0u)(v_ecx, 0);
		v_edx = *(int*) 0x5fb5b0u;
		((int(__cdecl*)(int, int, int, int)) 0x438e60u)(v_edx, 0, 0x160, 0x50d100);
		v_eax = *(int*) 0x5fb5b0u;
		((int(__cdecl*)(int, int, int, int)) 0x438e60u)(v_eax, 0, 6, 0x50d730);
		v_ecx = *(int*) (buf + 0x30);
		v_edx = *(int*) (buf + 0x2c);
		*(unsigned char*) v_ecx = (unsigned char) v_ebx;
		((int(__cdecl*)(int, int)) 0x4478e0u)(v_edx, 0);
		goto L_471;
	}
	v_eax = (signed char) *(unsigned char*) v_ptr;
	v_ecx = v_eax;
	v_ecx = (v_ecx << 5) - v_eax;
	v_ecx <<= 5;
	if (*(unsigned char*) (v_ecx + 0xfd7f75) == 0) {
		goto L_471;
	}
	if (*(unsigned char*) 0x6f25acu != 0) {
		v_eax = *(int*) 0x6f22bcu;
		if (v_eax <= 0) {
			v_edx = *(short*) 0xfb9070u;
			v_eax = *(short*) 0xfb9072u;
			v_esi = *(int*) 0x760638u;
			v_esi = (v_esi & 0xfffffff7) | 0x80;
			v_edi =
				((int(__cdecl*)(int, int, int, int, int, int, int)) 0x4767c0u)(0, 0, v_eax, v_edx, 0x5fea18, 0x32, 1);
			if ((*(unsigned char*) v_edi & 4) == 0) {
			L_251:
				((int(__cdecl*)(int, int)) 0x5309d0u)(0, v_esi);
				v_eax = *(unsigned char*) v_edi;
				if ((v_eax & 4) == 0) {
					goto L_251;
				}
			}
			((int(__cdecl*)(void)) 0x46e980u)();
			((int(__cdecl*)(int)) 0x476850u)(v_edi);
			v_esi = 0x521c50;
		}
	}
	v_ecx = v_ptr;
	v_ebx = (signed char) *(unsigned char*) v_ecx;
	((int(__cdecl*)(int, int)) 0x4478e0u)(v_ebx, 0);
	v_s1 = buf + 0x128;
	((int(__cdecl*)(int, char*)) 0x50dba0u)(v_ebp, v_s1);
	v_s2 = buf + 0x130;
	v_s3 = buf + 0x2c;
	((int(__cdecl*)(char*, int, char*)) 0x5de7a2u)(v_s3, 0x622f70, v_s2);
	((int(__cdecl*)(char*)) 0x5eaad6u)(buf + 0x38);
	v_eax = ((int(__cdecl*)(char*, int, int)) 0x44be60u)(buf + 0x40, 0, v_esi);
	if ((v_eax & 0xff) == 0) {
		v_ecx = *(int*) (buf + 4);
		((int(__cdecl*)(int, int)) 0x4478e0u)(v_ecx, 0);
		goto L_471;
	}
	v_eax = *(int*) 0x633738u;
	if (v_eax != 0) {
		((int(__cdecl*)(int, int)) 0x5135c0u)(v_eax, 1);
	}
	v_edx = *(int*) 0x633444u;
	((int(__cdecl*)(int, int)) 0x4478e0u)(v_edx, 0);
	v_eax = *(int*) 0x5fb5b0u;
	v_ecx = *(int*) (v_eax + 0xb0);
	((int(__cdecl*)(int)) 0x45ef50u)(v_ecx);
	v_edx = *(int*) 0x5fb5b0u;
	*(int*) (v_edx + 0xb0) = 0;
	v_eax = *(int*) 0x5fb5b0u;
	((int(__cdecl*)(int)) 0x402220u)(v_eax);
	v_edx = *(int*) 0x5fb5b0u;
	v_ecx = *(int*) 0x633738u;
	v_eax = *(int*) (v_edx + 0xb0);
	((int(__cdecl*)(int, int)) 0x45e610u)(v_eax, v_ecx);
	v_ecx = *(int*) 0x5fb5b0u;
	((int(__cdecl*)(int, int, int, int)) 0x438e60u)(v_ecx, 0, 0x160, 0x50d100);
	v_edx = *(int*) 0x5fb5b0u;
	((int(__cdecl*)(int, int, int, int)) 0x438e60u)(v_edx, 0, 6, 0x50d730);
	v_ebp = 0x1468ae0;
L_36f:
	v_esi = *(int*) v_ebp;
	if (v_esi != 0) {
		v_ecx = *(int*) (v_esi + 0x88);
		v_eax = v_ebx;
		v_eax = (v_eax << 5) - v_ebx;
		v_eax <<= 5;
		v_eax += 0xfd7ba0;
		if (v_ecx == v_eax) {
			v_edi = v_esi + 0x38;
			v_eax = ((int(__cdecl*)(char*, int, int)) 0x453e70u)(v_edi, 0x5ebba4, 0x3f000000);
			if (v_eax == 0) {
				((int(__cdecl*)(int, int, int)) 0x4025c0u)(v_esi, v_edi, 1);
			}
			else {
				v_eax = *(int*) (v_esi + 0x124);
				if (v_eax == 0) {
					goto L_3d5;
				}
				v_eax = ((int(__cdecl*)(int, int, int, int)) 0x449690u)(0, 0x100, 0, 0x60c494);
				if (v_eax != 0) {
					goto L_40e;
				}
			L_3d5:
				v_eax = ((int(__cdecl*)(void)) 0x406790u)();
				if (v_eax != 0) {
					goto L_40e;
				}
				v_eax = ((int(__cdecl*)(int, int, int, int)) 0x449690u)(v_eax, 0x100, v_eax, 0x5f1890);
				if (v_eax != 0) {
					goto L_40e;
				}
				v_eax = ((int(__cdecl*)(int, int, int, int)) 0x449690u)(v_eax, 0x100, v_eax, 0x60c580);
				if (v_eax == 0) {
					goto L_43b;
				}
			L_40e:
				v_ecx = v_eax + 0x4c;
				((int(__cdecl*)(int, int, char*)) 0x458a10u)(v_eax, v_ecx, buf + 0xc);
				((int(__cdecl*)(int, char*, int)) 0x4025c0u)(v_esi, buf + 0x18, 1);
			}
		}
	}
L_43b:
	v_ebp += 4;
	if (v_ebp < 0x14696e0) {
		goto L_36f;
	}
	v_ecx = v_ptr;
	v_eax = (signed char) *(unsigned char*) v_ecx;
	v_edx = v_eax;
	v_edx = (v_edx << 5) - v_eax;
	v_edx <<= 5;
	*(unsigned char*) (v_edx + 0xfd7f75) = 0;
L_464:
	((int(__cdecl*)(int, int)) 0x4478e0u)(v_ptr, 0);
L_471:
	if ((*(unsigned char*) 0x6f23f8u & 8) != 0) {
		if (v_flag != 0) {
			((int(__cdecl*)(int, int)) 0x42ea10u)(0x5315f0, 0);
		}
	}
	return 0;
}
