


#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int d3_ActiveScene;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(int);
int __cdecl ch_QueuePlayAnimation(char* e, char* name, int param);
char __cdecl d3sm_3D2SuperMap(int, float*, int*, int*, int*);
char* __cdecl ch_CreateAction(char*, int, int, int, int);

/* ADDRESS: GOLDDE 0x0052f8a0 */
void __cdecl he_CharacterBehavior(char* u, int where)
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
		if (e == 0 || *(int*) (e->f_184.p + 0x128) != 0) {
			continue;
		}
		if (gm_RandomMod(100) > 40) {
			char g[3][0x20] = { "gestik/durch_haar_fahr", "gestik/kopf_kratzen", "gestik/mit_faust_droh" };

			ch_QueuePlayAnimation(e->f_184.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
			ch_QueuePlayAnimation(e->f_184.p, g[gm_RandomMod(3)], gm_RandomMod(3) + 1);
		} else {
			world = *(int*) (((char*)d3_ActiveScene) + 0xb0);
			n = gm_RandomMod(3) + 1;
			n = ch_GenerateNearbyWalkablePoints(where, n, list);
			for (i = 0; i < n; i++) {
				if (d3sm_3D2SuperMap(world, list[i], &b, &a, &c) != 0) {
					r = ch_CreateAction(e->f_184.p, 0x2d, b, a, 0);
					strcpy(r + 0x70, "he_CharacterBehavior");
				}
			}
		}
	}
}
