#include <stdio.h>
#include <string.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"

void __cdecl ReportClientMessage(const char* text);
int __cdecl d2_FindResourceByName(const char* name);
void __cdecl d2_SetClipRect(int x, int y, int w, int h);
int __cdecl gfx_CreateSurface(int* descriptor, int flags);
int __cdecl d2_QuerySurfaceDesc(char* surface, int* out);
int __cdecl d2_LockSurface(char* surface);
int __cdecl d2_ClearSurface(char* surface);
int __cdecl d3_UnlockSurfaceHandle(void* surface);
int __cdecl d2_SetCurrentFont(int id);
SCENE_RESOURCE* __cdecl d3_CreateSceneResource(const char* name, unsigned char flag);

#define OPEN_Z_ORDER (*(void***) 0x6ed964)
#define OPEN_RESOURCES (*(char**) 0x6ed918)
#define OPEN_RESOURCE_COUNT (*(int*) 0x6ed91c)
#define OPEN_RESOURCE_FILE (*(FILE**) 0x6ed988)
#define OPEN_SHAPE_ROOT ((char*) 0xf8ef80)
#define OPEN_SCREEN_WIDTH (*(int*) 0x1463594)
#define OPEN_SCREEN_HEIGHT (*(int*) 0x1463598)
#define OPEN_MAIN_SURFACE (*(char**) 0x6ed924)
#define OPEN_TEMP_SURFACE (*(char**) 0x6ed92c)
#define OPEN_FONT ((const char*) 0x5fe800)
#else
extern int d2_MainHwnd;
extern void** d2_ZOrderStack;
extern char* d2_Controls;
extern char* d2_FileObjTable;
extern char* d2_DirtyRectBuffers;
extern char* d2_RedrawInfo1;
extern char* d2_RedrawInfo2;
extern char* d2_DirtyRects;
extern unsigned int d3_MaxTextureWidth;
extern unsigned int d3_CapsMaxTextureDim;
extern int d2_MaxTextureSize;
extern int d2_UseDxt5Textures;
extern int g_14ce77c;
extern signed char d2_CreateSurfFlagBit1;
extern signed char d2_CreateSurfFlagBit5;
extern int d2_MaxBmpTextureSize;
extern char d2_Windows[];
extern char* d2_OverlaySprites[];
extern int d2_DirtyMaxX;
extern int d2_DirtyMaxY;
extern int d2_DirtyMinX;
extern int d2_DirtyMinY;
extern int d2_ViewportWidth;
extern int d2_ScreenHeight;
extern int d2_Forms[];
extern char d2_RadioGroups[];
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern char d2_ResourceBaseDir[];
extern int d2_ResourceCount;
extern int d2_ExcludedShapeCount;
extern char* d2_ExcludedShapeNames;
extern float d2_UiScale;
extern signed char d2_ResourceResolutionTier;
extern int d2_CenterX;
extern int d2_DialogCenterY;
extern int d2_ScreenSurface;
extern void* d3_Direct3DDevice8;
extern int d2_DefaultShapeSurfaceFmt;
#include "Develop/Units/d2.v1/d2_surface.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
extern char* d2_BlackTexture;
extern int d2_WinIconsResourceId;
extern int d2_SliderInputResourceId;
extern int d2_DefaultFont;
extern int d2_ButtonPulldownResourceId;
extern int d2_WinBorderResourceId;
extern int d2_WinBorderPergaResourceId;
extern int d2_MiscResourceId;
extern int d2_MouseCursorResourceId;
extern int d2_ExtraSymbolsResourceId;
extern int d2_HeadlineGoldBigResourceId;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern float flt_0_00125;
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
#endif

/* ADDRESS: GOLDTL 0x004700a0 */
/* ADDRESS: GOLDDE 0x004635e0 */
int __cdecl d2_Open(int a0, int a1, int screenHeight, char* a3, char* a4)
{
#if defined(REBREW_GOLD)
	char path[0x100];
	int descriptor[0x40 / sizeof(int)];
	int screen_info[0x7c / sizeof(int)];
	int temporary_info[0x7c / sizeof(int)];
	char* entry;
	char* separator;
	int i;

	*(int*) 0xf8eee0 = 0;
	OPEN_Z_ORDER = m_alloc(0xc00, (const char*) 0x5feabc);
	d2_Controls = m_alloc(0x8c400, (const char*) 0x5feab4);
	OPEN_RESOURCES = m_alloc(0x2a000, (const char*) 0x5feaa8);
	*(void**) 0x6ed994 = m_alloc(0x3000, (const char*) 0x5fea94);
	*(void**) 0x6ed998 = m_alloc(0x3000, (const char*) 0x5fea80);
	*(void**) 0x6ed99c = m_alloc(0x3000, (const char*) 0x5fea6c);
	*(void**) 0x6ed9a0 = m_alloc(0x3c00, (const char*) 0x5fea54);
	memset((void*) 0xf8f120, 0, 0x16980);
	*(int*) d2_Controls = 0;
	*(int*) OPEN_RESOURCES = 0;
	OPEN_Z_ORDER[0] = 0;
	*(int*) 0xfb9060 = 0;
	*(int*) 0xfb9064 = 0;
	*(int*) 0xfb9068 = 0;
	memset((void*) 0xf8f0a0, 0, 0x80);
	*(int*) 0xfb906c = 0;
	for (i = 0; i < 0x30; i++) {
		*(int*) (0xfb1020 + i * 0x2ac) = i;
	}
	for (i = 0; i < 0x60; i++) {
		*(int*) (0xf8f120 + i * 0x3c4) = i;
	}
	for (i = 0; i < 0x300; i++) {
		((D2_CONTROL_GOLD*) d2_Controls)[i].value_000 = i;
	}
	*(int*) 0x5fe720 = *(int*) 0x14635a4;
	if (OPEN_RESOURCE_FILE) {
		return 0;
	}
	sprintf(path, (const char*) 0x5fea48, a3, a4);
	strcpy((char*) 0xfa5f20, path);
	strcpy(OPEN_SHAPE_ROOT, path);
	separator = strrchr(OPEN_SHAPE_ROOT, '\\');
	if (separator) {
		separator[1] = 0;
	}
	OPEN_RESOURCE_FILE = fopen(path, (const char*) 0x5f1084);
	if (OPEN_RESOURCE_FILE == 0) {
		return 0;
	}
	fread(&OPEN_RESOURCE_COUNT, 4, 1, OPEN_RESOURCE_FILE);
	if (OPEN_RESOURCE_COUNT > 0x800) {
		fclose(OPEN_RESOURCE_FILE);
		ReportClientMessage((const char*) 0x5fea20);
		return 0;
	}
	for (i = 0; i < OPEN_RESOURCE_COUNT; i++) {
		fread(OPEN_RESOURCES + i * 0x54, 0x54, 1, OPEN_RESOURCE_FILE);
	}
	fclose(OPEN_RESOURCE_FILE);
	((void (__cdecl *)(int, int)) 0x479de0)(0, 1);
	for (i = 0; i < OPEN_RESOURCE_COUNT; i++) {
		entry = OPEN_RESOURCES + i * 0x54;
		if ((entry[0x44] & 1) && *(int*) (entry + 0x38)) {
			((int (__cdecl *)(int, char*)) 0x4688f0)(i, 0);
		}
	}
	*(float*) 0x5fe708 = (float) a1 * *(const float*) 0x5ece38;
	if (a1 == 0x320) {
		*(unsigned char*) 0x6ed934 = 0;
	} else if (a1 == 0x400) {
		*(unsigned char*) 0x6ed934 = 1;
	} else if (a1 == 0x480) {
		*(unsigned char*) 0x6ed934 = 2;
	}
	*(int*) 0xf8eee0 = a0;
	d2_ScreenHeight = screenHeight;
	d2_ViewportWidth = a1;
	d2_SetClipRect(0, 0, a1, screenHeight);

	*(int*) 0xf8f08c = OPEN_SCREEN_HEIGHT / 2;
	*(int*) 0xf8f088 = OPEN_SCREEN_WIDTH / 2;
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = OPEN_SCREEN_HEIGHT;
	descriptor[2] = OPEN_SCREEN_WIDTH;
	OPEN_TEMP_SURFACE = (char*) gfx_CreateSurface(descriptor, 0xb);
	if (OPEN_TEMP_SURFACE == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = 0x100;
	descriptor[2] = 0x100;
	*(int*) 0x6ed930 = gfx_CreateSurface(descriptor, 3);
	if (*(int*) 0x6ed930 == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = OPEN_SCREEN_HEIGHT;
	descriptor[2] = OPEN_SCREEN_WIDTH;
	descriptor[10] = *(int*) 0x631208;
	OPEN_MAIN_SURFACE = (char*) gfx_CreateSurface(descriptor, 4);
	if (OPEN_MAIN_SURFACE == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = OPEN_SCREEN_HEIGHT;
	descriptor[2] = OPEN_SCREEN_WIDTH;
	descriptor[10] = *(int*) 0x631210;
	*(int*) 0x6ed928 = gfx_CreateSurface(descriptor, 6);
	if (*(int*) 0x6ed928 == 0) {
		return 0;
	}
	d2_QuerySurfaceDesc(OPEN_MAIN_SURFACE, screen_info);
	d2_QuerySurfaceDesc(OPEN_TEMP_SURFACE, temporary_info);
	if (d2_LockSurface(OPEN_MAIN_SURFACE)) {
		d2_ClearSurface(OPEN_MAIN_SURFACE);
		d3_UnlockSurfaceHandle(OPEN_MAIN_SURFACE);
	}
	d2_SetCurrentFont(d2_FindResourceByName(OPEN_FONT));
	*(SCENE_RESOURCE**) 0x6ed960 = d3_CreateSceneResource((const char*) 0x5fea18, 0);
	if (*(SCENE_RESOURCE**) 0x6ed960 == 0) {
		ReportClientMessage((const char*) 0x5fe9f0);
	}
	*(int*) 0x5fe734 = d2_FindResourceByName((const char*) 0x5fe9e4);
	*(int*) 0x5fe738 = d2_FindResourceByName((const char*) 0x5fe9d4);
	*(int*) 0x5fe73c = d2_FindResourceByName(OPEN_FONT);
	*(int*) 0x5fe740 = d2_FindResourceByName((const char*) 0x5fe9c0);
	*(int*) 0x5fe744 = d2_FindResourceByName((const char*) 0x5fe9b4);
	*(int*) 0x5fe748 = d2_FindResourceByName((const char*) 0x5fe9a0);
	*(int*) 0x5fe74c = d2_FindResourceByName((const char*) 0x5fe998);
	*(int*) 0x5fe750 = d2_FindResourceByName((const char*) 0x5fe988);
	*(int*) 0x5fe754 = d2_FindResourceByName((const char*) 0x5fe978);
	*(int*) 0x5fe758 = d2_FindResourceByName((const char*) 0x5fe968);
	if (*(int*) 0x5fe758 == -1) {
		*(int*) 0x5fe758 = *(int*) 0x5fe754 + 8;
	}
	return 1;
#else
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

	d2_MainHwnd = 0;
	d2_ZOrderStack = (void**) m_alloc(d2_ELEMENT_CAPACITY * 4, s_67d768);
	d2_Controls = m_alloc(d2_ELEMENT_CAPACITY * 0x2f4, s_67d760);
	d2_FileObjTable = m_alloc(0x2a000, s_67d754);
	d2_DirtyRectBuffers = m_alloc(d2_ELEMENT_CAPACITY * 0x10, s_67d740);
	d2_RedrawInfo1 = m_alloc(d2_ELEMENT_CAPACITY * 0x10, s_67d72c);
	d2_RedrawInfo2 = m_alloc(d2_ELEMENT_CAPACITY * 0x10, s_67d718);
	d2_DirtyRects = m_alloc(d2_ELEMENT_CAPACITY * 0x14, s_67d700);
	d2_MaxTextureSize = d3_MaxTextureWidth;
	if (!(d3_MaxTextureWidth < d3_CapsMaxTextureDim)) {
		d2_MaxTextureSize = d3_CapsMaxTextureDim;
	}
	d2_UseDxt5Textures = 1;
	d2_CreateSurfFlagBit1 = g_14ce77c & 2;
	d2_CreateSurfFlagBit5 = g_14ce77c & 0x20;
	d2_MaxBmpTextureSize = d3_MaxTextureWidth;
	if (!(d3_MaxTextureWidth < d3_CapsMaxTextureDim)) {
		d2_MaxBmpTextureSize = d3_CapsMaxTextureDim;
	}
	d2_CreateRenderToSurface();
	d2_InitQuadVertexBuffer();
	memset(d2_Windows, 0, 0x16c80);
	*(int*) d2_Controls = 0;
	*(int*) d2_FileObjTable = 0;
	*(int*) d2_ZOrderStack = 0;
	memset(&d2_DirtyMaxX, 0, 0x10);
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
	if (d2_ResourceFile) {
		return 0;
	}
	sprintf(path, s_67d6f4, a3, a4);
	i = 0;
	do {
		c = path[i];
		d2_ResourceFilePath[i] = c;
		i++;
	} while (c);
	i = 0;
	do {
		c = path[i];
		d2_ResourceBaseDir[i] = c;
		i++;
	} while (c);
	p = strrchr(d2_ResourceBaseDir, '\\');
	if (p) {
		p[1] = 0;
	}
	d2_ResourceFile = fopen(path, s_6750e8);
	if (d2_ResourceFile == 0) {
		sprintf(message, s_67d6d4, path);
		return 0;
	}
	fread(&d2_ResourceCount, 4, 1, d2_ResourceFile);
	if (0x800 < d2_ResourceCount) {
		fclose(d2_ResourceFile);
		ReportClientMessage(s_67d6ac);
		return 0;
	}
	for (i = 0; i < d2_ResourceCount; i++) {
		fread(d2_FileObjTable + i * 0x54, 0x54, 1, d2_ResourceFile);
	}
	fclose(d2_ResourceFile);
	sprintf(path, s_67d690, a3);
	d2_ResourceFile = fopen(path, s_679070);
	if (d2_ResourceFile) {
		d2_ExcludedShapeCount = 0;
		fseek(d2_ResourceFile, 0, 0);
		do {
			for (i = 0; i < 0x18; i++) {
				((int*) line)[i] = 0;
			}
			fgets(line, 0x60, d2_ResourceFile);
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
				d2_ExcludedShapeCount++;
			}
		} while (!(*(unsigned char*) ((char*) d2_ResourceFile + 0xc) & 0x10));
		d2_ExcludedShapeNames = m_alloc(d2_ExcludedShapeCount * 0x30, s_67d684);
		fseek(d2_ResourceFile, 0, 0);
		d2_ExcludedShapeCount = 0;
		do {
			for (i = 0; i < 0x18; i++) {
				((int*) line)[i] = 0;
			}
			fgets(line, 0x60, d2_ResourceFile);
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
				q = d2_ExcludedShapeNames + d2_ExcludedShapeCount * 0x30;
				d2_ExcludedShapeCount++;
				do {
					c = *p++;
					*q++ = c;
				} while (c);
			}
		} while (!(*(unsigned char*) ((char*) d2_ResourceFile + 0xc) & 0x10));
		fclose(d2_ResourceFile);
	}
	shp_InitRenderState(0, 1);
	for (i = 0; i < d2_ResourceCount; i++) {
		if ((*(unsigned char*) (d2_FileObjTable + i * 0x54 + 0x44) & 1) && *(int*) (d2_FileObjTable + i * 0x54 + 0x38)) {
			d2_Show(i, 0);
		}
	}
	d2_UiScale = (float) a1 * flt_0_00125;
	if (a1 == 0x320) {
		d2_ResourceResolutionTier = 0;
	} else if (a1 == 0x400) {
		d2_ResourceResolutionTier = 1;
	} else if (a1 == 0x480) {
		d2_ResourceResolutionTier = 2;
	}
	d2_ViewportWidth = a1;
	d2_MainHwnd = a0;
	d2_ScreenHeight = screenHeight;
	d2_SetClipRect(0, 0, a1, screenHeight);
	d2_CenterX = (unsigned int) d3_ScreenWidth >> 1;
	d2_DialogCenterY = (unsigned int) d3_ScreenHeight >> 1;
	for (i = 0; i < 0x17; i++) {
		((int*) info)[i] = 0;
	}
	d2_ScreenSurface = 0;
	*(int*) (info + 4) = d3_ScreenWidth;
	*(int*) (info + 8) = d3_ScreenHeight;
	(*(void (__stdcall**) (void*, int, int, void*)) (*(char**) d3_Direct3DDevice8 + 0x40))(d3_Direct3DDevice8, 0, 0, info + 0x24);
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
	*(int*) (info + 0x28) = d2_DefaultShapeSurfaceFmt;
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
	d2_WinIconsResourceId = d2_FindResourceByName(s_67d648);
	d2_SliderInputResourceId = d2_FindResourceByName(s_67d638);
	d2_DefaultFont = d2_FindResourceByName(s_67d474);
	d2_ButtonPulldownResourceId = d2_FindResourceByName(s_67d624);
	d2_WinBorderResourceId = d2_FindResourceByName(s_67d618);
	d2_WinBorderPergaResourceId = d2_FindResourceByName(s_67d604);
	d2_MiscResourceId = d2_FindResourceByName(s_67d5fc);
	d2_MouseCursorResourceId = d2_FindResourceByName(s_67d5ec);
	d2_ExtraSymbolsResourceId = d2_FindResourceByName(s_67d5dc);
	d2_HeadlineGoldBigResourceId = d2_FindResourceByName(s_67d5c8);
	return 1;
#endif
}
