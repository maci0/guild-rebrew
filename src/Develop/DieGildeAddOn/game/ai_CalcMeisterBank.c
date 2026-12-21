#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"

#include <stdlib.h>
typedef struct Stat {
	int v[9];
} Stat;
/* SIZE 0x24 */

#include "Develop/DieGildeAddOn/game/game_law.h"
struct unit* he_StartHandlungSearch(int n, ...);
int he_fn_Handlung(void);
unsigned short gm_RandomMod(unsigned short n);
int gm_QueryEntitySum(int, char);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_SendTraceEnd(char*);
void cm_RequestChangeAttribute(void);

extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];
extern char* cm_PacketDeltaBase;

typedef struct Master47de Master47de;

/* Nudges the stock level of the entity's home building towards the level the
   entity is drifting to, then rebalances the building's per-kind stock against
   the entity's total. */
/* ADDRESS: GOLDTL 0x00482b60 */
/* ADDRESS: GOLDDETL 0x00471b10 */
/* ADDRESS: GOLD 0x00483690 */
/* ADDRESS: GOLDDE 0x004836a0 */
void ai_CalcMeisterBank(Master47de* master)
{
	ENTITY_SLOT* e;
	Stat st;
	BUILDING_RECORD* o;
	int n;
	int i;
	int sum;
	int d;
	int t;
	int total;

	e = (ENTITY_SLOT*) master;
	if (e->f_1c8.s32 & 8) {
		return;
	}
	if (!gm_GetLawEntry(0xe, &st)) {
		return;
	}
	n = 0;
	if (he_StartHandlungSearch(2, 0, 0x23, 3, ((BUILDING_RECORD*) e->home_building.p)->entity_id.s32)) {
		do {
			n++;
		} while (he_fn_Handlung());
	}
	if (abs(((BUILDING_RECORD*) e->home_building.p)->f_65.s32 - st.v[6]) > 3) {
		if (((BUILDING_RECORD*) e->home_building.p)->f_65.s32 > st.v[6]) {
			t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 - 1;
		}
		else {
			t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 + 1;
		}
		cm_BeginPacketFieldDelta(
			(char*) ((BUILDING_RECORD*) e->home_building.p),
			((BUILDING_RECORD*) e->home_building.p)->entity_id.s32
		);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(unsigned short) (e->home_building.u16 - *(unsigned short*) &cm_PacketDeltaBase) + 0x65,
			&t
		);
		cm_RequestChangeAttribute();
	}
	else if (n == 0) {
		if (((BUILDING_RECORD*) e->home_building.p)->f_65.s32 <= st.v[6] - 2) {
			goto stock_done;
		}
		t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 - (gm_RandomMod(3) & 0xffff) - 1;
		if (st.v[6] - 2 > t) {
			t = st.v[6] - 2;
		}
		if (t < 4) {
			t = 4;
		}
		cm_BeginPacketFieldDelta(
			(char*) ((BUILDING_RECORD*) e->home_building.p),
			((BUILDING_RECORD*) e->home_building.p)->entity_id.s32
		);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(unsigned short) (e->home_building.u16 - *(unsigned short*) &cm_PacketDeltaBase) + 0x65,
			&t
		);
		cm_RequestChangeAttribute();
	}
	else {
		if (n <= 3 || ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 >= st.v[6]) {
			goto stock_done;
		}
		t = ((BUILDING_RECORD*) e->home_building.p)->f_65.s32 + (gm_RandomMod(3) & 0xffff) + 1;
		if (t >= st.v[6] + 3) {
			t = st.v[6] + 3;
		}
		cm_BeginPacketFieldDelta(
			(char*) ((BUILDING_RECORD*) e->home_building.p),
			((BUILDING_RECORD*) e->home_building.p)->entity_id.s32
		);
		cm_AppendPacketFieldDelta(
			4,
			1,
			(unsigned short) (e->home_building.u16 - *(unsigned short*) &cm_PacketDeltaBase) + 0x65,
			&t
		);
		cm_RequestChangeAttribute();
	}
stock_done:
	sum = 0;
	for (i = 1; i < 4; i++) {
		t = gm_QueryEntitySum(((BUILDING_RECORD*) e->home_building.p)->object_list_head.s32, i);
		total = e->ai_spending_budget;
		if (t < total * 3 / 0x14) {
			d = total * 5 / 0x14 - t;
			sum += d;
			cm_SendLogAction("Bankmeister");
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(o->entity_id.s32, -1, i, d);
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(
				-1,
				*(int*) (gm_EntityIdField + o->slot_index.u16 * 0x21c),
				gm_ActiveTownIndex,
				(d * 1.03)
			);
			cm_SendTraceEnd("Bankmeister");
		}
		else if (t > total * 6 / 0x14) {
			d = t - total * 4 / 0x14;
			sum -= d;
			cm_SendLogAction("Bankmeister");
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(*(int*) (gm_EntityIdField + o->slot_index.u16 * 0x21c), -1, gm_ActiveTownIndex, d);
			o = (BUILDING_RECORD*) e->home_building.p;
			cm_RequestMoveCredits(-1, o->entity_id.s32, i, (d * 1.03));
			cm_SendTraceEnd("Bankmeister");
		}
	}
	t = gm_QueryEntitySum(((BUILDING_RECORD*) e->home_building.p)->object_list_head.s32, gm_ActiveTownIndex);
	total = e->ai_spending_budget;
	if ((double) t < 1.5 * (double) total && total - sum > 0) {
		o = (BUILDING_RECORD*) e->home_building.p;
		d = o->entity_id.s32;
		cm_RequestMoveCredits(
			d,
			*(int*) (gm_EntityIdField + o->slot_index.u16 * 0x21c),
			gm_ActiveTownIndex,
			((total - sum) * 0.8)
		);
	}
	else {
		o = (BUILDING_RECORD*) e->home_building.p;
		if (gm_SlotTableKindView[o->slot_index.u16].kind != 6 && gm_SlotTableKindView[o->slot_index.u16].kind != 7 &&
			t > total * 2) {
			d = o->entity_id.s32;
			cm_RequestMoveCredits(
				*(int*) (gm_EntityIdField + o->slot_index.u16 * 0x21c),
				d,
				gm_ActiveTownIndex,
				(t - total * 2.25)
			);
		}
	}
	e->f_1c8.s32 |= 8;
}
