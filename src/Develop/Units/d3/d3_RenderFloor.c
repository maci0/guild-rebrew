/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int dummy;
	char* base;
	char* o;
	char* m;
	float* g1;
	float* g2;
	float* g3;
	float* g4;
	float x;
	float y;
	float z;
	float a;
	float b;
	float c;
	int i;
	int j;
	int k;
	int n;
	int w;
	int h;
	int cnt;
	int cnt2;
	int idx;
	int tmp;
	int tmp2;
	unsigned char cb;
	unsigned char shade;
	char* tile;
	char* vert;
	char* src;
	float ftmp;
	int itmp;
	base = (char*) &dummy;
	o = *(char**) (base + 12);
	if (!*(unsigned char*) 0x00633450) {
		return 0;
	}
	m = *(char**) 0x00fc2dec;
	if (!m) {
		return 0;
	}
	{
		int v0;
		int v1;
		int v2;
		int v3;
		int v4;
		v0 = *(int*) (o + 4);
		v1 = *(int*) (o + 0x1c);
		v2 = *(int*) (o + 0x14);
		v3 = *(int*) (o + 0x10);
		v4 = *(int*) (o + 8);
		*(int*) (o) = *(int*) (o);
		dummy = v0 + v1 + v2 + v3 + v4;
	}
	cb = (unsigned char) *(o + 0x1c70);
	if (cb & 2) {
		*(int*) 0x00fbbd20 = 0;
		*(int*) 0x00fbbd24 = 0;
		*(int*) 0x00fbbd28 = 0;
		*(int*) 0x00fbb880 = 0;
		*(int*) 0x00fbb884 = 0;
		*(int*) 0x00fbb888 = 0;
		*(float*) 0x00fbb860 = (float) 1;
		*(float*) 0x00fbb864 = (float) 1;
		*(float*) 0x00fbb868 = (float) 1;
	}
	else {
		*(int*) 0x00fbbd20 = *(int*) 0x005fcc78;
		*(int*) 0x00fbbd24 = *(int*) 0x005fcc7c;
		*(int*) 0x00fbbd28 = *(int*) 0x005fcc80;
		*(int*) 0x00fbb880 = *(int*) 0x00633b1c;
		*(int*) 0x00fbb884 = *(int*) 0x00633b20;
		*(int*) 0x00fbb888 = *(int*) 0x00633b24;
		*(int*) 0x00fbb860 = *(int*) (o + 0xd0);
		*(int*) 0x00fbb864 = *(int*) (o + 0xd4);
		*(int*) 0x00fbb868 = *(int*) (o + 0xd8);
	}
	x = *(float*) (o + 0x90) - *(float*) (m + 0x4c);
	y = *(float*) (o + 0x94) - *(float*) (m + 0x50);
	z = *(float*) (o + 0x98) - *(float*) (m + 0x54);
	*(float*) 0x00fbbd30 = z * *(float*) (m + 0x1ac) + y * *(float*) (m + 0x19c) + x * *(float*) (m + 0x18c);
	*(float*) 0x00fbbd34 = z * *(float*) (m + 0x190) + x * *(float*) (m + 0x1b0) + y * *(float*) (m + 0x1a0);
	*(float*) 0x00fbbd38 = z * *(float*) (m + 0x1b4) + y * *(float*) (m + 0x1a4) + x * *(float*) (m + 0x194);
	*(float*) 0x00fc0d50 = *(float*) (o + 0xa0) * *(float*) (m + 0x18c) + *(float*) (o + 0xa8) * *(float*) (m + 0x1ac) +
						   *(float*) (o + 0xa4) * *(float*) (m + 0x19c);
	*(float*) 0x00fc0d54 = *(float*) (o + 0xa8) * *(float*) (m + 0x1b0) + *(float*) (o + 0xa4) * *(float*) (m + 0x1a0) +
						   *(float*) (o + 0xa0) * *(float*) (m + 0x190);
	*(float*) 0x00fc0d58 = *(float*) (o + 0xa0) * *(float*) (m + 0x194) + *(float*) (o + 0xa8) * *(float*) (m + 0x1b4) +
						   *(float*) (o + 0xa4) * *(float*) (m + 0x1a4);
	*(float*) 0x00fbb8e0 = *(float*) (o + 0xb0) * *(float*) (m + 0x18c) + *(float*) (o + 0xb8) * *(float*) (m + 0x1ac) +
						   *(float*) (o + 0xb4) * *(float*) (m + 0x19c);
	*(float*) 0x00fbb8e4 = *(float*) (o + 0xb8) * *(float*) (m + 0x1b0) + *(float*) (o + 0xb4) * *(float*) (m + 0x1a0) +
						   *(float*) (o + 0xb0) * *(float*) (m + 0x190);
	*(float*) 0x00fbb8e8 = *(float*) (o + 0xb0) * *(float*) (m + 0x194) + *(float*) (o + 0xb8) * *(float*) (m + 0x1b4) +
						   *(float*) (o + 0xb4) * *(float*) (m + 0x1a4);
	*(float*) 0x00fbbd00 = *(float*) (o + 0xc0) * *(float*) (m + 0x18c) + *(float*) (o + 0xc8) * *(float*) (m + 0x1ac) +
						   *(float*) (o + 0xc4) * *(float*) (m + 0x19c);
	*(float*) 0x00fbbd04 = *(float*) (o + 0xc8) * *(float*) (m + 0x1b0) + *(float*) (o + 0xc4) * *(float*) (m + 0x1a0) +
						   *(float*) (o + 0xc0) * *(float*) (m + 0x190);
	*(float*) 0x00fbbd08 = *(float*) (o + 0xc0) * *(float*) (m + 0x194) + *(float*) (o + 0xc8) * *(float*) (m + 0x1b4) +
						   *(float*) (o + 0xc4) * *(float*) (m + 0x1a4);
	g1 = (float*) 0x00fc0d50;
	g2 = (float*) 0x00fbb8e0;
	g3 = (float*) 0x00fbbd00;
	g4 = (float*) 0x00fbbd30;
	if (!(*(unsigned char*) (o + 0x1c70) & 1)) {
		goto done_main;
	}
	shade = (unsigned char) ((int(__cdecl*)(char*)) 0x004437f0)(o);
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			w = *(int*) (o + 4);
			tile = o + 0xe0 + (((j + i * 8) * 5) * 5) * 4;
			cnt = (unsigned char) *(tile + 0x5e);
			if (!cnt) {
				*(int*) (tile + 0x20) = 0;
				*(int*) (tile + 0x10) = 0;
				continue;
			}
			idx = j * w;
			tmp = i * w;
			src = (char*) (*(int*) (o + 0x10) + (*(int*) (o + 0x1c) & 0));
			(void) src;
			a = (float) (j * w) * g1[0] + (float) (i * w) * g2[0] * (float) (cnt >> 1) / (float) cnt;
			b = (float) (j * w) * g1[1] + (float) (i * w) * g2[1] * (float) (cnt >> 1) / (float) cnt;
			c = (float) (j * w) * g1[2] + (float) (i * w) * g2[2] * (float) (cnt >> 1) / (float) cnt;
			a += g4[0];
			b += g4[1];
			c += g4[2];
			tmp2 = w / cnt + 1;
			if (j == 7) {
				tmp2 -= 4 / cnt;
			}
			if (i == 7) {
				tmp -= 4 / cnt;
			}
			vert = (char*) *(int*) (tile + 0x18);
			{
				int rows;
				int cols;
				int r;
				int s;
				float sx;
				float sy;
				float sz;
				float px;
				float py;
				float pz;
				float dx;
				float dy;
				float dz;
				rows = tmp2;
				cols = cnt;
				if (rows <= 0 || cols <= 0) {
					continue;
				}
				dx = (float) cnt * g3[0];
				dy = (float) cnt * g3[1];
				dz = (float) cnt * g3[2];
				sx = a;
				sy = b;
				sz = c;
				for (r = 0; r < rows; r++) {
					px = sx;
					py = sy;
					pz = sz;
					for (s = 0; s < cols; s++) {
						unsigned char hv;
						unsigned char lv;
						float lf;
						hv = (unsigned char) *(src + ((idx + r * cnt + s) & *(int*) (o + 0x1c)));
						(void) hv;
						lv = (unsigned char) *(src + ((idx + r * cnt + s) & *(int*) (o + 0x1c)));
						lf = (float) (lv & 0x7f) * (float) 2;
						*(float*) (vert + 0) = px;
						*(float*) (vert + 4) = py;
						*(float*) (vert + 8) = pz;
						if (lv & 0x80) {
							itmp = (int) (lf * *(float*) 0x00fbb860 + *(float*) 0x00fbb880 + *(float*) 0x00fbbd20);
							if (itmp > 0xff) {
								itmp = 0xff;
							}
							*(unsigned char*) (vert + 0x42) = (unsigned char) itmp;
							itmp = (int) (lf * *(float*) 0x00fbb864 + *(float*) 0x00fbb884 + *(float*) 0x00fbbd24);
							if (itmp > 0xff) {
								itmp = 0xff;
							}
							*(unsigned char*) (vert + 0x41) = (unsigned char) itmp;
							itmp = (int) (lf * *(float*) 0x00fbb868 + *(float*) 0x00fbb888 + *(float*) 0x00fbbd28);
							if (itmp > 0xff) {
								itmp = 0xff;
							}
							*(unsigned char*) (vert + 0x40) = (unsigned char) itmp;
						}
						else {
							itmp = (int) (lf * *(float*) 0x00fbb860 + *(float*) 0x00fbbd20);
							if (itmp > 0xff) {
								itmp = 0xff;
							}
							*(unsigned char*) (vert + 0x42) = (unsigned char) itmp;
							itmp = (int) (lf * *(float*) 0x00fbb864 + *(float*) 0x00fbbd24);
							if (itmp > 0xff) {
								itmp = 0xff;
							}
							*(unsigned char*) (vert + 0x41) = (unsigned char) itmp;
							itmp = (int) (lf * *(float*) 0x00fbb868 + *(float*) 0x00fbbd28);
							if (itmp > 0xff) {
								itmp = 0xff;
							}
							*(unsigned char*) (vert + 0x40) = (unsigned char) itmp;
						}
						*(int*) (vert + 0x44) = *(int*) (vert + 0x40);
						px += dx;
						py += dy;
						pz += dz;
						vert += 0x50;
					}
					sx += (float) cnt * g2[0];
					sy += (float) cnt * g2[1];
					sz += (float) cnt * g2[2];
				}
			}
			(void) shade;
		}
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			tile = o + 0xe0 + (((j + i * 8) * 5) * 5) * 4;
			if (*(unsigned char*) (tile + 0x5e)) {
				((void(__cdecl*)(void*, int, int)) 0x0043fc10)(tile, cnt, tmp);
				break;
			}
		}
	}
	for (i = 0; i < 8; i++) {
		float* fp;
		fp = (float*) (o + 0xf0 + i * 0x64);
		for (j = 0; j < 8; j++) {
			if (*(unsigned char*) (fp + 0x4e / 4)) {
				((void(__cdecl*)(int, int, int, int, int)) 0x00439a60)(
					*(int*) (fp + 0x10 / 4),
					*(int*) (fp + 0x18 / 4),
					*(int*) fp,
					*(int*) (fp + 8 / 4),
					(unsigned char) *(fp + 0x52 / 4)
				);
				n = *(int*) (fp + 0x10 / 4);
				src = (char*) *(int*) (fp + 8 / 4);
				for (k = 0; k < n; k++) {
					if (*(signed char*) (src + 0x4c) < 0) {
						ftmp = (float) 1 / *(float*) (src + 8);
						*(float*) (src + 0x10) = ftmp * *(float*) src * *(float*) 0x00fc5348 + *(float*) 0x00fe75fc;
						*(float*) (src + 0x14) =
							ftmp * *(float*) (src + 4) * *(float*) 0x00fc2944 + *(float*) 0x00fe7604;
						*(float*) (src + 0x1c) = ftmp;
					}
					src += 0x50;
				}
				n = *(int*) (fp + 0x10 / 4);
				src = (char*) *(int*) (fp + 0x18 / 4);
				for (k = 0; k < n; k++) {
					if (*(signed char*) (*(char**) (src + 8) + 0x4c) < 0 ||
						*(signed char*) (*(char**) (src + 4) + 0x4c) < 0 ||
						*(signed char*) (*(char**) src + 0x4c) < 0) {
						*(unsigned char*) (src + 0x24) = (unsigned char) (*(unsigned char*) (src + 0x24) | 0x40);
					}
					src += 0x28;
				}
			}
			fp = (float*) ((char*) fp + 0x64);
		}
	}
done_main:
	*(unsigned char*) (o + 0x1c70) = (unsigned char) (*(unsigned char*) (o + 0x1c70) & 0xfe);
	if ((unsigned char) *(base + 16)) {
		((
			void(__cdecl*)(int, int, int)
		) 0x00442ed0)(*(int*) 0x006333cc, (unsigned char) *(o + 0x1c6d), *(int*) (o + 0x19e0));
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			char* cell;
			cell = o + 0x130 + (i * 8 + j) * 0x64;
			if (!*(unsigned char*) (cell + 0xe)) {
				continue;
			}
			if (*(float*) cell > *(float*) 0x00fc5344) {
				*(float*) 0x00fc5344 = *(float*) cell;
			}
			if (*(float*) (cell + 4) > *(float*) 0x00fc5338) {
				*(float*) 0x00fc5338 = *(float*) (cell + 4);
			}
			*(int*) 0x00fc7b60 += *(int*) (cell - 0x30);
			*(int*) 0x00fc2dc4 += *(int*) (cell - 0x40);
			*(int*) 0x00fe75b0 += *(int*) (cell - 0x40);
			n = *(int*) (cell - 0x30);
			if (*(int*) 0x00fe73f8 - *(int*) 0x00fc2dcc > n) {
				n = n;
			}
			src = (char*) *(int*) (cell - 0x28);
			for (k = 0; k < n; k++) {
				if (*(signed char*) (src + 0x24) >= 0) {
					continue;
				}
				{
					char* res;
					char* vtx;
					res = (char*) *(int*) (src + 0x14);
					if (res && *(unsigned char*) res == '*') {
						vtx = (char*) *(int*) (res + 0x4c);
						if (vtx && !*(unsigned char*) (vtx + 0x40)) {
							if (!*(int*) (res + 0x60)) {
								((void(__cdecl*)(char*)) 0x004614b0)(res);
							}
							if (((void*(__cdecl*) (int, int) ) 0x0041de30)(0x20, *(int*) (res + 0x60))) {
								((void(__cdecl*)(void*, void*)) 0x0043eef0)(*(int*) (res + 0x60), vtx + 0x10);
								((void(__cdecl*)(int)) 0x0041e740)(*(int*) (res + 0x60));
								if (*(unsigned char*) 0x0063373c) {
									((void(__cdecl*)(int, int)) 0x004371d0)(*(int*) (res + 0x60), 0);
								}
								*(unsigned char*) (vtx + 0x40) = 1;
							}
						}
					}
					*(int*) ((char*) *(int*) 0x00fc2dc8 + 4) = (int) src;
					if (res) {
						*(int*) *(int*) 0x00fc2dc8 = (int) ((res - (char*) *(int*) 0x00fb9074) / 128 + 1);
						*(int*) (res + 0x54) = *(int*) 0x0063343c;
					}
					else {
						*(int*) *(int*) 0x00fc2dc8 = 0;
					}
					*(int*) 0x00fc2dc8 += 8;
					*(int*) 0x00fc2dcc += 1;
					*(int*) (src + 0xc) = (int) (0x00fc3020 + (*(unsigned char*) (cell + 0x12) & 0x3f) * 24);
				}
				src += 0x28;
			}
			((void(__cdecl*)(char*, char*)) 0x004430c0)(o, cell - 0x50);
		}
	}
	return 0;
}
