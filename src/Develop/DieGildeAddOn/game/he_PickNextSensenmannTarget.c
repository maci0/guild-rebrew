/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"

#if defined(REBREW_GOLD)
extern unsigned char* lpGebaeudeINST;
#endif
/* clang-format on */
#pragma pack(push, 1)
typedef struct Bld {
	unsigned char kind;
	int id;
	char pad5[0x22];
	unsigned short x27;
	char pad29[0x80];
} Bld;
/* SIZE 0xa9 */
#pragma pack(pop)

extern pos14_7f4c00 gm_GameTime;

void he_FreeAction(char*);
void io_FormatTextBuffer(char*, char*, ...);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDTL 0x00558d10 */
/* ADDRESS: GOLDDETL 0x0053f070 */
/* ADDRESS: GOLDDE 0x005509f0 */
void he_PickNextSensenmannTarget(char* e)
{
	char buf[0x200];
	pos14_7f4c00* clock;
	Bld* p;
	BUILDING_PROTOTYPE* q;
	int idx;
	unsigned int bit_lo;
	unsigned int bit_hi;
	int n;

	clock = (pos14_7f4c00*) (e + 0x52);
	*clock = gm_GameTime;
	idx = ((HE_ACTION_RECORD*) e)->f_b8;
	n = 0x100;
	do {
		bit_hi = 0;
		p = &((Bld*) lpGebaeudeINST)[idx];
		q = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->kind];
		bit_lo = 0;
		if (q->category > 0x1f) {
			bit_hi = 1 << (q->category - 0x20);
		}
		else {
			bit_lo = 1 << q->category;
		}
		if (p->x27 != 0xffff && ((bit_lo & 0x807c4110U) != 0 || (bit_hi & 1) != 0)) {
			break;
		}
		p = 0;
		n--;
		idx = (idx + ((HE_ACTION_RECORD*) e)->f_bc) % 256;
	} while (n != 0);
	((HE_ACTION_RECORD*) e)->f_b8 = (((HE_ACTION_RECORD*) e)->f_bc + idx) % 256;
	if (p == 0) {
		he_FreeAction(e);
	}
	else {
		io_FormatTextBuffer(buf, "EvtSensenmann: next target = %G", p);
	}
	((HE_ACTION_RECORD*) e)->f_b4.s32 = p->id;
	if (he_SpawnSensenmann(e) == 0) {
		he_FreeAction(e);
	}
	gm_AddTime(clock, 0, 0xf, 0);
}
