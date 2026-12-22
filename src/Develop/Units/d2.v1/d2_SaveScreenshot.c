/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_empty[];
extern int d2_ScreenshotIndex;
extern char main_GfxPath[];
extern char str_sgamedata_screenshots_gilde_04i_bmp[];
extern char* g_14b5f14;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
extern char* txt_TextEntries[];
/* clang-format on */

void d2_ShowStatusBanner(char*);
int main_RunFrameLoop(void*, int);
long __stdcall D3DXSaveSurfaceToFileA(char*, int, int, int, int);

#if defined(REBREW_GOLD)
/* clang-format off */
#include <stdio.h>
/* clang-format on */
void* m_alloc(int, char*);
void m_FreeTracked(void*);
void dd_LockDrawingBuffer(void);
void d2_CopySurface16ToRgb24(int, int, int, int, int, int, int, void*);
void dd_UnlockDrawingBuffer(void);
char SaveBMP24(char*, int, int, unsigned char*); /* GOLD 0x00401b90 SaveBMP24 */
#endif

/* ADDRESS: GOLDDETL 0x005780b0 */
/* ADDRESS: GOLD 0x00589e90 */
/* ADDRESS: GOLDDE 0x00589bc0 */
void d2_SaveScreenshot(void)
{
	char buf[0x80];
#if defined(REBREW_GOLD)
	void* p;

	d2_ShowStatusBanner(str_empty);
	main_RunFrameLoop(0, main_LoopFlags);
	sprintf(buf, "gamedata/screenshots/gilde%04i.bmp", d2_ScreenshotIndex++);
	p = m_alloc((d2_ViewportWidth) * (d2_ScreenHeight) * 3, "f3_sv_t:d");
	dd_LockDrawingBuffer();
	d2_CopySurface16ToRgb24(0, 0, d2_ViewportWidth, d2_ScreenHeight, *(int*) 0x1463590, 0, 0, p);
	dd_UnlockDrawingBuffer();
	SaveBMP24(buf, d2_ViewportWidth, d2_ScreenHeight, (unsigned char*) p);
	m_FreeTracked(p);
	d2_ShowStatusBanner(*(char**) ((char*) txt_TextEntries + 0x10bf4));
#else
	d2_ShowStatusBanner(str_empty);
	main_RunFrameLoop(0, main_LoopFlags);
	sprintf(buf, str_sgamedata_screenshots_gilde_04i_bmp, main_GfxPath, d2_ScreenshotIndex++);
	D3DXSaveSurfaceToFileA(buf, 0, *(int*) (((char*) d2_ScreenSurface) + 0x24), 0, 0);
	d2_ShowStatusBanner(g_14b5f14);
#endif
}
