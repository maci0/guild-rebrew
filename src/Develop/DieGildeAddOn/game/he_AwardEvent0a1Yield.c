#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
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


ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int a1);
int __cdecl gm_ResolveEntityById(void** out, void** a2, void** a3, int a4);
void __cdecl gm_CheckEntityObjectSlots(char* e, int n, Slot57ceb0* slots, Counts57ceb0* cnt);
int __cdecl io_FormatTextBuffer(char* dst, int id, ...);
int __cdecl cm_SendSellObjekt(int a1, int a2, short a3, int a4, char a5, int a6);
void __cdecl cm_RequestTransferCurrencyNoKill(int a1, int a2, char a3, int a4);
float __cdecl gm_GetSeasonPrice(int id, unsigned char a);
int __cdecl he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

/* ADDRESS: GOLDTL 0x0057ceb0 */
/* ADDRESS: GOLDDE 0x00562ce0 */
void __cdecl he_AwardEvent0a1Yield(char* entity)
{
	char buf[0x200];
	char msg[0x100];
	Slot57ceb0 slots[4];
	Counts57ceb0 counts;
	int handles[4];
	unsigned short* p;
	ENTITY_SLOT* ownerRec;
	char* item;
	int id;
	int n;
	int queued;
	int i;
	void* resolvedTarget;

	ownerRec = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->owner);
	if (ownerRec == 0) {
		return;
	}
	gm_ResolveEntityById(&resolvedTarget, 0, 0, ((HE_ACTION_RECORD*) entity)->f_10);
	if (resolvedTarget == 0) {
		return;
	}
	memset(slots, 0, sizeof(slots));
	n = 0;
	p = (unsigned short*) (entity + 0xc8);
	for (i = 0; i < 4; i++) {
		if (*p != 0) {
			slots[n].id = *p;
			n++;
		}
		p++;
	}
	if (n != 0) {
		gm_CheckEntityObjectSlots((char *) ownerRec, n, slots, &counts);
		queued = 0;
		p = (unsigned short*) (entity + 0xc8);
		for (i = 0; i < n; i++) {
			if (*p != 0) {
				id = *p;
				item = slots[i].item;
				if (item != 0) {
					if (*(int*) (item + 0xe) < 3) {
						handles[queued++] = id;
						cm_SendSellObjekt(ownerRec->entity_id.s32, -1, id, 1, gm_ActiveTownIndex, 0);
						goto next;
					}
					((HE_ACTION_RECORD*) entity)->f_ac.s32 += (int) gm_GetSeasonPrice(id, gm_ActiveTownIndex);
					goto next;
				}
				if (counts.total < 6) {
					counts.total++;
					handles[queued++] = id;
					cm_SendSellObjekt(ownerRec->entity_id.s32, -1, id, 1, gm_ActiveTownIndex, 0);
					goto next;
				}
				((HE_ACTION_RECORD*) entity)->f_ac.s32 += (int) gm_GetSeasonPrice(id, gm_ActiveTownIndex);
			}
next:
			p++;
		}
		if (queued != 0) {
			io_FormatTextBuffer(msg, 0x41f2, *(unsigned int*) (entity + 0xac));
		}
		else {
			io_FormatTextBuffer(msg, 0x41f1, *(unsigned int*) (entity + 0xac));
		}
	}
	else {
		io_FormatTextBuffer(msg, 0x41f1, *(unsigned int*) (entity + 0xac));
	}
	cm_RequestTransferCurrencyNoKill(ownerRec->entity_id.s32, -1, gm_ActiveTownIndex, *(unsigned int*) (entity + 0xac));
	io_FormatTextBuffer(buf, 0x41f0, resolvedTarget, msg);
	he_PostEntityMessage(ownerRec->entity_id.s32, -1, buf, 0, 0x5ff, 0);
}
