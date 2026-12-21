/* clang-format off */
#include "Develop/DieGildeAddOn/game/goods_plan.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
typedef struct Ware {
	unsigned short id;
	char pad2[0x1a];
	int unit;
} Ware;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int gm_GetStorageSlotCapacity(char* pkt, int item_id);
int gm_GetMsgField(char* pkt, Ware* q);
float gm_GetSeasonPrice(int id, unsigned char k);
float eval_ObjektPreis2Credits(int id, int pct);
char* gm_FindCityItemHolder(int id);
Ware* gm_QueryEntities(int, int, int, int);

/* ADDRESS: GOLD 0x0047ec10 */
/* ADDRESS: GOLDTL 0x0047e0e0 */
/* ADDRESS: GOLDDETL 0x0046d090 */
/* ADDRESS: GOLDDE 0x0047ec20 */
void ai_PlanResourceRestock(int building, char* pkt)
{
	float ratio;
	char* town;
	Ware* w;
	int want;
	int i;

	for (i = 0; i < ai_ResourceRequestCount; i++) {
		if ((ai_ResourceRequests[i].flags & 0x20) == 0 && (ai_ResourceRequests[i].flags & 0x200) == 0 &&
			ai_ResourceRequests[i].allocated == 0 &&
			ai_ResourceRequests[i].stock < gm_GetStorageSlotCapacity(pkt, ai_ResourceRequests[i].goods_id) / 4) {
			ratio = gm_GetSeasonPrice(ai_ResourceRequests[i].goods_id, gm_ActiveTownIndex) /
					eval_ObjektPreis2Credits(ai_ResourceRequests[i].goods_id, 100);
			if (ratio < 0.8f) {
				ai_ResourceRequests[i].supplier = 0;
				want = ((1.0f - ratio) * ai_ResourceRequests[i].capacity);
				ai_ResourceRequests[i].requested = want;
				if (want >= ai_ResourceRequests[i].capacity) {
					want = ai_ResourceRequests[i].capacity;
				}
				ai_ResourceRequests[i].requested = want;
				town = gm_FindCityItemHolder(ai_ResourceRequests[i].goods_id);
				if (town != 0) {
					w = gm_QueryEntities(((OBJECT_INSTANCE*) town)->children, 1, 0, ai_ResourceRequests[i].goods_id);
					if (w != 0) {
						if (gm_GetMsgField(town, w) -
								(int) ((unsigned int) (gm_GetStorageSlotCapacity(town, w->id) * w->unit) >> 2) >=
							5) {
							ai_ResourceRequests[i].supplier = gm_MarketEntity;
						}
					}
				}
			}
		}
	}
}
