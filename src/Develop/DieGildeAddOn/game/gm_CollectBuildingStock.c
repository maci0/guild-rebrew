#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>

/* SIZE 0xb8 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	int max;
	int n;
	int caps[16];
	unsigned short ids[16];
	int vals[16];
	char pada8[0xb4 - 0xa8];
	char* store;
} Stock;

extern char* lpObjektePROT;

unsigned short* gm_QueryEntities(int obj, int mode, ...);
int gm_GetMsgField(char* pkt, unsigned short* q);
int gm_GetStorageSlotCapacity(char* pkt, int item_id);
unsigned short* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDETL 0x004f7a70 */
/* ADDRESS: GOLDDE 0x005098a0 */
int gm_CollectBuildingStock(BUILDING_RECORD* o, Stock* out, int producers)
{
	OBJECT_INSTANCE* b;
	unsigned short* e;
	char* rec;

	memset(out, 0, sizeof(Stock));
	if (gm_QueryEntities(o->object_list_head.s32, 1, 0, 0xfd) == 0) {
		return 0;
	}
	b = (OBJECT_INSTANCE*) gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x2a);
	if (b == 0) {
		b = (OBJECT_INSTANCE*) gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x116);
		if (b == 0) {
			return 0;
		}
	}
	if (producers) {
		if (b->type.u16 == 0x116) {
			return 0;
		}
		out->max = (unsigned char) b->f_1c.c[0];
	}
	else {
		out->max = (unsigned char) b->f_1c.c[1];
		if (b->type.u16 == 0x116) {
			out->max = out->max > (unsigned char) b->f_1c.c[0] ? out->max : (unsigned char) b->f_1c.c[0];
		}
	}
	for (e = gm_QueryEntities(b->children, 1, 5); e != 0; e = gm_NextEntityQueryMatch()) {
		rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*e]);
		if (((*rec == 0x17 || *rec == 0x25) && producers) || (*rec != 0x17 && *rec != 0x25 && !producers) ||
			b->type.u16 == 0x116) {
			out->vals[out->n] = gm_GetMsgField((char*) b, e);
			out->caps[out->n] = gm_GetStorageSlotCapacity((char*) b, *e);
			out->ids[out->n] = *e;
			out->n++;
		}
	}
	out->store = (char*) b;
	return 1;
}
