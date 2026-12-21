/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct Ent {
	unsigned short id;
	char pad2[0x178 - 2];
	int stock;
} Ent;
/* SIZE 0x17c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_SumQueryEntryValues(int a, unsigned char b);

/* ADDRESS: GOLD 0x0048e9e0 */
/* ADDRESS: GOLDTL 0x0048df90 */
/* ADDRESS: GOLDDETL 0x0047ce60 */
/* ADDRESS: GOLDDE 0x0048e9f0 */
int ai_SetupSecretRoomMode3(Ent* e, char* firstOut, char* secondOut)
{
	int t;
	int thr[3];
	int m;
	int v;
	int i;

	t = gm_CalcPersonWealth(e->id);
	m = gm_SumQueryEntryValues(e->stock, gm_ActiveTownIndex);
	v = (m * 0.25f);
	thr[0] = (t * 0.01f);
	thr[1] = (t * 0.015f);
	thr[2] = (t * 0.02f);
	if (v > thr[2]) {
		i = 2;
	}
	else if (v > thr[1]) {
		i = 1;
	}
	else if (v > thr[0]) {
		i = 0;
	}
	else {
		return 0;
	}
	*(int*) (firstOut + 0x10) = 3;
	*(int*) (secondOut + 0x10) = i;
	*(int*) (secondOut + 8) = thr[i];
	return 1;
}
