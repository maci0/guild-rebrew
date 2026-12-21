#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
typedef struct {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} Stats;
/* SIZE 0xb8 */

char* gm_QueryEntities(int list, int arg_count, int filter_kind, ...);
char* gm_NextEntityQueryMatch(void);
int gm_GetStorageSlotCapacity(char* q, int id);
float eval_ObjektPreis2Credits(int id, int n);

/* ADDRESS: GOLDDETL 0x004f8bd0 */
/* ADDRESS: GOLDDE 0x0050aa00 */
int gm_CalcEntityInventoryStats(char* e, Stats* s)
{
	char* q;
	OBJECT_INSTANCE* r;

	memset(s, 0, sizeof(Stats));
	q = gm_QueryEntities(*(int*) (e + 0x14), 1, 0, 0x1dd);
	if (q == 0) {
		return 0;
	}
	r = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) q)->children, 1, 5);
	s->slot_limit = ((OBJECT_INSTANCE*) q)->f_1c.u8[0];
	while (r != 0) {
		s->quantities[s->item_count] = r->quantity;
		s->capacities[s->item_count] = gm_GetStorageSlotCapacity(q, r->type.u16);
		s->total_capacity += s->capacities[s->item_count];
		s->total_quantity += r->quantity;
		s->goods_ids[s->item_count] = r->type.u16;
		s->item_count++;
		s->total_value = (eval_ObjektPreis2Credits(r->type.u16, 100) * r->quantity + s->total_value);
		r = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
	}
	s->inventory = q;
	return 1;
}
