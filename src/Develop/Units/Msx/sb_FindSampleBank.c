#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

/* ADDRESS: GOLDDETL 0x0041f740 */
/* ADDRESS: GOLD 0x00426450 */
/* ADDRESS: GOLDTL 0x004228c0 */
/* ADDRESS: GOLDDE 0x00426450 */
char* sb_FindSampleBank(char* sample_slot)
{
	SB_SAMPLE_BANK* bank;
	int sample_index;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	if (sb_WaveDriver == 0) {
		return sb_NullSampleBank;
	}
	for (; bank != 0; bank = bank->next_bank) {
		for (sample_index = 0; sample_index < bank->sample_count; sample_index++) {
			if ((char*) &bank->sample_slots[sample_index] == sample_slot) {
				return (char*) bank;
			}
		}
	}
	return (char*) bank;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_14483c4[99324];
#endif
