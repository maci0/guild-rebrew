/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */

int* cut_FindLowestIdFlaggedCutscene(void);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/cutscene.h"
/* clang-format on */

int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);

/* ADDRESS: GOLDDETL 0x004d3160 */
/* ADDRESS: GOLDDE 0x004e4f80 */
char cut_RunPendingCutscenes(int idx)
{
	char ok;
	int* p;
	int saved;

	ok = 0;
	saved = *(int*) (gm_EntityIdField + idx * 0x21c + 0x208);
	p = cut_FindLowestIdFlaggedCutscene();
	while (p != 0) {
		if (cut_IsParticipant(*(int*) (gm_EntityIdField + idx * 0x21c), (unsigned char*) p) != 0) {
			*(int*) (gm_EntityIdField + idx * 0x21c + 0x208) = *p;
			cut_ExecuteCutscene(p);
			*(int*) (gm_EntityIdField + idx * 0x21c + 0x208) = -1;
			ok = 1;
		}
		cut_FreeCutscene(*p);
		p = cut_FindLowestIdFlaggedCutscene();
	}
	cm_BeginPacketFieldDelta(gm_EntityIdField + idx * 0x21c - 4, *(int*) (gm_EntityIdField + idx * 0x21c));
	cm_AppendCommandSyncField(4, 1, (gm_EntityIdField + idx * 0x21c + 0x208 - cm_PacketDeltaBase), &saved);
	cm_SendSetAttribute();
	return ok;
}
