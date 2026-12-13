/* ADDRESS: GOLD 0x0045e610 */
int d3sm_Build(void)
{
	int a0;
	int* esi;
	int* edi;
	int* cam;
	int i;
	int j;
	int n;
	int cells;
	float bounds[8];
	float camSave[7];
	float f1;
	float f2;
	float f3;
	unsigned char* hm;
	int* list;
	int count;
	int k;
	int idx;
	int clampVal;
	int* obj;
	float lo;
	float limit;
	float hi;
	float px[6];
	unsigned char hb[3];
	int edgeIdx[2];
	float tmp;
	int m;
	int t;
	extern int d3_ActiveCamera;
	extern int d3_SceneRenderLock;
	extern int d3_ActiveScene;
	extern int d3_ExpandObjectBounds();
	extern int d3_ProjectObjectToSupermap();
	esi = (int*) (&a0)[3];
	if (esi && esi[8] > 0 && esi[10] && d3_ActiveCamera) {
		d3_SceneRenderLock++;
		cam = (int*) d3_ActiveCamera;
		camSave[0] = *(float*) (cam + 19);
		camSave[1] = *(float*) (cam + 20);
		camSave[2] = *(float*) (cam + 21);
		camSave[4] = *(float*) (cam + 33);
		camSave[5] = *(float*) (cam + 34);
		camSave[6] = *(float*) (cam + 35);
		((int (*)(int, int, int, int)) 0x43c880)((int) cam, 0, 0, 0);
		((int (*)(int, int, int, int)) 0x43c8f0)(d3_ActiveCamera, 0, 0, 0);
		((int (*)(void)) 0x43c9c0)();
		bounds[0] = 10000000000.0f;
		bounds[1] = 10000000000.0f;
		bounds[2] = 10000000000.0f;
		bounds[4] = -10000000000.0f;
		bounds[5] = -10000000000.0f;
		bounds[6] = -10000000000.0f;
		i = d3_ExpandObjectBounds(d3_ActiveScene, 0, 0x40, (int) d3_ExpandObjectBounds, (int) bounds);
		if (esi[9]) {
			n = esi[8];
			cells = n * n;
			hm = (unsigned char*) esi[9];
			for (i = 0; i < cells * 28; i++) {
				hm[i] = 0;
			}
			for (i = 0, hm = (unsigned char*) esi[9]; i < esi[8] * esi[8]; i++, hm += 0x1c) {
				*(int*) hm = 1;
			}
		}
		edi = (int*) (&a0)[4];
		if (edi) {
			float localBounds[8];
			float corners[32];
			float scale[3];
			float rangeScale[3];
			float f4;
			float f5;
			float f6;
			(&a0)[4] = 0xff;
			m = 0;
			obj = (int*) ((unsigned char*) edi + 0x13c);
			for (i = 8; i; i--) {
				for (j = 8; j; j--) {
					if (m <= (int) ((unsigned char*) obj)[1]) {
						m = (int) ((unsigned char*) obj)[1];
					}
					if ((&a0)[4] >= (int) ((unsigned char*) obj)[0]) {
						(&a0)[4] = ((unsigned char*) obj)[0];
					}
					obj = (int*) ((unsigned char*) obj + 0x64);
				}
			}
			f1 = (float) (&a0)[4];
			scale[0] = f1 * *(float*) (edi + 0x30) + *(float*) (edi + 0x24);
			scale[1] = f1 * *(float*) (edi + 0x31) + *(float*) (edi + 0x25);
			scale[2] = f1 * *(float*) (edi + 0x32) + *(float*) (edi + 0x26);
			corners[0] = scale[0];
			corners[1] = scale[1];
			corners[2] = scale[2];
			f3 = (float) *(int*) edi;
			corners[4] = f3 * *(float*) (edi + 0x28) + scale[0];
			corners[5] = f3 * *(float*) (edi + 0x29) + scale[1];
			corners[6] = f3 * *(float*) (edi + 0x2a) + scale[2];
			corners[8] = f3 * *(float*) (edi + 0x2c) + scale[0];
			corners[9] = f3 * *(float*) (edi + 0x2d) + scale[1];
			corners[10] = f3 * *(float*) (edi + 0x2e) + scale[2];
			corners[12] = corners[8] + f3 * *(float*) (edi + 0x28);
			corners[13] = corners[9] + f3 * *(float*) (edi + 0x29);
			corners[14] = corners[10] + f3 * *(float*) (edi + 0x2a);
			f2 = (float) (m - (&a0)[4]);
			rangeScale[0] = f2 * *(float*) (edi + 0x30);
			rangeScale[1] = f2 * *(float*) (edi + 0x31);
			rangeScale[2] = f2 * *(float*) (edi + 0x32);
			for (i = 0; i < 4; i++) {
				corners[16 + i * 4] = corners[i * 4] + rangeScale[0];
				corners[17 + i * 4] = corners[i * 4 + 1] + rangeScale[1];
				corners[18 + i * 4] = corners[i * 4 + 2] + rangeScale[2];
			}
			localBounds[0] = 10000000000.0f;
			localBounds[1] = 10000000000.0f;
			localBounds[2] = 10000000000.0f;
			localBounds[4] = -10000000000.0f;
			localBounds[5] = -10000000000.0f;
			localBounds[6] = -10000000000.0f;
			for (i = 0; i < 8; i++) {
				if (corners[i * 4] >= localBounds[0]) {
				}
				else {
					localBounds[0] = corners[i * 4];
				}
				if (corners[i * 4 + 1] >= localBounds[1]) {
				}
				else {
					localBounds[1] = corners[i * 4 + 1];
				}
				if (corners[i * 4 + 2] >= localBounds[2]) {
				}
				else {
					localBounds[2] = corners[i * 4 + 2];
				}
				if (corners[i * 4] <= localBounds[4]) {
				}
				else {
					localBounds[4] = corners[i * 4];
				}
				if (corners[i * 4 + 1] <= localBounds[5]) {
				}
				else {
					localBounds[5] = corners[i * 4 + 1];
				}
				if (corners[i * 4 + 2] > localBounds[6]) {
					localBounds[6] = corners[i * 4 + 2];
				}
			}
			if (bounds[1] < localBounds[1]) {
				bounds[1] = localBounds[1];
			}
			if (bounds[5] > localBounds[5]) {
				bounds[5] = localBounds[5];
			}
			bounds[0] = localBounds[0];
			bounds[2] = localBounds[2];
			bounds[4] = localBounds[4];
			bounds[6] = localBounds[6];
		}
		*(float*) (esi + 1) = bounds[1] + 1.0f;
		*(int*) esi = *(int*) &bounds[0];
		*(int*) (esi + 2) = *(int*) &bounds[4];
		f3 = (float) esi[8] - 50.0f;
		*(float*) (esi + 4) = (bounds[4] - bounds[0]) / f3;
		*(float*) (esi + 5) = (bounds[5] - bounds[1]) * 0.5f;
		*(float*) (esi + 6) = (bounds[2] - bounds[6]) / f3;
		clampVal = (int) (50.0f / (bounds[4] - bounds[0]) + 0.5f) / 4;
		if (clampVal < 1) {
			clampVal = 1;
		}
		if (clampVal > 4) {
			clampVal = 4;
		}
		if (!edi) {
			n = esi[8];
			cells = n * n;
			hm = (unsigned char*) esi[10];
			for (i = 0; i < cells * 28; i++) {
				hm[i] = 0;
			}
		}
		else {
			((int (*)(int, int)) 0x45e040)((int) esi, (int) edi);
		}
		list = (int*) *(int*) 0xfc2de0;
		*(int*) 0xfc2dcc = 0;
		*(int*) 0xfc2dc8 = (int) list;
		i = d3_ExpandObjectBounds(d3_ActiveScene, 0, 0x40, (int) d3_ProjectObjectToSupermap, (int) esi);
		((int (*)(int, int)) 0x45b7c0)(*(int*) 0xfc2dcc, 0);
		for (idx = 0; idx < *(int*) 0xfc2dcc; idx++) {
			obj = (int*) ((int*) *(int*) 0xfc2de0)[idx * 2 + 1];
			if (((unsigned char*) obj)[0x24] & 0x40) {
				float scale[3];
				float f5;
				float f6;
				lo = 10000000000.0f;
				hi = -10000000000.0f;
				for (k = 0; k < 3; k++) {
					float vf;
					px[k * 2] = *(float*) ((int*) obj[k] + 4);
					px[k * 2 + 1] = *(float*) ((int*) obj[k] + 5);
					vf = *(float*) ((int*) obj[k] + 1);
					hb[k] = ((unsigned char*) obj[k])[0x42];
					if (vf > hi) {
						hi = vf;
						edgeIdx[1] = k;
					}
					if (vf < lo) {
						lo = vf;
						edgeIdx[0] = k;
					}
				}
				((int (*)(int, int, int, float*)) 0x45ac10)(obj[0], obj[1], obj[2], scale);
				f5 = *(float*) ((int*) obj[*(int*) (0x5eba80 + edgeIdx[1] * 8)] + 1) +
					 *(float*) ((int*) obj[*(int*) (0x5eba84 + edgeIdx[1] * 8)] + 1) - 2.0f * hi;
				if (f5 < 0.0f) {
					f5 = -f5;
				}
				f6 = *(float*) ((int*) obj[*(int*) (0x5eba80 + edgeIdx[0] * 8)] + 1) +
					 *(float*) ((int*) obj[*(int*) (0x5eba84 + edgeIdx[0] * 8)] + 1) - 2.0f * lo;
				if (f6 < 0.0f) {
					f6 = -f6;
				}
				m = edgeIdx[0];
				if (f5 == f6) {
					m = edgeIdx[1];
				}
				edgeIdx[0] = *(int*) (0x5eba80 + m * 8);
				edgeIdx[1] = *(int*) (0x5eba84 + m * 8);
				t = (m + 1) % 3;
				px[m * 2] = px[m * 2] - scale[0] * *(float*) 0x5ebc14;
				px[m * 2 + 1] = px[m * 2 + 1] - scale[1] * *(float*) 0x5ebc14;
				px[t * 2] = px[t * 2] + scale[0] * *(float*) 0x5ebc14;
				px[t * 2 + 1] = px[t * 2 + 1] + scale[1] * *(float*) 0x5ebc14;
				j = (m + 2) % 3;
				px[j * 2] = px[j * 2] + scale[0] * *(float*) 0x5ebc14;
				px[j * 2 + 1] = px[j * 2 + 1] + scale[1] * *(float*) 0x5ebc14;
				limit = (float) (esi[8] - 1);
				for (k = 0; k < 3; k++) {
					px[k * 2] = px[k * 2] > limit   ? limit
								: px[k * 2] < 0.0f  ? 0.0f
								: px[k * 2] > limit ? limit
								: px[k * 2] < 0.0f  ? 0.0f
													: px[k * 2];
					px[k * 2 + 1] = px[k * 2 + 1] > limit   ? limit
									: px[k * 2 + 1] < 0.0f  ? 0.0f
									: px[k * 2 + 1] > limit ? limit
									: px[k * 2 + 1] < 0.0f  ? 0.0f
															: px[k * 2 + 1];
					hb[k + 1] = ((unsigned char*) obj[k])[0x42];
				}
			}
			else {
				limit = (float) (esi[8] - 1);
				for (k = 0; k < 3; k++) {
					px[k * 2] = *(float*) ((int*) obj[k] + 4) > limit   ? limit
								: *(float*) ((int*) obj[k] + 4) < 0.0f  ? 0.0f
								: *(float*) ((int*) obj[k] + 4) > limit ? limit
								: *(float*) ((int*) obj[k] + 4) < 0.0f  ? 0.0f
																		: *(float*) ((int*) obj[k] + 4);
					px[k * 2 + 1] = *(float*) ((int*) obj[k] + 5) > limit   ? limit
									: *(float*) ((int*) obj[k] + 5) < 0.0f  ? 0.0f
									: *(float*) ((int*) obj[k] + 5) > limit ? limit
									: *(float*) ((int*) obj[k] + 5) < 0.0f  ? 0.0f
																			: *(float*) ((int*) obj[k] + 5);
					hb[k + 1] = ((unsigned char*) obj[k])[0x42];
				}
			}
			((int (*)(float*, unsigned char*, int, int, int, int, int)
			) 0x45ea80)(px, hb, esi[10], esi[8], ((unsigned char*) obj[0])[0x41], esi[9], clampVal);
		}
		*(int*) 0xfc2dcc = 0;
		*(int*) 0xfc2dc8 = *(int*) 0xfc2de0;
		if (esi[9]) {
			((int (*)(int, int, int)) 0x45ed20)((int) esi, 11, 12);
			list = 0;
			for (i = 0; i < esi[8]; i++) {
				list += 0x1c;
				*(int*) ((unsigned char*) esi[9] + (int) list - 0x1c) = 0xd;
				*(int*) ((unsigned char*) esi[9] + ((esi[8] - 1) * esi[8] + i) * 28) = 0xd;
				*(int*) ((unsigned char*) esi[9] + i * esi[8] * 28) = 0xd;
				*(int*) ((unsigned char*) esi[9] + (i + 1) * esi[8] * 28 - 0x1c) = 0xd;
			}
		}
		((int (*)(int, float*)) 0x43bfe0)(d3_ActiveCamera, camSave);
		((int (*)(int, float*)) 0x43c0b0)(d3_ActiveCamera, &camSave[4]);
		d3_SceneRenderLock--;
	}
	return d3_SceneRenderLock;
}
