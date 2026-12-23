#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLD)
#define SLOT_TABLE_END ((int) g_entity_base + 0x170)
#else
extern char g_85a210[];
#define SLOT_TABLE_END ((int) &g_85a210)
#endif
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include <stdlib.h>
extern int gm_QueuedCommandCount;
extern unsigned char gm_ActiveTownIndex;
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
char* gm_FindPublicTreasury(int a);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
extern unsigned char g_entity_base[];
int gm_ConvertUnitsToAmount(int a, unsigned char b);
void cm_StepCommandQueue(void);
int gm_AccumulateTyped2(char* rec);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
float gm_ApplyEntityHealthDelta(unsigned short, int);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);

/* ADDRESS: GOLD 0x004fa580 */
/* ADDRESS: GOLDTL 0x004fcc20 */
/* ADDRESS: GOLDDETL 0x004e8750 */
/* ADDRESS: GOLDDE 0x004fa580 */
int gm_UpdateBuildingSubsidies()
{
	int handle;
	GM_LAW_ENTRY law;
	int i;
	int n;
	int r;
	char* rec;
	char* q;
	char* e;

	handle = (int) gm_FindPublicTreasury(1);
	gm_GetLawEntry(5, &law);
	r = 0xe - law.value;
	n = gm_ConvertUnitsToAmount(r, gm_ActiveTownIndex);
	i = 0;
	gm_QueuedCommandCount = 0;
	q = (char*) ((int) &gm_EntitySlotTable + 0x170);
	do {
		rec = q - 0x170;
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if (*(unsigned short*) rec != 0xffff && *(unsigned char*) (rec + 8) != 0 && *(unsigned char*) (rec + 2) == 0 &&
			*(int*) (rec + 0x170) != 0) {
			e = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) *(int*) (rec + 0x170)];
			r = gm_AccumulateTyped2(rec);
			if (r < 0) {
				int obj;

				obj = *(int*) (rec + 0x16c);
				if (*(int*) (rec + 0x16c) == 0 && *(int*) (rec + 0x5c) == -1) {
					r = abs(r);
					if (r > n * 2) {
						gm_ApplyEntityHealthDelta(i, 0xffffec78);
						goto inc;
					}
				}
				if (obj != 0) {
					cm_RequestCopyEntityData(
						((ENTITY_RECORD*) &gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)].entity_id,
						*(int*) (rec + 4),
						-0xa,
						1
					);
					gm_QueuedCommandCount++;
				}
			}
			if (*e == 1) {
				cm_RequestTransferCurrencyNoKill(((OBJECT_INSTANCE*) handle)->entity_id.s32, *(int*) (rec + 4), 0, n);
			inc:
				gm_QueuedCommandCount++;
			}
		}
		q += sizeof(ENTITY_RECORD);
		i++;
	} while ((int) q < SLOT_TABLE_END);
	gm_QueuedCommandCount = 0;
}
