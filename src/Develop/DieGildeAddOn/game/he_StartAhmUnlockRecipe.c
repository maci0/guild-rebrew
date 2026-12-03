


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CalcUnlockDuration(char*, int*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_AssignActionSlot(char*, int, int, char*);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x0055b8e0 */
void __cdecl he_StartAhmUnlockRecipe(char* u)
{
	ENTITY_SLOT* h;
	int* p;
	int r;

	h = gm_LookupEntityRecordById(*(int*) (u + 0xac));
	if (h != 0) {
		p = ahm_PickRandomUnknownRecipe((char *) h);
		if (p != 0) {
			*(int*) (u + 0xb0) = *p;
			r = ahm_CalcUnlockDuration((char *) h, p);
			*(int*) (u + 0xb4) = r;
			*(int*) (u + 0xb8) = r;
			*(pos14_7f4c00*) (u + 0xbc) = gm_GameTime;
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
			*(int*) (u + 0x70) = 0;
			he_AssignActionSlot(h->home_building.p, gm_QueryEntities(*(int*) (h->home_building.p + 0x5d), 2, 6, 0, 0x24b),
			    h->entity_index.u16, u);
			d3snd_PlayWorkerOrderVoice();
			return;
		}
	}
	he_FreeAction(u);
}
