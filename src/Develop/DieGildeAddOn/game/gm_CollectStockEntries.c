/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"


#include <string.h>
/* clang-format on */

/* SIZE 0xb8 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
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

/* ADDRESS: GOLDDETL 0x004f7bb0 */
/* ADDRESS: GOLDDE 0x005099e0 */
int gm_CollectStockEntries(char* o, Stock* out, int producers)
{
	char* b;
	unsigned short* e;
	char* rec;

	memset(out, 0, sizeof(Stock));
	if (gm_QueryEntities(*(int*) (o + 0x5d), 1, 0, 0xfd) == 0) {
		return 0;
	}
	b = (char*) gm_QueryEntities(*(int*) (o + 0x5d), 2, 6, 0, 0x2a);
	if (b == 0) {
		b = (char*) gm_QueryEntities(*(int*) (o + 0x5d), 2, 6, 0, 0x116);
		if (b == 0) {
			return 0;
		}
	}
	if (producers) {
		if (((OBJECT_INSTANCE*) b)->type.u16 == 0x116) {
			return 0;
		}
		out->max = (unsigned char) b[0x1c];
	}
	else {
		out->max = (unsigned char) b[0x1d];
		if (((OBJECT_INSTANCE*) b)->type.u16 == 0x116) {
			out->max = out->max > (unsigned char) b[0x1c] ? out->max : (unsigned char) b[0x1c];
		}
	}
	for (e = gm_QueryEntities(((OBJECT_INSTANCE*) b)->children, 1, 5); e != 0; e = gm_NextEntityQueryMatch()) {
		rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*e]);
		if ((*rec == 0x17 && producers) || (*rec != 0x17 && !producers)) {
			out->vals[out->n] = gm_GetMsgField(b, e);
			out->caps[out->n] = gm_GetStorageSlotCapacity(b, *e);
			out->ids[out->n] = *e;
			out->n++;
		}
	}
	out->store = b;
	return 1;
}
