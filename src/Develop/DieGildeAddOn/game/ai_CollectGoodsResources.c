/* Collects the goods ids of the two id lists (VA_100E760, VA_100E720) into the */
/* segment table, then adds each production record's stock to the matching */
/* segments. The second list prices its entries by the first list's id at the */
/* same index. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct Stats {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} Stats;
/* SIZE 0xb8 */

#include "Develop/DieGildeAddOn/game/game_data.h"

#ifdef REBREW_GOLD
#define VA_100E720 0xf8a0a0
#define VA_100E760 0xf8a0e0
#else
#define VA_100E720 ((int) ai_ArmorGoodsIds)
#define VA_100E760 ((int) ai_WeaponGoodsIds)
#endif

float gm_GetSeasonPrice(int id, unsigned char k);
int gm_GetMsgObjektField(char* b, int id);
int gm_eval_SlotVoll(char*, int, int);
char* he_StartHandlungSearch(int, int, int, int, int);
char* he_fn_Handlung(void);
char* gm_FindRecordById(int);
int gm_CalcEntityInventoryStats(char* e, Stats* s);

/* ADDRESS: GOLD 0x486180 */
/* ADDRESS: GOLDDETL 0x00474600 */
/* ADDRESS: GOLD 0x00486180 */
/* ADDRESS: GOLDDE 0x00486190 */
void ai_CollectGoodsResources(ENTITY_SLOT* a, char* b)
{
	int i;
	int j;
	int k;
	int m;
	int found;
	unsigned short id;
	char* e;
	char* r;
	Stats st;

	for (j = 0; ai_WeaponGoodsIds[j] != 0; j++) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == ai_WeaponGoodsIds[j]) {
				break;
			}
		}
		if (i >= ai_ResourceRequestCount) {
			ai_ResourceRequests[ai_ResourceRequestCount].goods_id = ai_WeaponGoodsIds[j];
			ai_ResourceRequests[ai_ResourceRequestCount].parent_index = -1;
			ai_ResourceRequests[ai_ResourceRequestCount].supplier = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_10 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].requested = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_18 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].price =
				gm_GetSeasonPrice(ai_WeaponGoodsIds[j], gm_ActiveTownIndex);
			ai_ResourceRequests[ai_ResourceRequestCount].allocated = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].state_30 = 0x81;
			ai_ResourceRequests[ai_ResourceRequestCount].flags = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = gm_GetMsgObjektField(b, ai_WeaponGoodsIds[j]);
			ai_ResourceRequests[ai_ResourceRequestCount].capacity = gm_eval_SlotVoll(b, ai_WeaponGoodsIds[j], 1000000);
			ai_ResourceRequestCount++;
		}
	}
	for (j = 0; ai_ArmorGoodsIds[j] != 0; j++) {
		for (i = 0; i < ai_ResourceRequestCount; i++) {
			if (ai_ResourceRequests[i].goods_id == ai_ArmorGoodsIds[j]) {
				break;
			}
		}
		if (i >= ai_ResourceRequestCount) {
			ai_ResourceRequests[ai_ResourceRequestCount].goods_id = ai_ArmorGoodsIds[j];
			ai_ResourceRequests[ai_ResourceRequestCount].parent_index = -1;
			ai_ResourceRequests[ai_ResourceRequestCount].supplier = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_10 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].requested = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].unk_18 = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].price =
				gm_GetSeasonPrice(ai_WeaponGoodsIds[j], gm_ActiveTownIndex);
			ai_ResourceRequests[ai_ResourceRequestCount].allocated = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].state_30 = 0x81;
			ai_ResourceRequests[ai_ResourceRequestCount].flags = 0;
			ai_ResourceRequests[ai_ResourceRequestCount].stock = gm_GetMsgObjektField(b, ai_ArmorGoodsIds[j]);
			ai_ResourceRequests[ai_ResourceRequestCount].capacity = gm_eval_SlotVoll(b, ai_ArmorGoodsIds[j], 1000000);
			ai_ResourceRequestCount++;
		}
	}
	for (e = he_StartHandlungSearch(2, 0, 0xb, 3, *(int*) (a->home_building.p + 1)); e != 0; e = he_fn_Handlung()) {
		r = gm_FindRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (r == 0) {
			continue;
		}
		gm_CalcEntityInventoryStats(r, &st);
		for (k = 0; k < st.slot_limit; k++) {
			id = st.goods_ids[k];
			if (id == 0) {
				continue;
			}
			found = 0;
			for (m = 0; found == 0 && m < 3; m++) {
				if (((unsigned short*) (e + 0xd0))[m] == id) {
					found = 1;
				}
			}
			if (found == 0) {
				for (i = 0; i < ai_ResourceRequestCount; i++) {
					if (id == ai_ResourceRequests[i].goods_id) {
						ai_ResourceRequests[i].allocated += st.quantities[k];
					}
				}
			}
		}
		for (m = 0; m < 3; m++) {
			if (((unsigned short*) (e + 0xd6))[m] != 0) {
				for (i = 0; i < ai_ResourceRequestCount; i++) {
					if (((unsigned short*) (e + 0xd6))[m] == ai_ResourceRequests[i].goods_id) {
						ai_ResourceRequests[i].allocated += ((int*) (e + 0xdc))[m];
					}
				}
			}
		}
	}
}
