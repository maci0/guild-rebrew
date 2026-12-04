

extern char str_empty[];
extern int main_LoopFlags;
extern int g_774a2c;
extern char g_6a3448[];
extern char g_6a9b68[];
extern int d2_ScreenSurface;
extern char* g_14b5f14;
extern short g_00fb9070;
extern short g_00fb9072;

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
	main_RunFrameLoop(0, *(int*) 0x760638);
	sprintf(buf, "gamedata/screenshots/gilde%04i.bmp", (*(int*) 0x6f2674)++);
	p = m_alloc((g_00fb9070) * (g_00fb9072) * 3, "f3_sv_t:d");
	fcn_0041dec0();
	d2_CopySurface16ToRgb24(0, 0, g_00fb9072, g_00fb9070, *(int*) 0x1463590, 0, 0, p);
	fcn_0041e050();
	nt_InitBroadcastSocket(buf, g_00fb9072, g_00fb9070, p);
	m_FreeTracked(p);
	d2_ShowStatusBanner(*(char**) 0x144adb4);
#else
	d2_ShowStatusBanner(str_empty);
	main_RunFrameLoop(0, main_LoopFlags);
	sprintf(buf, g_6a9b68, g_6a3448, g_774a2c++);
	D3DXSaveSurfaceToFileA(buf, 0, *(int*) (((char*)d2_ScreenSurface) + 0x24), 0, 0);
	d2_ShowStatusBanner(g_14b5f14);
#endif
}
