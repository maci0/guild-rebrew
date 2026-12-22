/* Collects the town buildings that stock itemId into ai_SupplyCandidates and
 * sorts them by descending season-price score. */
#include "Develop/DieGildeAddOn/game/ai_supply_candidate.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern unsigned char* g_entity_ptr;
char* gm_QueryEntities(int, ...);
char* gm_FindCityItemHolder(int);
int gm_GetStorageSlotCapacity(char*, int);
int gm_GetMsgField(char*, char*);
float gm_GetSeasonPrice(int id, unsigned char a);

/* ADDRESS: GOLDTL 0x00503a70 */
/* ADDRESS: GOLDDETL 0x004eedf0 */
/* ADDRESS: GOLDDE 0x00500c20 */
/* ADDRESS: GOLD 0x00500c20 */
int gm_CollectItemSuppliers(int itemId)
{
	unsigned char* p;
	char* holder;
	char* slot;
	char* building;
	int direct;
	int limit;
	int i;
	int j;
	AI_SUPPLY_CANDIDATE tmp;

	if (lpGebaeudePROT == 0) {
		return 1;
	}
	gm_ItemSupplierCount = 0;
	p = g_entity_ptr;
	for (i = 0; i < 0x58; i++) {
		if (*p != 0) {
			direct = 0;
			ai_SupplyCandidates[gm_ItemSupplierCount].entity = 0;
			ai_SupplyCandidates[gm_ItemSupplierCount].holder_slot = 0;
			ai_SupplyCandidates[gm_ItemSupplierCount].unk_14 = 0;
			if ((char*) p == gm_MarketEntity) {
				holder = gm_FindCityItemHolder(itemId);
				if (holder != 0 && (slot = gm_QueryEntities(*(int*) (holder + 0x14), 1, 0, itemId)) != 0) {
					ai_SupplyCandidates[gm_ItemSupplierCount].entity = (char*) p;
					ai_SupplyCandidates[gm_ItemSupplierCount].unk_04 = (int) holder;
					ai_SupplyCandidates[gm_ItemSupplierCount].holder_slot = (int) slot;
					limit = gm_GetMsgField(holder, slot) -
							((unsigned int) (gm_GetStorageSlotCapacity(holder, *(unsigned short*) slot) *
											 *(int*) (slot + 0x1c)) >>
							 2);
					ai_SupplyCandidates[gm_ItemSupplierCount].limit = limit;
					ai_SupplyCandidates[gm_ItemSupplierCount].limit =
						ai_SupplyCandidates[gm_ItemSupplierCount].limit < 0
							? 0
							: ai_SupplyCandidates[gm_ItemSupplierCount].limit;
					direct = 1;
				}
			}
			else {
				building = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0xff);
				if (building != 0 && gm_QueryEntities(*(int*) (building + 0x14), 1, 0, itemId) != 0) {
					ai_SupplyCandidates[gm_ItemSupplierCount].entity = (char*) p;
					ai_SupplyCandidates[gm_ItemSupplierCount].unk_14 = 1;
					direct = 1;
				}
				holder = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x2a);
				if (holder != 0 && (slot = gm_QueryEntities(*(int*) (holder + 0x14), 1, 0, itemId)) != 0) {
					ai_SupplyCandidates[gm_ItemSupplierCount].entity = (char*) p;
					ai_SupplyCandidates[gm_ItemSupplierCount].unk_04 = (int) holder;
					ai_SupplyCandidates[gm_ItemSupplierCount].holder_slot = (int) slot;
					limit = gm_GetMsgField(holder, slot) -
							((unsigned int) (gm_GetStorageSlotCapacity(holder, *(unsigned short*) slot) *
											 *(int*) (slot + 0x1c)) >>
							 2);
					ai_SupplyCandidates[gm_ItemSupplierCount].limit = limit;
					ai_SupplyCandidates[gm_ItemSupplierCount].limit =
						ai_SupplyCandidates[gm_ItemSupplierCount].limit < 0
							? 0
							: ai_SupplyCandidates[gm_ItemSupplierCount].limit;
					direct = 1;
				}

			}
			if (direct) {
				gm_ItemSupplierCount++;
			}
		}
		p += 0xa9;
	}
	for (i = 0; i < gm_ItemSupplierCount; i++) {
		ai_SupplyCandidates[i].score =
			gm_GetSeasonPrice(itemId, gm_ActiveTownIndex) * *(float*) (ai_SupplyCandidates[i].entity + 0x49);
	}
	for (i = 0; i < gm_ItemSupplierCount; i++) {
		for (j = i + 1; j < gm_ItemSupplierCount; j++) {
			if (ai_SupplyCandidates[j].score > ai_SupplyCandidates[i].score) {
				tmp = ai_SupplyCandidates[i];
				ai_SupplyCandidates[i] = ai_SupplyCandidates[j];
				ai_SupplyCandidates[j] = tmp;
			}
		}
	}
	return 0;
}
