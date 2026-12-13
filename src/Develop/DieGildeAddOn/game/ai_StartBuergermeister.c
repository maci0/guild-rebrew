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
/* ADDRESS: GOLDDE 0x0048bd40 */
int ai_StartBuergermeister(int a0, unsigned short* a1, int a2, unsigned int* a3, unsigned int* a4)
{
	unsigned char* best;
	char* prot;
	unsigned char* e;
	unsigned char* sel;
	float f;
	int r;
	int n;
	int vals[6];
	int ptrs[6];
	float buf[10];
	char val;
	unsigned short flags;

	ptrs[0] = 0;
	ptrs[1] = 0;
	vals[0] = 0;
	vals[1] = 0;
	if (a0 != 0 || a2 != 0 || *(unsigned char*) &a1[0xb3] != 0x0f) {
		return 0;
	}
	r = gm_GetGuildHall(1);
	if (r == 0) {
		return 0;
	}
	r = gm_QueryEntities(*(int*) (r + 0x5d), 2, 6, 0, 0x115);
	a0 = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
	gm_GetCityStatsSummary((char*) buf);
	e = lpGebaeudeINST;
	prot = lpGebaeudePROT;
	best = 0;
	a2 = 0x100;
	do {
		if (*e != 0 && prot[*e * 0x24d] == 1) {
			flags = *(unsigned short*) (e + 0x5a);
			if ((flags & 0x40) == 0 && (flags & 0x05) == 0) {
				if (*(char*) (e + 0x5c) < 0x50 && (best == 0 || *(char*) (best + 0x5c) > *(char*) (e + 0x5c))) {
					best = e;
				}
				if (*e == 3) {
				}
				else if (*e == 2) {
					vals[1] += 1;
					if ((flags & 0x45) == 0) {
						ptrs[1] = (int) e;
					}
				}
				else {
					vals[0] += 1;
					if ((flags & 0x45) == 0) {
						ptrs[0] = (int) e;
					}
				}
			}
		}
		e += 0xa9;
		a2 -= 1;
	} while (a2 != 0);
	if ((float) ((*(float*) ((char*) a1 + 0x100) - dbl_2_0) * dbl_0_4_f32) < buf[3]) {
		if (vals[0] != 0 && ptrs[0] != 0) {
			sel = (unsigned char*) ptrs[0];
			*(unsigned char*) a3 = 4;
			a3[1] = 2;
			n = gm_GetTypeProductValue(2);
			f = (float) n;
		}
		else if (vals[1] != 0 && ptrs[1] != 0) {
			sel = (unsigned char*) ptrs[1];
			*(unsigned char*) a3 = 4;
			a3[1] = 3;
			n = gm_GetTypeProductValue(3);
			f = (float) n;
		}
		else {
			*(unsigned char*) ptrs = 5;
			ptrs[1] = 1;
			n = gm_GetTypeProductValue(1);
			if ((float) n * flt_1_2_2 > (float) a0) {
				return 0;
			}
			ptrs[2] = 1;
			*(unsigned char*) vals = 0;
			vals[1] = 0;
			vals[2] = 0;
			if (ai_PrepareBuildSite(0, (char*) a1, 1, ptrs, vals, 1) == 0) {
				return 0;
			}
			memcpy(a3, ptrs, 0x18);
			memcpy(a4, vals, 0x18);
			return 0x2e;
		}
		if (f * flt_0_4 > (float) a0) {
			a3[2] = 1;
			*(unsigned char*) a4 = 4;
			a4[1] = *(unsigned int*) (sel + 1);
			a4[2] = 1;
			return 0x2e;
		}
	}
	else if (best != 0) {
		val = *(char*) (best + 0x5c);
		if (val - (gm_RandomMod(0x20) & 0xffff) < 0x42) {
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
			vals[2] = a0;
			vals[4] = 1;
			*(unsigned char*) vals = 1;
			n = ai_SelectBestMethod(0xf, *a1, 0, ptrs, vals);
			if (n != 0) {
				memcpy(a3, ptrs, 0x18);
				memcpy(a4, vals, 0x18);
				return n;
			}
		}
	}
	return 0;
}
