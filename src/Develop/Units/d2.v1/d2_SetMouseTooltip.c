#include <string.h>

extern char g_f8aae0[];

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00478860 */
void __cdecl d2_SetMouseTooltip(char* text)
{
	strcpy(g_f8aae0, text);
}
#else
#if defined(REBREW_GOLDDE)
#define MOUSE_TOOLTIP_TEXT 0xfb6d60
#else
#define MOUSE_TOOLTIP_TEXT 0x100f8c0
#endif

/* ADDRESS: GOLDTL 0x00475220 */
/* ADDRESS: GOLDDE 0x00467f20 */
void __cdecl d2_SetMouseTooltip(char* text)
{
	strcpy((char*) MOUSE_TOOLTIP_TEXT, text);
}
#endif
