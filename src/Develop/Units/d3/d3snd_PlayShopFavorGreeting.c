#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3snd_ShopGreetingSampleBank;

unsigned short gm_RandomMod(int);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_CollectBuildingStock(void*, void*, int);
int gm_CollectStockEntries(void*, void*, int);
void d3snd_PlaySoundEffect(int, int, int, int);

/* ADDRESS: GOLDTL 0x004c3800 */
/* ADDRESS: GOLD 0x004c2f30 */
/* ADDRESS: GOLDDE 0x004c2f30 */
/* ADDRESS: GOLDDETL 0x004b12b0 */
void d3snd_PlayShopFavorGreeting(void* arg)
{
	volatile int stock_has_no_entries; /* native rereads flag from its stack slot before each test */
	unsigned char stock[0xb8];
	int stock_found;
	void* obj;
	unsigned char* shop_entity;
	int favor_tier;
	int greeting_variant;

	stock_has_no_entries = 0;
	greeting_variant = gm_RandomMod(3);
#ifdef REBREW_GOLD
	obj = *(void**) (*(int*) ((char*) arg + 0x34) + 0x200);
#else
	obj = *(void**) (*(int*) ((char*) arg + 0x34) + 0x204);
#endif
	if (obj != 0) {
		shop_entity = *(unsigned char**) ((char*) obj + 0x16c);
		favor_tier = (int) gm_CalcEntityFavor(gm_LocalPlayerSlot, *(unsigned short*) (shop_entity + 0x27), 1) / 33;
		if (*shop_entity == 0x20 || *shop_entity == 0x1f || *shop_entity == 0x1e) {
			if (gm_CollectStockEntries(shop_entity, stock, 0) != 0 && *(int*) (stock + 4) == 0) {
				stock_has_no_entries = 1;
			}
		}
		else {
			if (gm_CollectBuildingStock(shop_entity, stock, 0) != 0 && *(int*) (stock + 4) == 0) {
				stock_has_no_entries = 1;
			}
		}

		if (favor_tier == 0) {
			if (stock_has_no_entries) {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_SCHLECHTE_GUNST",
					3
				);
			}
			else {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_SCHLECHTE_GUNST",
					greeting_variant
				);
			}
		}
		else if (favor_tier == 1) {
			if (stock_has_no_entries) {
				d3snd_PlaySoundEffect(*(unsigned short*) obj, d3snd_ShopGreetingSampleBank, (int) "_MITTLERE_GUNST", 3);
			}
			else {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_MITTLERE_GUNST",
					greeting_variant
				);
			}
		}
		else if (favor_tier >= 2) {
			if (stock_has_no_entries) {
				d3snd_PlaySoundEffect(*(unsigned short*) obj, d3snd_ShopGreetingSampleBank, (int) "_GUTE_GUNST", 3);
			}
			else {
				d3snd_PlaySoundEffect(
					*(unsigned short*) obj,
					d3snd_ShopGreetingSampleBank,
					(int) "_GUTE_GUNST",
					greeting_variant
				);
			}
		}
	}
}
