#if defined(REBREW_GOLDDE)
#define TUTORIAL_UPDATES_ENABLED 0x71db38
#else
#define TUTORIAL_UPDATES_ENABLED 0x774a18
#endif

/* ADDRESS: GOLDTL 0x0057e860 */
/* ADDRESS: GOLDDE 0x00564650 */
void __cdecl d2_PauseTutorialUpdates(void)
{
	*(int*) TUTORIAL_UPDATES_ENABLED = 0;
}
