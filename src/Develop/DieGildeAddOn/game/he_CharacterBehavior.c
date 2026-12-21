#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
int ch_QueuePlayAnimation(char* e, char* name, int param);
char d3sm_3D2SuperMap(int, float*, int*, int*, int*);
char* ch_CreateAction(char*, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0052f8a0 */
/* ADDRESS: GOLDDE 0x00541280 */
void he_CharacterBehavior(char* u, int where)
{
	int* p;
	int n;
	int k;
	int a;
	int world;
	int b;
	int c;
	ENTITY_SLOT* e;
	char* r;
	int i;
	float list[8][4];

	if (d3_CurrentContextIndex != 0) {
		return;
	}
	p = (int*) (u + 0x8c);
	for (k = 8; k != 0; k--, p++) {
		if (*p == -1) {
			continue;
		}
		e = gm_LookupEntityRecordById(*p);
		if (e == 0 || *(int*) (e->character_instance.p + 0x128) != 0) {
			continue;
		}
		if (gm_RandomMod(100) > 40) {
			char g[3][0x20] = {"gestik/durch_haar_fahr", "gestik/kopf_kratzen", "gestik/mit_faust_droh"};

			ch_QueuePlayAnimation(e->character_instance.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
			ch_QueuePlayAnimation(e->character_instance.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
		}
		else {
			world = *(int*) (((char*) d3_ActiveScene) + 0xb0);
			n = gm_RandomMod(3) + 1;
			n = ch_GenerateNearbyWalkablePoints(where, n, list);
			for (i = 0; i < n; i++) {
				if (d3sm_3D2SuperMap(world, list[i], &b, &a, &c) != 0) {
					r = ch_CreateAction(e->character_instance.p, 0x2d, b, a, 0);
					strcpy(r + 0x70, "he_CharacterBehavior");
				}
			}
		}
	}
}
