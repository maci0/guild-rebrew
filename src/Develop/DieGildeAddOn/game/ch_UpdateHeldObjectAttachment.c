/* clang-format off */
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */
extern char str_ob_s[];

int* gm_GetEquippedCombatGear(char*);

/* ADDRESS: GOLDDETL 0x004bc180 */
/* ADDRESS: GOLDDE 0x004cde20 */
void ch_UpdateHeldObjectAttachment(char* entity)
{
	char buf[0x80];
	int* obj_rec;
	int obj_kind;
	char* name;

	obj_rec = gm_GetEquippedCombatGear(entity);
	if (obj_rec != 0 && *obj_rec != 0) {
		obj_kind = *obj_rec;
		name = lpObjektePROT + obj_kind * 0x40 + obj_kind;
		if (*(char**) (entity + 0x184) == 0) {
			return;
		}
		sprintf(buf, str_ob_s, _strupr(name + 1));
		if (*(char**) (*(char**) (entity + 0x184) + 0x64) != 0 &&
			strcmpi(*(char**) (*(char**) (entity + 0x184) + 0x64), buf) == 0) {
			return;
		}
		if (*(char**) (*(char**) (entity + 0x184) + 0x64) != 0) {
			ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, 0);
		}
		ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, buf);
		return;
	}
	if (*(char**) (entity + 0x184) != 0 && *(char**) (*(char**) (entity + 0x184) + 0x64) != 0) {
		ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, 0);
	}
}
