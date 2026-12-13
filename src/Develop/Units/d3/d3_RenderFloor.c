/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int arg0;
	int i;
	int j;
	int k;
	int gx;
	int gy;
	int subdiv;
	int count;
	int count2;
	int dim;
	int stride;
	int mask;
	int idx;
	int sx;
	int sy;
	unsigned char* scene;
	unsigned char* cam;
	unsigned char* tile;
	unsigned char* blk;
	unsigned char* vt;
	unsigned char* base1;
	unsigned char* base2;
	unsigned char* src;
	unsigned char hb;
	unsigned char cb;
	int flat;
	int ci;
	float dx;
	float dy;
	float dz;
	float px;
	float py;
	float pz;
	float hx;
	float hy;
	float hz;
	float tx;
	float ty;
	float tz;
	float ux;
	float uy;
	float uz;
	float basex;
	float basey;
	float basez;
	float stepx;
	float stepy;
	float stepz;
	float hgt;
	float r;
	float depth;
	float sdepth;
	int tmp;
	extern unsigned int d3_ActiveCamera;
	extern unsigned int d3_SceneAmbientColor;
	extern unsigned int d3_SceneAmbientColorG;
	extern unsigned int d3_SceneAmbientColorB;
	extern float d3_ProjectionDist;
	extern float d3_ProjectionScaleY;
	extern float d3_ViewportCenterX;
	extern float d3_ViewportCenterY;
	extern float d3_FogStart;
	extern float d3_FogStartSquared;
	extern float d3_FogInvRange;
	extern float d3_FrameMinDepth;
	extern unsigned char d3_FogEnabled;
	scene = (unsigned char*) *(unsigned int*) ((char*) &arg0 + 12);
	if (!*(unsigned char*) 0x633450) {
		return 0;
	}
	if (!d3_ActiveCamera) {
		return 0;
	}
	cam = (unsigned char*) d3_ActiveCamera;
	dim = *(int*) (scene + 4);
	stride = *(int*) scene;
	mask = *(int*) (scene + 8);
	base1 = (unsigned char*) *(int*) (scene + 0x10);
	base2 = (unsigned char*) *(int*) (scene + 0x1c);
	if (scene[0x1c70] & 2) {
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
		*(int*) 0xfbbd20 = d3_SceneAmbientColor;
		*(int*) 0xfbbd24 = d3_SceneAmbientColorG;
		*(int*) 0xfbbd28 = d3_SceneAmbientColorB;
		*(int*) 0xfbb880 = *(int*) 0x633b1c;
		*(int*) 0xfbb884 = *(int*) 0x633b20;
		*(int*) 0xfbb888 = *(int*) 0x633b24;
		*(float*) 0xfbb860 = *(float*) (scene + 0xd0);
		*(float*) 0xfbb864 = *(float*) (scene + 0xd4);
		*(float*) 0xfbb868 = *(float*) (scene + 0xd8);
	}
	dx = *(float*) (scene + 0x90) - *(float*) (cam + 0x4c);
	dy = *(float*) (scene + 0x94) - *(float*) (cam + 0x50);
	dz = *(float*) (scene + 0x98) - *(float*) (cam + 0x54);
	*(float*) 0xfbbd30 = dz * *(float*) (cam + 0x1ac) + dx * *(float*) (cam + 0x18c) + dy * *(float*) (cam + 0x19c);
	*(float*) 0xfbbd34 = dx * *(float*) (cam + 0x190) + dz * *(float*) (cam + 0x1b0) + dy * *(float*) (cam + 0x1a0);
	*(float*) 0xfbbd38 = dz * *(float*) (cam + 0x1b4) + dy * *(float*) (cam + 0x1a4) + dx * *(float*) (cam + 0x194);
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
						 *(float*) (scene + 0xb4) * *(float*) (cam + 0x1a4);
	*(float*) 0xfbbd00 = *(float*) (scene + 0xc0) * *(float*) (cam + 0x18c) +
						 *(float*) (scene + 0xc8) * *(float*) (cam + 0x1ac) +
						 *(float*) (scene + 0xc4) * *(float*) (cam + 0x19c);
	*(float*) 0xfbbd04 = *(float*) (scene + 0xc8) * *(float*) (cam + 0x1b0) +
						 *(float*) (scene + 0xc4) * *(float*) (cam + 0x1a0) +
						 *(float*) (scene + 0xc0) * *(float*) (cam + 0x190);
	*(float*) 0xfbbd08 = *(float*) (scene + 0xc0) * *(float*) (cam + 0x194) +
						 *(float*) (scene + 0xc8) * *(float*) (cam + 0x1b4) +
						 *(float*) (scene + 0xc4) * *(float*) (cam + 0x1a4);
	if (!(scene[0x1c70] & 1)) {
		goto tail;
	}
	flat = 0;
	for (gy = 0; gy < 8; gy++) {
		for (gx = 0; gx < 8; gx++) {
			tile = scene + 0xe0 + 100 * (gx + gy * 8);
			subdiv = tile[0x5e] & 0xff;
			if (!subdiv) {
				*(int*) (tile + 0x20) = 0;
				*(int*) (tile + 0x10) = 0;
				continue;
			}
			count = dim / subdiv;
			count2 = count + 1;
			count++;
			if (gx == 7) {
				count -= 4 / subdiv;
			}
			if (gy == 7) {
				count2 -= 4 / subdiv;
			}
			if (tile[0x5f] != tile[0x5e] || flat) {
				*(int*) (tile + 0x10) = count * count2;
			}
			vt = (unsigned char*) *(int*) (tile + 0x18);
			if (!count2) {
				continue;
			}
			basex =
				(float) (gx * dim) * *(float*) 0xfc0d50 + (float) (gy * dim) * *(float*) 0xfbb8e0 + *(float*) 0xfbbd30;
			basey =
				(float) (gx * dim) * *(float*) 0xfc0d54 + (float) (gy * dim) * *(float*) 0xfbb8e4 + *(float*) 0xfbbd34;
			basez =
				(float) (gx * dim) * *(float*) 0xfc0d58 + (float) (gy * dim) * *(float*) 0xfbb8e8 + *(float*) 0xfbbd38;
			stepx = (float) subdiv * *(float*) 0xfc0d50;
			stepy = (float) subdiv * *(float*) 0xfc0d54;
			stepz = (float) subdiv * *(float*) 0xfc0d58;
			hx = basex;
			hy = basey;
			hz = basez;
			idx = (gx * dim + gy * dim * stride) & mask;
			for (j = 0; j < count2; j++) {
				tx = hx;
				ty = hy;
				tz = hz;
				for (k = 0; k < count; k++) {
					px = tx;
					py = ty;
					pz = tz;
					hb = base1[idx];
					hgt = (float) hb;
					px += hgt * *(float*) 0xfbbd00;
					py += hgt * *(float*) 0xfbbd04;
					pz += hgt * *(float*) 0xfbbd08;
					*(float*) vt = px;
					*(float*) (vt + 4) = py;
					*(float*) (vt + 8) = pz;
					cb = base2[idx];
					hgt = (float) (cb & 0x7f);
					hgt += hgt;
					if ((signed char) cb < 0) {
						ci = (int) (hgt * *(float*) 0xfbb860 + *(float*) 0xfbb880 + *(float*) 0xfbbd20);
						if (ci > 0xff) {
							ci = 0xff;
						}
						vt[0x42] = (unsigned char) ci;
						ci = (int) (hgt * *(float*) 0xfbb864 + *(float*) 0xfbb884 + *(float*) 0xfbbd24);
						if (ci > 0xff) {
							ci = 0xff;
						}
						vt[0x41] = (unsigned char) ci;
						ci = (int) (hgt * *(float*) 0xfbb868 + *(float*) 0xfbb888 + *(float*) 0xfbbd28);
					}
					else {
						ci = (int) (hgt * *(float*) 0xfbb860 + *(float*) 0xfbbd20);
						if (ci > 0xff) {
							ci = 0xff;
						}
						vt[0x42] = (unsigned char) ci;
						ci = (int) (hgt * *(float*) 0xfbb864 + *(float*) 0xfbbd24);
						if (ci > 0xff) {
							ci = 0xff;
						}
						vt[0x41] = (unsigned char) ci;
						ci = (int) (hgt * *(float*) 0xfbb868 + *(float*) 0xfbbd28);
					}
					if (ci > 0xff) {
						ci = 0xff;
					}
					vt[0x40] = (unsigned char) ci;
					*(int*) (vt + 0x44) = *(int*) (vt + 0x40);
					tx = px + stepx;
					ty = py + stepy;
					tz = pz + stepz;
					vt += 0x50;
					idx = (idx + subdiv) & mask;
				}
				idx = (idx + subdiv * stride) & mask;
				hx += (float) subdiv * *(float*) 0xfbb8e0;
				hy += (float) subdiv * *(float*) 0xfbb8e4;
				hz += (float) subdiv * *(float*) 0xfbb8e8;
			}
		}
	}
	for (gy = 0; gy < 8; gy++) {
		for (gx = 0; gx < 8; gx++) {
			blk = scene + 0xe0 + 100 * (gx + gy * 8);
			scene[0x13e + 100 * (gx + gy * 8)] = scene[0x13f + 100 * (gx + gy * 8)];
			if (!blk[0x5e]) {
				continue;
			}
			vt = (unsigned char*) *(int*) (blk + 0x18);
			if (!vt) {
				continue;
			}
			count = *(int*) (blk + 0x10);
			for (i = 0; i < count; i++) {
				if ((signed char) vt[0x4c] >= 0) {
					vt += 0x50;
					continue;
				}
				r = 1.0f / *(float*) (vt + 8);
				*(float*) (vt + 0x10) = r * *(float*) vt * d3_ProjectionDist + d3_ViewportCenterX;
				*(float*) (vt + 0x14) = r * *(float*) (vt + 4) * d3_ProjectionScaleY + d3_ViewportCenterY;
				*(float*) (vt + 0x1c) = r;
				if (d3_FogEnabled) {
					depth = *(float*) vt * *(float*) vt + *(float*) (vt + 4) * *(float*) (vt + 4) +
							*(float*) (vt + 8) * *(float*) (vt + 8);
					*(float*) 0xfc294c = depth;
					if (depth <= d3_FogStartSquared) {
						if (depth < d3_FogStart * d3_FogStart) {
							*(float*) (vt + 0x1c) = 1.0f;
						}
						else {
							*(float*) (vt + 0x1c) = 0.0f;
						}
					}
					(void) sdepth;
				}
				vt += 0x50;
			}
		}
	}
tail:
	scene[0x1c70] &= 0xfe;
	if (*(unsigned char*) ((char*) &arg0 + 16)) {
		tmp = *(int*) (scene + 0x19e0);
		(void) tmp;
	}
	for (gy = 0; gy < 8; gy++) {
		for (gx = 0; gx < 8; gx++) {
			blk = scene + 0x130 + 100 * (gx + gy * 8);
			if (!blk[0xe]) {
				continue;
			}
			if (*(float*) blk < d3_FrameMinDepth) {
				d3_FrameMinDepth = *(float*) blk;
			}
			if (*(float*) (blk + 4) < *(float*) 0xfc5338) {
				*(float*) 0xfc5338 = *(float*) (blk + 4);
			}
			count = *(int*) (blk - 0x28);
			if (count > *(int*) (blk - 0x30)) {
				count = *(int*) (blk - 0x30);
			}
			*(int*) 0xfc7b60 += *(int*) (blk - 0x30);
			*(int*) 0xfc2dc4 += *(int*) (blk - 0x40);
			*(int*) 0xfe75b0 += *(int*) (blk - 0x40);
			for (i = 0; i < count; i++) {
				vt = blk - 0x30 + i * 0x28;
				if ((signed char) vt[0x24] >= 0) {
					continue;
				}
				*(unsigned char**) (vt + 0xc) = (unsigned char*) 0xfc3020 + 24 * (blk[0x12] & 0x3f);
				src = (unsigned char*) *(int*) 0xfc2dc8;
				*(int*) src = vt[0x14] ? 1 : 0;
				*(unsigned char**) (src + 4) = vt;
				*(int*) 0xfc2dc8 += 8;
				*(int*) 0xfc2dcc += 1;
			}
		}
	}
	return 0;
}
