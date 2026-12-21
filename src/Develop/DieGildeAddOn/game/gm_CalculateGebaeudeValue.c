#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLD)
extern unsigned char* lpGebaeudePROT;

extern char* g_item_def_table;
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...);
float eval_ObjektPreis2Credits(int, unsigned char);

/* ADDRESS: GOLD 0x00509b40 */
/* ADDRESS: GOLDDE 0x00509b10 */
int gm_CalculateGebaeudeValue(unsigned char* building, int condition_percent)
{
	unsigned char* row;
	unsigned short* words;
	OBJECT_INSTANCE* ent;
	unsigned short* rec;
	unsigned char* kind;
	int acc;
	int i;
	int id;
	char seen;

	row = lpGebaeudePROT + *building * 0x24d;
	acc = *(int*) (row + 0x249) * 0xf00;
	ent = 0;
	seen = 0;
	i = 0;
	words = (unsigned short*) (row + 0x25);
	for (; i < 0x40; i++, words++) {
		if (words[-1] == 0) {
			break;
		}
		id = words[-1] & 0x7fff;
		kind = (unsigned char*) g_item_def_table + (id << 6) + id;
		if (!seen) {
			if (*kind != 2 && *kind != 6) {
				continue;
			}
			ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, id);
			if (ent == 0) {
				continue;
			}
			acc = (eval_ObjektPreis2Credits(ent->type.u16, *((unsigned char*) ent + 0x12)) + acc);
			if (i >= 0x3f) {
				continue;
			}
			id = words[0] & 0x7fff;
			if (g_item_def_table[id * 0x41] != 2 && g_item_def_table[id * 0x41] != 6) {
				seen = 1;
			}
		}
		else if (ent != 0) {
			rec = gm_QueryEntities(ent->children, 1, 0, id);
			if (rec != 0) {
				acc = (eval_ObjektPreis2Credits(rec[0], *((unsigned char*) rec + 0x12)) + acc);
			}
			if (i >= 0x3f) {
				continue;
			}
			id = words[0] & 0x7fff;
			if (g_item_def_table[id * 0x41] == 2 || g_item_def_table[id * 0x41] == 6) {
				seen = 0;
			}
		}
	}
	return (acc * (condition_percent * 0.01f));
}
#else
extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;

float eval_ObjektPreis2Credits(int, unsigned char);
char* gm_QueryEntities(int, int, int, int);

/* ADDRESS: GOLDTL 0x0050cf50 */
/* ADDRESS: GOLDDETL 0x004f7ce0 */
int gm_CalculateGebaeudeValue(unsigned char* building, int condition_percent)
{
	char* record;
	OBJECT_INSTANCE* query_result;
	int total;
	char have_query;
	unsigned short* comp_ptr;
	OBJECT_INSTANCE* sub;
	int i;
	unsigned short comp;
	unsigned short next_comp;
	int q_slot;
	char* comp_record;

	record = (char*) lpGebaeudePROT + building[0] * 0x24d;
	total = *(int*) (record + 0x249) * 0xf00;
	query_result = 0;
	have_query = 0;
	i = 0;
	comp_ptr = (unsigned short*) (record + 0x25);
	while (i < 0x40) {
		comp = comp_ptr[-1];
		if (comp == 0) {
			break;
		}
		comp_record = lpObjektePROT + (comp & 0x7fff) * 0x41;
		if (have_query == 0) {
			if (*comp_record == 2 || *comp_record == 6) {
				query_result = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, comp & 0x7fff);
				if (query_result != 0) {
					q_slot = query_result->type.u16;
					total = (eval_ObjektPreis2Credits(q_slot, query_result->f_12.u8) + (double) total);
					if (i < 0x3f) {
						next_comp = *comp_ptr;
						if ((lpObjektePROT)[(next_comp & 0x7fff) * 0x41] != 2 &&
							(lpObjektePROT)[(next_comp & 0x7fff) * 0x41] != 6) {
							have_query = 1;
						}
					}
				}
			}
		}
		else if (query_result != 0) {
			sub = (OBJECT_INSTANCE*) gm_QueryEntities(query_result->children, 1, 0, comp & 0x7fff);
			if (sub != 0) {
				total = (eval_ObjektPreis2Credits(sub->type.u16, sub->f_12.u8) + (double) total);
			}
			if (i < 0x3f) {
				next_comp = *comp_ptr;
				if ((lpObjektePROT)[(next_comp & 0x7fff) * 0x41] == 2 ||
					(lpObjektePROT)[(next_comp & 0x7fff) * 0x41] == 6) {
					have_query = 0;
				}
			}
		}
		i++;
		comp_ptr++;
	}
	return ((condition_percent * 0.01f) * total);
}
#endif
