#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned char* lpGebaeudePROT;
extern float flt_0_0;
extern float g_665bf4;
extern float g_665bf0;
extern float g_6652c8;
extern double g_664e60;

#include "Develop/DieGildeAddOn/game/spiel.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int obj, int mode, ...);
int __cdecl gm_GetMsgField(char* pkt, char* q);
float __cdecl eval_ObjektPreis2Credits(int id, int pct);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDE 0x004f7370 */
int __cdecl gm_EvalEntityInventoryValue(BUILDING_RECORD* o, int* out)
{
	BUILDING_PROTOTYPE *rec;
	float v;
	float sum;
	char* q;
	char* e;
	int c;

	rec = &((BUILDING_PROTOTYPE *)lpGebaeudePROT)[o->type.u8];
	v = flt_0_0;
	if (o->slot_index.u16 != 0xffff) {
		v = gm_CalcPersonWealth(o->slot_index.u16);
		if (g_665bf4 < v) {
			v = g_665bf4;
		}
	}
	if (rec->category == 2) {
		v *= g_665bf0;
	} else {
		v *= g_6652c8;
	}
	if (flt_0_0 > v) {
		v = flt_0_0;
	}
	out[0] = v;
	sum = 0;
	q = gm_QueryEntities(o->f_5d.s32, 2, 6, 0, 0x2a);
	if (q != 0) {
		for (e = gm_QueryEntities(((OBJECT_INSTANCE*) q)->children, 1, 5); e != 0; e = gm_NextEntityQueryMatch()) {
			c = (gm_GetMsgField(q, e) * g_664e60);
			if (c < 1) {
				c = 1;
			}
			sum += eval_ObjektPreis2Credits(((OBJECT_INSTANCE*) e)->type.u16, 100) * c;
		}
	}
	out[1] = sum;
	return 0;
}
