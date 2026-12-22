/* clang-format off */
#include <string.h>
extern char d2_StatusBannerText[];
extern int d2_StatusBannerStartTick;
/* clang-format on */
extern volatile int gm_GameTicks;

#ifdef REBREW_GOLD
#define VA_6A251C ((int) &d2_StatusBannerStartTick)
#define VA_7E5FC0 ((int) d2_StatusBannerText)
#else
#define VA_6A251C ((int) &d2_StatusBannerStartTick)
#define VA_7E5FC0 ((int) d2_StatusBannerText)
#endif

#if defined(REBREW_GOLDDETL)
#define STATUS_BANNER_TEXT ((int) d2_StatusBannerText)
#define STATUS_BANNER_TIME ((int) &d2_StatusBannerStartTick)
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
