#include "Develop/DieGildeAddOn/loadsave/g_774a78.h"

#ifdef REBREW_GOLD
#define VA_5B1A80 0x5a8600
#else
#define VA_5B1A80 0x5b1a80
#endif


extern Node* hp_ProdEntryList;


/* ADDRESS: GOLDTL 0x005b1a80 */
/* ADDRESS: GOLDDE 0x00596480 */
char* __cdecl hp_FindProdSettingNode(int key)
{
	char* p;

	p = (char*) hp_ProdEntryList;
	while (p != 0) {
		if (*(int*) p == key) {
			return p;
		}
		p = *(char**) (p + 0x48);
	}
	return 0;
}

void __cdecl hp_UpdateProdSetting(int a, char* o);


/* ADDRESS: GOLD 0x005a89a0 */
/* ADDRESS: GOLDTL 0x005b1e20 */
/* ADDRESS: GOLDDE 0x00596820 */
void __cdecl hp_SyncProdSetting(char* p)
{
	char* o;

	o = hp_FindProdSettingNode(*(int*) (p + 1));
	if (o != 0) {
		hp_UpdateProdSetting((int) p, o);
	}
}

float __cdecl gm_NextLCGFloat(int* rng);
extern float flt_100_0;


/* ADDRESS: GOLD 0x005a89c0 */
/* ADDRESS: GOLDTL 0x005b1e40 */
/* ADDRESS: GOLDDE 0x00596840 */
int __cdecl hp_PickWeightedProdItem(char* p)
{
	char* o;
	int thr;
	int k;
	int res;
	int sum;
	int* e;

	o = hp_FindProdSettingNode(*(int*) (p + 1));
	if (o == 0) {
		return 0;
	}
	thr = (int) (gm_NextLCGFloat(o) * flt_100_0);
	k = 0;
	res = 0;
	sum = 0;
	e = (int*) (o + 0xc);
	for (; k < 7; k++, e += 2) {
		if (res != 0) {
			break;
		}
		if (e[0] != 0) {
			sum += *(unsigned char*) (e + 1);
			if (*(unsigned char*) (e + 1) != 0 && thr < sum) {
				res = e[0];
			}
		}
	}
	return res;
}
