#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004bba20 */
int __cdecl gm_HandleMsg42PostNews(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* entity;
	int len;
	int big;

	entity = gm_LookupEntityRecordById(*request);
	if (entity == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4));
	len = strlen(buf);
	big = (unsigned int) len > 0x100u;
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, big, 0x603, 0);
	return 0;
}
