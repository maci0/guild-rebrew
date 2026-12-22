/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_ClearRandomSicknessBit(char*);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004bb590 */
/* ADDRESS: GOLDTL 0x004bb980 */
/* ADDRESS: GOLDDETL 0x004a99f0 */
/* ADDRESS: GOLDDE 0x004bb590 */
int gm_HandleMsg41ClearSickness(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* entity;

	entity = gm_LookupEntityRecordById(*request);
	if (entity == 0) {
		return 1;
	}
	if (gm_ClearRandomSicknessBit((char*) entity) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4));
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}
