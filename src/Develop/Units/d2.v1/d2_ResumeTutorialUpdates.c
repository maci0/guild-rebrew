#if defined(REBREW_GOLDDE)
#define TUTORIAL_UPDATES_ENABLED 0x71db38
#else
#define TUTORIAL_UPDATES_ENABLED 0x774a18
#endif

/* ADDRESS: GOLDTL 0x0057e870 */
/* ADDRESS: GOLDDE 0x00564660 */
void __cdecl d2_ResumeTutorialUpdates(void)
{
	*(int*) TUTORIAL_UPDATES_ENABLED = 1;
}
