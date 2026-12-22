extern int d2_TutorialPaused; /* 0x006f2660 */

/* ADDRESS: GOLDDE 0x00576030 */
void d2_ResumeTutorialUpdates(void)
{
	d2_TutorialPaused = 1;
}
