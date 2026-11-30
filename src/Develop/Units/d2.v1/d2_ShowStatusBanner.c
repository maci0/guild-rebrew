#include <string.h>

#if defined(REBREW_GOLDDE)
#define STATUS_BANNER_TEXT 0x78e100
#define STATUS_BANNER_TIME 0x64ca54
#define FRAME_TIME 0x6612cc
#else
#define STATUS_BANNER_TEXT 0x7e5fc0
#define STATUS_BANNER_TIME 0x6a251c
#define FRAME_TIME 0x6b7fac
#endif

/* ADDRESS: GOLDDE 0x0051c330 */
void __cdecl d2_ShowStatusBanner(char* a)
{
	strcpy((char*) STATUS_BANNER_TEXT, a);
	*(int*) STATUS_BANNER_TIME = *(int*) FRAME_TIME;
}
