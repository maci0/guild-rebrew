/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int stk;
	char** stack;
	char* scene;
	char* cam;
	float* amb;
	float* amb2;
	float* scale;
	float* org;
	float* u;
	float* v;
	float* t;
	float x0;
	float x1;
	float x2;
	float s0;
	float s1;
	float s2;
	float p0;
	float p1;
	float p2;
	float hf;
	int y;
	int x;
	int i;
	int j;
	int w;
	int h;
	int stride;
	int tile;
	int n;
	int m;
	int base;
	int idx;
	int light;
	unsigned char* cell;
	unsigned char* vert;
	unsigned char* hm;
	unsigned char* lm;
	unsigned char c;
	unsigned char cc;
	char* p;
	int cnt;
	float* vp;
	int fog;
	float dist;
	float sx;
	float sy;
	float sz;
	if (*(unsigned char*) 0x633450 == 0) {
		return 0;
	}
	if (*(int*) 0x633410 == 0) {
		return 0;
	}
	stack = (char**) &stk;
	scene = stack[3];
	cam = *(char**) 0x633410;
	w = *(int*) (scene + 4);
	h = *(int*) (scene + 0x1c);
	tile = *(int*) (scene + 0x14);
	stride = *(int*) (scene + 0x10);
	if ((*(unsigned char*) (scene + 0x1c70) & 2) != 0) {
		*(int*) 0xfbbd20 = 0;
		*(int*) 0xfbbd24 = 0;
		*(int*) 0xfbbd28 = 0;
		*(int*) 0xfbb880 = 0;
		*(int*) 0xfbb884 = 0;
		*(int*) 0xfbb888 = 0;
		*(float*) 0xfbb860 = 1.0f;
		*(float*) 0xfbb864 = 1.0f;
		*(float*) 0xfbb868 = 1.0f;
	}
	else {
		*(int*) 0xfbbd20 = *(int*) 0x6334a0;
		*(int*) 0xfbbd24 = *(int*) 0x6334a4;
		*(int*) 0xfbbd28 = *(int*) 0x6334a8;
		*(int*) 0xfbb880 = *(int*) 0x633b1c;
		*(int*) 0xfbb884 = *(int*) 0x633b20;
		*(int*) 0xfbb888 = *(int*) 0x633b24;
		*(int*) 0xfbb860 = *(int*) (scene + 0xd0);
		*(int*) 0xfbb864 = *(int*) (scene + 0xd4);
		*(int*) 0xfbb868 = *(int*) (scene + 0xd8);
	}
	x0 = *(float*) (scene + 0x90) - *(float*) (cam + 0x4c);
	x1 = *(float*) (scene + 0x94) - *(float*) (cam + 0x50);
	x2 = *(float*) (scene + 0x98) - *(float*) (cam + 0x54);
	*(float*) 0xfbbd30 = x2 * *(float*) (cam + 0x1ac) + x0 * *(float*) (cam + 0x19c) + x1 * *(float*) (cam + 0x18c);
	*(float*) 0xfbbd34 = x2 * *(float*) (cam + 0x190) + x1 * *(float*) (cam + 0x1b0) + x0 * *(float*) (cam + 0x1a0);
	*(float*) 0xfbbd38 = x2 * *(float*) (cam + 0x1b4) + x1 * *(float*) (cam + 0x1a4) + x0 * *(float*) (cam + 0x194);
	*(float*) 0xfc0d50 = *(float*) (scene + 0xa0) * *(float*) (cam + 0x18c) +
						 *(float*) (scene + 0xa8) * *(float*) (cam + 0x1ac) +
						 *(float*) (scene + 0xa4) * *(float*) (cam + 0x19c);
	*(float*) 0xfc0d54 = *(float*) (scene + 0xa8) * *(float*) (cam + 0x1b0) +
						 *(float*) (scene + 0xa4) * *(float*) (cam + 0x1a0) +
						 *(float*) (scene + 0xa0) * *(float*) (cam + 0x190);
	*(float*) 0xfc0d58 = *(float*) (scene + 0xa0) * *(float*) (cam + 0x194) +
						 *(float*) (scene + 0xa8) * *(float*) (cam + 0x1b4) +
						 *(float*) (scene + 0xa4) * *(float*) (cam + 0x1a4);
	*(float*) 0xfbb8e0 = *(float*) (scene + 0xb0) * *(float*) (cam + 0x18c) +
						 *(float*) (scene + 0xb8) * *(float*) (cam + 0x1ac) +
						 *(float*) (scene + 0xb4) * *(float*) (cam + 0x19c);
	*(float*) 0xfbb8e4 = *(float*) (scene + 0xb8) * *(float*) (cam + 0x1b0) +
						 *(float*) (scene + 0xb4) * *(float*) (cam + 0x1a0) +
						 *(float*) (scene + 0xb0) * *(float*) (cam + 0x190);
	*(float*) 0xfbb8e8 = *(float*) (scene + 0xb0) * *(float*) (cam + 0x194) +
						 *(float*) (scene + 0xb8) * *(float*) (cam + 0x1b4) +
						 *(float*) (scene + 0xa4) * *(float*) (cam + 0x1a4);
	*(float*) 0xfbbd00 = *(float*) (scene + 0xc0) * *(float*) (cam + 0x18c) +
						 *(float*) (scene + 0xc8) * *(float*) (cam + 0x1ac) +
						 *(float*) (scene + 0xc4) * *(float*) (cam + 0x19c);
	*(float*) 0xfbbd04 = *(float*) (scene + 0xc8) * *(float*) (cam + 0x1b0) +
						 *(float*) (scene + 0xc4) * *(float*) (cam + 0x1a0) +
						 *(float*) (scene + 0xc0) * *(float*) (cam + 0x190);
	*(float*) 0xfbbd08 = *(float*) (scene + 0xc0) * *(float*) (cam + 0x194) +
						 *(float*) (scene + 0xc8) * *(float*) (cam + 0x1b4) +
						 *(float*) (scene + 0xc4) * *(float*) (cam + 0x1a4);
	if ((*(unsigned char*) (scene + 0x1c70) & 1) == 0) {
		goto post;
	}
	*(unsigned char*) &stk = (unsigned char) ((int(__cdecl*)(void*)) 0x443b58)(scene);
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			cell = (unsigned char*) (scene + 0xe0 + (x + y * 8) * 160);
			c = cell[0x5e];
			if (c == 0) {
				*(int*) (cell + 0x20) = 0;
				*(int*) (cell + 0x10) = 0;
				continue;
			}
			n = c / 2 + 1;
			m = x * w;
			base = y * w;
			p0 = org[0] + (float) m * u[0] + (float) base * v[0];
			p1 = org[1] + (float) m * u[1] + (float) base * v[1];
			p2 = org[2] + (float) m * u[2] + (float) base * v[2];
			s0 = t[0];
			s1 = t[1];
			s2 = t[2];
			hm = (unsigned char*) (*(int*) (scene + 0xac));
			lm = (unsigned char*) (*(int*) (scene + 0xa0));
			if (x == 7) {
				n -= 4 / c;
			}
			if (y == 7) {
				n -= 0;
			}
			j = 0;
			while (j < n) {
				i = 0;
				while (i < n) {
					vert = (unsigned char*) (*(int*) (cell + 0x18) + (j * stride + i) * 0x50);
					*(float*) vert = p0;
					*(float*) (vert + 4) = p1;
					*(float*) (vert + 8) = p2;
					idx = (m + i) + (base + j) * stride;
					cc = hm[idx];
					hf = (float) (cc & 0x7f) * 2.0f;
					if ((cc & 0x80) != 0) {
						light = (int) (hf * scale[0] + amb2[0] + amb[0]);
					}
					else {
						light = (int) (hf * scale[0] + amb[0]);
					}
					if (light > 255) {
						light = 255;
					}
					vert[0x42] = (unsigned char) light;
					light = (int) (hf * scale[1] + amb2[1] + amb[1]);
					if (light > 255) {
						light = 255;
					}
					vert[0x41] = (unsigned char) light;
					light = (int) (hf * scale[2] + amb2[2] + amb[2]);
					if (light > 255) {
						light = 255;
					}
					vert[0x40] = (unsigned char) light;
					*(int*) (vert + 0x44) = *(int*) (vert + 0x40);
					p0 += s0;
					p1 += s1;
					p2 += s2;
					i++;
				}
				p0 += v[0] - s0 * (float) n;
				p1 += v[1] - s1 * (float) n;
				p2 += v[2] - s2 * (float) n;
				j++;
			}
			(void) tile;
			(void) h;
			(void) lm;
		}
	}
post:
	*(unsigned char*) (scene + 0x1c70) &= 0xfe;
	if (stack[4] != 0) {
		((void(__cdecl*)(int, int, int)
		) 0x4434d0)(*(int*) (scene + 0x19e0), *(unsigned char*) (scene + 0x1c6d), *(int*) 0x633540);
	}
	p = scene + 0x130;
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			if (p[0xe] != 0) {
				if (*(float*) p < *(float*) 0xfc5334) {
					*(float*) 0xfc5334 = *(float*) p;
				}
				if (*(float*) (p + 4) < *(float*) 0xfc5338) {
					*(float*) 0xfc5338 = *(float*) (p + 4);
				}
				cnt = (*(int*) (p - 0x28) != 0) ? *(int*) (p - 0x28) : 0;
				(void) cnt;
			}
			p += 0x64;
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			vp = (float*) (scene + 0xf0 + (x + y * 8) * 100);
			if (vp[19] == 0.0f) {
				continue;
			}
			vp = (float*) 0;
			(void) vp;
			fog = *(unsigned char*) 0x633450;
			(void) fog;
			(void) dist;
			(void) sx;
			(void) sy;
			(void) sz;
		}
	}
	return 0;
}
