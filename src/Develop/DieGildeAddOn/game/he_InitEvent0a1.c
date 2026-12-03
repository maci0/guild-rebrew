


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl he_FreeAction(char*);
void __cdecl gm_GenerateShuffledIndices(int, int*);

/* ADDRESS: GOLDDE 0x00562b80 */
void __cdecl he_InitEvent0a1(char* u)
{
	short kinds[4];
	int pick[4];
	ENTITY_SLOT* h;
	int i;

	kinds[0] = 7;
	kinds[1] = 0x16;
	kinds[2] = 0xf;
	kinds[3] = 0xa;
	for (i = 0; i < 4; i++) {
		h = gm_LookupEntityRecordById(*(int*) (u + 0x8c + i * 4));
		if (h != 0 && h->home_building.p != 0 && *(int*) (h->home_building.p + 1) == *(int*) (u + 0x10)) {
			*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_GenerateShuffledIndices(4, pick);
			*(short*) (u + 0xce) = 0;
			*(short*) (u + 0xc0) = kinds[pick[0]];
			*(short*) (u + 0xc2) = kinds[pick[1]];
			*(short*) (u + 0xc4) = kinds[pick[2]];
			*(short*) (u + 0xc6) = kinds[pick[3]];
			*(short*) (u + 0xcc) = 0;
			*(short*) (u + 0xca) = 0;
			*(short*) (u + 0xc8) = 0;
			*(int*) (u + 0xac) = 0;
			*(int*) (u + 0xb0) = 0xf0;
			*(int*) (u + 0xb4) = 0xf0;
			*(int*) (u + 0xbc) = 0;
			*(int*) (u + 0xd0) = -1;
			*(int*) (u + 0x70) = 0;
			return;
		}
	}
	he_FreeAction(u);
}
