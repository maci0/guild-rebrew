


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;

char* __cdecl gm_LookupEntityRecordById(int);
char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_QueryEntities(int, int, int, int, int);
void __cdecl he_AssignActionSlot(char*, char*, int, char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00546f00 */
void __cdecl he_InitTrainieren(char* u)
{
	ENTITY_SLOT* h;
	char* e;
	char* q;

	q = 0;
	h = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (u + 0xb0));
	if (h != 0 && (h->f_17c.p == 0 || *h->f_17c.p != 0x16)) {
		e = gm_StartFilteredEntitySearch(1, 1, *(int*) (u + 0x10));
		if (e != 0) {
			if (*(int*) (u + 0xb4) != -1) {
				q = gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 1, *(int*) (u + 0xb4));
			}
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
			if (q != 0) {
				he_AssignActionSlot(e, q, h->entity_index.u16, u);
			} else {
				he_AssignActionSlot(e, 0, h->entity_index.u16, u);
			}
			*(pos14_7f4c00*) (u + 0x60) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
			*(pos14_7f4c00*) (u + 0xb8) = *(pos14_7f4c00*) (u + 0x52);
			gm_AddTime((pos14_7f4c00*) (u + 0xb8), 6, 0, 0);
			if (*(unsigned short*) (u + 0xbc) < 6) {
				*(unsigned short*) (u + 0xbc) = *(unsigned short*) (u + 0xbc) - *(unsigned short*) (u + 0x56) + 0x1d;
			}
			return;
		}
	}
	he_FreeAction(u);
}
