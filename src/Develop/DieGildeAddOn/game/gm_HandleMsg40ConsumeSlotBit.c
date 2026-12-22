/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_ConsumeRandomEntitySlotBit(char*);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004bb4f0 */
/* ADDRESS: GOLDTL 0x004bb8e0 */
/* ADDRESS: GOLDDETL 0x004a9950 */
/* ADDRESS: GOLDDE 0x004bb4f0 */
int gm_HandleMsg40ConsumeSlotBit(int* request)
{
	char buf[0x400];
	ENTITY_SLOT* p;
	size_t len;

	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	if (gm_ConsumeRandomEntitySlotBit((char*) p) == 0) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4));
	len = strlen(buf);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, len > 0x100, 0x603, 0);
	return 0;
}
