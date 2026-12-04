#include <stdlib.h>

#include "Develop/DieGildeAddOn/game/g_7f4ca2.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct Stat {
	int v[9];
} Stat;
// SIZE 0x24

int __cdecl gm_GetLawEntry(int idx, void* dst);
struct unit* __cdecl he_StartHandlungSearch(int n, ...);
int __cdecl he_fn_Handlung(void);
unsigned short __cdecl gm_RandomMod(unsigned short n);
int __cdecl gm_QueryEntitySum(int, int);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void __cdecl cm_SendLogAction(char*);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
void __cdecl cm_SendTraceEnd(char*);
void __cdecl cm_RequestChangeAttribute(void);

extern Slot7f4ca2 gm_SlotTableKindView[768];
extern char gm_EntityIdField[];
extern unsigned char gm_ActiveTownIndex;
extern int cm_PacketDeltaBase;

typedef struct Master47de Master47de;

/* Nudges the stock level of the entity's home building towards the level the
   entity is drifting to, then rebalances the building's per-kind stock against
   the entity's total. */
/* ADDRESS: GOLDTL 0x00482b60 */
/* ADDRESS: GOLDDE 0x00471b10 */
void __cdecl ai_CalcMeisterBank(Master47de* master)
{
	ENTITY_SLOT* e;
	Stat st;
	BUILDING_RECORD* o;
	int n;
	int i;
	int sum;
	int d;
	int t;
	int r;
	int total;

	e = (ENTITY_SLOT*) master;
	if (e->f_1c8.s32 & 8) {
		return;
	}
	if (!gm_GetLawEntry(0xe, &st)) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	n = 0;
	if (he_StartHandlungSearch(2, 0, 0x23, 3, o->entity_id.s32)) {
		do {
			n++;
		} while (he_fn_Handlung());
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	if (abs(o->f_65.s32 - st.v[6]) > 3) {
		if (o->f_65.s32 > st.v[6]) {
			t = o->f_65.s32 - 1;
			cm_BeginPacketFieldDelta((char *) o, o->entity_id.s32);
		} else {
			t = o->f_65.s32 + 1;
			cm_BeginPacketFieldDelta((char *) o, o->entity_id.s32);
		}
	} else if (n == 0) {
		if (o->f_65.s32 <= st.v[6] - 2) {
			goto stock_done;
		}
		o = (BUILDING_RECORD*) e->home_building.p;
		t = o->f_65.s32 - (gm_RandomMod(3) & 0xffff) - 1;
		if (t < st.v[6] - 2) {
			t = st.v[6] - 2;
		}
		if (t < 4) {
			t = 4;
		}
		cm_BeginPacketFieldDelta((char *) o, o->entity_id.s32);
	} else {
		if (n <= 3 || o->f_65.s32 >= st.v[6]) {
			goto stock_done;
		}
		o = (BUILDING_RECORD*) e->home_building.p;
		t = o->f_65.s32 + (gm_RandomMod(3) & 0xffff) + 1;
		if (t >= st.v[6] + 3) {
			t = st.v[6] + 3;
		}
		cm_BeginPacketFieldDelta((char *) o, o->entity_id.s32);
	}
	cm_AppendPacketFieldDelta(4, 1,
	             (unsigned short) (e->home_building.u16 -
	                               *(unsigned short*) &cm_PacketDeltaBase) + 0x65,
	             &t);
	cm_RequestChangeAttribute();
stock_done:
	sum = 0;
	for (i = 1; i < 4; i++) {
		o = (BUILDING_RECORD*) e->home_building.p;
		r = gm_QueryEntitySum(o->f_5d.s32, i);
		total = e->f_1b8;
		if (r < total * 3 / 0x14) {
			d = total * 5 / 0x14 - r;
			sum += d;
			cm_SendLogAction("Bankmeister");
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(o->entity_id.s32, -1, (char) i, d);
			t = (int) (d * 1.03);
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(
				-1,
				*(int*) (gm_EntityIdField +
				         o->slot_index.u16 * 0x21c),
				(char) gm_ActiveTownIndex, t);
			cm_SendTraceEnd("Bankmeister");
		} else if (r > total * 6 / 0x14) {
			d = r - total * 4 / 0x14;
			sum -= d;
			cm_SendLogAction("Bankmeister");
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(
				*(int*) (gm_EntityIdField +
				         o->slot_index.u16 * 0x21c),
				-1, (char) gm_ActiveTownIndex, d);
			t = (int) (d * 1.03);
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(-1, o->entity_id.s32, (char) i, t);
			cm_SendTraceEnd("Bankmeister");
		}
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	t = gm_QueryEntitySum(o->f_5d.s32, (char) gm_ActiveTownIndex);
	total = e->f_1b8;
	if ((double) t < 1.5 * (double) total && total - sum > 0) {
		o = (BUILDING_RECORD*) e->home_building.p;
		cm_RequestMoveCredits(
			o->entity_id.s32,
			*(int*) (gm_EntityIdField + o->slot_index.u16 * 0x21c),
			(char) gm_ActiveTownIndex, (int) ((total - sum) * 0.8));
	} else {
		o = (BUILDING_RECORD*) e->home_building.p;
		if (gm_SlotTableKindView[o->slot_index.u16].kind != 6 &&
		    gm_SlotTableKindView[o->slot_index.u16].kind != 7 &&
		    t > total * 2) {
			cm_RequestMoveCredits(
				*(int*) (gm_EntityIdField +
				         o->slot_index.u16 * 0x21c),
				o->entity_id.s32, (char) gm_ActiveTownIndex,
				(int) (t - total * 2.25));
		}
	}
	e->f_1c8.s32 |= 8;
}
