#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_MapEntityStatRange(int);
int __cdecl gm_RandomMod(int);
int __cdecl gm_CalcPersonWealth(short);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004b6af0 */
/* ADDRESS: GOLDDE 0x004a4d80 */
int __cdecl gm_HandleMsg04DebitWealth(int* request)
{
	double d;
	int* ent;
	int v;
	char buf[0x100];

	ent = (int*) gm_LookupEntityRecordById(*request);
	if (!ent) {
		return 1;
	}
	if (gm_MapEntityStatRange(((ENTITY_SLOT*) ent)->age.u8) == 7) {
		return 0x400;
	}
	v = 0xffff & (gm_RandomMod)(4);
	d = (double) v + 1.0;
	v = ((double) gm_CalcPersonWealth(((ENTITY_SLOT*) ent)->entity_index.s16) * d * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, v);
	cm_RequestTransferCurrencyNoKill(*request, -1, gm_ActiveTownIndex, v);
	he_PostEntityMessage(1[ent], ent[1], buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}
