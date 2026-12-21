#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct Player {
	char pad0[0x40];
	int x;
	int y;
	char pad48[0x2f4 - 0x48];
} Player;
/* SIZE 0x2f4 */

typedef struct STUDIUM_OFFER {
	int tuition_cost;
	int stat_id;
	int goal_stat_id;
} STUDIUM_OFFER;

#include "Develop/DieGildeAddOn/game/spiel.h"
float gm_GetTileDistance(int x0, int y0, int x1, int y1);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x004942a0 */
/* ADDRESS: GOLDDETL 0x00482d60 */
/* ADDRESS: GOLDDE 0x004948f0 */
void gm_CalcStudiumOffers(unsigned short* entity_id, STUDIUM_OFFER* offers)
{
	int base_tuition_cost;
	float dist[3];
	int table[3][4];
	float max;
	float inv;
	int i;

	table[0][0] = 4;
	table[0][1] = 0;
	table[0][2] = 3;
	table[0][3] = 1;
	table[1][0] = 3;
	table[1][1] = 1;
	table[1][2] = 2;
	table[1][3] = 0;
	table[2][0] = 2;
	table[2][1] = 0;
	table[2][2] = 4;
	table[2][3] = 1;
	base_tuition_cost = (gm_CalcPersonWealth(*entity_id) * 0.025f);
	max = 0;
	for (i = 0; i < 3; i++) {
		dist[i] = gm_GetTileDistance(
			((Player*) gm_TownTable)[0].x,
			((Player*) gm_TownTable)[0].y,
			((Player*) gm_TownTable)[i + 1].x,
			((Player*) gm_TownTable)[i + 1].y
		);
		if (dist[i] > max) {
			max = dist[i];
		}
		offers[i].stat_id = table[i][0];
		offers[i].goal_stat_id = table[i][1 + gm_RandomMod(3)];
	}
	inv = 1.0f / max;
	for (i = 0; i < 3; i++) {
		dist[i] = inv * dist[i];
		offers[i].tuition_cost = (base_tuition_cost * dist[i]);
	}
}
