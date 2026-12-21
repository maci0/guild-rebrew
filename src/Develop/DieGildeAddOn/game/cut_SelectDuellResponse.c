extern int cut_DuelTurnCounter;

unsigned int cut_RandMod(unsigned int);

/* ADDRESS: GOLDDETL 0x004ce2b0 */
/* ADDRESS: GOLDDE 0x004dff80 */
void cut_SelectDuellResponse(char* state)
{
	int r;

	if (cut_DuelTurnCounter == 0) {
		if (cut_RandMod(10) > 7) {
			state[0x94] = 1;
		}
		else {
			state[0x94] = 0;
		}
	}
	else {
		r = cut_RandMod(100);
		if (r > 50) {
			state[0x94] = 4;
		}
		else if (r > 15) {
			state[0x94] = 2;
		}
		else {
			state[0x94] = 3;
		}
	}
}
