/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

int gm_HandleMsg43PostNews(void* record)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	unsigned len;

	p = gm_LookupEntityRecordById(*(int*) record);
	if (p == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) record + 4) + 0x12e7);
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, len > 0x100, 0x603, 0);
	return 0;
}
