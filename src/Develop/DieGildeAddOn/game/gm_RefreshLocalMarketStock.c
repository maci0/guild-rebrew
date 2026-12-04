#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char* gm_MarketEntity;
extern unsigned char gm_ActiveTownIndex;
extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
void* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, ...);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, ...);
char* __cdecl gm_AllocObjekt(int, int, int);
/* ADDRESS: GOLDTL 0x00501d20 */
/* ADDRESS: GOLDDE 0x004ed360 */
void __cdecl gm_RefreshLocalMarketStock(int season)
{
	unsigned int ids[8];
	char* slots;
	BUILDING_RECORD* entity;
	OBJECT_INSTANCE* query;
	OBJECT_INSTANCE* result;
	OBJECT_INSTANCE* r2;
	char* def;
	int i;
	int j;
	int k;
	int count;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
	ids[0] = 0x92;
	ids[1] = 0x93;
	ids[2] = 0x94;
	ids[3] = 0x95;
	ids[4] = 0x96;
	ids[5] = 0x97;
	ids[6] = 0x2db;
	ids[7] = 0;

	(*(int*)&gm_MarketEntity) = (int) gm_StartFilteredEntitySearch(1, 5, 0xa);
	if ((*(int*)&gm_MarketEntity) == 0) {
		return;
	}

	slots = gm_MarketStockTable + season * 0x2a90;
	if (season != gm_ActiveTownIndex) {
		return;
	}
	for (i = 0; i < 0x55; i++) {
		((MARKET_STOCK_SLOT*)slots)[i].active = 0;
	}

	entity = gm_StartFilteredEntitySearch(1, 6);
	while (entity != 0) {
		if (((char) ((BUILDING_PROTOTYPE *)lpGebaeudePROT)[entity->type.u8].category) != '\n') {
			query = gm_QueryEntities(entity->f_5d.s32, 1, 0, 0xff);
			for (i = 0; query != 0 && i < 0x55; i++) {
				if (((MARKET_STOCK_SLOT*)slots)[i].objekt_id != 0 &&
				    gm_QueryEntities(query->children, 1, 0, ((MARKET_STOCK_SLOT*)slots)[i].objekt_id) != 0) {
					((MARKET_STOCK_SLOT*)slots)[i].active = 1;
					def = (char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[((MARKET_STOCK_SLOT*)slots)[i].objekt_id];
					for (j = 0; j < 0x55; j++) {
						for (k = 0; k < 4; k++) {
							if (((MARKET_STOCK_SLOT*)slots)[j].objekt_id == ((OBJECT_PROTOTYPE *)def)->ingredient_ids[k]) {
								((MARKET_STOCK_SLOT*)slots)[j].active = 1;
							}
						}
					}
				}
			}
		}
		entity = gm_FindNextFilteredEntity();
	}

	for (i = 0; i < 0x55; i++) {
		result = gm_QueryEntities(*(int*) ((char*) (*(int*)&gm_MarketEntity) + 0x5d), 1, 0, ((MARKET_STOCK_SLOT*)slots)[i].target_id);
		if (result != 0) {
			result = gm_QueryEntities(result->children, 1, 0, 0xff);
			if (((MARKET_STOCK_SLOT*)slots)[i].active != 0) {
				if (gm_QueryEntities(result->children, 1, 0, ((MARKET_STOCK_SLOT*)slots)[i].objekt_id) == 0) {
					gm_AllocObjekt(result->entity_id.s32, ((MARKET_STOCK_SLOT*)slots)[i].objekt_id, 1);
				}
			}
		}
	}

	for (i = 0; ids[i] != 0; i++) {
		count = 0;
		result = gm_QueryEntities(*(int*) ((char*) (*(int*)&gm_MarketEntity) + 0x5d), 1, 0, ids[i]);
		if (result != 0) {
			r2 = gm_QueryEntities(result->children, 1, 0, 0xff);
			if (r2 != 0) {
				r2 = gm_QueryEntities(r2->children, 1, 5);
				while (r2 != 0) {
					count++;
					r2 = gm_NextEntityQueryMatch();
				}
				result = gm_QueryEntities(result->children, 1, 4, 0x11);
				if (result != 0 && result->f_1c.u8[0] != count)
					result->f_1c.u8[0] = (unsigned char) count;
			}
		}
	}
}
