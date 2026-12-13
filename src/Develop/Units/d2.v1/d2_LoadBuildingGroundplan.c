#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char* lpGebaeudePROT;
extern char* lpObjektePROT;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
void d2_ReleaseSurface(int);
void d2_LockSurface(int);
void d2_UnlockSurface(int);
int d2_LoadBmp24Surface(char*);
char* d2_LoadGroundplanTexture(char*);
int gm_GetBuildingTypeCategory(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int d2_CompareRgb(void*, void*);
void d2_ReadSurfacePixel(int, int, int, void*);
#if defined(REBREW_GOLD)
int d2_WriteSurfacePixel(int, int, unsigned char, unsigned char, unsigned char, int);
#endif
int gm_GetWareIconId(void*);
#if defined(REBREW_GOLD)
int d2_CreateElement(short, short, int);
#else
int d2_CreateElement(int, int, int);
#endif
int sprintf(char*, const char*, ...);
char* strrchr(const char*, int);

extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern int d2_GroundplanElements[15];
extern char d2_ResourceBaseDir[256];
#if !defined(REBREW_GOLD)
extern char* d2_GroundplanMaskSurface;
extern int tp_d2_GroundplanSurface;
#endif
/* ADDRESS: GOLDTL 0x00527540 */
/* ADDRESS: GOLDDE 0x00510750 */
void d2_LoadBuildingGroundplan(void)
{
#define GROUNDPLAN_VA_7746C4 ((int) &d2_VisitedBuilding)
#define GROUNDPLAN_VA_7746C8 ((int) &d2_InteriorBuilding)
#define GROUNDPLAN_VA_7EA380 ((int) d2_GroundplanElements)
#define GROUNDPLAN_VA_1015DA0 ((int) d2_ResourceBaseDir)
#define GROUNDPLAN_VA_1040494 ((int) &d2_ViewportWidth)
#if defined(REBREW_GOLD)
#define GROUNDPLAN_VA_6A24EC 0x62379c
#define GROUNDPLAN_VA_6A2519 0x6237c9
#define GROUNDPLAN_VA_774680 0x6f22c4
#define GROUNDPLAN_VA_774684 0x6f22c8
#elif defined(REBREW_GOLDDE)
#define GROUNDPLAN_VA_6A24EC 0x64ca24
#define GROUNDPLAN_VA_6A2519 0x64ca51
#define GROUNDPLAN_VA_774680 ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_VA_774684 ((int) &tp_d2_GroundplanSurface)
#else
#define GROUNDPLAN_VA_6A24EC 0x6a24ec
#define GROUNDPLAN_VA_6A2519 0x6a2519
#define GROUNDPLAN_VA_774680 ((int) &d2_GroundplanMaskSurface)
#define GROUNDPLAN_VA_774684 ((int) &tp_d2_GroundplanSurface)
#endif
	char buf[256];
	char key[4];
	char white[3];
	char* prefix;
	char* q;
	char* p;
	char* r;
	unsigned char* v8;
	unsigned char* v20;
	int v3;
	int v13;
	int v14;
	int j;
	int v19;
	int v21;
	int v22;
	int v12;
	OBJECT_INSTANCE* v4;
	short* v7;
	int v5;
	int v6;
	char c;
	int i;

	white[0] = white[1] = white[2] = c = -1;
	prefix = (char*) GROUNDPLAN_VA_1015DA0;
	v3 = 0;
	c = 0;

	v22 = 0;
	v19 = 0;
	v21 = 0;
	v13 = 0;
	v8 = *(int*) GROUNDPLAN_VA_7746C4 ? (unsigned char*) *(int*) GROUNDPLAN_VA_7746C4
									  : (unsigned char*) *(int*) GROUNDPLAN_VA_7746C8;
	v20 = v8;
#if defined(REBREW_GOLD)
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3) {
		d2_ReleaseSurface(v3);
		*(int*) GROUNDPLAN_VA_774680 = 0;
	}
#else
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3) {
		d2_ReleaseSurface(v3);
		*(int*) GROUNDPLAN_VA_774680 = 0;
	}
	v3 = *(int*) GROUNDPLAN_VA_774684;
	if (v3) {
		d2_ReleaseSurface(v3);
		*(int*) GROUNDPLAN_VA_774684 = 0;
	}
#endif
	r = (((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) *v8]));
	q = r;
	p = q + 1;
	sprintf(buf, "%sbmp\\groundplans\\riss_%s.bmp", prefix, p);
	*(int*) GROUNDPLAN_VA_774680 = d2_LoadBmp24Surface(buf);
	if (*(int*) GROUNDPLAN_VA_774680) {
		goto have_image;
	}
	v3 = gm_GetBuildingTypeCategory(*v8);
	if (v3 == 1) {
		if (*q == 0x16) {
			sprintf(buf, "%sbmp\\groundplans\\riss_wirtshaus.bmp", prefix);
		}
		else if (*q == 0x0e) {
			sprintf(buf, "%sbmp\\groundplans\\riss_parfuemerie.bmp", prefix);
		}
		else if (*q == 8) {
			sprintf(buf, "%sbmp\\groundplans\\riss_tinkturei.bmp", prefix);
		}
		else {
			sprintf(buf, "%sbmp\\groundplans\\riss_%s.bmp", prefix, p);
			*(int*) GROUNDPLAN_VA_774680 = d2_LoadBmp24Surface(buf);
			if (*(int*) GROUNDPLAN_VA_774680) {
				goto have_image;
			}
			sprintf(buf, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", prefix);
		}
		goto have_image;
	}
	else if (v3 == 3) {
		if (*q == 0x0f) {
			sprintf(buf, "%sbmp\\groundplans\\riss_rathaus.bmp", prefix);
		}
		else if (*q == 0x01) {
			sprintf(buf, "%sbmp\\groundplans\\Riss_Arbeiterunterkunft.bmp", prefix);
		}
		goto have_image;
	}
	else if (v3 == 5) {
		sprintf(buf, "%sbmp\\groundplans\\riss_zunfthaus.bmp", prefix);
	}
	else {
		if (*q == 0x05) {
			sprintf(buf, "%sbmp\\groundplans\\riss_geldleihe.bmp", prefix);
		}
		else if (*q == 0x09) {
			sprintf(buf, "%sbmp\\groundplans\\riss_lagerhaus.bmp", prefix);
		}
		else if (*q == 0x07) {
			sprintf(buf, "%sbmp\\groundplans\\riss_kirche.bmp", prefix);
		}
		else if (*q == 0x13) {
			sprintf(buf, "%sbmp\\groundplans\\riss_stadtwache.bmp", prefix);
		}
		else {
			sprintf(buf, "%sbmp\\groundplans\\riss_%s.bmp", prefix, p);
			v3 = d2_LoadBmp24Surface(buf);
			*(int*) GROUNDPLAN_VA_774680 = v3;
			if (v3) {
				goto have_image;
			}
			sprintf(buf, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", prefix);
		}
	}
have_image:
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (!v3) {
		v3 = d2_LoadBmp24Surface(buf);
		*(int*) GROUNDPLAN_VA_774680 = v3;
		if (!v3) {
			return;
		}
	}
#if defined(REBREW_GOLD)
	d2_LockSurface(v3);
	d2_LockSurface(*(int*) GROUNDPLAN_VA_774684);
	v3 = *(int*) GROUNDPLAN_VA_774680;
	for (v14 = 0; v14 < *(int*) (v3 + 8); v14++) {
		for (i = 0; i < *(int*) (v3 + 4); i++) {
			d2_ReadSurfacePixel(i, v14, v3, key);
			d2_WriteSurfacePixel(i, v14, key[0], key[1], key[2], *(int*) GROUNDPLAN_VA_774684);
			v3 = *(int*) GROUNDPLAN_VA_774680;
		}
	}
	d2_UnlockSurface(*(int*) GROUNDPLAN_VA_774684);
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3) {
		d2_ReleaseSurface(v3);
		*(int*) GROUNDPLAN_VA_774680 = 0;
	}
#else
	d2_LockSurface(v3);
	*(int*) GROUNDPLAN_VA_774684 = d2_LoadBmp24Surface(buf);
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3) {
		d2_ReleaseSurface(v3);
		*(int*) GROUNDPLAN_VA_774680 = 0;
	}
#endif
	q = strrchr(buf, '.');
	*q = 0;
	strcat(buf, "_C.bmp");
	*(int*) GROUNDPLAN_VA_774680 = d2_LoadBmp24Surface(buf);
	v22 = 0;
	d2_LockSurface(*(int*) GROUNDPLAN_VA_774680);
	v12 = *(int*) GROUNDPLAN_VA_774680;
	v3 = 0;
#if !defined(REBREW_GOLD)
	if (!v12) {
		return;
	}
#endif
	if (v12) {
		while (1) {
			if (v3 >= *(int*) (v12 + 8)) {
				break;
			}
			for (v14 = 0; v14 < *(int*) (v12 + 4); v14++) {
				d2_ReadSurfacePixel(v14, v3, v12, key);
				if (d2_CompareRgb(key, white)) {
					goto next_pixel;
				}
				d2_ReadSurfacePixel(v14 + 1, v3, *(int*) GROUNDPLAN_VA_774680, key);
				i = 0;
				q = (char*) GROUNDPLAN_VA_6A24EC;
				while ((int) q < (int) GROUNDPLAN_VA_6A2519) {
					if (!d2_CompareRgb(key, q)) {
						if (i >= 0xf) {
							goto next_pixel;
						}
						v21 = 0;
						if (*r == 2) {
							v4 = gm_QueryEntities(*(unsigned int*) (v20 + 0x5d), 1, 4, 2);
							while (v4) {
								if (v4->type.s16 != 0xfd) {
									if (v21 == i) {
										goto found;
									}
									v21++;
								}
								v4 = gm_NextEntityQueryMatch();
							}
							goto next_pixel;
						}
						j = 0;
						v7 = (short*) (r + 0x23);
						while (j < 0x40) {
							if (*v7 != -1) {
								v5 = *v7 & 0x7fff;
#if defined(REBREW_GOLD)
								c = *(lpObjektePROT + v5 + v5 * 64);
#else
								c = *(lpObjektePROT + v5 + v5 * 64);
#endif
								if ((c == 2 || c == 6) && v5 != 0xfd) {
									if (v21 == i) {
										goto found2;
									}
									v21++;
								}
							}
							j++;
							v7++;
						}
						goto next_pixel;
					}
					q += 3;
					i++;
				}
				goto next_pixel;
			found2:
				v4 = gm_QueryEntities(*(unsigned int*) (v20 + 0x5d), 1, 0, v5);
			found:
				if (v4 != 0) {
					v13 = gm_GetWareIconId(v4);
					if (v13 != -1) {
#if defined(REBREW_GOLD)
						v6 = d2_CreateElement((*(short*) GROUNDPLAN_VA_1040494 + v14 - 0x7e), (v3 + 0x4c), v13);
#else
						v6 = d2_CreateElement(
							(short) (*(int*) GROUNDPLAN_VA_1040494 + v14 - 0x7e),
							(short) (v3 + 0x4c),
							v13
						);
#endif
						*(int*) (v22 * 4 + GROUNDPLAN_VA_7EA380) = v6;
						v22++;
					}
				}
			next_pixel:
				v12 = *(int*) GROUNDPLAN_VA_774680;
			}
			v3++;
		}
	}
#if defined(REBREW_GOLD)
	if (*(int*) GROUNDPLAN_VA_774684) {
		d2_UnlockSurface(*(int*) GROUNDPLAN_VA_774684);
	}
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3) {
		d2_UnlockSurface(v3);
	}
#else
	d2_UnlockSurface(v12);
#endif
#undef GROUNDPLAN_VA_6A24EC
#undef GROUNDPLAN_VA_6A2519
#undef GROUNDPLAN_VA_774680
#undef GROUNDPLAN_VA_774684
#undef GROUNDPLAN_VA_7746C4
#undef GROUNDPLAN_VA_7746C8
#undef GROUNDPLAN_VA_7EA380
#undef GROUNDPLAN_VA_1015DA0
#undef GROUNDPLAN_VA_1040494
}
