/* ADDRESS: GOLD 0x0043a160 */
int d3_RenderSceneObject(void)
{
	int esi;
	int edi;
	int ebp;
	int bl;
	int eax;
	int ecx;
	int edx;
	esi = ((int*) &esi)[5];
	*(int*) 0x633494 = *(int*) 0x633494 + 1;
	edi = ((int(__cdecl*)(int)) 0x43a000)(esi);
	if (edi != 0) {
		eax = *(int*) (edi + 12);
		ecx = *(int*) 0xfc7b60;
		ebp = *(int*) (esi + 492);
		ecx = ecx + eax;
		eax = *(int*) 0xfc2dc4;
		*(int*) 0xfc7b60 = ecx;
		ecx = *(int*) (edi + 8);
		eax = eax + ecx;
		*(int*) 0xfc2dc4 = eax;
		bl = *(unsigned char*) (esi + 528) & 0xef;
		*(unsigned char*) (esi + 528) = bl;
		ecx = bl;
		bl = (bl >> 2) & 1;
		ecx = ecx & 0xf3;
		eax = bl & 1;
		eax = eax << 3;
		eax = eax ^ ecx;
		*(unsigned char*) (esi + 528) = eax;
		edx = *(int*) (ebp + 176);
		if (edx == *(int*) 0x63343c) {
			eax = *(unsigned char*) (ebp + 2413) | 0x40;
		}
		else {
			if (bl == 0 && (*(unsigned char*) (ebp + 2413) & 0x40) == 0) {
				goto L_b6;
			}
			eax = *(int*) 0xfc2dec;
			((void(__cdecl*)(int, int, int)) 0x4399e0)(esi, edi, eax);
			ebp = *(int*) (esi + 492);
			eax = *(unsigned char*) (ebp + 2413) | 0x40;
		}
		*(unsigned char*) (ebp + 2413) = eax;
	L_b6:
		eax = *(unsigned char*) (ebp + 2413);
		if ((eax & 0x40) == 0) {
			ecx = *(int*) (edi + 8);
			eax = *(int*) 0xfe75b0;
			edx = *(int*) 0x633498;
			eax = eax + ecx;
			edx = edx + 1;
			*(int*) 0xfe75b0 = eax;
			*(int*) 0x633498 = edx;
			eax = *(unsigned char*) (esi + 528);
			if ((eax & 0x40) != 0) {
				eax = eax & 0xfb;
				*(int*) (esi + 460) = edi;
				eax = eax ^ 4;
				bl = 1;
				*(unsigned char*) (esi + 528) = eax;
				eax = *(int*) (esi + 536);
				if (eax == 4 && esi != *(int*) 0x633448) {
					edx = *(int*) (esi + 492);
					ecx = *(int*) 0x633b10;
					eax = *(int*) (edx + 2396);
					if (eax < ecx || *(unsigned char*) 0x633b14 != 0) {
						((void(__cdecl*)(int)) 0x453270)(esi);
					}
				}
				*(unsigned char*) (esi + 528) = *(unsigned char*) (esi + 528) & 0xbf;
			}
			else {
				if ((eax & 4) == 0) {
					if (*(float*) (ebp + 136) > *(float*) 0xfc5344) {
						*(float*) 0xfc5344 = *(float*) (ebp + 136);
					}
					if (*(float*) (ebp + 140) < *(float*) 0xfc5338) {
						*(float*) 0xfc5338 = *(float*) (ebp + 140);
					}
				}
			}
		L_190:
			ecx = *(unsigned char*) (esi + 529);
			eax = *(unsigned char*) 0xfe7671;
			edx = *(unsigned char*) 0x633450;
			ecx = (ecx >> 2) & eax & edx;
			if ((ecx & 1) == 0) {
				if (bl != 0) {
					goto L_1d7;
				}
				if (*(unsigned char*) (edi + 404) == 0) {
					goto L_21c;
				}
			}
			else {
				*(int*) 0x633dc0 = 0;
				((void(__cdecl*)(int)) 0x45ca10)(esi);
				if (*(int*) 0x633dc0 == 0 && bl == 0 && *(unsigned char*) (edi + 404) == 0) {
					goto L_21c;
				}
			}
		L_1d7:
			eax = *(int*) (edi + 16);
			if (eax != 0) {
				((void(__stdcall*)(int, int, int)) * (int*) (eax + 496))(esi, edi, ebp + 72);
			}
			else {
				((void(__cdecl*)(int, int, int)) 0x4592f0)(esi, edi, ebp + 72);
			}
			((
				void(__cdecl*)(int, int, int, int, int)
			) 0x439a60)(esi, *(int*) (edi + 4), *(int*) (edi + 8), *(int*) (edi + 12), ebp);
			((void(__cdecl*)(int)) 0x438f60)(esi);
		L_21c:
			if (esi != *(int*) 0x633448 && *(int*) (esi + 536) == 4) {
				eax = *(int*) (ebp + 2396);
				if (eax < *(int*) 0x633b10) {
					eax = *(int*) 0x633b0c;
					if (eax < *(int*) 0x5fcc70) {
						eax = eax + *(int*) (edi + 8);
						*(int*) 0x633b0c = eax;
						((void(__cdecl*)(int)) 0x453270)(esi);
					}
				}
			}
			((void(__cdecl*)(int, int)) 0x4554a0)(esi, 0xfb9900);
			if (esi == *(int*) 0x633448 || *(unsigned char*) (edi + 400) >= 0xff ||
				(*(unsigned char*) (edi + 402) & 1) == 0) {
				edx = 0x4000;
			}
			else {
				edx = ((int*) &esi)[-2];
			}
			eax = *(int*) 0xfe73f8;
			ecx = *(int*) 0xfc2dcc;
			ecx = *(int*) (edi + 12);
			eax = eax - *(int*) 0xfc2dcc;
			if (ecx < eax) {
				eax = ecx;
			}
			edi = *(int*) (edi + 4);
			if (*(unsigned char*) 0x633450 == 0) {
				goto L_347;
			}
			if (eax <= 0) {
				goto L_return;
			}
			ecx = eax;
			bl = 0x80;
		L_2c6:
			if ((*(unsigned char*) (edi + 36) & bl) != 0) {
				eax = *(int*) (edi + 20);
				*(int*) (*(int*) 0xfc2dc8 + 4) = edi;
				if (eax != 0) {
					*(int*) (eax + 84) = *(int*) 0x63343c;
					*(int*) 0xfc2dc8 = *(int*) 0xfc2dc8;
				}
				else {
					*(int*) 0xfc2dc8 = 0;
				}
				eax = *(unsigned char*) (edi + 36) & 0x3f;
				*(int*) (edi + 12) = eax * 104 + 0xfc3020;
				*(int*) 0xfc2dc8 = *(int*) 0xfc2dc8 + 8;
				*(int*) 0xfc2dcc = *(int*) 0xfc2dcc + 1;
			}
			edi = edi + 40;
			ecx = ecx - 1;
			if (ecx != 0) {
				goto L_2c6;
			}
			goto L_return;
		L_347:
			if (eax <= 0) {
				goto L_return;
			}
			esi = eax;
			bl = 0x80;
		L_353:
			if ((*(unsigned char*) (edi + 36) & bl) != 0) {
				*(int*) (*(int*) 0xfc2dc8 + 4) = edi;
				eax = *(int*) (edi + 20);
				if (eax != 0) {
					*(int*) (eax + 84) = *(int*) 0x63343c;
				}
				eax = *(unsigned char*) (edi + 36) & 0x3f;
				*(int*) (edi + 12) = eax * 104 + 0xfc3020;
				*(int*) 0xfc2dc8 = *(int*) 0xfc2dc8 + 8;
				*(int*) 0xfc2dcc = *(int*) 0xfc2dcc + 1;
			}
			edi = edi + 40;
			esi = esi - 1;
			if (esi != 0) {
				goto L_353;
			}
		}
		else {
		L_40d:
			edx = *(unsigned char*) (esi + 531);
			eax = *(unsigned char*) (esi + 529);
			ecx = *(unsigned char*) 0x633450;
			edx = (edx >> 1) | bl;
			eax = eax >> 2;
			edx = edx & eax;
			eax = *(unsigned char*) 0xfe7671;
			edx = edx & eax & ecx;
			if ((edx & 1) != 0) {
				*(int*) 0x633dc0 = 0;
				if (bl != 0) {
					((void(__cdecl*)(int)) 0x45ca50)(esi);
				}
				else {
					((void(__cdecl*)(int)) 0x45ca10)(esi);
				}
			}
			if (esi != *(int*) 0x633448 && *(int*) (esi + 536) == 4) {
				ecx = *(int*) (ebp + 2396);
				if (ecx < *(int*) 0x633b10) {
					eax = *(int*) 0x633b08;
					if (eax < *(int*) 0x5fcc6c) {
						eax = eax + *(int*) (edi + 8);
						*(int*) 0x633b08 = eax;
						*(unsigned char*) (esi + 528) = *(unsigned char*) (esi + 528) | 4;
						((void(__cdecl*)(int)) 0x453270)(esi);
					}
				}
			}
		}
	}
L_return:
	return 1;
}
