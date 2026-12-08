extern int * d2_TutorialState;
/* ADDRESS: GOLD 0x00578410 */
/* d2_ResetActionSelection: [0x5eec60+0x1c]=0, [0x5eec60+0x20]=-1. */

void d2_ResetActionSelection(void)
{
	*(int*) (*(char**) &d2_TutorialState + 0x1c) = 0;
	*(int*) (*(char**) &d2_TutorialState + 0x20) = 0xffffffff;
}
