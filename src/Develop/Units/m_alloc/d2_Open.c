#include <stdio.h>
#include <string.h>

extern int g_1015ce0;
extern void** d2_ZOrderStack;
extern char* d2_Controls;
extern char* d2_FileObjTable;
extern char* d2_DirtyRectBuffers;
extern char* d2_RedrawInfo1;
extern char* d2_RedrawInfo2;
extern char* d2_DirtyRects;
extern unsigned int g_14ce798;
extern unsigned int g_14ce79c;
extern int g_67dac0;
extern int g_67dabc;
extern int g_14ce77c;
extern signed char g_67d91c;
extern signed char g_67d91d;
extern int g_67d920;
extern char d2_Windows[];
extern char* d2_OverlaySprites[];
extern int g_1040480;
extern int g_1040484;
extern int g_1040488;
extern int g_104048c;
extern int g_1040494;
extern int d2_ScreenHeight;
extern int d2_Forms[];
extern char d2_RadioGroups[];
extern FILE* g_772564;
extern char g_102d040[];
extern char g_1015da0[];
extern int g_772504;
extern int g_7725b0;
extern char* d2_ExcludedShapeNames;
extern float d2_UiScale;
extern signed char g_772510;
extern int d2_CenterX;
extern int d2_DialogCenterY;
extern int d2_ScreenSurface;
extern void* g_6b5de0;
extern int g_67dab8;
#include "Develop/Units/d2.v1/d2_surface.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
extern char* d2_BlackTexture;
extern int g_67d390;
extern int g_67d394;
extern int d2_DefaultFont;
extern int g_67d39c;
extern int g_67d3a0;
extern int g_67d3a4;
extern int g_67d3a8;
extern int g_67d3ac;
extern int g_67d3b0;
extern int g_67d3b4;
extern int g_14ce860;
extern int g_14ce864;
extern float g_664080;
extern char s_67d474[];
extern char s_67d5c8[];
extern char s_67d5dc[];
extern char s_67d5ec[];
extern char s_67d5fc[];
extern char s_67d604[];
extern char s_67d618[];
extern char s_67d624[];
extern char s_67d638[];
extern char s_67d648[];
extern char s_67d654[];
extern char s_67d67c[];
extern char s_67d684[];
extern char s_67d690[];
extern char s_67d6ac[];
extern char s_67d6d4[];
extern char s_67d6f4[];
extern char s_67d700[];
extern char s_67d718[];
extern char s_67d72c[];
extern char s_67d740[];
extern char s_67d754[];
extern char s_67d760[];
extern char s_67d768[];
extern char s_6750e8[];
extern char s_679070[];

char* __cdecl m_alloc(int size, const char* tag);
int __cdecl ReportClientMessage(const char* text);
int __cdecl d2_FindResourceByName(const char* name);
int __cdecl d2_Show(int idx, char* path);
void __cdecl d2_CreateRenderToSurface(void);
void __cdecl d2_InitQuadVertexBuffer(void);
int __cdecl d2_SetClipRect(int a0, int a1, int a2, int a3);
int __cdecl shp_InitRenderState(int a0, int a1);
int __cdecl d2_CreateSurface(void* info, int kind);
void __cdecl d2_GetSurfaceDesc(int win, char* buf);
int __cdecl d2_LockSurface(int win);
void __cdecl d2_ClearSurface(int win);
void __cdecl d2_UnlockSurface(int win);
void __cdecl d2_WriteSurfacePixel(int x, int y, int r, int g, int b, int win);
void __cdecl d2_SelectFont(int handle);
char* __cdecl d3_LoadTextureWithDefaultTint(char* name, int a1);
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLDTL 0x004700a0 */
/* ADDRESS: GOLDDE 0x004635e0 */
int __cdecl d2_Open(int a0, int a1, int screenHeight, char* a3, char* a4)
{
	char path[0x100];
	char message[0x400];
	char line[0x100];
	char name[0x100];
	char info[0x7c];
	char* p;
	char* q;
	char c;
	int i;
	int j;

	g_1015ce0 = 0;
	d2_ZOrderStack = (void**) m_alloc(d2_ELEMENT_CAPACITY * 4, s_67d768);
	d2_Controls = (char*) m_alloc(d2_ELEMENT_CAPACITY * 0x2f4, s_67d760);
	d2_FileObjTable = (char*) m_alloc(0x2a000, s_67d754);
	d2_DirtyRectBuffers = (char*) m_alloc(d2_ELEMENT_CAPACITY * 0x10, s_67d740);
	d2_RedrawInfo1 = (char*) m_alloc(d2_ELEMENT_CAPACITY * 0x10, s_67d72c);
	d2_RedrawInfo2 = (char*) m_alloc(d2_ELEMENT_CAPACITY * 0x10, s_67d718);
	d2_DirtyRects = (char*) m_alloc(d2_ELEMENT_CAPACITY * 0x14, s_67d700);
	g_67dac0 = g_14ce798;
	if (!(g_14ce798 < g_14ce79c)) {
		g_67dac0 = g_14ce79c;
	}
	g_67dabc = 1;
	g_67d91c = g_14ce77c & 2;
	g_67d91d = g_14ce77c & 0x20;
	g_67d920 = g_14ce798;
	if (!(g_14ce798 < g_14ce79c)) {
		g_67d920 = g_14ce79c;
	}
	d2_CreateRenderToSurface();
	d2_InitQuadVertexBuffer();
	memset(d2_Windows, 0, 0x16c80);
	*(int*) d2_Controls = 0;
	*(int*) d2_FileObjTable = 0;
	*(int*) d2_ZOrderStack = 0;
	memset(&g_1040480, 0, 0x10);
	memset(d2_OverlaySprites, 0, 0x80);
	for (i = 0; i < 0x30; i++) {
		*(int*) ((int) &d2_Forms + i * 0x2bc) = i;
	}
	for (i = 0; i < 0x60; i++) {
		*(int*) (d2_Windows + i * 0x3cc) = i;
	}
	for (i = 0; i < d2_ELEMENT_CAPACITY; i++) {
		*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[i]) = i;
	}
	if (g_772564) {
		return 0;
	}
	sprintf(path, s_67d6f4, a3, a4);
	i = 0;
	do {
		c = path[i];
		g_102d040[i] = c;
		i++;
	} while (c);
	i = 0;
	do {
		c = path[i];
		g_1015da0[i] = c;
		i++;
	} while (c);
	p = strrchr(g_1015da0, '\\');
	if (p) {
		p[1] = 0;
	}
	g_772564 = fopen(path, s_6750e8);
	if (g_772564 == 0) {
		sprintf(message, s_67d6d4, path);
		return 0;
	}
	fread(&g_772504, 4, 1, g_772564);
	if (0x800 < g_772504) {
		fclose(g_772564);
		ReportClientMessage(s_67d6ac);
		return 0;
	}
	for (i = 0; i < g_772504; i++) {
		fread(d2_FileObjTable + i * 0x54, 0x54, 1, g_772564);
	}
	fclose(g_772564);
	sprintf(path, s_67d690, a3);
	g_772564 = fopen(path, s_679070);
	if (g_772564) {
		g_7725b0 = 0;
		fseek(g_772564, 0, 0);
		do {
			for (i = 0; i < 0x18; i++) {
				((int*) line)[i] = 0;
			}
			fgets(line, 0x60, g_772564);
			q = strchr(line, '"');
			if (q) {
				q++;
				*strchr(q, '"') = 0;
				p = q;
				do {
					c = *p;
					name[p - q] = c;
					p++;
				} while (c);
				g_7725b0++;
			}
		} while (!(*(unsigned char*) ((char*) g_772564 + 0xc) & 0x10));
		d2_ExcludedShapeNames = m_alloc(g_7725b0 * 0x30, s_67d684);
		fseek(g_772564, 0, 0);
		g_7725b0 = 0;
		do {
			for (i = 0; i < 0x18; i++) {
				((int*) line)[i] = 0;
			}
			fgets(line, 0x60, g_772564);
			q = strchr(line, '"');
			if (q) {
				q++;
				*strchr(q, '"') = 0;
				p = q;
				do {
					c = *p;
					name[p - q] = c;
					p++;
				} while (c);
				p = name;
				q = d2_ExcludedShapeNames + g_7725b0 * 0x30;
				g_7725b0++;
				do {
					c = *p++;
					*q++ = c;
				} while (c);
			}
		} while (!(*(unsigned char*) ((char*) g_772564 + 0xc) & 0x10));
		fclose(g_772564);
	}
	shp_InitRenderState(0, 1);
	for (i = 0; i < g_772504; i++) {
		if ((*(unsigned char*) (d2_FileObjTable + i * 0x54 + 0x44) & 1) && *(int*) (d2_FileObjTable + i * 0x54 + 0x38)) {
			d2_Show(i, 0);
		}
	}
	d2_UiScale = (float) a1 * g_664080;
	if (a1 == 0x320) {
		g_772510 = 0;
	} else if (a1 == 0x400) {
		g_772510 = 1;
	} else if (a1 == 0x480) {
		g_772510 = 2;
	}
	g_1040494 = a1;
	g_1015ce0 = a0;
	d2_ScreenHeight = screenHeight;
	d2_SetClipRect(0, 0, a1, screenHeight);
	d2_CenterX = (unsigned int) g_14ce860 >> 1;
	d2_DialogCenterY = (unsigned int) g_14ce864 >> 1;
	for (i = 0; i < 0x17; i++) {
		((int*) info)[i] = 0;
	}
	d2_ScreenSurface = 0;
	*(int*) (info + 4) = g_14ce860;
	*(int*) (info + 8) = g_14ce864;
	(*(void (__stdcall**) (void*, int, int, void*)) (*(char**) g_6b5de0 + 0x40))(g_6b5de0, 0, 0, info + 0x24);
	d2_ScreenSurface = d2_CreateSurface(info, 4);
	if (!d2_ScreenSurface) {
		return 0;
	}
	d2_GetSurfaceDesc(d2_ScreenSurface, info + 0x5c);
	if (d2_LockSurface(d2_ScreenSurface)) {
		d2_ClearSurface(d2_ScreenSurface);
		d2_UnlockSurface(d2_ScreenSurface);
	}
	for (i = 0; i < 0x17; i++) {
		((int*) info)[i] = 0;
	}
	*(int*) (info + 4) = 0x20;
	*(int*) (info + 8) = 0x20;
	*(int*) (info + 0x28) = g_67dab8;
	d2_WhiteSurface = (D2_SURFACE*) d2_CreateSurface(info, 2);
	if (!d2_WhiteSurface) {
		return 0;
	}
	d2_LockSurface((int) d2_WhiteSurface);
	for (i = 0; i < 0x20; i++) {
		for (j = 0; j < 0x20; j++) {
			d2_WriteSurfacePixel(j, i, 0xff, 0xff, 0xff, (int) d2_WhiteSurface);
		}
	}
	d2_UnlockSurface((int) d2_WhiteSurface);
	d2_SelectFont(d2_FindResourceByName(s_67d474));
	d2_BlackTexture = d3_LoadTextureWithDefaultTint(s_67d67c, 0);
	if (d2_BlackTexture == 0) {
		ReportClientMessage(s_67d654);
	}
	g_67d390 = d2_FindResourceByName(s_67d648);
	g_67d394 = d2_FindResourceByName(s_67d638);
	d2_DefaultFont = d2_FindResourceByName(s_67d474);
	g_67d39c = d2_FindResourceByName(s_67d624);
	g_67d3a0 = d2_FindResourceByName(s_67d618);
	g_67d3a4 = d2_FindResourceByName(s_67d604);
	g_67d3a8 = d2_FindResourceByName(s_67d5fc);
	g_67d3ac = d2_FindResourceByName(s_67d5ec);
	g_67d3b0 = d2_FindResourceByName(s_67d5dc);
	g_67d3b4 = d2_FindResourceByName(s_67d5c8);
	return 1;
}
