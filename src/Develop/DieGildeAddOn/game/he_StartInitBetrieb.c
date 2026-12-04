#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;


void __cdecl he_FreeAction(char*);
unsigned char* __cdecl gm_SearchTable67(int);
int __cdecl cm_RequestAssignWorker(unsigned char*, int, int, int);
unsigned short __cdecl gm_RandomMod(int);
int __cdecl gm_GetRangeStatId(int, int);
int __cdecl cm_RequestAllocSpieler(int, int, int, short, int, int, int, int);

/* ADDRESS: GOLDDE 0x00553e60 */
void __cdecl he_StartInitBetrieb(char* o)
{
	int x;
	unsigned char* t;
	unsigned char* r;
	int i;
	int k;

	k = 0;
	r = gm_SearchTable67(*(int*) (o + 0xb4));
	if (r == 0) {
		he_FreeAction(o);
		return;
	}
	t = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*r];
	if (*t != 2) {
		for (i = 5; i >= 0; i--) {
			if (t[0x223 + i] != 0) {
				k = t[0x223 + i];
				break;
			}
		}
		*(int*) (o + 0xac) = cm_RequestAssignWorker(r, 1, t[0x230], k);
	} else {
		x = gm_GetRangeStatId(gm_RandomMod(12) + 1, 1);
		*(int*) (o + 0xac) = cm_RequestAllocSpieler(2, -1, -1, gm_RandomMod(5) + 0x16, -1, x, 0, 2);
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
}
