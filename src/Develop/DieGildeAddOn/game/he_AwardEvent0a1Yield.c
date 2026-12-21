#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>
typedef struct {
	int id;
	int availability_value;
	int object_entity_id;
	char* item;
} HE_YIELD_SLOT;

typedef struct {
	int total;
	int blocked;
	int free;
} HE_YIELD_COUNTS;

ENTITY_SLOT* gm_LookupEntityRecordById(int entity_id);
int gm_ResolveEntityById(void** out, void** existing, void** static_ptr, int entity_id);
void gm_CheckEntityObjectSlots(char* entity, int slotCount, HE_YIELD_SLOT* slots, HE_YIELD_COUNTS* counts);
int io_FormatTextBuffer(char* dst, int id, ...);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
float gm_GetSeasonPrice(int id, unsigned char a);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

/* ADDRESS: GOLDTL 0x0057ceb0 */
/* ADDRESS: GOLDDETL 0x00562ce0 */
/* ADDRESS: GOLDDE 0x005746b0 */
void he_AwardEvent0a1Yield(char* entity)
{
	char message[0x200];
	char yield_text[0x100];
	HE_YIELD_SLOT slots[4];
	HE_YIELD_COUNTS counts;
	int sale_ids[4];
	ENTITY_SLOT* ownerRec;
	unsigned short* object_id;
	char* item;
	int slot_count;
	int sale_count;
	int remaining;
	void* resolvedTarget;
	HE_YIELD_SLOT* slot;

	ownerRec = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->owner);
	if (ownerRec == 0) {
		return;
	}
	gm_ResolveEntityById(&resolvedTarget, 0, 0, ((HE_ACTION_RECORD*) entity)->f_10);
	if (resolvedTarget == 0) {
		return;
	}
	memset(slots, 0, sizeof(slots));
	slot_count = 0;
	slot = slots;
	object_id = (unsigned short*) (entity + 0xc8);
	for (remaining = 4; remaining != 0; remaining--) {
		if (*object_id != 0) {
			slot->id = *object_id;
			slot_count++;
			slot++;
		}
		object_id++;
	}
	if (slot_count != 0) {
		gm_CheckEntityObjectSlots((char*) ownerRec, slot_count, slots, &counts);
		sale_count = 0;
		for (slot = slots, object_id = (unsigned short*) (entity + 0xc8); slot_count > 0;
			 object_id++, slot++, slot_count--) {
			if (*object_id != 0) {
				item = slot->item;
				if (item != 0) {
					if (*(int*) (item + 0xe) >= 3) {
						((HE_ACTION_RECORD*) entity)->f_ac.s32 +=
							(int) gm_GetSeasonPrice(*object_id, gm_ActiveTownIndex);
					}
					else {
						cm_SendSellObjekt(
							ownerRec->entity_id.s32,
							-1,
							sale_ids[sale_count++] = *object_id,
							1,
							gm_ActiveTownIndex,
							0
						);
					}
				}
				else if (counts.total >= 6) {
					((HE_ACTION_RECORD*) entity)->f_ac.s32 += (int) gm_GetSeasonPrice(*object_id, gm_ActiveTownIndex);
				}
				else {
					counts.total++;
					cm_SendSellObjekt(
						ownerRec->entity_id.s32,
						-1,
						sale_ids[sale_count++] = *object_id,
						1,
						gm_ActiveTownIndex,
						0
					);
				}
			}
		}
		if (sale_count != 0) {
			io_FormatTextBuffer(yield_text, 0x41f2, *(unsigned int*) (entity + 0xac));
			goto done_format;
		}
	}
	io_FormatTextBuffer(yield_text, 0x41f1, *(unsigned int*) (entity + 0xac));
done_format:
	cm_RequestTransferCurrencyNoKill(ownerRec->entity_id.s32, -1, gm_ActiveTownIndex, *(unsigned int*) (entity + 0xac));
	io_FormatTextBuffer(message, 0x41f0, resolvedTarget, yield_text);
	he_PostEntityMessage(ownerRec->entity_id.s32, -1, message, 0, 0x5ff, 0);
}
