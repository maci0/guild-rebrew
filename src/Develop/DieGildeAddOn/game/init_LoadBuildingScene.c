/* ADDRESS: GOLD 0x0050dc30 */
int init_LoadBuildingScene(void)
{
	int v_esp10;
	int v_esp18;
	unsigned char al;
	int ebp;
	int edx;
	int eax;
	char* ptr;
	int esi;
	int edi;
	int ebx;
	int ecx;
	char buf1[256];
	char buf2[256];
	char buf3[64];
	char buf4[64];
	unsigned char ret;
	int vesp3c;
	int vesp40;
	int* listp;
	int* entry;
	int eax2;
	char* edi2;
	int eax3;
	char local1c[64];

	v_esp10 = 0;
	*(int*) (0x633444);
	al = *(unsigned char*) 0x6f23f8;
	if ((al & 8) != 0) {
		eax = ((int(__cdecl*)(int)) 0x42ea50)(0x5315f0);
		if (eax == 0) {
			((int(__cdecl*)(int, int)) 0x42ea10)(0x5315f0, 1);
			v_esp10 = 1;
		}
	}
	ebp = *(int*) ((char*) &v_esp10 + 932 - 932 + 0x3a4);
	edx = *(int*) 0x7e3f30;
	edx += ebp;
	eax = (ebp + ebp * 2) << 4;
	eax += ebp;
	ecx = (eax + eax * 2);
	ecx = ecx * 4;
	al = *(unsigned char*) (edx + ecx);
	ptr = (char*) (eax * 0 + (int) al + 0x76fa60);
	v_esp18 = (int) ptr;
	al = *ptr;
	if ((unsigned char) al == 0xff) {
		al = *(unsigned char*) 0x6f25ac;
		if (al != 0) {
			eax = *(int*) 0x6f22bc;
			if (eax > 0) {
				goto L_98;
			}
			if (*(int*) 0x75e8c0 == 0) {
				goto L_f7;
			}
		L_98:
			eax = *(short*) 0xfb9070;
			ecx = *(short*) 0xfb9072;
			esi = *(int*) 0x760638;
			edi = ((int(__cdecl*)(int, int, int, int, int, int, int)) 0x4767c0)(0, 0, ecx, eax, 0x5fea18, 0x32, 1);
			esi &= 0xfffffff7;
			esi |= 0x80;
			while ((*(unsigned char*) edi & 4) == 0) {
				((int(__cdecl*)(int, int)) 0x5309d0)(0, esi);
			}
			((int(__cdecl*)(void)) 0x46e980)();
			((int(__cdecl*)(int)) 0x476850)(edi);
			esi = 0x521c50;
		}
		else {
		L_f7:
			esi = 0;
		}
		ebx = ((int(__cdecl*)(void)) 0x411bb0)();
		if (ebx == -1) {
			ebx = ((int(__cdecl*)(int)) 0x4222b0)(0x622f84);
		}
		((int(__cdecl*)(int, int)) 0x4478e0)(ebx, 0);
		((int(__cdecl*)(int, int)) 0x50dba0)(ebp, (int) (buf1 + 128));
		((int(__cdecl*)(int, int, int)) 0x5de7a2)((int) (buf1 + 64), 0x622f70, (int) (buf1 + 128));
		((int(__cdecl*)(int)) 0x5eaad6)((int) (buf2));
		((int(__cdecl*)(int, int, int)) 0x5de7a2)((int) (buf2 + 16), 0x622f54, (int) (buf2 + 64));
		al = ((unsigned char(__cdecl*)(int, int, int, int)) 0x44be60)((int) (buf2 + 32), 0, esi, 0);
		if (al == 0) {
			goto L_464;
		}
		((int(__cdecl*)(int, int)) 0x4478e0)(ebx, 0);
		eax = *(int*) 0x633738;
		if (eax != 0) {
			((int(__cdecl*)(int, int)) 0x5135c0)(eax, 1);
		}
		ecx = *(int*) 0x633444;
		((int(__cdecl*)(int, int)) 0x4478e0)(ecx, 0);
		edx = *(int*) 0x5fb5b0;
		((int(__cdecl*)(int, int, int, int)) 0x438e60)(edx, 0, 0x160, 0x50d100);
		eax = *(int*) 0x5fb5b0;
		((int(__cdecl*)(int, int, int, int)) 0x438e60)(eax, 0, 6, 0x50d730);
		ecx = *(int*) ((char*) buf1 + 4);
		edx = *(int*) ((char*) buf1 + 0);
		*(unsigned char*) ecx = (unsigned char) ebx;
		((int(__cdecl*)(int, int)) 0x4478e0)(edx, 0);
		goto L_471;
	}
	eax = (signed char) al;
	ecx = eax;
	ecx = ((ecx << 5) - eax) << 5;
	if (*(unsigned char*) (ecx + 0xfd7f75) == 0) {
		goto L_471;
	}
	al = *(unsigned char*) 0x6f25ac;
	if (al == 0) {
		goto L_275;
	}
	eax = *(int*) 0x6f22bc;
	if (eax > 0) {
		goto L_275;
	}
	edx = *(short*) 0xfb9070;
	eax = *(short*) 0xfb9072;
	esi = *(int*) 0x760638;
	edi = ((int(__cdecl*)(int, int, int, int, int, int, int)) 0x4767c0)(0, 0, eax, edx, 0x5fea18, 0x32, 1);
	esi &= 0xfffffff7;
	esi |= 0x80;
	while ((*(unsigned char*) edi & 4) == 0) {
		((int(__cdecl*)(int, int)) 0x5309d0)(0, esi);
	}
	((int(__cdecl*)(void)) 0x46e980)();
	((int(__cdecl*)(int)) 0x476850)(edi);
	esi = 0x521c50;
L_275:
	ecx = v_esp18;
	ebx = *(signed char*) ecx;
	((int(__cdecl*)(int, int)) 0x4478e0)(ebx, 0);
	((int(__cdecl*)(int, int)) 0x50dba0)(ebp, (int) (buf1 + 128));
	((int(__cdecl*)(int, int, int)) 0x5de7a2)((int) (buf1 + 64), 0x622f70, (int) (buf1 + 128));
	((int(__cdecl*)(int)) 0x5eaad6)((int) (buf2));
	al = ((unsigned char(__cdecl*)(int, int, int)) 0x44be60)((int) (buf2 + 32), 0, esi);
	if (al == 0) {
		ecx = *(int*) ((char*) &v_esp10 + 20);
		((int(__cdecl*)(int, int)) 0x4478e0)(ecx, 0);
		goto L_469;
	}
	eax = *(int*) 0x633738;
	if (eax != 0) {
		((int(__cdecl*)(int, int)) 0x5135c0)(eax, 1);
	}
	edx = *(int*) 0x633444;
	((int(__cdecl*)(int, int)) 0x4478e0)(edx, 0);
	eax = *(int*) 0x5fb5b0;
	ecx = *(int*) (eax + 0xb0);
	((int(__cdecl*)(int)) 0x45ef50)(ecx);
	edx = *(int*) 0x5fb5b0;
	*(int*) (edx + 0xb0) = 0;
	eax = *(int*) 0x5fb5b0;
	((int(__cdecl*)(int)) 0x402220)(eax);
	edx = *(int*) 0x5fb5b0;
	ecx = *(int*) 0x633738;
	eax = *(int*) (edx + 0xb0);
	((int(__cdecl*)(int, int)) 0x45e610)(eax, ecx);
	ecx = *(int*) 0x5fb5b0;
	((int(__cdecl*)(int, int, int, int)) 0x438e60)(ecx, 0, 0x160, 0x50d100);
	edx = *(int*) 0x5fb5b0;
	((int(__cdecl*)(int, int, int, int)) 0x438e60)(edx, 0, 6, 0x50d730);
	ebp = 0x1468ae0;
L_36f:
	esi = *(int*) ebp;
	if (esi == 0) {
		goto L_43b;
	}
	eax = ebx;
	ecx = *(int*) (esi + 0x88);
	eax = ((eax << 5) - ebx) << 5;
	eax += 0xfd7ba0;
	if (ecx != eax) {
		goto L_43b;
	}
	edi2 = (char*) (esi + 0x38);
	eax = ((int(__cdecl*)(char*, int, int)) 0x453e70)(edi2, 0x5ebba4, 0x3f000000);
	if (eax == 0) {
		((int(__cdecl*)(int, char*, int)) 0x4025c0)(esi, edi2, 1);
		goto L_43b;
	}
	eax = *(int*) (esi + 0x124);
	if (eax == 0) {
		goto L_3d5;
	}
	eax = ((int(__cdecl*)(int, int, int, int)) 0x449690)(0, 0x100, 0, 0x60c494);
	if (eax != 0) {
		goto L_40e;
	}
L_3d5:
	eax = ((int(__cdecl*)(void)) 0x406790)();
	if (eax != 0) {
		goto L_40e;
	}
	eax = ((int(__cdecl*)(int, int, int, int)) 0x449690)(eax, 0x100, eax, 0x5f1890);
	if (eax != 0) {
		goto L_40e;
	}
	eax = ((int(__cdecl*)(int, int, int, int)) 0x449690)(eax, 0x100, eax, 0x60c580);
	if (eax == 0) {
		goto L_43b;
	}
L_40e:
	((int(__cdecl*)(int, int, int)) 0x458a10)(eax, (int) (eax + 0x4c), (int) local1c);
	((int(__cdecl*)(int, int, int)) 0x4025c0)(esi, (int) (local1c + 12), 1);
L_43b:
	ebp += 4;
	if (ebp < 0x14696e0) {
		goto L_36f;
	}
	ecx = v_esp18;
	eax = *(signed char*) ecx;
	edx = ((eax << 5) - eax) << 5;
	*(unsigned char*) (edx + 0xfd7f75) = 0;
L_464:
	eax = v_esp18;
	((int(__cdecl*)(int, int)) 0x4478e0)(eax, 0);
L_469:
L_471:
	if ((*(unsigned char*) 0x6f23f8 & 8) != 0) {
		if (v_esp10 != 0) {
			((int(__cdecl*)(int, int)) 0x42ea10)(0x5315f0, 0);
		}
	}
	return 0;
}
