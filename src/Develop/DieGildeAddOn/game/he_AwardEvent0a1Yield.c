#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>
typedef struct {
	int id;
	int a;
	int b;
	char* item;
} Slot57ceb0;

typedef struct {
	int total;
	int blocked;
	int free;
} Counts57ceb0;

ENTITY_SLOT* gm_LookupEntityRecordById(int a1);
int gm_ResolveEntityById(void** out, void** existing, void** static_ptr, int entity_id);
void gm_CheckEntityObjectSlots(char* e, int n, Slot57ceb0* slots, Counts57ceb0* cnt);
int io_FormatTextBuffer(char* dst, int id, ...);
int cm_SendSellObjekt(int targetId, int buildingId, short itemId, int amount, char marketId, int flags);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
float gm_GetSeasonPrice(int id, unsigned char a);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

/* ADDRESS: GOLDTL 0x0057ceb0 */
/* ADDRESS: GOLDDE 0x00562ce0 */
void he_AwardEvent0a1Yield(char* entity)
{
	char buf[0x200];
	char msg[0x100];
	Slot57ceb0 slots[4];
	Counts57ceb0 counts;
	int handles[4];
	ENTITY_SLOT* ownerRec;
	unsigned short* p;
	char* item;
	int n;
	int queued;
	int i;
	void* resolvedTarget;
	Slot57ceb0* sp;

	ownerRec = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->owner);
	if (ownerRec == 0) {
		return;
	}
	gm_ResolveEntityById(&resolvedTarget, 0, 0, ((HE_ACTION_RECORD*) entity)->f_10);
	if (resolvedTarget == 0) {
		return;
	}
	p = (unsigned short*) (entity + 0xc8);
	memset(slots, 0, sizeof(slots));
	sp = slots;
	n = 0;
	for (i = 4; i != 0; i--) {
		if (*p != 0) {
			sp->id = *p;
			n++;
			sp++;
		}
		p++;
	}
	if (n != 0) {
		gm_CheckEntityObjectSlots((char*) ownerRec, n, slots, &counts);
		queued = 0;
		for (sp = slots, p = (unsigned short*) (entity + 0xc8); n > 0; p++, sp++, n--) {
			if (*p != 0) {
				item = sp->item;
				if (item != 0) {
					if (*(int*) (item + 0xe) >= 3) {
						((HE_ACTION_RECORD*) entity)->f_ac.s32 += (int) gm_GetSeasonPrice(*p, gm_ActiveTownIndex);
					}
					else {
						cm_SendSellObjekt(
							ownerRec->entity_id.s32,
							-1,
							handles[queued++] = *p,
							1,
							gm_ActiveTownIndex,
							0
						);
					}
				}
				else if (counts.total >= 6) {
					((HE_ACTION_RECORD*) entity)->f_ac.s32 += (int) gm_GetSeasonPrice(*p, gm_ActiveTownIndex);
				}
				else {
					counts.total++;
					cm_SendSellObjekt(ownerRec->entity_id.s32, -1, handles[queued++] = *p, 1, gm_ActiveTownIndex, 0);
				}
			}
		}
		if (queued != 0) {
			io_FormatTextBuffer(msg, 0x41f2, *(unsigned int*) (entity + 0xac));
			goto done_format;
		}
	}
	io_FormatTextBuffer(msg, 0x41f1, *(unsigned int*) (entity + 0xac));
done_format:
	cm_RequestTransferCurrencyNoKill(ownerRec->entity_id.s32, -1, gm_ActiveTownIndex, *(unsigned int*) (entity + 0xac));
	io_FormatTextBuffer(buf, 0x41f0, resolvedTarget, msg);
	he_PostEntityMessage(ownerRec->entity_id.s32, -1, buf, 0, 0x5ff, 0);
}
