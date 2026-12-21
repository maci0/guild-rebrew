#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/dynamic_entity_save.h"
int d2_BuildPersonStatusDesc(void* sel);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
int d2_BuildPersonStatusDesc(void* sel);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLD 0x005bfee0 */
/* ADDRESS: GOLDTL 0x005cc100 */
/* ADDRESS: GOLDDETL 0x005adb90 */
/* ADDRESS: GOLDDE 0x005bfd90 */
int d2_CollectPromotionPeers(char* entity, unsigned int capacity, char* results, int query)
{
	int n;
	int i;
	int ids[4];
	char* ent;
	char* out;
	int count;

	count = 0;
	if (entity[0x166] == 0) {
		return 0;
	}
	n = amt_ListPromotionOffices((unsigned char*) entity, 4, ids);
	if (n == 0) {
		return 0;
	}
	if (capacity == 0) {
		ent = (char*) ((int) &gm_EntitySlotTable + 0x168);
		do {
			if (*ent != 0) {
				i = 0;
				if (n > 0) {
					do {
						if (ids[i] == (int) (unsigned char) *ent) {
							count++;
							break;
						}
						i++;
					} while (i < n);
				}
			}
			ent += 0x21c;
		} while ((int) ent < ((int) &ls_DynamicEntitySaveEntries + 0x168));
		return count;
	}
	i = 0;
	if (n > 0) {
		do {
			if ((unsigned int) count >= capacity) {
				break;
			}
			out = results + count * 0x38;
			ent = (char*) &gm_EntitySlotTable;
			do {
				if (ids[i] == (int) (unsigned char) ent[0x168]) {
					*(char**) out = ent;
					*(int*) (out + 0x34) = ids[i];
					d2_BuildPersonStatusDesc(out);
					*(int*) (out + 0x30) = gm_MatchesTargetFilter(
						*(unsigned short*) entity,
						*(unsigned short*) *(char**) out,
						(unsigned char*) query,
						0
					);
					count++;
					out += 0x38;
					if ((unsigned int) count >= capacity) {
						break;
					}
				}
				ent += 0x21c;
			} while ((int) ent < (int) &ls_DynamicEntitySaveEntries);
			i++;
		} while (i < n);
	}
	return count;
}
