/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
unsigned short* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(unsigned short*, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004bb430 */
/* ADDRESS: GOLDTL 0x004bb820 */
/* ADDRESS: GOLDDETL 0x004a9890 */
/* ADDRESS: GOLDDE 0x004bb430 */
int gm_HandleMsg3fCheckState(int* request)
{
	char buf[0x400];
	unsigned short* entity;

	entity = gm_LookupEntityRecordById(request[0]);
	if (entity == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(entity, 0x290) != 0) {
		return 0x400;
	}
	if (gm_ApplyRandomAffliction(entity) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7);
	he_PostEntityMessage(
		((ENTITY_SLOT*) entity)->entity_id.s32,
		((ENTITY_SLOT*) entity)->entity_id.s32,
		buf,
		strlen(buf) > 0x100,
		0x603,
		0
	);
	return 0;
}
