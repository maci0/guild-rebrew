/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

int gm_LookupEntityRecordById(int);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
int gm_RandomMod(int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b78c0 */
/* ADDRESS: GOLDTL 0x004b7c70 */
/* ADDRESS: GOLDDETL 0x004a5d20 */
/* ADDRESS: GOLDDE 0x004b78c0 */
int gm_HandleMsg15BoostFavor(int* request)
{
	int frame[2];
	char text[0x400];
	int* ent;
	ENTITY_SLOT* slot;
	int id;
	int code;

	ent = (int*) gm_LookupEntityRecordById(*request);
	if (ent == 0) {
		return 1;
	}
	frame[1] = 0x600c00;
	if (gm_FindEntityCandidatesInRange(ent, 1, &frame[1], 0.0f, 100.0f, &frame[0]) == 0) {
		return 0x400;
	}
	slot = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + (frame[0] & 0xffff) * 0x21c);
	code = (gm_RandomMod(4) & 0xffff) * 2 + 4;
	cm_RequestCopyEntityData(ent[1], slot->entity_id.s32, code, 1);
	id = slot->entity_index.u16;
	io_FormatTextBuffer(text, *(unsigned short*) ((char*) request + 4) + 0x12e7, id, id);
	he_PostEntityMessage(ent[1], ent[1], text, 0x100 < strlen(text), 0x603, 0);
	return 0;
}
