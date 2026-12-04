#include "character_stat_record.h"

CharacterStatRecord __cdecl gm_GetStatRecord(int idx)
{
	if (idx >= 0x5f) {
		return gm_CharacterStatRecords[0];
	}
	return gm_CharacterStatRecords[idx];
}
