#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct Slots {
	int v[0x2d];
	char* obj;
} Slots;
// SIZE 0xb8
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/vfs/vfs.h"
extern unsigned char* lpGebaeudePROT;
extern char gm_TownTable[];
extern unsigned char gm_ActiveTownIndex;

int* __cdecl gm_GetChainNodeAtIndex(int, int);
char* __cdecl gm_ResolveParentEntity(char*);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);
int __cdecl gm_CollectBuildingStock(char*, Slots*, int);
int __cdecl gm_CalcEntityInventoryStats(char*, Slots*);
char* __cdecl gm_FindCityItemHolder(int);
char* __cdecl gm_QueryEntities(int, int, int, ...);
int __cdecl gm_GetMsgField(char*, char*);
int __cdecl gm_eval_SlotVoll(char*, int, int);
float __cdecl gm_GetSeasonPrice(int, unsigned char);
int __cdecl gm_GetSeasonTreasury(char*, char);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
int __cdecl cm_SendSellObjekt(int, int, int, int, char, int);

/* ADDRESS: GOLD 0x004bfc60 */
/* ADDRESS: GOLDTL 0x004c0460 */
/* ADDRESS: GOLDDE 0x004adfe0 */
void __cdecl he_BuyTransportCargoAtStop(OBJECT_INSTANCE* e, char who)
{
	int* p;
	BUILDING_RECORD* q;
	char* par;
	int k;
	BUILDING_PROTOTYPE *t;
	Slots a = {0};
	Slots b = {0};
	char name[0x80];
	char text[0x400];
	char* src;
	char* o;
	int n;
	int m;
	int val;
	int* d;

	if (e->f_29.s32 == 0) {
		return;
	}
	d = gm_GetChainNodeAtIndex(e->f_29.s32, e->f_2d.s32);
	par = gm_ResolveParentEntity((char *) e);
	q = (BUILDING_RECORD*) gm_SearchTable67(d[1]);
	if (q == 0) {
		return;
	}
	t = &((BUILDING_PROTOTYPE *)lpGebaeudePROT)[q->type.u8];
	if (t->category != 10 && t->category != 0x1c) {
		if (gm_CollectBuildingStock((char *) q, &a, 0) == 0) {
			return;
		}
	}
	if (gm_CalcEntityInventoryStats((char *) e, &b) == 0) {
		return;
	}
	for (k = 3, p = d + 2; k != 0; k--, p += 2) {
		if (p[0] == 0) {
			continue;
		}
		val = 0;
		if (t->category == 10) {
			src = gm_FindCityItemHolder(p[0]);
		} else if (t->category == 0x1c) {
			src = gm_QueryEntities(q->f_5d.s32, 2, 0, 0x1dc, 6);
		} else {
			src = a.obj;
		}
		o = gm_QueryEntities(*(int*) (src + 0x14), 1, 0, p[0]);
		if (o == 0) {
			continue;
		}
		n = p[1];
		if (n >= gm_GetMsgField(src, o)) {
			n = gm_GetMsgField(src, o);
		}
		m = gm_eval_SlotVoll(b.obj, p[0], n);
		if (q->slot_index.s16 != ((ENTITY_SLOT*) par)->entity_index.s16) {
			if (t->category == 10) {
				val = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) o)->type.u16, gm_ActiveTownIndex) * 1.1f);
			} else if (t->category == 0x1c) {
				val = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) o)->type.u16, q->f_65.c) * 1.1f);
			} else {
				val = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) o)->type.u16, gm_ActiveTownIndex) * q->f_49.f32);
			}
		}
		if (m > 0) {
			if (gm_GetSeasonTreasury(par, who) < m * val) {
				txt_GetCitySelectInfo(gm_TownTable + who * 756, name);
				io_FormatTextBuffer(text, 0x42f0, name, 0xc14, name, who);
				he_PostEntityMessage(((ENTITY_SLOT*) par)->entity_id.s32, -1, text, 0, 0x5ef, "");
			}
			cm_SendSellObjekt(*(int*) (b.obj + 2), *(int*) (src + 2), p[0], m, who, val);
		}
	}
}
