#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];
extern int d2_ScreenshotIndex;
extern char main_GfxPath[];
extern char str_sgamedata_screenshots_gilde_04i_bmp[];
extern char* g_14b5f14;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;

void __cdecl d2_ShowStatusBanner(char*);
int __cdecl main_RunFrameLoop(void*, int);
void __stdcall D3DXSaveSurfaceToFileA(char*, int, int, int, int);

#if defined(REBREW_GOLD)
#include <stdio.h>
void* __cdecl m_alloc(int, char*);
void __cdecl m_FreeTracked(void*);
void __cdecl fcn_0041dec0(void);
void __cdecl d2_CopySurface16ToRgb24(int, int, int, int, int, int, int, void*);
void __cdecl fcn_0041e050(void);
void __cdecl nt_InitBroadcastSocket(char*, int, int, void*);
#endif

/* ADDRESS: GOLDDE 0x005780b0 */
/* ADDRESS: GOLD 0x00589e90 */
void __cdecl d2_SaveScreenshot(void)
{
	char buf[0x80];
#if defined(REBREW_GOLD)
	void* p;

	d2_ShowStatusBanner(str_empty);
	main_RunFrameLoop(0, main_LoopFlags);
	sprintf(buf, "gamedata/screenshots/gilde%04i.bmp", (*(int*) 0x6f2674)++);
	p = m_alloc((d2_ScreenHeight) * (d2_ViewportWidth) * 3, "f3_sv_t:d");
	fcn_0041dec0();
	d2_CopySurface16ToRgb24(0, 0, d2_ViewportWidth, d2_ScreenHeight, *(int*) 0x1463590, 0, 0, p);
	fcn_0041e050();
	nt_InitBroadcastSocket(buf, d2_ViewportWidth, d2_ScreenHeight, p);
	m_FreeTracked(p);
	d2_ShowStatusBanner(*(char**) 0x144adb4);
#else
	d2_ShowStatusBanner(str_empty);
	main_RunFrameLoop(0, main_LoopFlags);
	sprintf(buf, str_sgamedata_screenshots_gilde_04i_bmp, main_GfxPath, d2_ScreenshotIndex++);
	D3DXSaveSurfaceToFileA(buf, 0, *(int*) (((char*)d2_ScreenSurface) + 0x24), 0, 0);
	d2_ShowStatusBanner(g_14b5f14);
#endif
}
