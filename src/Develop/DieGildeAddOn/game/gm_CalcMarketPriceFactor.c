#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
char* gm_FindCityItemHolder(int id);
void* gm_FindKind47ByOwner(int owner);
void* gm_QueryEntities(int container_id, int arg_count, ...);
float eval_ObjektPreis2Credits(int id, int percentage);

#define gm_SEASON_TABLES ((unsigned char (*)[0x2a90]) gm_MarketStockTable)

/* ADDRESS: GOLD 0x004ffa10 */
/* ADDRESS: GOLDDE 0x004ffa10 */
float gm_CalcMarketPriceFactor(int season, int slot)
{
	char* def;
	char* store;
	char* e;
	int id;
	float stock;
	float last;
	float factor;
	float ratio;
	double x;
	double scale;

	id = *(unsigned short*) &gm_SEASON_TABLES[season][slot * 0x80];
	def = g_item_def_table + id * 0x40 + id;
	store = gm_FindCityItemHolder(id);
	if (store == 0 && season != gm_ActiveTownIndex) {
		e = gm_FindKind47ByOwner(season);
		if (e != 0) {
			store = gm_QueryEntities(*(int*) (e + 0x5d), 2, 0, 0x1db, 6);
		}
	}
	stock = 0;
	if (store != 0) {
		e = gm_QueryEntities(((OBJECT_INSTANCE*) store)->children, 1, 0, id);
		if (e != 0) {
			stock = *(int*) (e + 0xe);
		}
		x = *(float*) &gm_SEASON_TABLES[season][0x24 + slot * 0x80] /
			*(float*) &gm_SEASON_TABLES[season][0x20 + slot * 0x80];
		last = *(float*) &gm_SEASON_TABLES[season][0x38 + slot * 0x80];
		if (stock > *(float*) &gm_SEASON_TABLES[season][0x20 + slot * 0x80] && *def != 0x17) {
			factor = *(float*) &gm_SEASON_TABLES[season][0x20 + slot * 0x80] / (stock < 1.0 ? 1.0 : stock);
		}
		else {
			factor = 1.0f;
		}
		x *= factor;
		ratio = (x > 0.25 ? x : 0.25);
		scale = ratio < 5.0 ? ratio : 5.0;
		x = (eval_ObjektPreis2Credits(id, 100) * (stock = scale) - last) * 0.4f +
			*(float*) &gm_SEASON_TABLES[season][0x38 + slot * 0x80];
		if (*(float*) &gm_SEASON_TABLES[season][0x38 + slot * 0x80] <= 0.0f) {
			return eval_ObjektPreis2Credits(id, 100) < 512.0f ? 512.0f : eval_ObjektPreis2Credits(id, 100);
		}
	}
	else {
		x = eval_ObjektPreis2Credits(id, 100);
	}
	return x;
}
