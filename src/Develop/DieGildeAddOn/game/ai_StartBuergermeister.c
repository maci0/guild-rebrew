#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#include <string.h>
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_0_4_f32;
extern float flt_1_2_2;

int gm_GetGuildHall(int);
int gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int, unsigned char);
float gm_GetCityStatsSummary(char*);
int gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int ai_PrepareBuildSite(int, char*, int, void*, void*, int);

/* ADDRESS: GOLDTL 0x0049d300 */
/* ADDRESS: GOLDDETL 0x0048bd40 */
/* ADDRESS: GOLDDE 0x0049d8d0 */
int ai_StartBuergermeister(
	int method_or_treasury,
	unsigned short* actor,
	int mode_or_remaining,
	unsigned int* primary_order,
	unsigned int* secondary_order
)
{
	int counts[3];
	unsigned char* buildings[3];
	unsigned char* e;
	unsigned char* best;
	unsigned char* prot;
	int r;
	int n;
	unsigned short flags;
	char val;
	float buf[10];

	buildings[0] = 0;
	buildings[1] = 0;
	counts[0] = 0;
	counts[1] = 0;
	if (method_or_treasury != 0 || mode_or_remaining != 0 || *(unsigned char*) &actor[0xb3] != 0x0f) {
		return 0;
	}
	r = gm_GetGuildHall(1);
	if (r == 0) {
		return 0;
	}
	r = gm_QueryEntities(*(int*) (r + 0x5d), 2, 6, 0, 0x115);
	method_or_treasury = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
	gm_GetCityStatsSummary((char*) buf);
	e = lpGebaeudeINST;
	prot = lpGebaeudePROT;
	best = 0;
	for (mode_or_remaining = 0x100; mode_or_remaining != 0; e += 0xa9, mode_or_remaining -= 1) {
		if (*e == 0) {
			continue;
		}
		if (prot[*e * 0x24d] != 1) {
			continue;
		}
		flags = *(unsigned short*) (e + 0x5a);
		if ((flags & 0x40) == 0 && (flags & 4) == 0 && (flags & 1) == 0) {
			if (*(char*) (e + 0x5c) < 0x50 && (best == 0 || *(char*) (best + 0x5c) > *(char*) (e + 0x5c))) {
				best = e;
			}
			if (*e == 3) {
			}
			else if (*e == 2) {
				counts[1] += 1;
				if ((flags & 0x45) == 0) {
					buildings[1] = e;
				}
			}
			else {
				counts[0] += 1;
				if ((flags & 0x45) == 0) {
					buildings[0] = e;
				}
			}
		}
	}
	if ((float) ((*(float*) ((char*) actor + 0x100) - dbl_2_0) * dbl_0_4_f32) < buf[3]) {
		if (counts[0] != 0 && buildings[0] != 0) {
			*(unsigned char*) primary_order = 4;
			primary_order[1] = 2;
			if ((float) gm_GetTypeProductValue(2) * flt_0_4 > method_or_treasury) {
				return 0;
			}
			primary_order[2] = 1;
			*(unsigned char*) secondary_order = 4;
			secondary_order[1] = *(unsigned int*) (buildings[0] + 1);
			secondary_order[2] = 1;
			return 0x2e;
		}
		else if (counts[1] != 0 && buildings[1] != 0) {
			*(unsigned char*) primary_order = 4;
			primary_order[1] = 3;
			if ((float) gm_GetTypeProductValue(3) * flt_0_4 > method_or_treasury) {
				return 0;
			}
			primary_order[2] = 1;
			*(unsigned char*) secondary_order = 4;
			secondary_order[1] = *(unsigned int*) (buildings[1] + 1);
			secondary_order[2] = 1;
			return 0x2e;
		}
		else {
			int ptrs[6];
			int vals[6];

			*(unsigned char*) ptrs = 5;
			ptrs[1] = 1;
			n = gm_GetTypeProductValue(1);
			if (n * flt_1_2_2 > method_or_treasury) {
				return 0;
			}
			ptrs[2] = 1;
			*(unsigned char*) vals = 0;
			vals[1] = 0;
			vals[2] = 0;
			if (ai_PrepareBuildSite(0, (char*) actor, 1, ptrs, vals, 1) == 0) {
				return 0;
			}
			memcpy(primary_order, ptrs, 0x18);
			memcpy(secondary_order, vals, 0x18);
			return 0x2e;
		}
	}
	else if (best != 0) {
		val = *(char*) (best + 0x5c);
		if (val - (gm_RandomMod(0x20) & 0xffff) < 0x42) {
			int ptrs[6];
			int vals[6];

			ptrs[1] = *(int*) (best + 1);
			*(unsigned char*) ptrs = 4;
			ptrs[2] = 1;
			if (val < 0x21) {
				ptrs[4] = 50;
			}
			else {
				ptrs[4] = val < 0x42 ? 30 : 10;
			}
			vals[1] = *(int*) (r + 2);
			vals[2] = method_or_treasury;
			vals[4] = 1;
			*(unsigned char*) vals = 1;
			n = ai_SelectBestMethod(0xf, *actor, 0, ptrs, vals);
			if (n != 0) {
				memcpy(primary_order, ptrs, 0x18);
				memcpy(secondary_order, vals, 0x18);
				return n;
			}
		}
	}
	return 0;
}
