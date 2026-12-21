/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
int strcmpi(const char*, const char*);
void SelectTextureSet(char*, int, char, int);

/* ADDRESS: GOLDDETL 0x00516300 */
/* ADDRESS: GOLDDE 0x00528290 */
char d3_ApplyWimpelTextureCallback(char* obj, char* building)
{
	if (strcmpi(obj, "sp_WIMPEL") == 0 && *(unsigned short*) (building + 0x27) != 0xffff) {
		SelectTextureSet(
			obj,
			*(int*) (obj + 0x1cc),
			*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)].value_054 + 0x66,
			1
		);
	}
	return 1;
}
