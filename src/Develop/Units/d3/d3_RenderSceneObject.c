extern char vfs_ConfigLineBuffer[];
/* ADDRESS: GOLD 0x0043a160 */
/* ADDRESS: GOLDDE 0x0043a160 */
int d3_RenderSceneObject(void)
{
	int* stack;
	int arg;
	char* esi;
	char* edi;
	char* ebp;
	unsigned char bl;
	unsigned char al;
	unsigned char cl;
	unsigned char dl;
	int eax;
	int edx;
	int count;
	int i;
	char* cur;
	char* base;
	float f1;
	float f2;
	float f3;
	int flags;
	unsigned char* b210;
	arg = ((int*) &stack)[6];
	esi = (char*) arg;
	esi = (char*) (*(int*) 0x633494 + 1);
	*(int*) 0x633494 = (int) esi;
	esi = (char*) (*(int*) 0x633494);
	edi = (char*) ((int(__cdecl*)(int)) 0x439f00)((int) esi);
	if (!edi) {
		return 1;
	}
	ebp = *(char**) (esi + 0x1ec);
	*(int*) 0xfc7b60 = *(int*) 0xfc7b60 + *(int*) (edi + 0xc);
	*(int*) 0xfc2dc4 = *(int*) 0xfc2dc4 + *(int*) (edi + 8);
	b210 = (unsigned char*) esi + 0x210;
	bl = *b210 & 0xef;
	*(volatile unsigned char*) b210 = bl;
	cl = bl;
	cl &= 0xf3;
	bl >>= 2;
	al = bl;
	bl &= 1;
	al &= 1;
	al <<= 3;
	al ^= cl;
	*b210 = al;
	if (*(int*) 0x631000 == *(int*) (ebp + 0xb0)) {
		al = *(unsigned char*) (ebp + 0x96d);
		al |= 0x40;
		goto store96d;
	}
	if (bl || (al & 0x40)) {
		((void(__cdecl*)(char*, char*, int)) 0x439fe0)(esi, edi, *(int*) ((char*) vfs_ConfigLineBuffer + 0xb4));
	store96d:
		*(unsigned char*) (ebp + 0x96d) = al;
	}
	al = *(unsigned char*) (ebp + 0x96d);
	if (!(al & 0x40)) {
		*(int*) 0xfe75b0 = *(int*) 0xfe75b0 + *(int*) (edi + 8);
		*(int*) 0x633498 = *(int*) 0x633498 + 1;
		al = *b210;
		flags = 1;
		if (al & 0x40) {
			al &= 0xfb;
			*(char**) (esi + 0x1cc) = edi;
			al ^= 4;
			bl = 1;
			*b210 = al;
			if (*(int*) (esi + 0x218) == 4 && esi != *(char**) 0x633448) {
				eax = *(int*) (*(char**) (esi + 0x1ec) + 0x95c);
				if (*(int*) 0x631008 > eax || *(unsigned char*) 0x63100c) {
					((void(__cdecl*)(char*)) 0x43b270)(esi);
				}
			}
			*b210 &= 0xbf;
			goto after_depth;
		}
		if (al & 4) {
			goto after_depth;
		}
		if (*(float*) (ebp + 0x88) > *(float*) 0x631010) {
			*(float*) 0x631010 = *(float*) (ebp + 0x88);
		}
		if (*(float*) (ebp + 0x8c) < *(float*) 0xfc5338) {
			*(float*) 0xfc5338 = *(float*) (ebp + 0x8c);
		}
	after_depth:
		cl = *(unsigned char*) (esi + 0x211);
		al = *(unsigned char*) 0xfe7671;
		dl = *(unsigned char*) 0x633450;
		cl >>= 2;
		cl &= al;
		cl &= dl;
		if (cl & 1) {
			*(int*) 0x633dc0 = 0;
			((int(__cdecl*)(char*)) 0x43c810)(esi);
			if (*(int*) 0x633dc0 > 0) {
				goto do_render;
			}
		}
		if (!bl && !*(unsigned char*) (edi + 0x194)) {
			goto after_render;
		}
	do_render:
		eax = *(int*) (edi + 0x10);
		if (eax) {
			((void(__stdcall*)(char*, char*, int))(*(int*) (eax + 0x1f0)))(esi, edi, (int) (ebp + 0x48));
		}
		else {
			((void(__cdecl*)(char*, char*, int)) 0x43d2f0)(esi, edi, (int) (ebp + 0x48));
		}
		((void(__cdecl*)(void*, void*, void*, void*)) 0x439f60)(
			(void*) (ebp + 0x48),
			(void*) *(char**) edi,
			(void*) *(char**) (edi + 4),
			(void*) *(int*) (edi + 0xc)
		);
		((void(__cdecl*)(char*)) 0x439e60)(esi);
	after_render:
		if (esi != *(char**) 0x633448 && *(int*) (esi + 0x218) == 4) {
			eax = *(int*) (ebp + 0x95c);
			if ((unsigned int) eax < (unsigned int) *(int*) 0x631014) {
				eax = *(int*) 0x631018;
				if ((unsigned int) eax < (unsigned int) *(int*) 0x63101c) {
					*(int*) 0x631018 = eax + *(int*) (edi + 8);
					((void(__cdecl*)(char*)) 0x43b270)(esi);
				}
			}
		}
		((void(__cdecl*)(char*, int)) 0x43b840)(esi, 0xfb9900);
		if (esi == *(char**) 0x633448) {
			goto set4000;
		}
		if (*(unsigned char*) (edi + 0x190) < 0xff) {
			goto set4000;
		}
		if ((*(unsigned char*) (edi + 0x192) & 1) == 0) {
			edx = flags;
			goto flags_done;
		}
	set4000:
		edx = 0x4000;
	flags_done:
		count = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
		eax = *(int*) (edi + 0xc);
		if (eax < count) {
			count = eax;
		}
		base = edi + 4;
		if (*(unsigned char*) 0x633450) {
			goto plain_loop;
		}
		if (count <= 0) {
			return 1;
		}
		cur = *(char**) base;
		bl = 0x80;
		for (i = count; i; i--) {
			if ((*(unsigned char*) (cur + 0x24) & bl) == 0) {
				goto next_sorted;
			}
			*(char**) (*(int*) 0xfc2dc8 + 4) = cur;
			f1 = *(float*) (*(int*) cur + 8);
			if (f1 < *(float*) (*(int*) (cur + 4) + 8)) {
				f1 = *(float*) (*(int*) (cur + 4) + 8);
			}
			if (f1 < *(float*) (*(int*) (cur + 8) + 8)) {
				f1 = *(float*) (*(int*) (cur + 8) + 8);
			}
			f2 = *(float*) 0x631020;
			f2 *= 16777216.0f;
			f2 *= f1;
			f2 *= 3.0f;
			*(float*) &f3 = f2;
			edx = *(int*) 0xfc2dc8;
			*(int*) edx = (int) (*(float*) &f3);
			if (*(int*) (cur + 0x14)) {
				*(int*) (*(int*) (cur + 0x14) + 0x54) = *(int*) 0x631000;
			}
			eax = *(unsigned char*) (cur + 0x24) & 0x3f;
			edx = eax + eax * 2;
			eax = eax + edx * 4;
			eax = eax * 8 + 0xfc3020;
			*(int*) (cur + 0xc) = eax;
			edx = *(int*) 0xfc2dc8;
			eax = *(int*) 0xfc2dcc;
			*(int*) 0xfc2dc8 = edx + 8;
			*(int*) 0xfc2dcc = eax + 1;
		next_sorted:
			cur += 0x28;
		}
		return 1;
	plain_loop:
		if (count <= 0) {
			return 1;
		}
		edi = *(char**) base;
		bl = 0x80;
		for (i = count; i; i--) {
			if ((*(unsigned char*) (edi + 0x24) & bl) == 0) {
				goto next_plain;
			}
			eax = *(int*) (edi + 0x14);
			esi = (char*) *(int*) 0xfc2dc8;
			*(char**) (esi + 4) = edi;
			if (eax) {
				*(int*) *(int*) 0xfc2dc8 = ((eax - *(int*) 0x631024) >> 7) + edx;
				*(int*) (eax + 0x54) = *(int*) 0x631000;
			}
			else {
				*(int*) *(int*) 0xfc2dc8 = 0;
			}
			eax = *(unsigned char*) (edi + 0x24) & 0x3f;
			esi = (char*) (eax + eax * 2);
			eax = eax + (int) esi * 4;
			eax = eax * 8 + 0xfc3020;
			*(int*) (edi + 0xc) = eax;
			esi = (char*) *(int*) 0xfc2dc8;
			eax = *(int*) 0xfc2dcc;
			*(int*) 0xfc2dc8 = (int) esi + 8;
			*(int*) 0xfc2dcc = eax + 1;
		next_plain:
			edi += 0x28;
		}
		return 1;
	}
culled:
	dl = *(unsigned char*) (esi + 0x213);
	al = *(unsigned char*) (esi + 0x211);
	cl = *(unsigned char*) 0x633450;
	dl >>= 1;
	dl |= bl;
	al >>= 2;
	dl &= al;
	al = *(unsigned char*) 0xfe7671;
	dl &= al;
	dl &= cl;
	if (dl & 1) {
		*(int*) 0x633dc0 = 0;
		if (bl) {
			((void(__cdecl*)(char*)) 0x228f0)(esi);
		}
		else {
			((void(__cdecl*)(char*)) 0x228b0)(esi);
		}
	}
	if (esi == *(char**) 0x633448) {
		return 1;
	}
	if (*(int*) (esi + 0x218) != 4) {
		return 1;
	}
	if ((unsigned int) *(int*) (ebp + 0x95c) >= (unsigned int) *(int*) ((char*) vfs_ConfigLineBuffer + 0xb8)) {
		return 1;
	}
	eax = *(int*) 0x633b08;
	if ((unsigned int) eax >= (unsigned int) *(int*) 0x63101c) {
		return 1;
	}
	*(int*) 0x633b08 = eax + *(int*) (edi + 8);
	*(unsigned char*) (esi + 0x210) = *(unsigned char*) (esi + 0x210) | 4;
	((void(__cdecl*)(char*)) 0x43b270)(esi);
	return 1;
}
