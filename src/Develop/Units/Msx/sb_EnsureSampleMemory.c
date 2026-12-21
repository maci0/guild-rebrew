#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x0041f790 */
/* ADDRESS: GOLD 0x004264a0 */
/* ADDRESS: GOLDTL 0x00422910 */
/* ADDRESS: GOLDDE 0x004264a0 */
int sb_EnsureSampleMemory(int required_bytes)
{
	SB_BANK_SAMPLE_SLOT* sample_slot;

	while (sb_MaxSampleMemory - MemUsed < required_bytes) {
		sample_slot = (SB_BANK_SAMPLE_SLOT*) sb_FindOldestUnusedSample();
		if (sample_slot != 0) {
			if (sample_slot->loaded_payload == 0) {
				return -1;
			}
			if (sample_slot->sample_type == 1) {
				MemUsed +=
					-(int) sizeof(SB_SAMPLE_BLOCK_HEADER) - sample_slot->loaded_payload->sample_size_or_entries.s32;
			}
			else {
				MemUsed +=
					-(int) sizeof(SB_SAMPLE_BLOCK_HEADER) - sample_slot->loaded_payload->sample_data_or_group_size.s32;
			}
			m_FreeTracked(sample_slot->loaded_payload);
			sample_slot->loaded_payload = 0;
		}
		else if (sb_MaxSampleMemory - MemUsed < required_bytes) {
			return -1;
		}
	}
	return 0;
}
