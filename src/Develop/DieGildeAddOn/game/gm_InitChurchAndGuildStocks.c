#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
extern unsigned char gm_ActiveTownIndex;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_AddObjekt(void);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
OBJECT_INSTANCE* gm_AllocObjekt(int, int, int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x004fd220 */
/* ADDRESS: GOLDDE 0x0050f0b0 */
void gm_InitChurchAndGuildStocks(void)
{
	int kinds[4];
	int ids[8];
	int* p;
	int kind;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* a;
	OBJECT_INSTANCE* b;
	int v;
	int i;

	kinds[0] = 0x20;
	kind = 0x20;
	kinds[1] = 0x1f;
	kinds[2] = 0x1e;
	kinds[3] = 0;
	p = kinds;
	do {
		for (s = gm_StartFilteredEntitySearch(1, 0, kind); s != 0; s = (BUILDING_RECORD*) gm_FindNextFilteredEntity()) {
			a = gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xff);
			b = gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xfe);
			if (a == 0) {
				a = gm_AllocObjekt(s->entity_id.s32, 0xff, 1);
			}
			if (b == 0) {
				b = gm_AllocObjekt(s->entity_id.s32, 0xfe, 1);
			}
			memset(ids, 0, sizeof(ids));
			switch (kind) {
			case 0x1e:
				ids[0] = 0x1b7;
				ids[1] = 0x1b8;
				ids[2] = 0x1b9;
				break;
			case 0x1f:
				ids[0] = 0x1ba;
				ids[1] = 0x1bb;
				ids[2] = 0x1bc;
				break;
			case 0x20:
				ids[0] = 0x1bd;
				ids[1] = 0x1bf;
				ids[2] = 0x1be;
				ids[3] = 0x1c0;
				break;
			}
			for (i = 0; i < 8; i++) {
				if (ids[i] == 0) {
					continue;
				}
				if (s->type.u8 == 0x1e) {
					cm_SendSellObjekt(a->entity_id.s32, -1, ids[i], 2, (*(char*) &gm_ActiveTownIndex), 0);
				}
				else {
					cm_SendSellObjekt(a->entity_id.s32, -1, ids[i], 2 - (i != 0), (*(char*) &gm_ActiveTownIndex), 0);
					if (i == 0) {
						cm_SendSellObjekt(
							b->entity_id.s32,
							-1,
							ids[0],
							gm_RandomMod(0x14) + 0x14,
							(*(char*) &gm_ActiveTownIndex),
							0
						);
					}
				}
				switch (ids[i]) {
				case 0x1bd:
					v = 0x1d0;
					break;
				case 0x1bf:
					v = 0x1d2;
					break;
				case 0x1be:
					v = 0x1d1;
					break;
				case 0x1c0:
					v = 0x1d3;
					break;
				case 0x1b7:
					v = 0x1ca;
					break;
				case 0x1b8:
					v = 0x1cb;
					break;
				case 0x1b9:
					v = 0x1cc;
					break;
				case 0x1bb:
					v = 0x1ce;
					break;
				case 0x1bc:
					v = 0x1cf;
					break;
				default:
					continue;
				}
				cm_SendSellObjekt(a->entity_id.s32, -1, v, 2 - (i != 0), (*(char*) &gm_ActiveTownIndex), 0);
			}
		}
	} while ((kind = *++p) != 0);
}
