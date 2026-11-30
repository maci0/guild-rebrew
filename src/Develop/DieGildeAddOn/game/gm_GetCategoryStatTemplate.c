#include "character_stat_record.h"

CharacterStatRecord __cdecl gm_GetCategoryStatTemplate(int idx)
{
	if (idx >= 0x23) {
		return g_6995d8[0];
	}
	return g_6995d8[idx];
}
