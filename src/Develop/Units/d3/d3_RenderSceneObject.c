/* ADDRESS: GOLD 0x0043a160 */
int d3_RenderSceneObject(void)
{
	unsigned char* a;
	unsigned char* b;
	unsigned char* p;
	unsigned char* q;
	unsigned char* r;
	unsigned char bl;
	unsigned char al;
	unsigned char cl;
	unsigned char dl;
	unsigned char mask;
	int t;
	int cnt;
	int edxval;
	int local1;
	int tex;
	float f;
	extern int d3_CurrentTick;
	extern unsigned char* d3_ActiveCamera;
	extern unsigned int LightingUpdateCount;
	extern unsigned char d3_LightingUpdatePending;
	extern float d3_FrameMinDepth;
	extern unsigned char* d3_TextureBank;
	extern float d3_InvViewportZFar;
	extern float flt_3_0;
	extern int d3_FrameUpdatedObjectCount;
	extern int d3_MaxLightingUpdateVerts;
	extern int d3_MaxGeometryUpdateVerts;
	a = ((unsigned char**) &a)[2];
	t = *(int*) 0x633494 + 1;
	*(int*) 0x633494 = t;
	b = ((unsigned char* (*)(unsigned char*) ) 0x43a01c)(a);
	if (!b) {
		return 1;
	}
	p = *(unsigned char**) (a + 0x1ec);
	t = *(int*) 0xfc7b60 + *(int*) (b + 0xc);
	*(int*) 0xfc7b60 = t;
	t = *(int*) 0xfc2dc4 + *(int*) (b + 8);
	*(int*) 0xfc2dc4 = t;
	bl = a[0x210] & 0xef;
	a[0x210] = bl;
	cl = bl;
	bl = (bl >> 2) & 1;
	al = bl;
	al = (al & 1) << 3;
	al ^= cl & 0xf3;
	a[0x210] = al;
	if (*(int*) (p + 0xb0) == d3_CurrentTick) {
		al = p[0x96d] | 0x40;
		p[0x96d] = al;
	}
	else if (bl || (al & 0x40)) {
		al = ((unsigned char (*)(unsigned char*, unsigned char*, unsigned char*)) 0x43a0e4)(a, b, d3_ActiveCamera);
		p[0x96d] = al;
	}
	if (p[0x96d] & 0x40) {
		dl = a[0x213];
		al = a[0x211];
		cl = *(unsigned char*) 0x633450;
		dl = (dl >> 1) | bl;
		al >>= 2;
		dl &= al;
		al = *(unsigned char*) 0xfe7671;
		dl &= al;
		dl &= cl;
		if (dl & 1) {
			*(int*) 0x633dc0 = 0;
			if (bl) {
				((void (*)(unsigned char*)) 0x228f0)(a);
			}
			else {
				((void (*)(unsigned char*)) 0x228b0)(a);
			}
		}
		if (a == *(unsigned char**) 0x633448) {
			return 1;
		}
		if (*(int*) (a + 0x218) != 4) {
			return 1;
		}
		if (*(unsigned int*) (p + 0x95c) >= LightingUpdateCount) {
			return 1;
		}
		t = *(int*) 0x633b08;
		if ((unsigned int) t >= (unsigned int) d3_MaxGeometryUpdateVerts) {
			return 1;
		}
		*(int*) 0x633b08 = t + *(int*) (b + 8);
		a[0x210] |= 4;
		((void (*)(unsigned char*)) 0x19110)(a);
		return 1;
	}
	t = *(int*) 0xfe75b0 + *(int*) (b + 8);
	*(int*) 0xfe75b0 = t;
	t = *(int*) 0x633498 + 1;
	*(int*) 0x633498 = t;
	al = a[0x210];
	local1 = 1;
	if (al & 0x40) {
		al &= 0xfb;
		*(unsigned char**) (a + 0x1cc) = b;
		al ^= 4;
		bl = 1;
		a[0x210] = al;
		if (*(int*) (a + 0x218) == 4 && a != *(unsigned char**) 0x633448 &&
			(*(unsigned int*) (*(unsigned char**) (a + 0x1ec) + 0x95c) < LightingUpdateCount ||
			 d3_LightingUpdatePending)) {
			((void (*)(unsigned char*)) 0x19110)(a);
		}
		a[0x210] &= 0xbf;
	}
	else if (!(al & 4)) {
		if (*(float*) (p + 0x88) < d3_FrameMinDepth) {
			d3_FrameMinDepth = *(float*) (p + 0x88);
		}
		if (*(float*) (p + 0x8c) > *(float*) 0xfc5338) {
			*(float*) 0xfc5338 = *(float*) (p + 0x8c);
		}
	}
	cl = a[0x211] >> 2;
	cl &= *(unsigned char*) 0xfe7671;
	cl &= *(unsigned char*) 0x633450;
	if ((cl & 1) &&
		(*(int*) 0x633dc0 = 0, ((void (*)(unsigned char*)) 0x228b0)(a), (unsigned int) *(int*) 0x633dc0 > 0)) {
		goto render;
	}
	if (bl) {
		goto render;
	}
	if (!b[0x194]) {
		goto after_render;
	}
render:
	if (*(int*) (b + 0x10)) {
		(*(int (*)(unsigned char*, unsigned char*, unsigned char*))(*(int*) (b + 0x10) + 0x1f0))(a, b, p + 0x48);
	}
	else {
		((int (*)(unsigned char*, unsigned char*, unsigned char*)) 0x1f190)(a, b, p + 0x48);
	}
	((
		void (*)(unsigned char*, unsigned char*, int, int, int)
	) 0x439c70)(p, *(int*) b, *(int*) (b + 8), *(int*) (b + 4), *(int*) (b + 0xc));
	((void (*)(unsigned char*)) 0x439180)(a);
after_render:
	if (a != *(unsigned char**) 0x633448 && *(int*) (a + 0x218) == 4 &&
		*(unsigned int*) (p + 0x95c) < LightingUpdateCount &&
		(unsigned int) d3_FrameUpdatedObjectCount < (unsigned int) d3_MaxLightingUpdateVerts) {
		d3_FrameUpdatedObjectCount += *(int*) (b + 8);
		((void (*)(unsigned char*)) 0x19110)(a);
	}
	((void (*)(unsigned char*, int)) 0x1b340)(a, 0xfb9900);
	if (a == *(unsigned char**) 0x633448 || b[0x190] < 0xff || !(b[0x192] & 1)) {
		edxval = 0x4000;
	}
	else {
		edxval = local1;
	}
	t = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
	if (*(int*) (b + 0xc) < t) {
		t = *(int*) (b + 0xc);
	}
	if (t <= 0) {
		return 1;
	}
	q = *(unsigned char**) (b + 4);
	cnt = t;
	mask = 0x80;
	if (!*(unsigned char*) 0x633450) {
		do {
			if (q[0x24] & mask) {
				*(unsigned char**) (*(int*) 0xfc2dc8 + 4) = q;
				r = *(unsigned char**) (q + 0);
				f = *(float*) (r + 8);
				if (f < *(float*) (*(unsigned char**) (q + 4) + 8)) {
					f = *(float*) (*(unsigned char**) (q + 4) + 8);
				}
				if (f < *(float*) (*(unsigned char**) (q + 8) + 8)) {
					f = *(float*) (*(unsigned char**) (q + 8) + 8);
				}
				*(int*) *(int*) 0xfc2dc8 = (int) ((d3_InvViewportZFar * *(float*) 0x5eba98) * f * flt_3_0);
				tex = *(int*) (q + 0x14);
				if (tex) {
					*(int*) (tex + 0x54) = d3_CurrentTick;
				}
				*(int*) (q + 0xc) = ((q[0x24] & 0x3f) * 104) + 0xfc3020;
				t = *(int*) 0xfc2dc8 + 8;
				*(int*) 0xfc2dc8 = t;
				t = *(int*) 0xfc2dcc + 1;
				*(int*) 0xfc2dcc = t;
			}
			q += 0x28;
			cnt--;
		} while (cnt);
		return 1;
	}
	do {
		if (q[0x24] & mask) {
			*(unsigned char**) (*(int*) 0xfc2dc8 + 4) = q;
			tex = *(int*) (q + 0x14);
			if (tex) {
				*(int*) *(int*) 0xfc2dc8 = ((tex - (int) d3_TextureBank) >> 7) + edxval;
				*(int*) (tex + 0x54) = d3_CurrentTick;
			}
			else {
				*(int*) *(int*) 0xfc2dc8 = 0;
			}
			*(int*) (q + 0xc) = ((q[0x24] & 0x3f) * 104) + 0xfc3020;
			t = *(int*) 0xfc2dc8 + 8;
			*(int*) 0xfc2dc8 = t;
			t = *(int*) 0xfc2dcc + 1;
			*(int*) 0xfc2dcc = t;
		}
		q += 0x28;
		cnt--;
	} while (cnt);
	return 1;
}
