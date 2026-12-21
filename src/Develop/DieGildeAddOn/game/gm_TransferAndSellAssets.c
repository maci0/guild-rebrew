#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern double dbl_0_001;
extern double dbl_0_07;

char* gm_QueryEntities(int, int, int, ...);
int gm_AccumulateTyped2(char* entity);
int cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
float gm_GetSeasonPrice(int id, unsigned char a);
unsigned int cut_RandMod(unsigned int n);
int __ftol(void);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char* entity);

/* ADDRESS: GOLD 0x004d3d10 */
/* ADDRESS: GOLDTL 0x004d5110 */
/* ADDRESS: GOLDDETL 0x004c2060 */
/* ADDRESS: GOLDDE 0x004d3d10 */
int gm_TransferAndSellAssets(char* bld1, char* bld2, char* entity, char* otherEntity)
{
	char* p1;
	OBJECT_INSTANCE* p2;
	OBJECT_INSTANCE* match;
	int v;
	int delay;

	p1 = gm_QueryEntities(*(int*) (bld2 + 0x5d), 2, 6, 0, 0x116);
	p2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (bld1 + 0x5d), 2, 6, 0, 0x2a);
	v = gm_AccumulateTyped2(otherEntity);
	v = v < 0 ? 0 : v;
	if (v >= 0x9c400) {
		v = 0x9c400;
	}
	v = (((double) cut_RandMod(0x32) * dbl_0_001 + dbl_0_07) * v);
	cm_RequestMoveCredits(*(int*) (entity + 4), *(int*) (otherEntity + 4), gm_ActiveTownIndex, v);
	if (p2 != 0 && p1 != 0) {
		match = (OBJECT_INSTANCE*) gm_QueryEntities(p2->children, 1, 5);
		while (match != 0) {
			delay = (((double) (cut_RandMod(0x14) + 0x50) * 0.01) * match->quantity);
			if (delay < 1) {
				delay = 1;
			}
			cm_SendSellObjekt(
				*(int*) (p1 + 2),
				p2->entity_id.s32,
				(unsigned int) (unsigned short) match->type.s16,
				delay,
				gm_ActiveTownIndex,
				0
			);
			v = (gm_GetSeasonPrice(match->type.u16, gm_ActiveTownIndex) * delay + v);
			match = gm_NextEntityQueryMatch();
		}
	}
	p1 = (char*) gm_GetEntityTableEntry(entity);
	if (p1 != 0) {
		*(int*) (p1 + 0x1c) += v;
	}
	return v;
}
