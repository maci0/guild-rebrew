#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ScreenHeight;
extern int g_1040494;
extern int g_7e1d40;



#include "Develop/DieGildeAddOn/game/client_timer.h"
extern short g_00fb9070;
extern short g_00fb9072;
extern int g_77250c;
extern char str_BLACK[6];
void d2_LoadingScreenTimerCallback(void);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void d2_ClearBackdropResource(void);
void d2_ClearSurface(int);
void d2_ReleaseOverlaySprite(unsigned char*);

#if defined(REBREW_GOLD)
void d2_FreeWindowSlot(int);
unsigned char* d2_CreateOverlaySprite(int, int, int, int, char*, int, int);
void d2_FreeOverlaySprite(unsigned char*);
#define d2_LoadingScreenTimerCallback ((TIMER_CALLBACK)0x541cb0)
#define d2_StartScreenFade d2_CreateOverlaySprite
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_ReleaseOverlaySprite d2_FreeOverlaySprite
#define d2_ScreenHeight g_00fb9070
#define g_1040494 g_00fb9072
#define g_7e1d40 (*(int*)0x75df00)
#define d2_ScreenSurface g_77250c
#define FADE_BLACK_NAME str_BLACK
#else
#define FADE_BLACK_NAME "BLACK"
#endif

/* ADDRESS: GOLDDE 0x00526230 */
void main_FadeOutToBlack(void)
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
