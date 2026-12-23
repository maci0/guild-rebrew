/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
/* clang-format on */
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
extern int d2_LoadingScreenFormId;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_timer.h"
extern void d2_NoOp(void);
/* clang-format on */
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
void d2_LoadingScreenTimerCallback(void);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
void d2_ClearBackdropResource(void);
void d2_ClearSurface(int);
void d2_ReleaseOverlaySprite(unsigned char*);

#if defined(REBREW_GOLD)
void d2_DestroyForm(int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void d2_ReleaseOverlaySprite(unsigned char*);
#define d2_LoadingScreenTimerCallback ((TIMER_CALLBACK) d2_NoOp)
#define FADE_BLACK_NAME "BLACK"
#else
#define FADE_BLACK_NAME "BLACK"
#endif

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define d2_ClearBackdropResource d2_NoOp
#endif

/* ADDRESS: GOLDDETL 0x00526230 */
/* ADDRESS: GOLDDE 0x00537be0 */
void main_FadeOutToBlack(void)
{
	int flags;
	unsigned char* p;

	flags = 0x24087;
	if (nt_ClientSocket == -1) {
		flags = 0x24086;
	}
	tb_CloseFunction(d2_LoadingScreenTimerCallback);
	p = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, FADE_BLACK_NAME, 0x1e, 1);
	while ((*p & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	d2_DestroyForm(d2_LoadingScreenFormId);
	d2_ClearBackdropResource();
	d2_ClearSurface(d2_ScreenSurface);
	d2_SuppressOverlay = 0;
	d2_ReleaseOverlaySprite(p);
}
