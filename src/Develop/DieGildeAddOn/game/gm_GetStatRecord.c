#include "character_stat_record.h"

CharacterStatRecord __cdecl gm_GetStatRecord(int idx)
{
	if (idx >= 0x5f) {
		return g_699398[0];
	}
	return g_699398[idx];
}
