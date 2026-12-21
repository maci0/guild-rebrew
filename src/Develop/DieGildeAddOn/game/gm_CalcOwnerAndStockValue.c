/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
int gm_AccumulateTyped2(char*);
#if !defined(REBREW_SERVER)
extern unsigned char gm_ActiveTownIndex;
extern char gm_EntitySlotTable[][0x21c];
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
float gm_GetSeasonPrice(int, unsigned char);
#endif

/* ADDRESS: GOLD 0x00509cb0 */
/* ADDRESS: GOLDTL 0x0050d0c0 */
/* ADDRESS: GOLDDETL 0x004f7e50 */
/* ADDRESS: GOLDDE 0x00509c80 */
int gm_CalcOwnerAndStockValue(char* bld, int flag)
{
	OBJECT_INSTANCE* slot;
	unsigned int i;
	int val;

	val = 0;
	if (*(unsigned short*) (bld + 0x27) != 0xffff) {
		i = *(unsigned short*) (bld + 0x27);
		if ((unsigned char) gm_EntitySlotTable[i][2] < 0xa) {
			val = gm_AccumulateTyped2(gm_EntitySlotTable[i]);
		}
	}
	if (flag != 0) {
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (bld + 0x5d), 2, 6, 0, 0x2a);
		if (slot != 0) {
			slot = (OBJECT_INSTANCE*) gm_QueryEntities(slot->children, 1, 5);
			if (slot != 0) {
				do {
					val = (gm_GetSeasonPrice(slot->type.u16, gm_ActiveTownIndex) + (float) val);
					slot = gm_NextEntityQueryMatch();
				} while (slot != 0);
			}
		}
	}
	return val;
}
