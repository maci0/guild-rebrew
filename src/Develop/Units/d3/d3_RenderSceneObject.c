/* ADDRESS: GOLD 0x0043a160 */
int d3_RenderSceneObject(void)
{
	unsigned char* esi;
	unsigned char* edi;
	unsigned char* ebp;
	unsigned char bl;
	unsigned char al;
	int cl;
	int edx;
	int eax;
	int ecx;
	esi = ((unsigned char**) &esi)[6];
	(*(int*) 0x00633494)++;
	edi = (unsigned char*) ((unsigned char*(__cdecl*) (unsigned char*) ) 0x0043a000)(esi);
	if (!edi) {
		return 1;
	}
	eax = *(int*) (edi + 12);
	ecx = *(int*) 0x00fc7b60;
	ebp = *(unsigned char**) (esi + 0x1ec);
	ecx += eax;
	eax = *(int*) 0x00fc2dc4;
	*(int*) 0x00fc7b60 = ecx;
	ecx = *(int*) (edi + 8);
	eax += ecx;
	*(int*) 0x00fc2dc4 = eax;
	bl = esi[0x210] & 0xef;
	esi[0x210] = bl;
	cl = bl;
	bl = (bl >> 2) & 1;
	cl &= 0xf3;
	al = ((bl & 1) << 3) ^ (unsigned char) cl;
	esi[0x210] = al;
	edx = *(int*) (ebp + 0xb0);
	if (edx == *(int*) 0x0063343c) {
		al = ebp[0x96d] | 0x40;
		goto L_b0;
	}
	if (bl) {
		goto L_9c;
	}
	if (!(al & 0x40)) {
		goto L_b6;
	}
L_9c:
	((void(__cdecl*)(unsigned char*, unsigned char*, int)) 0x004399e0)(esi, edi, *(int*) 0x00fc2dec);
	ebp = *(unsigned char**) (esi + 0x1ec);
L_b0:
	ebp[0x96d] = al;
L_b6:
	al = ebp[0x96d];
	if (al & 0x40) {
		goto L_40d;
	}
	ecx = *(int*) (edi + 8);
	eax = *(int*) 0x00fe75b0;
	edx = *(int*) 0x00633498;
	eax += ecx;
	edx++;
	*(int*) 0x00fe75b0 = eax;
	*(int*) 0x00633498 = edx;
	al = esi[0x210];
	if (al & 0x40) {
		al &= 0xfb;
		*(unsigned char**) (esi + 0x1cc) = edi;
		al ^= 4;
		bl = 1;
		esi[0x210] = al;
		eax = *(int*) (esi + 0x218);
		if (eax == 4 && esi != *(unsigned char**) 0x00633448) {
			edx = *(int*) (esi + 0x1ec);
			if (*(unsigned int*) (edx + 0x95c) < *(unsigned int*) 0x00633b10 || *(unsigned char*) 0x00633b14) {
				((void(__cdecl*)(unsigned char*)) 0x00453270)(esi);
			}
		}
		esi[0x210] &= 0xbf;
		goto L_190;
	}
	if (al & 4) {
		goto L_190;
	}
	if (*(float*) (ebp + 0x88) < *(float*) 0x00fc5344) {
		*(float*) 0x00fc5344 = *(float*) (ebp + 0x88);
	}
	if (*(float*) (ebp + 0x8c) < *(float*) 0x00fc5338) {
		*(float*) 0x00fc5338 = *(float*) (ebp + 0x8c);
	}
L_190:
	cl = ((esi[0x211] >> 2) & *(unsigned char*) 0x00fe7671 & *(unsigned char*) 0x00633450) & 1;
	if (cl) {
		*(int*) 0x00633dc0 = 0;
		((void(__cdecl*)(unsigned char*)) 0x0045ca10)(esi);
		if (*(int*) 0x00633dc0 > 0) {
			goto L_1d7;
		}
	}
	else if (bl) {
		goto L_1d7;
	}
	if (!edi[0x194]) {
		goto L_21c;
	}
L_1d7:
	eax = *(int*) (edi + 0x10);
	if (eax) {
		((void(__stdcall*)(unsigned char*, unsigned char*, unsigned char*)) *
		 (void**) (eax + 0x1f0))(esi, edi, ebp + 0x48);
	}
	else {
		((void(__cdecl*)(unsigned char*, unsigned char*, unsigned char*)) 0x004592f0)(esi, edi, ebp + 0x48);
	}
	((
		void(__cdecl*)(unsigned char*, int, int, int, int, unsigned char*)
	) 0x00439a60)(esi, *(int*) (edi + 8), *(int*) (edi + 4), *(int*) (edi + 12), *(int*) edi, ebp);
	((void(__cdecl*)(unsigned char*)) 0x00438f60)(esi);
L_21c:
	if (esi != *(unsigned char**) 0x00633448 && *(int*) (esi + 0x218) == 4) {
		eax = *(int*) (ebp + 0x95c);
		if (eax < *(int*) 0x00633b10 && *(int*) 0x00633b0c < *(int*) 0x005fcc70) {
			*(int*) 0x00633b0c += *(int*) (edi + 8);
			((void(__cdecl*)(unsigned char*)) 0x00453270)(esi);
		}
	}
	((void(__cdecl*)(unsigned char*, int)) 0x004554a0)(esi, 0x00fb9900);
	if (esi == *(unsigned char**) 0x00633448 || edi[0x190] >= 0xff) {
		edx = 0x4000;
	}
	else if (edi[0x192] & 1) {
		edx = *(int*) ((char*) &edx - 8);
	}
	else {
		edx = 0x4000;
	}
	eax = *(int*) 0x00fe73f8 - *(int*) 0x00fc2dcc;
	ecx = *(int*) (edi + 12);
	if (ecx < eax) {
		eax = ecx;
	}
	if (*(unsigned char*) 0x00633450) {
		if (eax <= 0) {
			return 1;
		}
		edi += 4;
		cl = eax;
		bl = 0x80;
		do {
			if (edi[0x24] & bl) {
				*(unsigned char**) (*(int*) 0x00fc2dc8 + 4) = edi;
				eax = *(int*) (edi + 0x14);
				if (eax) {
					*(int*) (eax + 0x54) = *(int*) 0x0063343c;
					*(int*) ((*(int*) 0x00fc2dc8)) = ((eax - *(int*) 0x00fb9074) >> 7) + edx;
				}
				else {
					*(int*) (*(int*) 0x00fc2dc8) = 0;
				}
				*(unsigned char**) (edi + 12) = (unsigned char*) (0x00fc3020 + ((edi[0x24] & 0x3f) * 104));
				*(int*) 0x00fc2dc8 += 8;
				(*(int*) 0x00fc2dcc)++;
			}
			edi += 0x28;
		} while (--cl);
		return 1;
	}
	if (eax <= 0) {
		return 1;
	}
	edi += 4;
	cl = eax;
	bl = 0x80;
	do {
		if (edi[0x24] & bl) {
			unsigned char* a;
			unsigned char* b;
			unsigned char* c;
			float f;
			*(unsigned char**) (*(int*) 0x00fc2dc8 + 4) = edi;
			a = *(unsigned char**) edi;
			b = *(unsigned char**) (edi + 4);
			c = *(unsigned char**) (edi + 8);
			f = *(float*) (a + 8);
			if (*(float*) (b + 8) > f) {
				f = *(float*) (b + 8);
			}
			if (*(float*) (c + 8) > f) {
				f = *(float*) (c + 8);
			}
			*(int*) (*(int*) 0x00fc2dc8) =
				(int) (f * *(float*) 0x00fc2dd4 * *(float*) 0x005eba98 * *(float*) 0x005eb790);
			eax = *(int*) (edi + 0x14);
			if (eax) {
				*(int*) (eax + 0x54) = *(int*) 0x0063343c;
			}
			*(unsigned char**) (edi + 12) = (unsigned char*) (0x00fc3020 + ((edi[0x24] & 0x3f) * 104));
			*(int*) 0x00fc2dc8 += 8;
			(*(int*) 0x00fc2dcc)++;
		}
		edi += 0x28;
	} while (--cl);
	return 1;
L_40d:
	cl = ((esi[0x213] >> 1) | bl) & (esi[0x211] >> 2) & *(unsigned char*) 0x00fe7671 & *(unsigned char*) 0x00633450;
	if (cl & 1) {
		*(int*) 0x00633dc0 = 0;
		if (bl) {
			((void(__cdecl*)(unsigned char*)) 0x0045ca50)(esi);
		}
		else {
			((void(__cdecl*)(unsigned char*)) 0x0045ca10)(esi);
		}
	}
	if (esi == *(unsigned char**) 0x00633448 || *(int*) (esi + 0x218) != 4) {
		return 1;
	}
	ecx = *(int*) (ebp + 0x95c);
	if (ecx >= *(int*) 0x00633b10) {
		return 1;
	}
	eax = *(int*) 0x00633b08;
	if (eax >= *(int*) 0x005fcc6c) {
		return 1;
	}
	*(int*) 0x00633b08 = eax + *(int*) (edi + 8);
	esi[0x210] |= 4;
	((void(__cdecl*)(unsigned char*)) 0x00453270)(esi);
	return 1;
}
