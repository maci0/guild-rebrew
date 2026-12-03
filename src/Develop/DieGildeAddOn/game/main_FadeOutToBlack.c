#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ScreenHeight;
extern int g_1040494;
extern int g_7e1d40;



#include "Develop/DieGildeAddOn/game/client_timer.h"
void __cdecl d2_LoadingScreenTimerCallback(void);
unsigned char* __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
void __cdecl d2_ClearBackdropResource(void);
void __cdecl d2_ClearSurface(int);
void __cdecl d2_ReleaseOverlaySprite(unsigned char*);

#if defined(REBREW_GOLD)
void __cdecl d2_FreeWindowSlot(int);
#define d2_LoadingScreenTimerCallback ((TIMER_CALLBACK)0x541cb0)
#define d2_StartScreenFade ((unsigned char* (__cdecl*)(int,int,int,int,char*,int,int))0x4767c0)
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_ClearBackdropResource ((void (__cdecl*)(void))0x541cb0)
#define d2_ReleaseOverlaySprite ((void (__cdecl*)(unsigned char*))0x476850)
#define nt_ClientSocket (*(int*)0x1460ae0)
#define d2_ScreenHeight (*(short*)0xfb9070)
#define g_1040494 (*(short*)0xfb9072)
#define g_7e1d40 (*(int*)0x75df00)
#define d2_ScreenSurface (*(int*)0x6ed924)
#define d2_SuppressOverlay (*(int*)0x6ed9d4)
#define FADE_BLACK_NAME ((char*)0x5fea18)
#else
#define FADE_BLACK_NAME "BLACK"
#endif

/* ADDRESS: GOLDDE 0x00526230 */
void __cdecl main_FadeOutToBlack(void)
{
	int flags;
	unsigned char* p;

	flags = 0x24087;
	if (nt_ClientSocket == -1) {
		flags = 0x24086;
	}
	tb_CloseFunction(d2_LoadingScreenTimerCallback);
	p = d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, FADE_BLACK_NAME, 0x1e, 1);
	while ((*p & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	d2_DestroyForm(g_7e1d40);
	d2_ClearBackdropResource();
	d2_ClearSurface(d2_ScreenSurface);
	d2_SuppressOverlay = 0;
	d2_ReleaseOverlaySprite(p);
}
