/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int dummy;
	unsigned char* edi;
	int* eax;
	int i;
	int j;
	int k;
	int* tile;
	unsigned char* cell;
	float* v;
	float* camf;
	float dx;
	float dy;
	float dz;
	float a00;
	float a01;
	float a02;
	float a10;
	float a11;
	float a12;
	float a20;
	float a21;
	float a22;
	float t0;
	float t1;
	float t2;
	int n;
	int m;
	int stride;
	int idx;
	unsigned char h;
	int hv;
	int col;
	int ci;
	float f;
	float fx;
	float fy;
	int ii;
	int jj;
	unsigned char* p;
	unsigned char* q;
	int* arr;
	int cnt;
	int tmp;
	dummy = 0;
	edi = (unsigned char*) ((int*) &dummy)[2];
	if (*(unsigned char*) 0x633450 == 0) {
		return 0;
	}
	eax = *(int**) 0x633450;
	if (eax == 0) {
		return 0;
	}
	{
		int w;
		int hgt;
		int x0;
		int y0;
		int x1;
		int y1;
		w = *(int*) (edi + 4);
		hgt = *(int*) (edi + 0x1c);
		x0 = *(int*) (edi + 0x14);
		y0 = *(int*) (edi);
		x1 = *(int*) (edi + 0x10);
		((int*) &dummy)[-44] = w;
		((int*) &dummy)[-40] = hgt;
		((int*) &dummy)[-34] = x0;
		((int*) &dummy)[-44 + 4] = y0;
	}
	if ((edi[0x1c70] & 2) == 0) {
		*(int*) 0xfbbd20 = *(int*) 0x633b1c;
		*(int*) 0xfbbd24 = *(int*) 0x633b20;
		*(int*) 0xfbbd28 = *(int*) 0x633b24;
		*(int*) 0xfbb880 = *(int*) 0x633b28;
		*(int*) 0xfbb884 = *(int*) 0x633b2c;
		*(int*) 0xfbb888 = *(int*) 0x633b30;
		*(int*) (0xfbb860) = *(int*) (edi + 0xd0);
		*(int*) (0xfbb864) = *(int*) (edi + 0xd4);
		*(int*) (0xfbb868) = *(int*) (edi + 0xd8);
	}
	else {
		*(int*) 0xfbbd20 = 0;
		*(int*) 0xfbbd24 = 0;
		*(int*) 0xfbbd28 = 0;
		*(int*) 0xfbb880 = 0;
		*(int*) 0xfbb884 = 0;
		*(int*) 0xfbb888 = 0;
		*(int*) 0xfbb860 = 0x3f800000;
		*(int*) 0xfbb864 = 0x3f800000;
		*(int*) 0xfbb868 = 0x3f800000;
	}
	camf = (float*) eax;
	dx = *(float*) (edi + 0x90) - camf[0x13];
	dy = *(float*) (edi + 0x94) - camf[0x14];
	dz = *(float*) (edi + 0x98) - camf[0x15];
	*(float*) 0xfbbd30 = dz * camf[0x6b] + dx * camf[0x67] + dy * camf[0x65];
	*(float*) 0xfbbd34 = dz * camf[0x6c] + dy * camf[0x66] + dx * camf[0x64];
	*(float*) 0xfbbd38 = dz * camf[0x6d] + dx * camf[0x69] + dy * camf[0x68];
	v = (float*) (edi + 0xa0);
	a00 = v[0] * camf[0x65] + v[2] * camf[0x6b] + v[1] * camf[0x67];
	a01 = v[2] * camf[0x6c] + v[1] * camf[0x66] + v[0] * camf[0x64];
	a02 = v[0] * camf[0x68] + v[2] * camf[0x6d] + v[1] * camf[0x69];
	*(float*) 0xfc0d50 = a00;
	*(float*) 0xfc0d54 = a01;
	*(float*) 0xfc0d58 = a02;
	v = (float*) (edi + 0xb0);
	*(float*) 0xfbb8e0 = v[0] * camf[0x65] + v[2] * camf[0x6b] + v[1] * camf[0x67];
	*(float*) 0xfbb8e4 = v[2] * camf[0x6c] + v[1] * camf[0x66] + v[0] * camf[0x64];
	*(float*) 0xfbb8e8 = v[0] * camf[0x68] + v[2] * camf[0x6d] + v[1] * camf[0x69];
	v = (float*) (edi + 0xc0);
	*(float*) 0xfbbd00 = v[0] * camf[0x65] + v[2] * camf[0x6b] + v[1] * camf[0x67];
	*(float*) 0xfbbd04 = v[2] * camf[0x6c] + v[1] * camf[0x66] + v[0] * camf[0x64];
	*(float*) 0xfbbd08 = v[0] * camf[0x68] + v[2] * camf[0x6d] + v[1] * camf[0x69];
	if ((edi[0x1c70] & 1) == 0) {
		goto floor_end;
	}
	stride = ((int*) &dummy)[-44];
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			unsigned char* base;
			int* vert;
			float px;
			float py;
			float pz;
			float gx;
			float gy;
			float gz;
			int stepx;
			int stepy;
			int xx;
			int yy;
			base = edi + 0xe0 + ((j + i * 8) * 40) * 4;
			h = base[0x5e];
			if (h == 0) {
				*(int*) (base + 0x20) = 0;
				*(int*) (base + 0x10) = 0;
				continue;
			}
			n = h;
			m = stride;
			gx = (float) (j * m) * *(float*) 0xfc0d50 + (float) (i * m) * *(float*) 0xfbb8e0;
			gy = (float) (j * m) * *(float*) 0xfc0d54 + (float) (i * m) * *(float*) 0xfbb8e4;
			gz = (float) (j * m) * *(float*) 0xfc0d58 + (float) (i * m) * *(float*) 0xfbb8e8;
			px = gx + *(float*) 0xfbbd30;
			py = gy + *(float*) 0xfbbd34;
			pz = gz + *(float*) 0xfbbd38;
			stepx = n;
			if (j == 7) {
				stepx -= 4 / n;
			}
			stepy = n;
			if (i == 7) {
				stepy -= 4 / n;
			}
			if (base[0x5f] != base[0x5e]) {
				*(int*) (base + 0x10) = stepx * stepy;
			}
			vert = (int*) *(int*) (base + 0x18);
			for (yy = 0; yy < stepy; yy++) {
				for (xx = 0; xx < stepx; xx++) {
					float* vp;
					unsigned char* hp;
					unsigned char* cp;
					int hv2;
					float lf;
					int lc;
					vp = (float*) vert;
					hp = *(unsigned char**) (edi + 0x1c) + (j * m + (i * m + yy * m + xx) * n);
					vp[0] = px + (float) ((unsigned char) hp[0]) * *(float*) 0xfbbd00;
					vp[1] = py + (float) ((unsigned char) hp[0]) * *(float*) 0xfbbd04;
					vp[2] = pz + (float) ((unsigned char) hp[0]) * *(float*) 0xfbbd08;
					cp = *(unsigned char**) (edi + 0x14) + (j * m + (i * m + yy * m + xx) * n);
					hv2 = cp[0] & 0x7f;
					lf = (float) hv2 + (float) hv2;
					if (cp[0] < 0) {
						ci = (int) (lf * *(float*) 0xfbb864 + *(float*) 0xfbb884 + *(float*) 0xfbbd24);
						if (ci > 255) {
							ci = 255;
						}
						((unsigned char*) vp)[0x41] = (unsigned char) ci;
						ci = (int) (lf * *(float*) 0xfbb868 + *(float*) 0xfbb888 + *(float*) 0xfbbd28);
						if (ci > 255) {
							ci = 255;
						}
						((unsigned char*) vp)[0x40] = (unsigned char) ci;
						ci = (int) (lf * *(float*) 0xfbb860 + *(float*) 0xfbb880 + *(float*) 0xfbbd20);
					}
					else {
						ci = (int) (lf * *(float*) 0xfbb860 + *(float*) 0xfbbd20);
						if (ci > 255) {
							ci = 255;
						}
						((unsigned char*) vp)[0x42] = (unsigned char) ci;
						ci = (int) (lf * *(float*) 0xfbb864 + *(float*) 0xfbbd24);
					}
					if (ci > 255) {
						ci = 255;
					}
					((unsigned char*) vp)[0x44] = (unsigned char) ci;
					px += *(float*) 0xfbbd00;
					py += *(float*) 0xfbbd04;
					pz += *(float*) 0xfbbd08;
					vert = (int*) ((unsigned char*) vert + 0x50);
				}
				px += (float) (n * m) * *(float*) 0xfbbd00 - (float) stepx * *(float*) 0xfbbd00;
				py += (float) (n * m) * *(float*) 0xfbbd04 - (float) stepx * *(float*) 0xfbbd04;
				pz += (float) (n * m) * *(float*) 0xfbbd08 - (float) stepx * *(float*) 0xfbbd08;
			}
		}
	}
floor_end:
	if (((unsigned char*) ((int*) &dummy)[3])[0] != 0) {
		tmp = *(int*) (edi + 0x19e0);
		(void) tmp;
	}
	edi[0x1c70] = (unsigned char) (edi[0x1c70] & 0xfe);
	return 0;
}
