#include "character_stat_record.h"

/* ADDRESS: GOLDDE 0x00503ee0 */
CharacterStatRecord gm_GetStatRecord(int idx)
{
	if (idx >= 0x5f) {
		return gm_CharacterStatRecords[0];
	}
	return gm_CharacterStatRecords[idx];
}
