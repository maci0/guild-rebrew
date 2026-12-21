/* clang-format off */
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#pragma pack(push, 1)
typedef Rec2d_9a3800 Rec2d;
/* SIZE 0x2d */
#pragma pack(pop)

typedef struct {
	int a;
	int b;
} Pair;
/* SIZE 0x8 */

extern Rec2d_9a3800 cm_CrimeRecords[512];
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int id);

/* ADDRESS: GOLDDETL 0x004e21b0 */
/* ADDRESS: GOLDDE 0x004f3fe0 */
int gs_CollectEvidenceIndicesForTarget(int targetId, int* outIndices, unsigned short holderSlot)
{
	ENTITY_SLOT* holder;
	int count;
	int i;
	int idx;

	count = 0;
	if (gm_LookupEntityRecordById(targetId) == 0) {
		return 0;
	}
	holder = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[holderSlot]);
	if (holder == 0) {
		return 0;
	}
	memset(outIndices, 0xff, 0x20 * 4);
	for (i = 0; i < 0x800; i++) {
		if (((Pair*) cm_CrimeEvidenceLinks)[i].a == holder->entity_id.s32) {
			idx = FindStraftatIndexById(((Pair*) cm_CrimeEvidenceLinks)[i].b);
			if (idx != -1 && cm_CrimeRecords[idx].x16 == targetId) {
				outIndices[count] = idx;
				count++;
				if (count > 0x20) {
					break;
				}
			}
		}
	}
	return count;
}
