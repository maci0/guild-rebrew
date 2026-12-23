/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
unsigned short gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int gm_HasActiveSpecialObject(void*, int);
void gm_EntityMessageNoop(void*);
void io_FormatTextBuffer(void*, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void he_PostEntityMessage(int, int, void*, int, int, int);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void gm_HandleUnusedUpdate(void*);
#define gm_EntityMessageNoop gm_HandleUnusedUpdate
#endif

/* ADDRESS: GOLDDETL 0x004a5430 */
/* ADDRESS: GOLDDE 0x004b6fd0 */
int gm_HandleEntityMsg0c(void* request)
{
	char buf[0x100];
	double d;
	int v;
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*(int*) request);
	if (p == 0) {
		return 1;
	}
	if (p->f_166.c == 0xe) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject(p, 0x290) != 0) {
		gm_EntityMessageNoop(p);
		return 0x400;
	}
	v = gm_RandomMod(3);
	d = (double) v + 1.0;
	n = (((double) gm_CalcPersonWealth(p->entity_index.u16) * d) * 0.01);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, n);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) request, (*(char*) &gm_ActiveTownIndex), n);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
