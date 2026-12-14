#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* g_entity_ptr;
extern char* gm_MarketEntity;
int gm_QueryEntities(int, ...);
int gm_FindCityItemHolder(int);
int gm_GetStorageSlotCapacity(int, int);
int gm_GetMsgField(int, int);
float gm_GetSeasonPrice(int id, unsigned char a);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4eedf0: addresses read from its body (D18) */
#define ADDR_86805C 0x8100fc
#elif defined(REBREW_GOLD)
#define ADDR_86805C 0x7e3f3c
#else
#define ADDR_86805C 0x86805c
#endif
#if defined(REBREW_GOLD)
#define ADDR_868C40 0x7e4b20
#define ADDR_868C44 0x7e4b24
#define ADDR_868C48 0x7e4b28
#define ADDR_868C4C 0x7e4b2c
#define ADDR_868C50 0x7e4b30
#define ADDR_868C54 0x7e4b34
#define ADDR_868C58 0x7e4b38
#else
#define ADDR_868C40 0x868c40
#define ADDR_868C44 0x868c44
#define ADDR_868C48 0x868c48
#define ADDR_868C4C 0x868c4c
#define ADDR_868C50 0x868c50
#define ADDR_868C54 0x868c54
#define ADDR_868C58 0x868c58
#endif
/* ADDRESS: GOLDTL 0x00503a70 */
/* ADDRESS: GOLDDE 0x004eedf0 */
int gm_CollectItemSuppliers(int itemId)
{
	char* p;
	int count;
	int n;
	int v3;
	int v4;
	int v5;
	int v6;
	int v7;
	int v8;
	int v9;
	int v10;
	int t;
	float f;
	int tmp[6];

	if (!lpGebaeudePROT) {
		return 1;
	}
	count = 0;
	*(int*) ADDR_86805C = count;
	n = 0x58;
	p = (char*) g_entity_ptr;
	do {
		if (*p) {
			v10 = count * 0x18;
			v4 = 0;
			*(int*) (v10 + ADDR_868C40) = 0;
			*(int*) (v10 + ADDR_868C48) = 0;
			*(int*) (v10 + ADDR_868C54) = 0;
			if (p == gm_MarketEntity) {
				v6 = gm_FindCityItemHolder(itemId);
				if (v6) {
					v7 = gm_QueryEntities(*(int*) (v6 + 0x14), 1, 0, itemId);
					if (v7) {
						v10 = *(int*) ADDR_86805C * 0x18;
						*(char**) (v10 + ADDR_868C40) = p;
						*(int*) (v10 + ADDR_868C44) = v6;
						*(void**) (v10 + ADDR_868C48) = (void*) v7;
						v9 = gm_GetMsgField(v6, v7) -
							 ((unsigned int) (gm_GetStorageSlotCapacity(v6, *(unsigned short*) v7) * *(int*) (v7 + 0x1c)
							  ) >>
							  2);
						count = *(int*) ADDR_86805C;
						*(volatile int*) (count * 0x18 + ADDR_868C4C) = v9;
						v9 = v9 & (v9 < 0 ? -1 : 0);
						*(int*) (count * 0x18 + ADDR_868C4C) = v9;
						count++;
						*(int*) ADDR_86805C = count;
					}
				}
			}
			else {
				v7 = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0xff);
				if (v7) {
					v7 = gm_QueryEntities(*(int*) (v7 + 0x14), 1, 0, itemId);
					if (v7) {
						v10 = *(int*) ADDR_86805C * 0x18;
						*(char**) (v10 + ADDR_868C40) = p;
						*(int*) (v10 + ADDR_868C54) = 1;
						v4 = 1;
					}
				}
				v6 = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x2a);
				if (v6) {
					v7 = gm_QueryEntities(*(int*) (v6 + 0x14), 1, 0, itemId);
					if (v7) {
						v10 = *(int*) ADDR_86805C * 0x18;
						*(char**) (v10 + ADDR_868C40) = p;
						*(int*) (v10 + ADDR_868C44) = v6;
						*(void**) (v10 + ADDR_868C48) = (void*) v7;
						v9 = gm_GetMsgField(v6, v7) -
							 ((unsigned int) (gm_GetStorageSlotCapacity(v6, *(unsigned short*) v7) * *(int*) (v7 + 0x1c)
							  ) >>
							  2);
						count = *(int*) ADDR_86805C;
						*(volatile int*) (count * 0x18 + ADDR_868C4C) = v9;
						v9 = v9 & (v9 < 0 ? -1 : 0);
						*(int*) (count * 0x18 + ADDR_868C4C) = v9;
						count++;
						*(int*) ADDR_86805C = count;
					}
					else if (v4) {
						count = *(int*) ADDR_86805C;
						count++;
						*(int*) ADDR_86805C = count;
					}
				}
				else if (v4) {
					count = *(int*) ADDR_86805C;
					count++;
					*(int*) ADDR_86805C = count;
				}
			}
			count = *(int*) ADDR_86805C;
		}
		p += 0xa9;
	} while (--n);
	v6 = 0;
	if (count > 0) {
		p = (char*) ADDR_868C50;
		do {
			*(float*) p = gm_GetSeasonPrice(itemId, gm_ActiveTownIndex) * *(float*) (*(int*) (p - 0x10) + 0x49);
			v6++;
			p += 0x18;
		} while (v6 < *(int*) ADDR_86805C);
		count = *(int*) ADDR_86805C;
	}
	if (count > 0) {
		v4 = 1;
		v5 = 0;
		while (v4 - 1 < count) {
			if (v4 < count) {
				v7 = v5 + ADDR_868C58;
				for (t = count - v4; t; --t) {
					if (*(float*) (v7 + 0x10) > *(float*) (v5 + ADDR_868C50)) {
						memcpy(tmp, (void*) (v5 + ADDR_868C40), 0x18);
						memcpy((void*) (v5 + ADDR_868C40), (void*) v7, 0x18);
						memcpy((void*) v7, tmp, 0x18);
					}
					v7 += 0x18;
				}
			}
			v4++;
			v5 += 0x18;
		}
	}
	return 0;
}
