#include <string.h>

#ifdef REBREW_GOLD
#define VA_6A251C 0x6237cc
#define VA_6B7FAC 0x6333cc
#define VA_7E5FC0 0x761f40
#else
#define VA_6A251C 0x6a251c
#define VA_6B7FAC 0x6b7fac
#define VA_7E5FC0 0x7e5fc0
#endif


#if defined(REBREW_GOLDDE)
#define STATUS_BANNER_TEXT 0x78e100
#define STATUS_BANNER_TIME 0x64ca54
#define FRAME_TIME 0x6612cc
#else
#define STATUS_BANNER_TEXT VA_7E5FC0
#define STATUS_BANNER_TIME VA_6A251C
#define FRAME_TIME VA_6B7FAC
#endif

/* ADDRESS: GOLDDE 0x0051c330 */
/* ADDRESS: GOLD 0x0052e360 */
void __cdecl d2_ShowStatusBanner(char* a)
{
	strcpy((char*) STATUS_BANNER_TEXT, a);
	*(int*) STATUS_BANNER_TIME = *(int*) FRAME_TIME;
}
