


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;
extern float flt_0_0;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
float __cdecl ahm_CalcResearchStep(char*, char*, int*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_AssignActionSlot(char*, int, int, char*);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x0055bc20 */
void __cdecl he_StartAhmRefineRecipe(char* u)
{
	ENTITY_SLOT* h;
	char* p;

	h = gm_LookupEntityRecordById(*(int*) (u + 0xac));
	if (h != 0) {
		p = ahm_FindRecipePrototypeByKey(*(int*) (u + 0xb0));
		if (p != 0) {
			*(float*) (u + 0xb4) = ahm_CalcResearchStep((char *) h, p, (int*) (u + 0xbc));
			if (!(*(float*) (u + 0xb4) <= flt_0_0)) {
				*(int*) (u + 0xb8) = *(int*) (u + 0xbc);
				*(pos14_7f4c00*) (u + 0xc0) = gm_GameTime;
				*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
				*(int*) (u + 0x70) = 0;
				he_AssignActionSlot(h->home_building.p,
				    gm_QueryEntities(*(int*) (h->home_building.p + 0x5d), 2, 6, 0, 0x24b), h->entity_index.u16, u);
				d3snd_PlayWorkerOrderVoice();
				return;
			}
		}
	}
	he_FreeAction(u);
}
