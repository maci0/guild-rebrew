#include "Develop/DieGildeAddOn/game/game_data.h"

int sbs_CountRootSamples(void);
int sbs_CountSets(void);
int sbs_CountSetEntries(int);

/* ADDRESS: GOLDTL 0x00423960 */
int sbs_CalcCompiledSize(void)
{
	int r = 0;
	int a;
	int b;
	int c;

	if ((int) sbs_BankManager != 0) {
		a = sbs_CountRootSamples();
		b = sbs_CountSets();
		c = sbs_CountSetEntries(0);
		r = (a + b) * 64 + (c + b + a + 0x1b) * 12 + *(int*) (sbs_BankManager + 0x34);
	}
	return r;
}
