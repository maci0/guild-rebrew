/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

int gm_HandleMsg44PostNews(void* request)
{
	char buf[0x200];
	ENTITY_SLOT* entity;
	unsigned len;

	entity = gm_LookupEntityRecordById(*(int*) request);
	if (entity == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7);
	len = strlen(buf);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, len > 0x100, 0x603, 0);
	return 0;
}
