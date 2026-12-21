/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_GetEntityControlMask.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include <string.h>
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
unsigned short gm_RandomMod(int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(void*, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLD 0x004b81a0 */
/* ADDRESS: GOLDTL 0x004b8550 */
/* ADDRESS: GOLDDETL 0x004a6600 */
/* ADDRESS: GOLDDE 0x004b81a0 */
int gm_HandleStenchFavorLoss(void* a1)
{
	char buf[0x400];
	int d2;
	unsigned short w1;
	ENTITY_SLOT* actor;
	ENTITY_SLOT* target;
	int n;

	actor = gm_LookupEntityRecordById(*(int*) a1);
	if (actor == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(actor, 0x290) != 0) {
		return 0x400;
	}
	d2 = 0x600c00;
	if (gm_FindEntityCandidatesInRange(actor, 1, &d2, 0.0f, 100.0f, &w1) == 0) {
		return 0x400;
	}
	target = (void*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[w1]));
	n = 2 * gm_RandomMod(8) + 4;
	cm_RequestCopyEntityData(actor->entity_id.s32, target->entity_id.s32, -n, 1);
	io_FormatTextBuffer(
		buf,
		*(unsigned short*) ((char*) a1 + 4) + 0x12e7,
		target->entity_index.u16,
		target->entity_index.u16
	);
	he_PostEntityMessage(actor->entity_id.s32, actor->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
