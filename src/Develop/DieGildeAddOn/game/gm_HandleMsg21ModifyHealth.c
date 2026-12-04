#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
unsigned short __cdecl gm_RandomMod(int a);
int __cdecl gm_ConvertUnitsToAmount(int a, char b);
void __cdecl io_FormatTextBuffer(char* buf, int fmt, ...);
void __cdecl he_PostEntityMessage(int a, int b, char* buf, int c, int d, int e);
void __cdecl gm_ModifyHealth(int a, int b);

/* ADDRESS: GOLDTL 0x004b8d00 */
/* ADDRESS: GOLDDE 0x004a6db0 */
int __cdecl gm_HandleMsg21ModifyHealth(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	io_FormatTextBuffer(buf, 0x12e7 + *(unsigned short*) ((char*) request + 4),
		gm_ConvertUnitsToAmount(1, gm_ActiveTownIndex),
		n = (unsigned short) gm_RandomMod(3) + 3);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf,
		strlen(buf) > 0x100, 0x603, 0);
	gm_ModifyHealth(p->entity_id.s32, n);
	return 0;
}
