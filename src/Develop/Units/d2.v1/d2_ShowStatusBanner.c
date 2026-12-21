/* clang-format off */
#include <string.h>
/* clang-format on */
extern volatile int gm_GameTicks;

#ifdef REBREW_GOLD
#define VA_6A251C 0x6237cc
#define VA_7E5FC0 0x761f40
#else
#define VA_6A251C 0x6a251c
#define VA_7E5FC0 0x7e5fc0
#endif

#if defined(REBREW_GOLDDETL)
#define STATUS_BANNER_TEXT 0x78e100
#define STATUS_BANNER_TIME 0x64ca54
#else
#define STATUS_BANNER_TEXT VA_7E5FC0
#define STATUS_BANNER_TIME VA_6A251C
#endif

/* ADDRESS: GOLDDETL 0x0051c330 */
/* ADDRESS: GOLD 0x0052e360 */
/* ADDRESS: GOLDDE 0x0052e330 */
void d2_ShowStatusBanner(char* a)
{
	strcpy((char*) STATUS_BANNER_TEXT, a);
	*(int*) STATUS_BANNER_TIME = gm_GameTicks;
}
