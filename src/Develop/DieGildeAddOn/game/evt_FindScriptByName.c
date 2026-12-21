/* SIZE 0xc98 */
typedef struct {
	char name[0xc98];
} T426d00;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int strcmpi(char*, char*);

/* ADDRESS: GOLDDETL 0x004217d0 */
/* ADDRESS: GOLDDE 0x004284e0 */
T426d00* evt_FindScriptByName(char* name)
{
	int i;

	for (i = 0; i < 0x80; i++) {
		if (strcmpi(((T426d00*) evt_ScriptSlots)[i].name, name) == 0) {
			return &((T426d00*) evt_ScriptSlots)[i];
		}
	}
	return 0;
}
