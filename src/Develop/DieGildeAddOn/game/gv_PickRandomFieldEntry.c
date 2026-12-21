/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef struct {
	int id;
	char pad[0x40];
} Rec44;
/* SIZE 0x44 */

int cm_GetBuildingStatCount(unsigned char* e);
int gm_RandomMod(unsigned short n);

/* ADDRESS: GOLDDETL 0x004ddb00 */
/* ADDRESS: GOLDDE 0x004ef930 */
Rec44* gv_PickRandomFieldEntry(unsigned char* e)
{
	BUILDING_PROTOTYPE* ent;
	char* d;
	Rec44* recs;
	int n;
	int k;
	int idx;

	ent = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	d = *(char**) (e + 0x65);
	if (ent->category == 0x1d && ent->level >= 1 && ent->level <= 3) {
		n = cm_GetBuildingStatCount(e);
		idx = (unsigned short) gm_RandomMod((unsigned short) n);
		k = n;
		if (k != 0) {
			recs = *(Rec44**) (d + 0x20);
			while (k != 0) {
				if (recs[idx].id != -1) {
					return &recs[idx];
				}
				k--;
				idx = (idx + 1) % n;
			}
		}
	}
	return 0;
}
