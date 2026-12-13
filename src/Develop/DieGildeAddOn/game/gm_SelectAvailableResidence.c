#include <math.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct { int word[2]; } QUERY_LIMIT;
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_FindNextFilteredEntity(void);
void d3_TransformPoint(int, int, float*);
int gm_RandomMod(unsigned short);

/* Inferred name; native Gold available-residence selection. */
/* ADDRESS: GOLD 0x004fd820 */
char* gm_SelectAvailableResidence(int unused, int nearEntity)
{
	BUILDING_RECORD* e;
	char* best;
	char* list[0x11];
	float p1[3];
	float p2[3];
	float bestd;
	float d;
	int n;
	QUERY_LIMIT selected;
	int currentExtra;
	int best_n;

	best = 0;
	bestd = 1e8f;
	gm_GetBuildingSlotLimits(1, selected.word);
	e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 5, 1);
	if (e != 0) {
		best_n = selected.word[0];
		do {
			{
				QUERY_LIMIT current;
				gm_GetBuildingSlotLimits(e->type.u8, current.word);
				n = current.word[0];
				currentExtra = current.word[1];
			}
			if ((unsigned short) e->f_65.u8 < (unsigned short) n && (e->f_5a.u8[0] & 1) == 0) {
				if (nearEntity != 0 && *(int*) (nearEntity + 0x61) != 0 && e->f_61.s32 != 0) {
					d3_TransformPoint(e->f_61.s32, e->f_61.s32 + 0x4c, p1);
					d3_TransformPoint(*(int*) (nearEntity + 0x61), *(int*) (nearEntity + 0x61) + 0x4c, p2);
					p1[0] = p1[0] - p2[0];
					p1[1] = p1[1] - p2[1];
					p1[2] = p1[2] - p2[2];
					d = sqrt(p1[0] * p1[0] + p1[1] * p1[1] + p1[2] * p1[2]);
					if (d < bestd) {
						best = e;
						bestd = d;
						best_n = n;
						selected.word[1] = currentExtra;
					}
				}
				else if (best == 0) {
					best = e;
					best_n = n;
					selected.word[1] = currentExtra;
				}
				else {
					if ((float) e->f_65.u8 / (float) (n & 0xffff) <
						(float) ((BUILDING_RECORD*) best)->f_65.u8 / (float) (best_n & 0xffff)) {
						best = e;
					}
				}
			}
			e = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
		} while (e != 0);
	}
	if (best == 0) {
		e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 5, 0x16);
		memset(list, 0, sizeof(list) - sizeof(list[0]));
		n = 0;
		while (e != 0 && (e->f_5a.u8[0] & 1) == 0 && n < 0x10) {
			list[n] = (char*) e;
			e = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
			n++;
		}
		return list[gm_RandomMod(n) & 0xffff];
	}
	return best;
}
