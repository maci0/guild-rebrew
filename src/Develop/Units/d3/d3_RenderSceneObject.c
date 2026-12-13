/* ADDRESS: GOLD 0x0043a160 */
int d3_RenderSceneObject(void)
{
	typedef int(__cdecl * PFN1)(char*);
	typedef int(__cdecl * PFN2)(char*, int);
	typedef int(__cdecl * PFN3)(char*, void*, void*);
	typedef int(__cdecl * PFN5)(void*, void*, void*, void*, void*);
	extern int d3_CurrentTick;
	extern void* d3_ActiveCamera;
	extern int LightingUpdateCount;
	extern char d3_LightingUpdatePending;
	extern float d3_FrameMinDepth;
	extern char* d3_TextureBank;
	extern float d3_InvViewportZFar;
	extern float flt_3_0;
	extern int d3_FrameUpdatedObjectCount;
	extern int d3_MaxLightingUpdateVerts;
	extern int d3_MaxGeometryUpdateVerts;
	char* esi;
	char* edi;
	void* ebp;
	unsigned char bit;
	register unsigned char al;
	unsigned char mask;
	unsigned char cl;
	unsigned char dl;
	int t;
	int n;
	int eax;
	int ecx;
	int edx;
	int ebx;
	void* ebpSave;
	volatile int texBase;
	char* p;
	char* q;
	float f;
	float a;
	float b;
	esi = *(char**) 0x633494;
	esi++;
	*(char**) 0x633494 = esi;
	esi = (char*) ((void**) &esi)[6];
	edi = (void*) ((PFN1) 0x43a000)(esi);
	if (!edi) {
		return al = 1;
	}
	eax = *(int*) ((char*) edi + 12);
	ecx = *(int*) 0xfc7b60;
	ebp = *(void**) (esi + 0x1ec);
	ebpSave = ebp;
	ecx += eax;
	eax = *(int*) 0xfc2dc4;
	*(int*) 0xfc7b60 = ecx;
	ecx = *(int*) ((char*) edi + 8);
	eax += ecx;
	*(int*) 0xfc2dc4 = eax;
	bit = *(unsigned char*) (esi + 0x210);
	bit &= 0xef;
	*(unsigned char*) (esi + 0x210) = bit;
	cl = bit;
	bit >>= 2;
	al = bit;
	bit &= 1;
	cl &= 0xf3;
	al &= 1;
	al <<= 3;
	al ^= cl;
	*(unsigned char*) (esi + 0x210) = al;
	if (*(int*) ((char*) ebp + 0xb0) == d3_CurrentTick) {
		al = *(unsigned char*) ((char*) ebp + 0x96d);
		al |= 0x40;
		goto L_b0;
	}
	if (!bit && !(al & 0x40)) {
		goto L_b6;
	}
	al = (unsigned char) ((PFN3) 0x4399e0)(esi, edi, d3_ActiveCamera);
L_b0:
	*(unsigned char*) ((char*) ebp + 0x96d) = al;
L_b6:
	al = *(unsigned char*) ((char*) ebp + 0x96d);
	*(volatile unsigned char*) &texBase = al;
	if (!(al & 0x40)) {
		ecx = *(int*) ((char*) edi + 8);
		eax = *(int*) 0xfe75b0;
		edx = *(int*) 0x633498;
		eax += ecx;
		edx++;
		*(int*) 0xfe75b0 = eax;
		*(int*) 0x633498 = edx;
		al = *(unsigned char*) (esi + 0x210);
		texBase = 1;
		if (al & 0x40) {
			al &= 0xfb;
			*(void**) (esi + 0x1cc) = edi;
			al ^= 4;
			bit = 1;
			*(unsigned char*) (esi + 0x210) = al;
			if (*(int*) (esi + 0x218) == 4 && esi != *(char**) 0x633448 &&
				(*(unsigned int*) ((char*) *(void**) (esi + 0x1ec) + 0x95c) < (unsigned int) LightingUpdateCount ||
				 d3_LightingUpdatePending)) {
				((PFN1) 0x45f270)(esi);
			}
			*(unsigned char*) (esi + 0x210) &= 0xbf;
			goto L_190;
		}
		if (al & 4) {
			goto L_190;
		}
		if (!(*(float*) ((char*) ebp + 0x88) > d3_FrameMinDepth)) {
			d3_FrameMinDepth = *(float*) ((char*) ebp + 0x88);
		}
		if (*(float*) ((char*) ebp + 0x8c) > *(float*) 0xfc5338) {
			*(float*) 0xfc5338 = *(float*) ((char*) ebp + 0x8c);
		}
	L_190:
		cl = *(unsigned char*) (esi + 0x211);
		al = *(unsigned char*) 0xfe7671;
		dl = *(unsigned char*) 0x633450;
		cl >>= 2;
		cl &= al;
		cl &= dl;
		if (cl & 1) {
			*(int*) 0x633dc0 = 0;
			((PFN1) 0x45fa10)(esi);
			if ((unsigned int) *(int*) 0x633dc0 > 0) {
				goto L_1d7;
			}
		}
		if (!bit && !*(unsigned char*) ((char*) edi + 0x194)) {
			goto L_21c;
		}
	L_1d7:
		eax = *(int*) ((char*) edi + 0x10);
		if (eax) {
			(*(PFN3*) ((char*) eax + 0x1f0))(esi, edi, (char*) ebp + 0x48);
		}
		else {
			((PFN3) 0x4592f0)(esi, edi, (char*) ebp + 0x48);
		}
		((PFN5) 0x439a60)(
			ebpSave,
			*(void**) edi,
			*(void**) ((char*) edi + 8),
			*(void**) ((char*) edi + 4),
			*(void**) ((char*) edi + 12)
		);
		((PFN1) 0x439360)(esi);
	L_21c:
		if (esi != *(char**) 0x633448 && *(int*) (esi + 0x218) == 4 &&
			*(unsigned int*) ((char*) ebp + 0x95c) < (unsigned int) LightingUpdateCount &&
			(unsigned int) d3_FrameUpdatedObjectCount < (unsigned int) d3_MaxLightingUpdateVerts) {
			d3_FrameUpdatedObjectCount += *(int*) ((char*) edi + 8);
			((PFN1) 0x45f270)(esi);
		}
		((PFN2) 0x45f4a0)(esi, 0xfb9900);
		if (esi == *(char**) 0x633448) {
			edx = 0x4000;
		}
		else if (*(unsigned char*) ((char*) edi + 0x190) < 0xff) {
			edx = 0x4000;
		}
		else if (*(unsigned char*) ((char*) edi + 0x192) & 1) {
			edx = 0x4000;
		}
		else {
			edx = texBase;
		}
		eax = *(int*) 0xfe73f8;
		eax -= *(int*) 0xfc2dcc;
		ecx = *(int*) ((char*) edi + 12);
		if (ecx < eax) {
			eax = ecx;
		}
		edi = *(char**) ((char*) edi + 4);
		if (*(unsigned char*) 0x633450) {
			if (eax <= 0) {
				return al = 1;
			}
			ecx = eax;
			bit = 0x80;
			while (ecx) {
				if (*(unsigned char*) (edi + 0x24) & bit) {
					eax = *(int*) (edi + 0x14);
					esi = *(char**) 0xfc2dc8;
					*(char**) (esi + 4) = edi;
					if (eax) {
						esi = (char*) ((eax - (int) d3_TextureBank) >> 7) + edx;
						ebp = *(void**) 0xfc2dc8;
						*(int*) ebp = (int) esi;
						*(int*) (eax + 0x54) = d3_CurrentTick;
					}
					else {
						eax = *(int*) 0xfc2dc8;
						*(int*) eax = 0;
					}
					*(char**) (edi + 12) = (char*) (104 * (*(unsigned char*) (edi + 0x24) & 0x3f) + 0xfc3020);
					esi = *(char**) 0xfc2dc8;
					eax = *(int*) 0xfc2dcc;
					esi += 8;
					eax++;
					*(char**) 0xfc2dc8 = esi;
					*(int*) 0xfc2dcc = eax;
				}
				edi = edi + 0x28;
				ecx--;
			}
			al = 1;
			return al;
		}
		if (eax <= 0) {
			return al = 1;
		}
		p = edi;
		n = eax;
		bit = 0x80;
		while (n) {
			if (*(unsigned char*) (p + 0x24) & bit) {
				q = *(char**) 0xfc2dc8;
				*(char**) (q + 4) = p;
				a = *(float*) (*(char**) p + 8);
				if (a < *(float*) (*(char**) (p + 4) + 8)) {
					a = *(float*) (*(char**) (p + 4) + 8);
				}
				if (a < *(float*) (*(char**) (p + 8) + 8)) {
					a = *(float*) (*(char**) (p + 8) + 8);
				}
				f = d3_InvViewportZFar * *(float*) 0x5eba98 * a * flt_3_0;
				ecx = *(int*) 0xfc2dc8;
				*(int*) ecx = (int) f;
				t = *(int*) (p + 0x14);
				if (t) {
					*(int*) (t + 0x54) = d3_CurrentTick;
				}
				*(char**) (p + 12) = (char*) (104 * (*(unsigned char*) (p + 0x24) & 0x3f) + 0xfc3020);
				t = *(int*) 0xfc2dcc;
				q = *(char**) 0xfc2dc8;
				q += 8;
				t++;
				*(char**) 0xfc2dc8 = q;
				*(int*) 0xfc2dcc = t;
			}
			p = p + 0x28;
			n--;
		}
		al = 1;
		return al;
	}
L_40d:
	mask = (unsigned char) (((*(unsigned char*) (esi + 0x213) >> 1) | bit) & (*(unsigned char*) (esi + 0x211) >> 2) &
							*(unsigned char*) 0xfe7671 & *(unsigned char*) 0x633450);
	if (mask & 1) {
		*(int*) 0x633dc0 = 0;
		if (bit) {
			((PFN1) 0x45fa50)(esi);
		}
		else {
			((PFN1) 0x45fa10)(esi);
		}
	}
	if (esi == *(char**) 0x633448) {
		return al = 1;
	}
	if (*(int*) (esi + 0x218) != 4) {
		return al = 1;
	}
	ecx = *(int*) ((char*) ebp + 0x95c);
	if ((unsigned int) ecx >= (unsigned int) LightingUpdateCount) {
		return al = 1;
	}
	eax = *(int*) 0x633b08;
	ecx = d3_MaxGeometryUpdateVerts;
	if ((unsigned int) eax >= (unsigned int) ecx) {
		return al = 1;
	}
ebx_temp:
	eax += *(int*) ((char*) edi + 8);
	*(int*) 0x633b08 = eax;
	dl = *(unsigned char*) (esi + 0x210);
	dl |= 4;
	*(unsigned char*) (esi + 0x210) = dl;
	((PFN1) 0x45f270)(esi);
	return al = 1;
}
