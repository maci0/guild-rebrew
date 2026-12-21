#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

/* ADDRESS: GOLD 0x00426630 */
/* ADDRESS: GOLDTL 0x00422aa0 */
/* ADDRESS: GOLDDETL 0x0041f920 */
/* ADDRESS: GOLDDE 0x00426630 */
char* sb_GetLastBank(void)
{
	SB_SAMPLE_BANK* bank;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	if (sb_WaveDriver == 0) {
		return sb_NullSampleBank;
	}
	if (bank != 0) {
		while (bank->next_bank != 0) {
			bank = bank->next_bank;
		}
	}
	return (char*) bank;
}
