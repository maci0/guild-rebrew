#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern int __cdecl gm_QueryEntities(int handle, ...);
extern int __cdecl gm_MatchCraftedItemKind(void* link);
extern void* __cdecl gm_NextEntityQueryMatch(void);
extern float flt_100_0;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Scores an entity's slot chain: matching slot types 2 and 6, plus links of the
 * queried chain that repeat with the same type, scaled by g_662cf8. */
/* ADDRESS: GOLDTL 0x0050bff0 */
int __cdecl gm_ScoreBuildingSlotChain(unsigned char* building)
{
	unsigned char* base;
	unsigned short* slot;
	unsigned short* s;
	OBJECT_INSTANCE* p;
	int chain_count;
	int match_count;
	int seen;
	int i;
	int repeats;
	int k;
	int want;
	int handle;
	unsigned int id;
	unsigned int id2;
	unsigned char* def;
	unsigned char* def2;
	double ratio, numerator;
	chain_count = 0;
	match_count = 0;
	seen = 0;
	i = 0;
	base = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*building];
	slot = ((BUILDING_PROTOTYPE*)base)->components;
	while (i < 0x40) {
		if (*slot == 0)
			break;
		id = *slot & 0x7fff;
		def = (unsigned char*) g_item_def_table + id * 0x41;
		if (seen != 0)
			chain_count += 1;
		if (*def == 2
			|| *def == 6) {
			seen = 1;
			handle = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, id);
			if (handle != 0) {
				match_count += 1;
				p = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (handle + 0x14), 1, 5);
				while (p != 0) {
					want = gm_MatchCraftedItemKind(p);
					repeats = 1;
					for (k = i + 1; k < 0x40; k++) {
						s = &((BUILDING_PROTOTYPE*)base)->components[k];
						if (*s == 0)
							break;
						id2 = *s & 0x7fff;
						def2 = (unsigned char*) g_item_def_table + id2 * 0x41;
						if (*def2 == 2
							|| *def2 == 6)
							break;
						if (id2 == p->type.u16) {
							match_count += repeats;
							break;
						}
						if (want != 0 && *def2 == want)
							repeats += 1;
					}
					p = gm_NextEntityQueryMatch();
				}
			}
		}
		i += 1;
		slot += 1;
	}
	ratio = (double) chain_count;
	numerator = (double) match_count;
	ratio = numerator / ratio;
	return (int) (ratio * flt_100_0);
}
