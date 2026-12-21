#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern float flt_2048000_0;
extern float flt_0_07;
extern float flt_0_03;
extern double dbl_0_3;

#include "Develop/DieGildeAddOn/game/spiel.h"
char* gm_QueryEntities(int obj, int mode, ...);
int gm_GetMsgField(char* pkt, char* q);
float eval_ObjektPreis2Credits(int id, int pct);
char* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDETL 0x004f7370 */
/* ADDRESS: GOLDDE 0x005091a0 */
int gm_EvalEntityInventoryValue(BUILDING_RECORD* o, int* out)
{
	BUILDING_PROTOTYPE* rec;
	float v;
	float sum;
	char* q;
	char* e;
	int c;

	rec = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[o->type.u8];
	v = flt_0_0;
	if (o->slot_index.u16 != 0xffff) {
		v = gm_CalcPersonWealth(o->slot_index.u16);
		if (flt_2048000_0 < v) {
			v = flt_2048000_0;
		}
	}
	if (rec->category == 2) {
		v *= flt_0_07;
	}
	else {
		v *= flt_0_03;
	}
	if (flt_0_0 > v) {
		v = flt_0_0;
	}
	out[0] = v;
	sum = 0;
	q = gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x2a);
	if (q != 0) {
		for (e = gm_QueryEntities(((OBJECT_INSTANCE*) q)->children, 1, 5); e != 0; e = gm_NextEntityQueryMatch()) {
			c = (gm_GetMsgField(q, e) * dbl_0_3);
			if (c < 1) {
				c = 1;
			}
			sum += eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) e)->type.u16, 100) * c;
		}
	}
	out[1] = sum;
	return 0;
}
