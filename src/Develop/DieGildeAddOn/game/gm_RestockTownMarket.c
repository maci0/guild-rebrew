/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
extern char* lpObjektePROT;
char* gm_FindCityItemHolder(int id);
double gm_RandomFloat01(char a, int b);
void cm_SendSellObjekt(int a, int b, int c, int d);

/* ADDRESS: GOLDTL 0x00515340 */
/* ADDRESS: GOLDDETL 0x004ffdb0 */
/* ADDRESS: GOLDDE 0x00511bc0 */
/* ADDRESS: GOLD 0x00511bf0 */
void gm_RestockTownMarket(int idx)
{
	char* rec;
	char* p;
	int i;
	int h;

	rec = (char*) &gm_MarketStockTable + idx * 0x2a90;
	i = 0x55;
	do {
		p = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) rec]);
		h = (int) gm_FindCityItemHolder(*(unsigned short*) rec);
		if (h != 0) {
			if (*(unsigned char*) p == 0x17 || *(unsigned char*) p == 0x25) {
				cm_SendSellObjekt(
					((OBJECT_INSTANCE*) h)->entity_id.s32,
					-1,
					*(unsigned short*) rec,
					((gm_RandomFloat01(gm_ActiveTownIndex, 0) + *&dbl_0_5) * *(float*) (rec + 0x20))
				);
			}
			else {
				cm_SendSellObjekt(
					((OBJECT_INSTANCE*) h)->entity_id.s32,
					-1,
					*(unsigned short*) rec,
					((gm_RandomFloat01(gm_ActiveTownIndex, 0) + *&dbl_0_2) * *(float*) (rec + 0x20))
				);
			}
		}
		rec += 0x80;
		i--;
	} while (i != 0);
}
