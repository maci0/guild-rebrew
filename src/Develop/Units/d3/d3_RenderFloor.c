#include "Develop/Units/d3/d3_floor_chunk_gold.h"
#include "Develop/Units/d3/d3_floor_gold.h"
/* ADDRESS: GOLD 0x004439e0 */
int d3_RenderFloor(void)
{
	int* fp;
	char* edi;
	char* eax;
	char* edx;
	char* ecx;
	int i;
	int j;
	int k;
	int n;
	int tmp;
	int tmp2;
	float f1;
	float f2;
	float f3;
	float f4;
	float f5;
	float f6;
	unsigned char* p;
	unsigned char* q;
	extern char* d3_ActiveCamera;
	extern int d3_SceneAmbientColor;
	extern int d3_SceneAmbientColorG;
	extern int d3_SceneAmbientColorB;
	extern char d3_FogEnabled;
	extern char* d3_TextureBank;
	extern int d3_CurrentTick;
	extern int gm_GameTicks;
	extern float d3_ProjectionDist;
	extern float d3_ProjectionScaleY;
	extern float d3_ViewportCenterX;
	extern float d3_ViewportCenterY;
	extern float d3_FogStart;
	extern float d3_FogInvRange;
	extern float d3_FogStartSquared;
	extern float d3_FrameMinDepth;
	if (*(char*) 0x633450 == 0) {
		return 0;
	}
	eax = d3_ActiveCamera;
	if (eax == 0) {
		return 0;
	}
	fp = (int*) &fp;
	edi = (char*) fp[2];
	tmp = *(int*) (edi + 4);
	tmp2 = *(int*) edi;
	*(int*) ((char*) fp - 0xb0) = tmp;
	tmp = *(int*) (edi + 0x1c);
	*(int*) ((char*) fp - 0xb0) = *(int*) (edi + 4);
	*(int*) ((char*) fp - 0xa0) = tmp;
	tmp = *(int*) (edi + 0x14);
	*(int*) ((char*) fp - 0x88) = tmp2;
	tmp2 = *(int*) (edi + 0x10);
	*(int*) ((char*) fp - 0x20) = tmp;
	*(int*) ((char*) fp - 0xac) = tmp2;
	tmp = *(int*) (edi + 8);
	*(int*) ((char*) fp - 0xa8) = tmp;
	if ((((D3_FLOOR_GOLD*) edi)->renderFlags.c & 2) != 0) {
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
	else {
		tmp2 = d3_SceneAmbientColor;
		tmp = d3_SceneAmbientColorG;
		*(int*) 0xfbbd20 = d3_SceneAmbientColor;
		tmp2 = d3_SceneAmbientColorB;
		*(int*) 0xfbbd24 = d3_SceneAmbientColorG;
		tmp = *(int*) 0x633b1c;
		*(int*) 0xfbbd28 = d3_SceneAmbientColorB;
		tmp2 = *(int*) 0x633b20;
		*(int*) 0xfbb880 = *(int*) 0x633b1c;
		tmp = *(int*) 0x633b24;
		*(int*) 0xfbb884 = *(int*) 0x633b20;
		*(int*) 0xfbb888 = *(int*) 0x633b24;
		tmp2 = *(int*) (edi + 0xd0);
		*(int*) 0xfbb860 = *(int*) (edi + 0xd0);
		tmp = *(int*) (edi + 0xd4);
		*(int*) 0xfbb864 = *(int*) (edi + 0xd4);
		*(int*) 0xfbb868 = *(int*) (edi + 0xd8);
	}
	f1 = *(float*) (edi + 0x90) - *(float*) (eax + 0x4c);
	f2 = *(float*) (edi + 0x94) - *(float*) (eax + 0x50);
	f3 = *(float*) (edi + 0x98) - *(float*) (eax + 0x54);
	*(float*) 0xfbbd30 = f3 * *(float*) (eax + 0x1ac) + f2 * *(float*) (eax + 0x19c) + f1 * *(float*) (eax + 0x18c);
	*(float*) 0xfbbd34 = f1 * *(float*) (eax + 0x190) + f3 * *(float*) (eax + 0x1b0) + f2 * *(float*) (eax + 0x1a0);
	*(float*) 0xfbbd38 = f3 * *(float*) (eax + 0x1b4) + f2 * *(float*) (eax + 0x1a4) + f1 * *(float*) (eax + 0x194);
	*(float*) 0xfc0d50 = *(float*) (edi + 0xa4) * *(float*) (eax + 0x19c) +
						 *(float*) (edi + 0xa8) * *(float*) (eax + 0x1ac) +
						 *(float*) (edi + 0xa0) * *(float*) (eax + 0x18c);
	*(float*) 0xfc0d54 = *(float*) (edi + 0xa0) * *(float*) (eax + 0x190) +
						 *(float*) (edi + 0xa4) * *(float*) (eax + 0x1a0) +
						 *(float*) (edi + 0xa8) * *(float*) (eax + 0x1b0);
	*(float*) 0xfc0d58 = *(float*) (edi + 0xa4) * *(float*) (eax + 0x1a4) +
						 *(float*) (edi + 0xa8) * *(float*) (eax + 0x1b4) +
						 *(float*) (edi + 0xa0) * *(float*) (eax + 0x194);
	*(float*) 0xfbb8e0 = *(float*) (edi + 0xb4) * *(float*) (eax + 0x19c) +
						 *(float*) (edi + 0xb8) * *(float*) (eax + 0x1ac) +
						 *(float*) (edi + 0xb0) * *(float*) (eax + 0x18c);
	*(float*) 0xfbb8e4 = *(float*) (edi + 0xb0) * *(float*) (eax + 0x190) +
						 *(float*) (edi + 0xb4) * *(float*) (eax + 0x1a0) +
						 *(float*) (edi + 0xb8) * *(float*) (eax + 0x1b0);
	*(float*) 0xfbb8e8 = *(float*) (edi + 0xb4) * *(float*) (eax + 0x1a4) +
						 *(float*) (edi + 0xb8) * *(float*) (eax + 0x1b4) +
						 *(float*) (edi + 0xb0) * *(float*) (eax + 0x194);
	*(float*) 0xfbbd00 = *(float*) (edi + 0xc4) * *(float*) (eax + 0x19c) +
						 *(float*) (edi + 0xc8) * *(float*) (eax + 0x1ac) +
						 *(float*) (edi + 0xc0) * *(float*) (eax + 0x18c);
	*(float*) 0xfbbd04 = *(float*) (edi + 0xc0) * *(float*) (eax + 0x190) +
						 *(float*) (edi + 0xc4) * *(float*) (eax + 0x1a0) +
						 *(float*) (edi + 0xc8) * *(float*) (eax + 0x1b0);
	*(float*) 0xfbbd08 = *(float*) (edi + 0xc4) * *(float*) (eax + 0x1a4) +
						 *(float*) (edi + 0xc8) * *(float*) (eax + 0x1b4) +
						 *(float*) (edi + 0xc0) * *(float*) (eax + 0x194);
	if ((((D3_FLOOR_GOLD*) edi)->renderFlags.c & 1) != 0) {
		for (i = 0; i < 8; i++) {
			for (j = 0; j < 8; j++) {
				p = (unsigned char*) (edi + 0xe0 + (j + i * 8) * 100);
				tmp = (unsigned char) ((D3_FLOOR_CHUNK_GOLD*) p)->currentLodStep;
				if (tmp == 0) {
					*(int*) (p + 0x20) = 0;
					*(int*) (p + 0x10) = 0;
					continue;
				}
				*(int*) (p + 0x10) = (j + 1) * (i + 1);
				for (k = 0; k < (i + 1) * (j + 1); k++) {
					q = *(unsigned char**) (p + 0x18);
					if (q == 0) {
						continue;
					}
					f1 = (float) (unsigned char) q[tmp];
					tmp2 = (unsigned char) (q[0] & 0x7f);
					f2 = (float) tmp2;
					f2 = f2 + f2;
					*(float*) (q + 0) = f1 * *(float*) 0xfbbd00;
					*(float*) (q + 4) = f1 * *(float*) 0xfbbd04;
					*(float*) (q + 8) = f1 * *(float*) 0xfbbd08;
					if ((char) q[0] < 0) {
						tmp2 = (int) ((f2 * *(float*) 0xfbb860 + *(float*) 0xfbb880) + *(float*) 0xfbbd20);
						if (tmp2 > 255) {
							tmp2 = 255;
						}
						q[0x42] = (char) tmp2;
						tmp2 = (int) ((f2 * *(float*) 0xfbb864 + *(float*) 0xfbb884) + *(float*) 0xfbbd24);
						if (tmp2 > 255) {
							tmp2 = 255;
						}
						q[0x41] = (char) tmp2;
						tmp2 = (int) ((f2 * *(float*) 0xfbb868 + *(float*) 0xfbb888) + *(float*) 0xfbbd28);
						if (tmp2 > 255) {
							tmp2 = 255;
						}
						q[0x40] = (char) tmp2;
					}
					else {
						tmp2 = (int) (f2 * *(float*) 0xfbb860 + *(float*) 0xfbbd20);
						if (tmp2 > 255) {
							tmp2 = 255;
						}
						q[0x42] = (char) tmp2;
						tmp2 = (int) (f2 * *(float*) 0xfbb864 + *(float*) 0xfbbd24);
						if (tmp2 > 255) {
							tmp2 = 255;
						}
						q[0x41] = (char) tmp2;
						tmp2 = (int) (f2 * *(float*) 0xfbb868 + *(float*) 0xfbbd28);
						if (tmp2 > 255) {
							tmp2 = 255;
						}
						q[0x40] = (char) tmp2;
					}
					*(int*) (q + 0x44) = *(int*) (q + 0x40);
				}
			}
		}
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			p = (unsigned char*) (edi + 0xe0 + (j + i * 8) * 100);
			((D3_FLOOR_CHUNK_GOLD*) p)->previousLodStep = ((D3_FLOOR_CHUNK_GOLD*) p)->currentLodStep;
		}
	}
	for (i = 0; i < 8; i++) {
		p = (unsigned char*) (edi + 0xf0 + i * 100);
		for (j = 0; j < 8; j++) {
			q = p + j * 100;
			if (q[0x4e] == 0) {
				continue;
			}
			n = *(int*) (q + 0x10);
			ecx = *(char**) (q + 0x18);
			tmp = *(int*) q;
			for (k = 0; k < tmp; k++) {
				edx = ecx + k * 0x50;
				if ((char) edx[0x4c] >= 0) {
					continue;
				}
				if (d3_FogEnabled != 0) {
					f1 = 1.0f / *(float*) (edx + 8);
					*(float*) (edx + 0x10) = f1 * *(float*) edx * d3_ProjectionDist + d3_ViewportCenterX;
					*(float*) (edx + 0x14) = f1 * *(float*) (edx + 4) * d3_ProjectionScaleY + d3_ViewportCenterY;
					*(float*) (edx + 0x1c) = f1;
					f2 = *(float*) edx * *(float*) edx + *(float*) (edx + 4) * *(float*) (edx + 4) +
						 *(float*) (edx + 8) * *(float*) (edx + 8);
					*(float*) 0xfc294c = f2;
				}
				else {
					f1 = 1.0f / *(float*) (edx + 8);
					*(float*) (edx + 0x10) = f1 * *(float*) edx * d3_ProjectionDist + d3_ViewportCenterX;
					*(float*) (edx + 0x14) = f1 * *(float*) (edx + 4) * d3_ProjectionScaleY + d3_ViewportCenterY;
					*(float*) (edx + 0x1c) = f1;
				}
			}
			for (k = 0; k < n; k++) {
				edx = ecx + k * 0x28;
				if ((char) edx[0x24] >= 0) {
					continue;
				}
				q = *(unsigned char**) edx;
				p = *(unsigned char**) (edx + 4);
				ecx = *(char**) (edx + 8);
				if (((int) q[0x4c] | (int) p[0x4c] | (int) ecx[0x4c]) & 0x10) {
					edx[0x24] = (char) (edx[0x24] | 0x40);
				}
				else if (
					(*(float*) (q + 0x10) - *(float*) (p + 0x10)) * (*(float*) (q + 0x14) - *(float*) (ecx + 0x14)) ==
					(*(float*) (q + 0x10) - *(float*) (ecx + 0x10)) * (*(float*) (q + 0x14) - *(float*) (p + 0x14))
				) {
					edx[0x24] = (char) (edx[0x24] & 0x7f);
				}
				else {
					edx[0x24] = (char) (edx[0x24] & 0xbf);
				}
			}
		}
	}
	((D3_FLOOR_GOLD*) edi)->renderFlags.c = (char) (((D3_FLOOR_GOLD*) edi)->renderFlags.c & 0xfe);
	eax = edi + 0x130;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			p = (unsigned char*) (edi + 0x130 + (i * 8 + j) * 100);
			if (p[0xe] == 0) {
				continue;
			}
			if (*(float*) p <= d3_FrameMinDepth) {
				d3_FrameMinDepth = *(float*) p;
			}
			if (*(float*) (p + 4) >= *(float*) 0xfc5338) {
				*(float*) 0xfc5338 = *(float*) (p + 4);
			}
			tmp = p[0x12] & 0x3f;
			*(int*) 0xfc7b60 += *(int*) (p - 0x30);
			*(int*) 0xfc2dc4 += *(int*) (p - 0x40);
			*(int*) 0xfe75b0 += *(int*) (p - 0x40);
			n = *(int*) (p - 0x30);
			tmp = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
			if ((unsigned int) n >= (unsigned int) tmp) {
				n = tmp;
			}
			ecx = *(char**) (p - 0x28);
			for (k = 0; k < n; k++) {
				edx = *(char**) ecx;
				ecx += 0x28;
				if (edx == 0) {
					continue;
				}
				if ((edx[0x24] & 0x80) == 0) {
					continue;
				}
				ecx = *(char**) (edx + 0x14);
				*(int*) (*(int*) 0xfc2dc8 + 1) = (int) edx;
				if (ecx != 0) {
					*(int*) *(int*) 0xfc2dc8 = (((int) ecx - (int) d3_TextureBank) >> 7) + 1;
					*(int*) (ecx + 0x54) = d3_CurrentTick;
				}
				else {
					*(int*) *(int*) 0xfc2dc8 = 0;
				}
				*(int*) (edx + 0xc) = 0xfc3020 + (p[0x12] & 0x3f) * 104;
				*(int*) 0xfc2dcc += 1;
				*(int*) 0xfc2dc8 += 8;
			}
		}
	}
	(void) fp;
	(void) d3_TextureBank;
	(void) gm_GameTicks;
	(void) d3_FogStart;
	(void) d3_FogInvRange;
	(void) d3_FogStartSquared;
	return 0;
}
