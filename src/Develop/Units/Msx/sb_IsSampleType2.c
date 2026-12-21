#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
char* sb_FindSampleByName(int, int);

/* ADDRESS: GOLDDETL 0x00420250 */
/* ADDRESS: GOLD 0x00426f60 */
/* ADDRESS: GOLDTL 0x004234a0 */
/* ADDRESS: GOLDDE 0x00426f60 */
int sb_IsSampleType2(int bank, int name)
{
	SB_BANK_SAMPLE_SLOT* sample_slot;

	if (sb_WaveDriver == 0) {
		return 1;
	}
	sample_slot = (SB_BANK_SAMPLE_SLOT*) sb_FindSampleByName(bank, name);
	if (sample_slot != 0 && sample_slot->sample_type == 2) {
		return 1;
	}
	return 0;
}
