/* SIZE 0x8 */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/client_types.h"
typedef Pair_99f800 Pair;

/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x21c - 8];
} Obj;

extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

int FindStraftatIndexById(int key);
char* gm_LookupEntityRecordById(int id);
void he_NotifyStraftatExpired(Obj* o, char* p);

/* ADDRESS: GOLDDETL 0x004e19b0 */
/* ADDRESS: GOLDDE 0x004f37e0 */
int gs_RemoveStraftat(int key, int force)
{
	int idx;
	char* targetEntity;
	int i;

	idx = FindStraftatIndexById(key);
	if (idx == -1) {
		return 3;
	}
	if (cm_CrimeRecords[idx].count > 0) {
		cm_CrimeRecords[idx].count--;
	}
	if (cm_CrimeRecords[idx].count != 0 && force == 0) {
		return 2;
	}
	if (cm_CrimeRecords[idx].state != 1 && (force == 0 || cm_CrimeRecords[idx].state == 0)) {
		return 1;
	}
	targetEntity = gm_LookupEntityRecordById(cm_CrimeRecords[idx].target_id);
	cm_SubtractCrimeGrid(cm_CrimeRecords[idx].location_entity_id, cm_CrimeRecords[idx].kind);
	for (i = 0; i < 2048; i++) {
		if (key == cm_CrimeEvidenceLinks[i].key) {
			if (gm_LocalPlayerSlot != 0xffff &&
				cm_CrimeEvidenceLinks[i].owner ==
					(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id) &&
				targetEntity != 0 && force == 0) {
				he_NotifyStraftatExpired(
					((Obj*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
					targetEntity
				);
			}
			cm_CrimeEvidenceLinks[i].owner = -1;
			cm_CrimeEvidenceLinks[i].key = -1;
		}
	}
	cm_CrimeRecords[idx].state = 0;
	cm_CrimeRecords[idx].target_id = -1;
	cm_CrimeRecords[idx].id = -1;
	return 0;
}
