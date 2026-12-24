extern volatile int gm_GameTicks;
extern int* const d2_TutorialState;

/* ADDRESS: GOLD 0x00576be0 */
/* ADDRESS: GOLDTL 0x0057f180 */
/* ADDRESS: GOLDDETL 0x00564f50 */
/* ADDRESS: GOLDDE 0x00576920 */
int d2_CheckTutCh2RathausStepDone(int* msg)
{
	short* e;

	if (*msg == 0x19) {
		e = (short*) msg[1];
		if (e != 0 && *e == 0x110) {
			d2_TutorialState[0] = 0xb;
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}
