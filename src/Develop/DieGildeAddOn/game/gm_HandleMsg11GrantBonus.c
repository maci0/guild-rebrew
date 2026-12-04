#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct F8 {
	int mask;
	int b;
} F8;

#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
int __cdecl gm_HasActiveSpecialObject(char* h, int n);
int __cdecl ai_FindEntityInFavorRange(char* p, int kind, F8 f, int c, float r, int* out);
int __cdecl gm_ResolveEntityById(void** out, int a, int b, int id);
unsigned short __cdecl gm_RandomMod(int n);
int __cdecl gm_CalcPersonWealth(unsigned short id);
int __cdecl io_FormatTextBuffer(char* buf, int id, int a, int b);
int __cdecl cm_RequestTransferCurrencyNoKill(int a, int b, unsigned char c, int d);
int __cdecl he_PostEntityMessage(int a, int b, char* s, int flag, int c, int d);

/* Builds a chat line for the owner of the record named by a0. */
/* ADDRESS: GOLDTL 0x004b7800 */
/* ADDRESS: GOLDDE 0x004a59b0 */
int __cdecl gm_HandleMsg11GrantBonus(int* request)
{
	char buf[512];
	char* h;
	char* e;
	int x;
	int y;
	int r;
	int w;
	double d;
	F8 f;

	h = gm_LookupEntityRecordById(*request);
	if (h == 0)
		return 1;
	if (gm_HasActiveSpecialObject(h, 0x290) != 0)
		return 0x400;
	f.mask = 0x400000;
	f.b = 0;
	if (ai_FindEntityInFavorRange(h, 6, f, 0, 100.0f, &x) == 0)
		return 0x400;
	if (gm_ResolveEntityById((void**) &y, 0, 0, x) == 0)
		return 0x400;
	d = (double) (gm_RandomMod(3) & 0xffff) + 1.0;
	r = ((double) gm_CalcPersonWealth(((ENTITY_SLOT*) h)->entity_index.u16) * d * 0.01);
	w = *(unsigned short*) ((char*) request + 4);
	io_FormatTextBuffer(buf, w + 0x12e7, y, r);
	cm_RequestTransferCurrencyNoKill(-1, *request, gm_ActiveTownIndex, r);
	e = (char*) ((ENTITY_SLOT*) h)->entity_id.s32;
	he_PostEntityMessage((int) e, (int) e, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
