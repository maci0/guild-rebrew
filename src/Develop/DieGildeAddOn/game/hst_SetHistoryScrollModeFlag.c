#if defined(REBREW_GOLDDE)
#define HISTORY_SCROLL_MODE 0x71bbf4
#else
#define HISTORY_SCROLL_MODE 0x7728d4
#endif

/* ADDRESS: GOLDTL 0x004b20d0 */
/* ADDRESS: GOLDDE 0x004a03f0 */
void __cdecl hst_SetHistoryScrollModeFlag(unsigned char v)
{
	*(unsigned char*) HISTORY_SCROLL_MODE = v;
}
