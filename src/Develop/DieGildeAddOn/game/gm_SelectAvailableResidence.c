#include <math.h>
#include <string.h>

typedef struct { int word[2]; } QUERY_LIMIT;
int __cdecl gm_GetBuildingSlotLimits(int, int*);
char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_FindNextFilteredEntity(void);
void __cdecl d3_TransformPoint(int, int, float*);
int __cdecl gm_RandomMod(unsigned short);

/* Inferred name; native Gold available-residence selection. */
/* ADDRESS: GOLD 0x004fd820 */
char* __cdecl gm_SelectAvailableResidence(int unused, int nearEntity)
{
	char* e;
	char* best;
	char* list[0x10];
	float p1[4];
	float p2[4];
	float bestd;
	float d;
	int n;
	QUERY_LIMIT selected;
	int currentExtra;
	int best_n;

	best = 0;
	bestd = 1e8f;
	gm_GetBuildingSlotLimits(1, selected.word);
	e = gm_StartFilteredEntitySearch(1, 5, 1);
	if (e != 0) {
		best_n = selected.word[0];
		do {
			{
				QUERY_LIMIT current;
				gm_GetBuildingSlotLimits(*(unsigned char*)e, current.word);
				n = current.word[0];
				currentExtra = current.word[1];
			}
			if ((unsigned short) *(unsigned char*) (e + 0x65) < (unsigned short)n
			    && (*(unsigned char*) (e + 0x5a) & 1) == 0) {
				if (nearEntity != 0 && *(int*) (nearEntity + 0x61) != 0 && *(int*) (e + 0x61) != 0) {
					d3_TransformPoint(*(int*) (e + 0x61), *(int*) (e + 0x61) + 0x4c, p1);
					d3_TransformPoint(*(int*) (nearEntity + 0x61), *(int*) (nearEntity + 0x61) + 0x4c, p2);
					p1[0] = p1[0] - p2[0];
					p1[1] = p1[1] - p2[1];
					p1[2] = p1[2] - p2[2];
					d = sqrt(p1[0] * p1[0] + p1[1] * p1[1] + p1[2] * p1[2]);
					if (d < bestd) {
						selected.word[1] = currentExtra;
						best_n = n;
						best = e;
						bestd = d;
					}
				} else if (best == 0) {
					selected.word[1] = currentExtra;
					best_n = n;
					best = e;
				} else {
					if ((float) *(unsigned char*) (e + 0x65) / (float) (n & 0xffff)
					    < (float) *(unsigned char*) (best + 0x65) / (float) (best_n & 0xffff)) {
						best = e;
					}
				}
			}
			e = gm_FindNextFilteredEntity();
		} while (e != 0);
		if (best != 0) {
			return best;
		}
	}
	e = gm_StartFilteredEntitySearch(1, 5, 0x16);
	memset(list, 0, sizeof(list));
	n = 0;
	while (e != 0 && (*(unsigned char*) (e + 0x5a) & 1) == 0 && n < 0x10) {
		list[n] = e;
		n++;
		e = gm_FindNextFilteredEntity();
	}
	return list[gm_RandomMod((unsigned short) n) & 0xffff];
}
