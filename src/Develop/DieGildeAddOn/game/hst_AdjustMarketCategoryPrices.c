/* clang-format off */
#include <string.h>
#include <stdlib.h>
#include "game_data.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
/* clang-format on */
/* SIZE 0x80 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */
typedef struct {
	unsigned short id;
	char pad2[2];
	int active;
	char pad8[0x20 - 8];
	float base;
	float price;
	char pad28[0x38 - 0x28];
	float value;
	char pad3c[0x80 - 0x3c];
} Ent80;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif
/* clang-format on */
int atoi(char*);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
float eval_ObjektPreis2Credits(int, int);

/* ADDRESS: GOLDTL 0x004b1320 */
/* ADDRESS: GOLDDETL 0x0049f640 */
/* ADDRESS: GOLD 0x004b11e0 */
/* ADDRESS: GOLDDE 0x004b11e0 */
int hst_AdjustMarketCategoryPrices(int unused1, int unused2, char* argumentText)
{
	float f;
	float factor;

	if (*argumentText != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char names[2][6] = {"MINUS", "PLUS"};
		char cats[3][12] = {"WAFFEN", "BUECHER", "ENDPRODUKTE"};
		Ent80 copy;
		int amount;
		int i;
		int j;
		char* row;
		WEAPON_SPEC* p;

		argumentText++;
		for (i = 0; i < 2; i++) {
			if (memcmp(argumentText, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		sign[0] = sign[i];
		argumentText += strlen(names[i]);
		if (*argumentText != '_') {
			return 0;
		}
		argumentText++;
		for (j = 0; j < 3; j++) {
			if (memcmp(argumentText, cats[j], strlen(cats[j])) == 0) {
				break;
			}
		}
		if (j >= 3) {
			return 0;
		}
		argumentText += strlen(cats[j]);
		if (*argumentText != '_') {
			return 0;
		}
		argumentText++;
		amount = atoi(argumentText) * sign[0];
		{
			factor = amount * 0.01;
			switch (j) {
			case 0: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i;
					if (((MARKET_STOCK_SLOT*) row)->objekt_id == 0) {
						continue;
					}
					if (((MARKET_STOCK_SLOT*) row)->active == 0) {
						continue;
					}
					p = gm_LookupWeaponSpec(((MARKET_STOCK_SLOT*) row)->objekt_id);
					if (p == 0 || p->f_0 == 0) {
						continue;
					}
					f = factor + 1.0f;
					copy = *(Ent80*) ((MARKET_STOCK_SLOT*) (gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i));
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
				return 1;
			}
			case 1: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i;
					if (((MARKET_STOCK_SLOT*) row)->objekt_id == 0) {
						continue;
					}
					if (((MARKET_STOCK_SLOT*) row)->active == 0) {
						continue;
					}
					if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) row)->objekt_id].kind !=
						8) {
						continue;
					}
					f = factor + 1.0f;
					copy = *(Ent80*) row;
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
				return 1;
			}
			case 2: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i;
					if (((MARKET_STOCK_SLOT*) row)->objekt_id == 0) {
						continue;
					}
					if (((MARKET_STOCK_SLOT*) row)->active == 0) {
						continue;
					}
					if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) row)->objekt_id].kind !=
						0x20) {
						continue;
					}
					f = factor + 1.0f;
					copy = *(Ent80*) row;
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
			}
			}
		}
	}
	return 1;
}
