#define MAX(a, b) ((a) > (b) ? (a) : (b))

int amt_GetEffectiveRoleLevel(unsigned short, int);
#include "Develop/DieGildeAddOn/game/spiel.h"
void gm_RandomizeIntArray(int, int*);

/* ADDRESS: GOLDDETL 0x00532bc0 */
/* ADDRESS: GOLDDE 0x00544550 */
void he_RollTripletEventScores(char* action, unsigned short* first_ent, unsigned short* second_ent)
{
	int arr[12];
	int half;
	int wealth_a;
	int wealth_b;
	int i;
	float total_wealth;

	half = amt_GetEffectiveRoleLevel(*first_ent, 0) / 2;
	wealth_a = MAX(gm_CalcPersonWealth(*first_ent), 32000);
	wealth_b = MAX(gm_CalcPersonWealth(*second_ent), 32000);
	for (i = 0; i < 12; i++) {
		arr[i] = i + half;
	}
	gm_RandomizeIntArray(12, arr);
	i = 0;
	total_wealth = (wealth_b + wealth_a);
	for (; i < 3; i++) {
		action[0xbc + i] = arr[i];
		((int*) (action + 0xc0))[i] = (((unsigned char) arr[i] + 1) * total_wealth * 0.0015625f);
	}
}
