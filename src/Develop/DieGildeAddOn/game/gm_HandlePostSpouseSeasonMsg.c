#include "Develop/client_types.h"

#include <string.h>

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_PackGameTime(pos14_7f4c00*, void*);
int gm_GetSeasonFromDate(void*);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

struct PACKED_DATE_MSG {
	int a;
	int b;
	int c;
};
/* SIZE 0xc */

/* ADDRESS: GOLD 0x004bb250 */
/* ADDRESS: GOLDTL 0x004bb640 */
/* ADDRESS: GOLDDETL 0x004a96b0 */
/* ADDRESS: GOLDDE 0x004bb250 */
int gm_HandlePostSpouseSeasonMsg(int* a1)
{
	pos14_7f4c00 st;
	struct PACKED_DATE_MSG d;
	char buf[0x100];
	ENTITY_SLOT* entity;

	entity = gm_LookupEntityRecordById(a1[0]);
	if (entity == 0) {
		return 1;
	}
	if (entity->affliction_flags.s32 == 0) {
		return 0x400;
	}
	st = (*&gm_GameTime);
	gm_PackGameTime(&st, &d);
	io_FormatTextBuffer(buf, *(unsigned short*) (a1 + 1) + 0x12e7, gm_GetSeasonFromDate(&d) + 0x4c);
	he_PostEntityMessage(entity->entity_id.s32, entity->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
