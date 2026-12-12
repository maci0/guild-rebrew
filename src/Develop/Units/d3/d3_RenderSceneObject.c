/* ADDRESS: GOLD 0x0043a160 */
int d3_RenderSceneObject(void)
{
	extern int d3_CurrentTick;
	extern int d3_ActiveCamera;
	extern int LightingUpdateCount;
	extern int d3_LightingUpdatePending;
	extern int d3_FrameUpdatedObjectCount;
	extern int d3_MaxLightingUpdateVerts;
	extern int d3_MaxGeometryUpdateVerts;
	extern int d3_FrameMinDepth;
	extern float d3_InvViewportZFar;
	extern int d3_TextureBank;
	int arg;
	int esi;
	int edi;
	int ebp;
	int eax;
	int ecx;
	int edx;
	unsigned char bl;
	unsigned char al;
	unsigned char cl;
	unsigned char dl;
	unsigned char tmp;
	int keep_esp18;
	int keep_esp10;
	arg = ((int*) &arg)[3];
	esi = *(int*) 0x633494;
	esi++;
	*(int*) 0x633494 = esi;
	edi = ((int(__cdecl*)(int)) 0xfffffea0)(arg);
	esi = arg;
	if (!edi) {
		goto L_4a5;
	}
	eax = *(int*) (edi + 0xc);
	ecx = *(int*) 0xfc7b60;
	ebp = *(int*) (esi + 0x1ec);
	ecx += eax;
	eax = *(int*) 0xfc2dc4;
	*(int*) 0xfc7b60 = ecx;
	ecx = *(int*) (edi + 8);
	keep_esp18 = ebp;
	eax += ecx;
	*(int*) 0xfc2dc4 = eax;
	bl = *(unsigned char*) (esi + 0x210);
	bl &= 0xef;
	*(unsigned char*) (esi + 0x210) = bl;
	cl = bl;
	bl >>= 2;
	bl &= 1;
	cl &= 0xf3;
	al = bl;
	al &= 1;
	al <<= 3;
	al ^= cl;
	*(unsigned char*) (esi + 0x210) = al;
	edx = *(int*) (ebp + 0xb0);
	if (edx == d3_CurrentTick) {
		al = *(unsigned char*) (ebp + 0x96d);
		al |= 0x40;
		goto L_b0;
	}
	if (!bl) {
		if ((al & 0x40) == 0) {
			goto L_b6;
		}
	}
	eax = d3_ActiveCamera;
	((int(__cdecl*)(int, int, int)) 0xfffff880)(esi, edi, eax);
	ebp = keep_esp18;
L_b0:
	*(unsigned char*) (ebp + 0x96d) = al;
L_b6:
	al = *(unsigned char*) (ebp + 0x96d);
	keep_esp18 = al;
	if (al & 0x40) {
		goto L_40d;
	}
	ecx = *(int*) (edi + 8);
	eax = *(int*) 0xfe75b0;
	edx = *(int*) 0x633498;
	eax += ecx;
	edx++;
	*(int*) 0xfe75b0 = eax;
	*(int*) 0x633498 = edx;
	al = *(unsigned char*) (esi + 0x210);
	keep_esp10 = 1;
	if (al & 0x40) {
		al &= 0xfb;
		*(int*) (esi + 0x1cc) = edi;
		al ^= 4;
		bl = 1;
		*(unsigned char*) (esi + 0x210) = al;
		eax = *(int*) (esi + 0x218);
		if (eax == 4 && esi != *(int*) 0x633448) {
			edx = *(int*) (esi + 0x1ec);
			ecx = LightingUpdateCount;
			eax = *(int*) (edx + 0x95c);
			if (eax < (unsigned) ecx || d3_LightingUpdatePending) {
				((int(__cdecl*)(int)) 0x19110)(esi);
			}
		}
		*(unsigned char*) (esi + 0x210) &= 0xbf;
		goto L_190;
	}
	if (al & 4) {
		goto L_190;
	}
	if (*(float*) (ebp + 0x88) < *(float*) &d3_FrameMinDepth) {
		*(float*) &d3_FrameMinDepth = *(float*) (ebp + 0x88);
	}
	if (*(float*) (ebp + 0x8c) > *(float*) 0xfc5338) {
		*(float*) 0xfc5338 = *(float*) (ebp + 0x8c);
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
		((int(__cdecl*)(int)) 0x228b0)(esi);
		eax = *(int*) 0x633dc0;
		if (eax > 0) {
			goto L_1d7;
		}
	}
	if (bl || *(unsigned char*) (edi + 0x194)) {
	L_1d7:
		eax = *(int*) (edi + 0x10);
		edx = ebp + 0x48;
		if (eax) {
			((int(__cdecl*)(int, int, int)) * (int*) (eax + 0x1f0))(esi, edi, edx);
		}
		else {
			((int(__cdecl*)(int, int, int)) 0x1f190)(esi, edi, edx);
		}
		ecx = *(int*) (edi + 0xc);
		edx = *(int*) (edi + 4);
		eax = *(int*) (edi + 8);
		((int(__cdecl*)(int, int, int, int, int)) 0xfffff900)(keep_esp18, ecx, edx, eax, *(int*) (edi));
		((int(__cdecl*)(int)) 0xffffee00)(esi);
	}
	if (esi == *(int*) 0x633448) {
		goto L_21c;
	}
	if (*(int*) (esi + 0x218) != 4) {
		goto L_25f;
	}
	eax = *(int*) (ebp + 0x95c);
	if (eax >= (unsigned) LightingUpdateCount) {
		goto L_25f;
	}
	if ((unsigned) d3_FrameUpdatedObjectCount >= (unsigned) d3_MaxLightingUpdateVerts) {
		goto L_25f;
	}
	edx = *(int*) (edi + 8);
	eax = d3_FrameUpdatedObjectCount;
	eax += edx;
	d3_FrameUpdatedObjectCount = eax;
	((int(__cdecl*)(int)) 0x19110)(esi);
	goto L_25f;
L_21c:
	if (*(int*) (esi + 0x218) != 4) {
		goto L_25f;
	}
	eax = *(int*) (ebp + 0x95c);
	if (eax >= (unsigned) LightingUpdateCount) {
		goto L_25f;
	}
	if ((unsigned) d3_FrameUpdatedObjectCount >= (unsigned) d3_MaxLightingUpdateVerts) {
		goto L_25f;
	}
	edx = *(int*) (edi + 8);
	eax = d3_FrameUpdatedObjectCount;
	eax += edx;
	d3_FrameUpdatedObjectCount = eax;
	((int(__cdecl*)(int)) 0x19110)(esi);
L_25f:
	((int(__cdecl*)(int, int)) 0x1b340)(esi, 0xfb9900);
	if (esi == *(int*) 0x633448 || *(unsigned char*) (edi + 0x190) >= 0xff) {
		edx = 0x4000;
	}
	else if (*(unsigned char*) (edi + 0x192) & 1) {
		edx = keep_esp10;
	}
	else {
		edx = 0x4000;
	}
	eax = *(int*) 0xfe73f8;
ebx:;
	{
		int ebx2;
		ebx2 = *(int*) 0xfc2dcc;
		eax -= ebx2;
	}
	ecx = *(int*) (edi + 0xc);
	if (ecx < eax) {
		eax = ecx;
	}
	cl = *(unsigned char*) 0x633450;
	edi = *(int*) (edi + 4);
	if (cl) {
		int count;
		if (eax <= 0) {
			goto L_4a5;
		}
		count = eax;
		bl = 0x80;
		do {
			if (*(unsigned char*) (edi + 0x24) & bl) {
				unsigned char al2;
				eax = *(int*) (edi + 0x14);
				esi = *(int*) 0xfc2dc8;
				*(int*) (esi + 4) = edi;
				if (eax) {
					ebp = d3_TextureBank;
					esi = eax;
					esi -= ebp;
					ebp = *(int*) 0xfc2dc8;
					esi >>= 7;
					esi += edx;
					*(int*) ebp = esi;
					esi = d3_CurrentTick;
					*(int*) (eax + 0x54) = esi;
				}
				else {
					*(int*) 0xfc2dc8 = 0;
				}
				al2 = *(unsigned char*) (edi + 0x24);
				eax = al2 & 0x3f;
				esi = eax + eax * 2;
				eax = eax + esi * 4;
				eax = eax * 8 + 0xfc3020;
				*(int*) (edi + 0xc) = eax;
				esi = *(int*) 0xfc2dc8;
				eax = *(int*) 0xfc2dcc;
				esi += 8;
				eax++;
				*(int*) 0xfc2dc8 = esi;
				*(int*) 0xfc2dcc = eax;
			}
			edi += 0x28;
			count--;
		} while (count);
		return 1;
	}
	{
		int count;
		if (eax <= 0) {
			goto L_4a5;
		}
		count = eax;
		bl = 0x80;
		do {
			if (*(unsigned char*) (edi + 0x24) & bl) {
				int cur;
				int p2;
				float f;
				cur = *(int*) 0xfc2dc8;
				*(int*) (cur + 4) = edi;
				p2 = *(int*) (edi + 4);
				f = *(float*) (*(int*) edi + 8);
				if (*(float*) (p2 + 8) > f) {
					f = *(float*) (p2 + 8);
				}
				p2 = *(int*) (edi + 8);
				if (*(float*) (p2 + 8) > f) {
					f = *(float*) (p2 + 8);
				}
				f = *(float*) &d3_InvViewportZFar;
				f *= *(float*) 0x5eba98;
				keep_esp18 = *(int*) 0xfc2dc8;
				*(int*) (keep_esp18) = (int) (f * *(float*) (&tmp) * 3.0f);
				cur = *(int*) (edi + 0x14);
				if (cur) {
					*(int*) (cur + 0x54) = d3_CurrentTick;
				}
				{
					unsigned char al2;
					int idx;
					al2 = *(unsigned char*) (edi + 0x24);
					idx = al2 & 0x3f;
					esi = idx + idx * 2;
					idx = idx + esi * 4;
					*(int*) (edi + 0xc) = idx * 8 + 0xfc3020;
				}
				cur = *(int*) 0xfc2dc8;
				eax = *(int*) 0xfc2dcc;
				cur += 8;
				eax++;
				*(int*) 0xfc2dc8 = cur;
				*(int*) 0xfc2dcc = eax;
			}
			edi += 0x28;
			count--;
		} while (count);
		return 1;
	}
L_40d:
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
			((int(__cdecl*)(int)) 0x228f0)(esi);
		}
		else {
			((int(__cdecl*)(int)) 0x228b0)(esi);
		}
	}
	if (esi == *(int*) 0x633448) {
		goto L_4a5;
	}
	if (*(int*) (esi + 0x218) != 4) {
		goto L_4a5;
	}
	ecx = *(int*) (ebp + 0x95c);
	eax = LightingUpdateCount;
	if (ecx >= (unsigned) eax) {
		goto L_4a5;
	}
	eax = *(int*) 0x633b08;
	ecx = d3_MaxGeometryUpdateVerts;
	if (eax >= (unsigned) ecx) {
		goto L_4a5;
	}
	{
		int ebx2;
		ebx2 = *(int*) (edi + 8);
		eax += ebx2;
		*(int*) 0x633b08 = eax;
	}
	dl = *(unsigned char*) (esi + 0x210);
	dl |= 4;
	*(unsigned char*) (esi + 0x210) = dl;
	((int(__cdecl*)(int)) 0x19110)(esi);
L_4a5:
	return 1;
}
