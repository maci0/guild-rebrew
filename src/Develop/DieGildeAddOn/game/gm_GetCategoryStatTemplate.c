#include "character_stat_record.h"

CharacterStatRecord gm_GetCategoryStatTemplate(int idx)
{
	if (idx >= 0x23) {
		return gm_CategoryStatTemplates[0];
	}
	return gm_CategoryStatTemplates[idx];
}
