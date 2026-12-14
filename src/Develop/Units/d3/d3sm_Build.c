/* ADDRESS: GOLD 0x0045e610 */
int d3sm_Build(void)
{
	int* s;
	int* arg2;
	int n;
	int lockv;
	int maxv;
	int minv;
	int j;
	int k;
	int c;
	int nn;
	int* p;
	int* q;
	unsigned char* r;
	unsigned char* t;
	float* fv;
	float* fw;
	float lo0;
	float lo1;
	float lo2;
	float hi0;
	float hi1;
	float hi2;
	float ux;
	float uy;
	float uz;
	float vx;
	float vy;
	float vz;
	float wx;
	float wy;
	float wz;
	int cnt;
	int qv;
	unsigned char buf[264];
	s = (int*) ((int*) &s)[2];
	arg2 = (int*) ((int*) &s)[3];
	if (!s) {
		return 0;
	}
	if ((n = s[8]) <= 0) {
		return 0;
	}
	if (!s[10]) {
		return 0;
	}
	if (!*(int*) 0x005ebc00) {
		return 0;
	}
	(*(int*) 0x005ebc04)++;
	*(int*) (buf + 120) = *(int*) (*(int**) 0x005ebc00 + 19);
	*(int*) (buf + 124) = *(int*) (*(int**) 0x005ebc00 + 20);
	*(int*) (buf + 128) = *(int*) (*(int**) 0x005ebc00 + 21);
	*(int*) (buf + 136) = *(int*) (*(int**) 0x005ebc00 + 33);
	*(int*) (buf + 140) = *(int*) (*(int**) 0x005ebc00 + 34);
	*(int*) (buf + 144) = *(int*) (*(int**) 0x005ebc00 + 35);
	((void(__cdecl*)(int*, int*, int*, int*)) 0)(*(int**) 0x005ebc00, 0, 0, 0);
	((void(__cdecl*)(int*, int*, int*, int*)) 0)(*(int**) 0x005ebc00, 0, 0, 0);
	((void(__cdecl*)(int*, int*, int*, int*)) 0)(*(int**) 0x005ebc00, 0, 0, 0);
	*(int*) (buf + 164) = 0x501502f9;
	*(int*) (buf + 168) = 0x501502f9;
	*(int*) (buf + 172) = 0x501502f9;
	*(int*) (buf + 180) = 0xd01502f9;
	*(int*) (buf + 184) = 0xd01502f9;
	*(int*) (buf + 188) = 0xd01502f9;
	((void(__cdecl*)(int*, int, int, int*, unsigned char*)) 0xfffda730)(
		*(int**) 0x005ebc00,
		0,
		64,
		(int*) ((void(__cdecl*)(int*, int, int, int*, unsigned char*)) 0),
		buf + 164
	);
	if (s[9]) {
		p = (int*) s[9];
		nn = s[8] * s[8] * 28;
		for (r = (unsigned char*) p, t = r + nn; r < t; r += 1) {
			*r = 0;
		}
		p = (int*) s[9];
		c = 0;
		if (s[8] * s[8] > 0) {
			do {
				*p = 1;
				c++;
				p += 7;
			} while (c < s[8] * s[8]);
		}
	}
	if (arg2) {
		maxv = 0;
		minv = 255;
		q = (int*) ((unsigned char*) arg2 + 54);
		for (j = 8; j; j--) {
			for (k = 8; k; k--) {
				r = (unsigned char*) q;
				if (maxv <= r[1]) {
					maxv = r[1];
				}
				if (minv >= r[0]) {
					minv = r[0];
				}
				q = (int*) ((unsigned char*) q + 100);
			}
			q = (int*) ((unsigned char*) q - 746);
		}
		cnt = maxv - minv;
		ux = (float) minv * ((float*) arg2)[48] + ((float*) arg2)[36];
		uy = (float) minv * ((float*) arg2)[49] + ((float*) arg2)[37];
		uz = (float) minv * ((float*) arg2)[50] + ((float*) arg2)[38];
		vx = (float) minv * ((float*) arg2)[40] + ux;
		vy = (float) minv * ((float*) arg2)[41] + uy;
		vz = (float) minv * ((float*) arg2)[42] + uz;
		*(float*) (buf + 8) = vx;
		*(float*) (buf + 12) = vy;
		*(float*) (buf + 16) = vz;
		*(float*) (buf + 24) = (float) minv * ((float*) arg2)[44] + vx;
		*(float*) (buf + 28) = (float) minv * ((float*) arg2)[45] + vy;
		*(float*) (buf + 32) = (float) minv * ((float*) arg2)[46] + vz;
		wx = (float) cnt * ((float*) arg2)[48];
		wy = (float) cnt * ((float*) arg2)[49];
		wz = (float) cnt * ((float*) arg2)[50];
		fv = (float*) (buf + 24);
		for (k = 4; k; k--) {
			fv[0] += wx;
			fv[1] += wy;
			fv[2] += wz;
			fv += 4;
		}
		lo0 = -1e10f;
		lo1 = -1e10f;
		lo2 = -1e10f;
		hi0 = 1e10f;
		hi1 = 1e10f;
		hi2 = 1e10f;
		fv = (float*) (buf + 4);
		for (k = 8; k; k--) {
			if (fv[0] > lo0) {
				lo0 = fv[0];
			}
			if (fv[1] > lo1) {
				lo1 = fv[1];
			}
			if (fv[2] > lo2) {
				lo2 = fv[2];
			}
			if (fv[0] < hi0) {
				hi0 = fv[0];
			}
			if (fv[1] < hi1) {
				hi1 = fv[1];
			}
			if (fv[2] < hi2) {
				hi2 = fv[2];
			}
			fv += 4;
		}
		if (*(float*) (buf + 100) < lo1) {
			*(float*) (buf + 100) = lo1;
		}
		if (*(float*) (buf + 100) > hi2) {
			*(float*) (buf + 100) = hi2;
		}
		*(float*) (buf + 104) = lo0;
		*(float*) (buf + 108) = lo2;
		*(float*) (buf + 112) = hi0;
		*(float*) (buf + 116) = hi2;
	}
	s[1] = (int) (*(float*) (buf + 100) + 1.0f);
	s[0] = *(int*) (buf + 104);
	s[2] = *(int*) (buf + 116);
	*(float*) (s + 4) = (*(float*) (buf + 112) - *(float*) (buf + 104)) /
						(50.0f / (200.0f * (*(float*) (buf + 108) - *(float*) (buf + 100)) + 0.5f) + 0.5f);
	*(float*) (s + 5) = (*(float*) (buf + 116) - *(float*) (buf + 108)) / (*(float*) (s + 4) * 0.5f);
	qv = (int) (*(float*) (buf + 116) * (1.0f / 50.0f));
	if (1 > qv) {
		qv = 1;
	}
	else if (4 < qv) {
		qv = 4;
	}
	if (arg2) {
		((void(__cdecl*)(int*, int*)) 0)(s, (int*) arg2);
	}
	else if (s[10]) {
		p = (int*) s[10];
		nn = n * n * 28;
		for (r = (unsigned char*) p, t = r + nn; r < t; r += 1) {
			*r = 0;
		}
	}
	*(int*) 0x00fc2dcc = 0;
	*(int**) 0x00fc2dc8 = *(int**) 0x00fc2de0;
	((void(__cdecl*)(int*, int)) 0)((int*) *(int*) 0x00fc2dcc, 0);
	cnt = 0;
	while (cnt < *(int*) 0x00fc2dcc) {
		q = *(int**) 0x00fc2de0;
		p = (int*) q[cnt * 2 + 1];
		if (p[9] & 64) {
			lo0 = -1e10f;
			hi0 = 1e10f;
			j = 0;
			k = 0;
			for (c = 0; c < 3; c++) {
				*(float*) (buf + 24 + c * 8) = *(float*) ((unsigned char*) p[c] + 16);
				*(float*) (buf + 28 + c * 8) = *(float*) ((unsigned char*) p[c] + 20);
				buf[8 + c] = *(unsigned char*) ((unsigned char*) p[c] + 66);
				ux = *(float*) ((unsigned char*) p[c] + 4);
				if (hi0 > ux) {
					hi0 = ux;
					j = c;
				}
				if (lo0 < ux) {
					lo0 = ux;
					k = c;
				}
			}
			((void(__cdecl*)(int*, int*, int*, int*)) 0)((int*) p[0], (int*) p[1], (int*) p[2], (int*) (buf + 200));
			ux = *(float*) ((unsigned char*) p[*(int*) (0x005eba84 + k * 8)] + 4) +
				 *(float*) ((unsigned char*) p[*(int*) (0x005eba80 + k * 8)] + 4) - lo0 * 2.0f;
			if (ux < 0.0f) {
				ux = -ux;
			}
			uy = *(float*) ((unsigned char*) p[*(int*) (0x005eba84 + j * 8)] + 4) +
				 *(float*) ((unsigned char*) p[*(int*) (0x005eba80 + j * 8)] + 4) - hi0 * 2.0f;
			if (uy < 0.0f) {
				uy = -uy;
			}
			if (ux == uy) {
				k = j;
			}
			for (c = 0; c < 3; c++) {
				ux = *(float*) (buf + 24 + c * 8);
				if ((float) (n - 1) < ux) {
					ux = (float) (n - 1);
				}
				if (0.0f > ux) {
					ux = 0.0f;
				}
				if ((float) (n - 1) < ux) {
					ux = (float) (n - 1);
				}
				*(float*) (buf + 24 + c * 8) = ux;
				uy = *(float*) (buf + 28 + c * 8);
				if ((float) (n - 1) < uy) {
					uy = (float) (n - 1);
				}
				if (0.0f > uy) {
					uy = 0.0f;
				}
				if ((float) (n - 1) < uy) {
					uy = (float) (n - 1);
				}
				*(float*) (buf + 28 + c * 8) = uy;
				buf[8 + c] = *(unsigned char*) ((unsigned char*) p[c] + 66);
			}
		}
		else {
			for (j = 0; j < 3; j++) {
				ux = *(float*) ((unsigned char*) p[j] + 16);
				if ((float) (n - 1) < ux) {
					ux = (float) (n - 1);
				}
				if (0.0f > ux) {
					ux = 0.0f;
				}
				if ((float) (n - 1) < ux) {
					ux = (float) (n - 1);
				}
				*(float*) (buf + 24 + j * 8) = ux;
				uy = *(float*) ((unsigned char*) p[j] + 20);
				if ((float) (n - 1) < uy) {
					uy = (float) (n - 1);
				}
				if (0.0f > uy) {
					uy = 0.0f;
				}
				if ((float) (n - 1) < uy) {
					uy = (float) (n - 1);
				}
				*(float*) (buf + 28 + j * 8) = uy;
				buf[8 + j] = *(unsigned char*) ((unsigned char*) p[j] + 66);
			}
		}
		((void(__cdecl*)(int*, int*, int, int, int)) 0)(p, (int*) (buf + 200), s[8], s[9], qv);
		cnt++;
	}
	if (s[9]) {
		((void(__cdecl*)(int*, int, int)) 0)(s, 11, 12);
		r = (unsigned char*) s[9];
		if (0 < s[8]) {
			c = 0;
			do {
				r += 28;
				*(int*) (r - 28) = 13;
				p = (int*) ((unsigned char*) s[9] + ((s[8] - 1) * s[8] + c) * 28);
				*p = 13;
				p = (int*) ((unsigned char*) s[9] + (c + 1) * s[8] * 28);
				*p = 13;
				c++;
				p = (int*) ((unsigned char*) s[9] + c * s[8] * 28 - 28);
				*p = 13;
			} while (s[8] > c);
		}
	}
	((void(__cdecl*)(int*, int*)) 0)(*(int**) 0x005ebc00, (int*) (buf + 120));
	((void(__cdecl*)(int*, int*)) 0)(*(int**) 0x005ebc00, (int*) (buf + 136));
	(*(int*) 0x005ebc04)--;
	return 0;
}
