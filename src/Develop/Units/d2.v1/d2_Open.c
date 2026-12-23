#include <stdio.h>
#include <string.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d2_DefaultFontId;

void ReportMessage(const char* text);
int d2_FindResourceByName(const char* name);
void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_CreateSurface(int* descriptor, int flags);
int d2_LockSurface(char* surface);
int d2_ClearSurface(char* surface);
int d2_UnlockSurface(void* surface);
int d2_SelectFont(int id);
SCENE_RESOURCE* d3_CreateSceneResource(const char* name, unsigned char flag);

#include "Develop/Units/d2.v1/gold_window.h"
extern int d2_MainHwnd;
extern void** d2_ZOrderStack;
extern void* g_6ed994;
extern void* g_6ed998;
extern void* d2_RedrawInfo2;
extern void* d2_DirtyRects;
extern GuiObj d2_Forms[];
extern int g_5fe720;
extern int g_14635a4;
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern char d2_ResourceBaseDir[];
extern int d2_ResourceCount;
extern signed char d2_ResourceResolutionTier;
extern float d2_UiCenterScale;
extern int d2_ScreenHalfWidth;
extern int d2_ScreenHalfHeight;
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern int g_631208;
extern int g_631210;
extern int g_6ed928;
extern char* d2_GoldUiDrawingSurface;
extern int g_6ed930;
extern char* d2_BlackTexture;
extern int d2_WinIconsResourceId;
extern int d2_SliderInputResourceId;
extern int d2_ButtonPulldownResourceId;
extern int d2_WinBorderResourceId;
extern int d2_WinBorderPergaResourceId;
extern int d2_MiscResourceId;
extern int d2_MouseCursorResourceId;
extern int d2_ExtraSymbolsResourceId;
extern int d2_HeadlineGoldBigResourceId;

#define OPEN_FONT "_FONT"
#else
extern int d2_MainHwnd;
extern void** d2_ZOrderStack;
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
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d2.v1/d2_window_view.h"

extern int d2_Forms[];
extern FILE* d2_ResourceFile;
extern char d2_ResourceFilePath[];
extern char d2_ResourceBaseDir[];
extern int d2_ResourceCount;
extern int d2_ExcludedShapeCount;
extern char* d2_ExcludedShapeNames;
extern signed char d2_ResourceResolutionTier;
extern void* d3_Direct3DDevice8;
extern int d2_DefaultShapeSurfaceFmt;
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_surface.h"
extern char* d2_BlackTexture;
extern int d2_WinIconsResourceId;
extern int d2_SliderInputResourceId;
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

char* m_alloc(int size, const char* tag);
int ReportMessage(const char* text);
int d2_FindResourceByName(const char* name);
int d2_Show(int idx, char* path);
void d2_InitQuadVertexBuffer(void);
int d2_SetClipRect(int left, int top, int right, int bottom);
int shp_InitRenderState(int windowHandle, int screenWidth);
int d2_CreateSurface(void* info, int kind);
void d2_GetSurfaceDesc(int win, char* buf);
int d2_LockSurface(int win);
void d2_ClearSurface(int win);
void d2_UnlockSurface(int win);
void d2_WriteSurfacePixel(int x, int y, int r, int g, int b, int win);
void d2_SelectFont(int handle);
char* d3_LoadTextureWithDefaultTint(char* name, int force_full_resolution);
#include "Develop/Units/d2.v1/d2_gui.h"
#endif

extern char str_MOUSE_CURSOR[];
extern int d2_DirtyMinY;
/* ADDRESS: GOLD 0x00473c00 */
/* ADDRESS: GOLDTL 0x004700a0 */
/* ADDRESS: GOLDDETL 0x004635e0 */
/* ADDRESS: GOLDDE 0x00473c10 */
int d2_Open(int windowHandle, int screenWidth, int screenHeight, char* projectName, char* resourceSubpath)
{
#if defined(REBREW_GOLD)
	char path[0x100];
	int descriptor[0x40 / sizeof(int)];
	int screen_info[0x7c / sizeof(int)];
	int temporary_info[0x7c / sizeof(int)];
	char* separator;
	int i;
	int j;
	char c;

	d2_MainHwnd = 0;
	d2_ZOrderStack = m_alloc(0xc00, "d2:zorder");
	d2_Controls = m_alloc(0x8c400, "d2:obj");
	d2_FileObjTable = m_alloc(0x2a000, "d2:fileobj");
	g_6ed994 = m_alloc(0x3000, "d2:d2_RedrawInfo0");
	g_6ed998 = m_alloc(0x3000, "d2:d2_RedrawInfo1");
	d2_RedrawInfo2 = m_alloc(0x3000, "d2:d2_RedrawInfo2");
	d2_DirtyRects = m_alloc(0x3c00, "d2:RedrawInfoVirtual");
	memset(d2_Windows, 0, 0x16980);
	*(int*) d2_Controls = 0;
	*(int*) d2_FileObjTable = 0;
	d2_ZOrderStack[0] = 0;
	memset(&d2_DirtyMaxX, 0, 0x10);
	memset(d2_OverlaySprites, 0, 0x80);
	for (i = 0; i < 0x30; i++) {
		*(int*) &d2_Forms[i] = i;
	}
	for (i = 0; i < 0x60; i++) {
		*(int*) &d2_Windows[i] = i;
	}
	for (i = 0; i < 0x300; i++) {
		((D2_CONTROL_GOLD*) d2_Controls)[i].value_000 = i;
	}
	g_5fe720 = g_14635a4;
	if (d2_ResourceFile) {
		return 0;
	}
	sprintf(path, "%sgfx\\%s", projectName, resourceSubpath);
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
	separator = strrchr(d2_ResourceBaseDir, '\\');
	if (separator) {
		separator[1] = 0;
	}
	d2_ResourceFile = fopen(path, "rb");
	if (d2_ResourceFile == 0) {
		return 0;
	}
	fread(&d2_ResourceCount, 4, 1, d2_ResourceFile);
	if (d2_ResourceCount > 0x800) {
		fclose(d2_ResourceFile);
		ReportMessage("d2_Open:Too many Objects in GFX-File...");
		return 0;
	}
	for (i = 0; i < d2_ResourceCount; i++) {
		fread(d2_FileObjTable + i * 0x54, 0x54, 1, d2_ResourceFile);
	}
	fclose(d2_ResourceFile);
	shp_InitRenderState(0, 1);
	for (i = 0; i < d2_ResourceCount; i++) {
		if ((*(unsigned char*) (d2_FileObjTable + i * 0x54 + 0x44) & 1) &&
			*(int*) (d2_FileObjTable + i * 0x54 + 0x38)) {
			d2_Show(i, 0);
		}
	}
	d2_UiCenterScale = (float) screenWidth * 0.00125f;
	if (screenWidth == 0x320) {
		d2_ResourceResolutionTier = 0;
	}
	else if (screenWidth == 0x400) {
		d2_ResourceResolutionTier = 1;
	}
	else if (screenWidth == 0x480) {
		d2_ResourceResolutionTier = 2;
	}
	d2_MainHwnd = windowHandle;
	d2_ScreenHeight = screenHeight;
	d2_ViewportWidth = screenWidth;
	d2_SetClipRect(0, 0, screenWidth, screenHeight);

	d2_ScreenHalfWidth = d3_ScreenWidth / 2;
	d2_ScreenHalfHeight = d3_ScreenHeight / 2;
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = d3_ScreenWidth;
	descriptor[2] = d3_ScreenHeight;
	d2_GoldUiDrawingSurface = (char*) d2_CreateSurface(descriptor, 0xb);
	if (d2_GoldUiDrawingSurface == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = 0x100;
	descriptor[2] = 0x100;
	g_6ed930 = d2_CreateSurface(descriptor, 3);
	if (g_6ed930 == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = d3_ScreenWidth;
	descriptor[2] = d3_ScreenHeight;
	descriptor[8] = g_631208;
	d2_ScreenSurface = d2_CreateSurface(descriptor, 4);
	if (d2_ScreenSurface == 0) {
		return 0;
	}
	memset(descriptor, 0, sizeof(descriptor));
	descriptor[1] = d3_ScreenWidth;
	descriptor[2] = d3_ScreenHeight;
	descriptor[8] = g_631210;
	g_6ed928 = d2_CreateSurface(descriptor, 6);
	if (g_6ed928 == 0) {
		return 0;
	}
	d2_QuerySurfaceDesc((char*) d2_ScreenSurface, screen_info);
	d2_QuerySurfaceDesc(d2_GoldUiDrawingSurface, temporary_info);
	if (d2_LockSurface((char*) d2_ScreenSurface)) {
		d2_ClearSurface((char*) d2_ScreenSurface);
		d2_UnlockSurface((void*) d2_ScreenSurface);
	}
	d2_SelectFont(d2_FindResourceByName(OPEN_FONT));
	d2_BlackTexture = (char*) d3_CreateSceneResource("BLACK", 0);
	if (d2_BlackTexture == 0) {
		ReportMessage("d2_Open: Could not init transparency...");
	}
	d2_WinIconsResourceId = d2_FindResourceByName("_WIN_ICONS");
	d2_SliderInputResourceId = d2_FindResourceByName("_SLIDER_INPUT");
	d2_DefaultFontId = d2_FindResourceByName(OPEN_FONT);
	d2_ButtonPulldownResourceId = d2_FindResourceByName("_BUTTON_PULLDOWN");
	d2_WinBorderResourceId = d2_FindResourceByName("_WIN_BORDER");
	d2_WinBorderPergaResourceId = d2_FindResourceByName("_WIN_BORDER_PERGA");
	d2_MiscResourceId = d2_FindResourceByName("_MISC");
	d2_MouseCursorResourceId = d2_FindResourceByName(((const char*) str_MOUSE_CURSOR));
	j = d2_FindResourceByName("_EXTRA_SYMBOLS");
	d2_ExtraSymbolsResourceId = j;
	d2_HeadlineGoldBigResourceId = d2_FindResourceByName("_TEXT_CURSOR");
	if (d2_HeadlineGoldBigResourceId == -1) {
		d2_HeadlineGoldBigResourceId = j + 8;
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
		*(int*) ((char*) d2_Windows + i * 0x3cc) = i;
	}
	for (i = 0; i < d2_ELEMENT_CAPACITY; i++) {
		*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[i]) = i;
	}
	if (d2_ResourceFile) {
		return 0;
	}
	sprintf(path, s_67d6f4, projectName, resourceSubpath);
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
		ReportMessage(s_67d6ac);
		return 0;
	}
	for (i = 0; i < d2_ResourceCount; i++) {
		fread(d2_FileObjTable + i * 0x54, 0x54, 1, d2_ResourceFile);
	}
	fclose(d2_ResourceFile);
	sprintf(path, s_67d690, projectName);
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
		if ((*(unsigned char*) (d2_FileObjTable + i * 0x54 + 0x44) & 1) &&
			*(int*) (d2_FileObjTable + i * 0x54 + 0x38)) {
			d2_Show(i, 0);
		}
	}
	d2_UiScale = (float) screenWidth * flt_0_00125;
	if (screenWidth == 0x320) {
		d2_ResourceResolutionTier = 0;
	}
	else if (screenWidth == 0x400) {
		d2_ResourceResolutionTier = 1;
	}
	else if (screenWidth == 0x480) {
		d2_ResourceResolutionTier = 2;
	}
	d2_ViewportWidth = screenWidth;
	d2_MainHwnd = windowHandle;
	d2_ScreenHeight = screenHeight;
	d2_SetClipRect(0, 0, screenWidth, screenHeight);
	d2_CenterX = (unsigned int) d3_ScreenWidth >> 1;
	d2_DialogCenterY = (unsigned int) d3_ScreenHeight >> 1;
	for (i = 0; i < 0x17; i++) {
		((int*) info)[i] = 0;
	}
	d2_ScreenSurface = 0;
	*(int*) (info + 4) = d3_ScreenWidth;
	*(int*) (info + 8) = d3_ScreenHeight;
	(*(void(__stdcall**)(void*, int, int, void*))(*(char**) d3_Direct3DDevice8 + 0x40))(
		d3_Direct3DDevice8,
		0,
		0,
		info + 0x24
	);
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
		ReportMessage(s_67d654);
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
