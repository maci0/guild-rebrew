/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_2i_2i_3i_ms[];

void d2_SelectFont(int c);
int sprintf(char*, const char*, ...);
void d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
#if defined(REBREW_GOLD)
void d2_AddDirtyRect(int, int, int, int);
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
#endif

/* ADDRESS: GOLDTL 0x004da1b0 */
/* ADDRESS: GOLDDETL 0x004c6ea0 */
/* ADDRESS: GOLDDE 0x004d8b50 */
void d2_DrawElapsedTimer(void)
{
	char buf[0x80];

	d2_SelectFont(0x54);
	sprintf(
		buf,
		str_2i_2i_3i_ms,
		(((unsigned int) gm_GameTicks) - (*(unsigned int*) &cut_StartTick)) * 14 / 60000,
		(((unsigned int) gm_GameTicks) - (*(unsigned int*) &cut_StartTick)) * 14 / 1000 % 60,
		(((unsigned int) gm_GameTicks) - (*(unsigned int*) &cut_StartTick)) * 14 % 1000
	);
	d2_DrawWordWrappedText(0, 10, 200, 0x18, d2_ScreenSurface, buf, 0x30);
#if defined(REBREW_GOLD)
	d2_AddDirtyRect(0, 10, d2_LastTextWidth, d2_LastTextHeight);
#endif
}
