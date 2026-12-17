/* SIZE 0x58 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct Deal {
	int price;
	int tax;
	int active;
	unsigned char* seller;
	int x10;
	int seller_id;
	char pad18[0x10];
	int x28;
	int x2c;
	unsigned char* buyer;
	int x34;
	int buyer_id;
	char pad3c[0x10];
	int x4c;
	int x50;
	int x54;
} Deal;

extern unsigned char gm_WirtshausGuestScratch[];

double log10(double x);

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);
float gm_RandomFloat01(void);

/* ADDRESS: GOLD 0x004931f0 */
/* ADDRESS: GOLDTL 0x004927c0 */
/* ADDRESS: GOLDDETL 0x00481670 */
int gm_ResolveWirtshausOffer(unsigned char* e, Deal* o, int kind)
{
	ENTITY_TABLE_ENTRY* d;
	int k;
	int pr;
	double x;

	d = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (e));
	if (e == 0 || e[2] != 6 || o == 0) {
		return 0;
	}
	if (kind != 1 && kind != 2 && kind != 4) {
		return 0;
	}
	o->price = 0;
	k = gm_PickWirtshausGuest(kind);
	o->x54 = 0;
	pr = gm_AmountToUnits(gm_CalcPersonWealth(((ENTITY_SLOT*) e)->entity_index.u16), gm_ActiveTownIndex);
	x = pr;
	if (10000.0 > x) {
		x = 10000.0;
	}
	x = x / (log10(x) + 1.0) * 0.1f;
	o->price = gm_ConvertUnitsToAmount((x * (kind * 0.25f)), gm_ActiveTownIndex);
	o->tax = (o->price * 0.1f);
	o->x28 = 0;
	o->x2c = 0;
	o->x4c = 0;
	o->x50 = 0;
	if (gm_RandomFloat01() > d->f_58) {
		o->seller = e;
		o->seller_id = 0xffff;
		o->buyer = gm_WirtshausGuestScratch;
		o->buyer_id = k;
		d->f_58 = gm_RandomFloat01() * 0.11f + d->f_58 + 0.2f;
	}
	else {
		o->buyer = e;
		o->buyer_id = 0xffff;
		o->seller = gm_WirtshausGuestScratch;
		o->seller_id = k;
		d->f_58 = d->f_58 - 0.2f - gm_RandomFloat01() * 0.11f;
	}
	o->active = 1;
	return 1;
}
