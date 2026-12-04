#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char* lpGebaeudePROT;
extern char* lpObjektePROT;
extern int g_1040494;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
void __cdecl d2_ReleaseSurface(int);
void __cdecl d2_LockSurface(int);
void __cdecl d2_UnlockSurface(int);
int __cdecl d2_LoadBmp24Surface(char*);
char* __cdecl fcn_00475000(char*);
int __cdecl gm_GetBuildingTypeCategory(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl d2_LoadBmp24Surface(char*);
int __cdecl d2_CompareRgb(void*, void*);
void __cdecl d2_ReadSurfacePixel(int, int, int, void*);
#if defined(REBREW_GOLD)
int __cdecl d2_WriteSurfacePixel(int, int, unsigned char, unsigned char, unsigned char, int);
#endif
int __cdecl gm_GetWareIconId(void*);
#if defined(REBREW_GOLD)
int __cdecl d2_CreateElement(short, short, int);
#else
int __cdecl d2_CreateElement(int, int, int);
#endif
int __cdecl sprintf(char*, const char*, ...);
char* __cdecl strrchr(const char*, int);

/* ADDRESS: GOLDTL 0x00527540 */
/* ADDRESS: GOLDDE 0x00510750 */
void __cdecl d2_LoadBuildingGroundplan(void)
{
#if defined(REBREW_GOLD)
#define GROUNDPLAN_VA_6A24EC 0x62379c
#define GROUNDPLAN_VA_6A2519 0x6237c9
#define GROUNDPLAN_VA_774680 0x6f22c4
#define GROUNDPLAN_VA_774684 0x6f22c8
#define GROUNDPLAN_VA_7746C4 0x6f2308
#define GROUNDPLAN_VA_7746C8 0x6f230c
#define GROUNDPLAN_VA_7EA380 0x7662e0
#define GROUNDPLAN_VA_1015DA0 0xf8ef80
#define GROUNDPLAN_VA_1040494 0xfb9072
#elif defined(REBREW_GOLDDE)
#define GROUNDPLAN_VA_6A24EC 0x64ca24
#define GROUNDPLAN_VA_6A2519 0x64ca51
#define GROUNDPLAN_VA_774680 0x71d79c
#define GROUNDPLAN_VA_774684 0x71d7a0
#define GROUNDPLAN_VA_7746C4 0x71d7e0
#define GROUNDPLAN_VA_7746C8 0x71d7e4
#define GROUNDPLAN_VA_7EA380 0x7924a0
#define GROUNDPLAN_VA_1015DA0 0xfbb200
#define GROUNDPLAN_VA_1040494 0xfe58f4
#define lpGebaeudePROT (*(char**) 0x8100f0)
#define lpObjektePROT (*(char**) 0x946cb0)
#else
#define GROUNDPLAN_VA_6A24EC 0x6a24ec
#define GROUNDPLAN_VA_6A2519 0x6a2519
#define GROUNDPLAN_VA_774680 0x774680
#define GROUNDPLAN_VA_774684 0x774684
#define GROUNDPLAN_VA_7746C4 0x7746c4
#define GROUNDPLAN_VA_7746C8 0x7746c8
#define GROUNDPLAN_VA_7EA380 0x7ea380
#define GROUNDPLAN_VA_1015DA0 0x1015da0
#define GROUNDPLAN_VA_1040494 0x1040494
#endif
	char buf[256];
	char key[4];
	char white[3];
	char* prefix;
	char* p;
	char* q;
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

	white[0] = (char) 0xff;
	white[1] = (char) 0xff;
	white[2] = (char) 0xff;
	prefix = (char*) GROUNDPLAN_VA_1015DA0;
	v3 = 0;
	c = 0;

	v22 = 0;
	v19 = 0;
	v21 = 0;
	v13 = 0;
	v8 = *(int*) GROUNDPLAN_VA_7746C4 ? (unsigned char*) *(int*) GROUNDPLAN_VA_7746C4 : (unsigned char*) *(int*) GROUNDPLAN_VA_7746C8;
	v20 = v8;
#if defined(REBREW_GOLD)
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3) {
		d2_ReleaseSurface(v3);
		*(int*) GROUNDPLAN_VA_774680 = 0;
	}
#else
	if (*(int*) GROUNDPLAN_VA_774680) {
		d2_ReleaseSurface(*(int*) GROUNDPLAN_VA_774680);
		*(int*) GROUNDPLAN_VA_774680 = 0;
	}
	if (*(int*) GROUNDPLAN_VA_774684) {
		d2_ReleaseSurface(*(int*) GROUNDPLAN_VA_774684);
		*(int*) GROUNDPLAN_VA_774684 = 0;
	}
#endif
	q = (char*) (((char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(unsigned int) *v8]));
	p = q + 1;
	r = q;
	sprintf(buf, "%sbmp\\groundplans\\riss_%s.bmp", prefix, p);
	*(int*) GROUNDPLAN_VA_774680 = d2_LoadBmp24Surface(buf);
	if (*(int*) GROUNDPLAN_VA_774680)
		goto have_image;
	v3 = gm_GetBuildingTypeCategory(*v8);
	if (v3 == 1) {
		if (*q == 0x16)
			sprintf(buf, "%sbmp\\groundplans\\riss_wirtshaus.bmp", prefix);
		else if (*q == 0x0e)
			sprintf(buf, "%sbmp\\groundplans\\riss_parfuemerie.bmp", prefix);
		else if (*q == 8)
			sprintf(buf, "%sbmp\\groundplans\\riss_tinkturei.bmp", prefix);
		else {
			sprintf(buf, "%sbmp\\groundplans\\riss_%s.bmp", prefix, p);
			*(int*) GROUNDPLAN_VA_774680 = d2_LoadBmp24Surface(buf);
			if (*(int*) GROUNDPLAN_VA_774680)
				goto have_image;
			sprintf(buf, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", prefix);
		}
		goto have_image;
	} else if (v3 == 3) {
		if (*q == 0x0f)
			sprintf(buf, "%sbmp\\groundplans\\riss_rathaus.bmp", prefix);
		else if (*q == 0x01)
			sprintf(buf, "%sbmp\\groundplans\\Riss_Arbeiterunterkunft.bmp", prefix);
		goto have_image;
	} else if (v3 == 5)
		sprintf(buf, "%sbmp\\groundplans\\riss_zunfthaus.bmp", prefix);
	else {
		if (*q == 0x05)
			sprintf(buf, "%sbmp\\groundplans\\riss_geldleihe.bmp", prefix);
		else if (*q == 0x09)
			sprintf(buf, "%sbmp\\groundplans\\riss_lagerhaus.bmp", prefix);
		else if (*q == 0x07)
			sprintf(buf, "%sbmp\\groundplans\\riss_kirche.bmp", prefix);
		else if (*q == 0x13)
			sprintf(buf, "%sbmp\\groundplans\\riss_stadtwache.bmp", prefix);
		else {
			sprintf(buf, "%sbmp\\groundplans\\riss_%s.bmp", prefix, p);
			v3 = d2_LoadBmp24Surface(buf);
			*(int*) GROUNDPLAN_VA_774680 = v3;
			if (v3)
				goto have_image;
			sprintf(buf, "%sbmp\\groundplans\\riss_handwerksbetrieb.bmp", prefix);
		}
	}
have_image:
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (!v3) {
		v3 = d2_LoadBmp24Surface(buf);
		*(int*) GROUNDPLAN_VA_774680 = v3;
		if (!v3)
			return;
	}
#if defined(REBREW_GOLD)
	d2_LockSurface(v3);
	d2_LockSurface(*(int*) GROUNDPLAN_VA_774684);
	v3 = *(int*) GROUNDPLAN_VA_774680;
	for (v14 = 0; v14 < *(int*) (v3 + 8); v14++) {
		for (i = 0; i < *(int*) (v3 + 4); i++) {
			d2_ReadSurfacePixel(i, v14, v3, key);
			d2_WriteSurfacePixel(i, v14, (unsigned char) key[0], (unsigned char) key[1], (unsigned char) key[2], *(int*) GROUNDPLAN_VA_774684);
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
	if (*(int*) GROUNDPLAN_VA_774680) {
		d2_ReleaseSurface(*(int*) GROUNDPLAN_VA_774680);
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
	if (!v12)
		return;
#endif
	if (v12) {
	while (1) {
		if (v3 >= *(int*) (v12 + 8))
			break;
		for (v14 = 0; v14 < *(int*) (v12 + 4); v14++) {
			d2_ReadSurfacePixel(v14, v3, v12, key);
			if (d2_CompareRgb(key, white))
				goto next_pixel;
			d2_ReadSurfacePixel(v14 + 1, v3, *(int*) GROUNDPLAN_VA_774680, key);
			for (i = 0, q = (char*) GROUNDPLAN_VA_6A24EC; q < (char*) GROUNDPLAN_VA_6A2519; q += 3, i++) {
				if (!d2_CompareRgb(key, q)) {
					if (i >= 0xf)
						goto next_pixel;
					v21 = 0;
					if (*r == 2) {
						v4 = gm_QueryEntities(*(unsigned int*) (v20 + 0x5d), 1, 4, 2);
						while (v4) {
							if (v4->type.s16 != 0xfd) {
								if (v21 == i)
									goto found;
								v21++;
							}
							v4 = gm_NextEntityQueryMatch();
						}
						goto next_pixel;
					}
					v7 = (short*) (r + 0x23);
					for (j = 0; j < 0x40; j++) {
						if (*v7 != -1) {
							v5 = *v7 & 0x7fff;
#if defined(REBREW_GOLD)
							c = *(lpObjektePROT + v5 * 64 + v5);
#else
							c = *(char*) (((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[v5]));
#endif
							if ((c == 2 || c == 6) && v5 != 0xfd) {
								if (v21 == i)
									goto found2;
								v21++;
							}
						}
						v7++;
					}
					goto next_pixel;
				}
			}
			goto next_pixel;
found2:
			v4 = gm_QueryEntities(*(unsigned int*) (v20 + 0x5d), 1, 0, v5);
found:
			if (v4 != 0) {
				v13 = gm_GetWareIconId(v4);
				if (v13 != -1) {
#if defined(REBREW_GOLD)
					v6 = d2_CreateElement((short) (*(short*) GROUNDPLAN_VA_1040494 + v14 - 0x7e),
						(short) (v3 + 0x4c), v13);
#else
					v6 = d2_CreateElement((short) (*(int*) GROUNDPLAN_VA_1040494 + v14 - 0x7e),
						(short) (v3 + 0x4c), v13);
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
	if (*(int*) GROUNDPLAN_VA_774684)
		d2_UnlockSurface(*(int*) GROUNDPLAN_VA_774684);
	v3 = *(int*) GROUNDPLAN_VA_774680;
	if (v3)
		d2_UnlockSurface(v3);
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
#if defined(REBREW_GOLDDE)
#undef lpGebaeudePROT
#undef lpObjektePROT
#endif
}
