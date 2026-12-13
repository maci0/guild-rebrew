#include "Develop/DieGildeAddOn/game/client_method_registry.h"
/* AI step: upgrade a guild workshop. Picks the workshop kind for the entity's
 * profession, then tries an upgrade order, a repair/expand order or a sale
 * order, writing the two 0x18-byte order records on success. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Blk24 {
	unsigned char kind;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	int e;
} Blk24;
/* SIZE 0x18 */

/* SIZE 0x24d */
typedef struct {
	char pad[0x247];
	unsigned char count;
	unsigned char max;
	char pad249[0x24d - 0x249];
} BuildingRow;

#include "Develop/DieGildeAddOn/game/game_data.h"

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int, unsigned char);
unsigned short gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int gm_CalcBuildingRepairCost(char*, int);
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
int gm_GetSeasonTreasury(char*, unsigned char);
float gm_GetSeasonPrice(int, unsigned char);

/* ADDRESS: GOLDTL 0x004a04b0 */
/* ADDRESS: GOLD 0x004a0a70 */
/* ADDRESS: GOLDDE 0x0048eee0 */
int ai_StartUpgradeZunft(int a0, char* e, int a2, Blk24* o1, Blk24* o2)
{
	Blk24 d;
	Blk24 c;
	Blk24 a;
	Blk24 b;
	int t;
	int need;
	int val;
	int flag;
	int r;
	unsigned short us;
	BUILDING_RECORD* w;
	OBJECT_INSTANCE* item;
	int price;
	BUILDING_PROTOTYPE* row;
	unsigned char k;
	char lvl;

	if (a2 != 0 || o1->kind != 0 || a0 != 0) {
		return 0;
	}
	k = e[0x169];
	if (k < 0x1e && k > 0x21) {
		return 0;
	}
	if (k == 0x1e) {
		w = gm_StartFilteredEntitySearch(1, 5, 0x17);
	}
	else if (k == 0x1f) {
		w = gm_StartFilteredEntitySearch(1, 5, 0x18);
	}
	else if (k == 0x20) {
		w = gm_StartFilteredEntitySearch(1, 5, 0x19);
	}
	else {
		w = gm_StartFilteredEntitySearch(1, 5, 0x1a);
	}
	if (w == 0) {
		return 0;
	}
	item = gm_QueryEntities(w->f_5d.s32, 2, 6, 0, 0x142);
	price = gm_SumQueryEntryValues(item->children, gm_ActiveTownIndex);
	lvl = w->f_5c.c;
	if (lvl < gm_RandomMod(0x10) + 0x32 && !(w->f_5a.c[0] & 4)) {
		a.a = w->entity_id.s32;
		a.kind = 4;
		a.b = 1;
		if (lvl < 0x21) {
			need = 0x32;
		}
		else {
			need = (lvl < 0x42) ? 0x1e : 10;
		}
		b.a = item->entity_id.s32;
		b.d = 1;
		a.d = need;
		b.kind = 1;
		b.b = price;
		r = ai_SelectBestMethod(0xf, *(unsigned short*) e, 0, &a, &b);
		if (r != 0) {
			*o1 = a;
			*o2 = b;
			return r;
		}
		val = gm_CalcBuildingRepairCost((char*) w, need);
		if (price < val) {
			t = val;
			flag = 1;
		sell:
			r = gm_GetSeasonTreasury(e, gm_ActiveTownIndex);
			if (r < 80000) {
				return 0;
			}
			t += 0x20;
			if ((int) ((r - 80000) * 0.25f) < t) {
				return 0;
			}
			o1->kind = 1;
			o1->a = item->entity_id.s32;
			o1->d = flag;
			o2->b = t;
			o2->kind = 0x12;
			return 0x39;
		}
	}
	if (((int (*)(int* a, int* b, char* q, int c)) ai_FindMissingBuildingUpgrade)(&a2, &a0, (char*) w, 0)) {
		flag = 1;
		c.kind = 2;
		c.a = a2;
		c.b = flag;
		c.c = item->entity_id.s32;
		c.d = 0x39;
		if (a0 != -1) {
			d.d = price;
			d.kind = flag;
			d.a = a0;
		}
		else {
			d.d = price;
			d.kind = 4;
			d.a = w->entity_id.s32;
		}
		d.b = flag;
		d.e = 0;
		t = gm_GetSeasonPrice(a2, gm_ActiveTownIndex);
		if (price <= t) {
			r = ai_SelectBestMethod(0x39, *(unsigned short*) e, flag, &c, &d);
			if (r == 0) {
				return 0;
			}
			*o1 = c;
			*o2 = d;
			return r;
		}
		goto sell;
	}
	t = w->type.u8;
	row = ((BUILDING_PROTOTYPE*) lpGebaeudePROT) + t;
	if (w->f_5a.c[0] & 0x45) {
		return 0;
	}
	if (row->level >= row->level_limit) {
		return 0;
	}
	flag = t + 1;
	t = (gm_GetTypeProductValue(flag) * 0.4f);
	if (price > t) {
		o1->kind = 4;
		o1->a = flag;
		o1->b = 1;
		o1->c = w->entity_id.s32;
		o2->kind = 1;
		o2->a = item->entity_id.s32;
		o2->b = 1;
		return 0x39;
	}
	r = gm_GetSeasonTreasury(e, gm_ActiveTownIndex);
	if (r < 80000) {
		return 0;
	}
	if ((int) ((r - 80000) * flt_0_5) < t + 0x20) {
		return 0;
	}
	o1->kind = 1;
	o1->a = item->entity_id.s32;
	o1->d = 1;
	o2->b = t + 0x20;
	o2->kind = 0x12;
	return 0x39;
}
