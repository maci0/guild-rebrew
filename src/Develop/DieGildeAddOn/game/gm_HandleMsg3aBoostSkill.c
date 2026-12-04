#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(unsigned short);
void __cdecl cm_RequestModifyEntityLevel(int, int, int);
void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);

#define MIN(a, b) ((a) < (b) ? (a) : (b))


/* ADDRESS: GOLD 0x004baf30 */
/* ADDRESS: GOLDTL 0x004bb320 */
/* ADDRESS: GOLDDE 0x004a9390 */
int __cdecl gm_HandleMsg3aBoostSkill(int* request)
{
	char buf[0x100];
	unsigned char* entity;
	int skill;
	int room;

	skill = gm_RandomMod(5);
	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0)
		return 1;
	room = 0xfc - entity[skill + 0x80];
	if (room <= 0)
		return 0x400;
	cm_RequestModifyEntityLevel(((ENTITY_SLOT*) entity)->entity_id.s32, skill, (char) MIN(room, gm_RandomMod(0x11) + 8));
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, skill + 0x16b7);
	he_PostEntityMessage(((ENTITY_SLOT*) entity)->entity_id.s32, ((ENTITY_SLOT*) entity)->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
