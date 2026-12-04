#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct Slots {
	int v[0x2d];
	char* obj;
} Slots;
// SIZE 0xb8
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
extern float g_664174;

int* __cdecl gm_GetChainNodeAtIndex(int, int);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);
int __cdecl gm_CollectBuildingStock(char*, Slots*, int);
short* __cdecl gm_ResolveParentEntity(short*);
int __cdecl gm_CalcEntityInventoryStats(char*, Slots*);
char* __cdecl gm_FindCityItemHolder(int);
char* __cdecl gm_QueryEntities(int, int, int, ...);
int __cdecl gm_GetMsgField(char*, char*);
int __cdecl gm_eval_SlotVoll(char*, int, int);
float __cdecl gm_GetSeasonPrice(int, unsigned char);
int __cdecl gm_GetSeasonTreasury(char*, int);
int __cdecl cm_SendSellObjekt(int, int, int, int, int, int);

/* ADDRESS: GOLDTL 0x004c0240 */
/* ADDRESS: GOLDDE 0x004addc0 */
void __cdecl he_UnloadTransportCargoAtStop(OBJECT_INSTANCE* route, int difficulty)
{
	char* rec;
	char* t;
	char* v4;
	BUILDING_RECORD* pkt;
	char* src;
	char* item;
	int n;
	int c;
	int cnt;
	int val;
	Slots buf;
	Slots stats;

	if (route->f_29.s32 == 0) {
		return;
	}
	rec = (char*) gm_GetChainNodeAtIndex(route->f_29.s32, route->f_2d.s32);
	pkt = (BUILDING_RECORD*) gm_SearchTable67(*(int*) (rec + 4));
	if (pkt == 0) {
		return;
	}
	t = (char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[pkt->type.u8];
	if ((((char)(((BUILDING_PROTOTYPE*)t)->category)) != 0xa && ((char)(((BUILDING_PROTOTYPE*)t)->category)) != 0x1c) && gm_CollectBuildingStock((char *) pkt, &buf, 0) == 0) {
		return;
	}
	v4 = (char*) gm_ResolveParentEntity((short*) route);
	if (gm_CalcEntityInventoryStats((char *) route, &stats) == 0) {
		return;
	}
	rec += 0x20;
	for (cnt = 3; cnt != 0; cnt--) {
		if (*(int*) rec != 0) {
			if (((char)(((BUILDING_PROTOTYPE*)t)->category)) == 0xa) {
				src = gm_FindCityItemHolder(*(int*) rec);
			} else if (((char)(((BUILDING_PROTOTYPE*)t)->category)) == 0x1c) {
				src = gm_QueryEntities(pkt->f_5d.s32, 2, 0, 0x1db, 6);
			} else {
				src = buf.obj;
			}
			item = gm_QueryEntities(*(int*) (stats.obj + 0x14), 1, 0, *(int*) rec);
			if (item != 0) {
				n = *(int*) (rec + 4);
				if (!(n < gm_GetMsgField(stats.obj, item))) {
					n = gm_GetMsgField(stats.obj, item);
				}
				c = gm_eval_SlotVoll(src, *(int*) rec, n);
				if (c > 0) {
					val = 0;
					if (pkt->slot_index.u16 != ((ENTITY_SLOT*) v4)->entity_index.u16) {
						if (((char)(((BUILDING_PROTOTYPE*)t)->category)) == 0xa) {
							val = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) item)->type.u16, gm_ActiveTownIndex) *
								     g_664174);
						} else {
							val = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) item)->type.u16, gm_ActiveTownIndex) *
								     pkt->f_49.f32);
						}
					}
					if (gm_GetSeasonTreasury(v4, difficulty) >= val * c) {
						cm_SendSellObjekt(*(int*) (src + 2), *(int*) (stats.obj + 2),
							     *(int*) rec, c, difficulty, val);
					}
				}
			}
		}
		rec += 8;
	}
}
