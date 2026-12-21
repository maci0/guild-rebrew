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
/* ADDRESS: GOLDDETL 0x0048eee0 */
/* ADDRESS: GOLDDE 0x004a0a70 */
int ai_StartUpgradeZunft(int container_id, char* entity, int item_id, Blk24* order1, Blk24* order2)
{
	Blk24 d;
	Blk24 c;
	Blk24 a;
	Blk24 b;
	int t;
	int repair_pct;
	int val;
	int flag;
	int r;
	BUILDING_RECORD* guild_building;
	OBJECT_INSTANCE* item;
	int price;
	BUILDING_PROTOTYPE* row;
	unsigned char guild_type;
	char condition_pct;

	if (item_id != 0 || order1->kind != 0 || container_id != 0) {
		return 0;
	}
	guild_type = entity[0x169];
	/* NOLINTNEXTLINE(misc-redundant-expression): preserve the native bounds test. */
	if (guild_type < 0x1e && guild_type > 0x21) {
		return 0;
	}
	if (guild_type == 0x1e) {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x17);
	}
	else if (guild_type == 0x1f) {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x18);
	}
	else if (guild_type == 0x20) {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x19);
	}
	else {
		guild_building = gm_StartFilteredEntitySearch(1, 5, 0x1a);
	}
	if (guild_building == 0) {
		return 0;
	}
	item = gm_QueryEntities(guild_building->object_list_head.s32, 2, 6, 0, 0x142);
	price = gm_SumQueryEntryValues(item->children, gm_ActiveTownIndex);
	condition_pct = guild_building->condition_percent.c;
	if (condition_pct < gm_RandomMod(0x10) + 0x32 && !(guild_building->state_flags.c[0] & 4)) {
		a.a = guild_building->entity_id.s32;
		a.kind = 4;
		a.b = 1;
		if (condition_pct < 0x21) {
			repair_pct = 0x32;
		}
		else {
			repair_pct = (condition_pct < 0x42) ? 0x1e : 10;
		}
		b.a = item->entity_id.s32;
		b.d = 1;
		a.d = repair_pct;
		b.kind = 1;
		b.b = price;
		r = ai_SelectBestMethod(0xf, *(unsigned short*) entity, 0, &a, &b);
		if (r != 0) {
			*order1 = a;
			*order2 = b;
			return r;
		}
		val = gm_CalcBuildingRepairCost((char*) guild_building, repair_pct);
		if (val > price) {
			t = val;
			flag = 1;
		sell:
			r = gm_GetSeasonTreasury(entity, gm_ActiveTownIndex);
			if (r < 80000) {
				return 0;
			}
			t += 0x20;
			if ((int) ((r - 80000) * 0.25f) < t) {
				return 0;
			}
			order1->kind = 1;
			order1->a = item->entity_id.s32;
			order1->d = flag;
			order2->b = t;
			order2->kind = 0x12;
			return 0x39;
		}
	}
	if (((int (*)(int* a, int* b, char* q, int c))
			 ai_FindMissingBuildingUpgrade)(&item_id, &container_id, (char*) guild_building, 0)) {
		flag = 1;
		c.kind = 2;
		c.a = item_id;
		c.b = flag;
		c.c = item->entity_id.s32;
		c.d = 0x39;
		if (container_id != -1) {
			d.d = price;
			d.kind = flag;
			d.a = container_id;
		}
		else {
			d.d = price;
			d.kind = 4;
			d.a = guild_building->entity_id.s32;
		}
		d.b = flag;
		d.e = 0;
		t = gm_GetSeasonPrice(item_id, gm_ActiveTownIndex);
		if (t >= price) {
			r = ai_SelectBestMethod(0x39, *(unsigned short*) entity, flag, &c, &d);
			if (r == 0) {
				return 0;
			}
			*order1 = c;
			*order2 = d;
			return r;
		}
		goto sell;
	}
	t = guild_building->type.u8;
	row = ((BUILDING_PROTOTYPE*) lpGebaeudePROT) + t;
	if (guild_building->state_flags.c[0] & 0x45) {
		return 0;
	}
	if (row->level >= row->level_limit) {
		return 0;
	}
	flag = t + 1;
	t = (gm_GetTypeProductValue(flag) * 0.4f);
	if (t < price) {
		order1->kind = 4;
		order1->a = flag;
		order1->b = 1;
		order1->c = guild_building->entity_id.s32;
		order2->kind = 1;
		order2->a = item->entity_id.s32;
		order2->b = 1;
		return 0x39;
	}
	r = gm_GetSeasonTreasury(entity, gm_ActiveTownIndex);
	if (r < 80000) {
		return 0;
	}
	if ((int) ((r - 80000) * flt_0_5) < t + 0x20) {
		return 0;
	}
	order1->kind = 1;
	order1->a = item->entity_id.s32;
	order1->d = 1;
	order2->b = t + 0x20;
	order2->kind = 0x12;
	return 0x39;
}
