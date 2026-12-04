#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned char gm_ActiveTownIndex;
extern char gm_EntitySlotTable[][0x21c];

typedef struct {
	unsigned short id;
	unsigned char type;
	char pad[0x21c - 3];
} OWNER_HEADER_STUB;

int __cdecl gm_AccumulateTyped2(void*);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
float __cdecl gm_GetSeasonPrice(int id, unsigned char a);

/* ADDRESS: GOLD 0x00509cb0 */
/* ADDRESS: GOLDTL 0x0050d0c0 */
/* ADDRESS: GOLDDE 0x004f7e50 */
int __cdecl gm_CalcOwnerAndStockValue(char* bld, int flag)
{
	char* unused;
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
		slot = gm_QueryEntities(*(int*) (bld + 0x5d), 2, 6, 0, 0x2a);
		if (slot != 0) {
			slot = gm_QueryEntities(slot->children, 1, 5);
			if (slot != 0) {
				do {
					val = (int) (gm_GetSeasonPrice(slot->type.u16,
					                          gm_ActiveTownIndex)
					             + (float) val);
					slot = gm_NextEntityQueryMatch();
				} while (slot != 0);
			}
		}
	}
	return val;
}
