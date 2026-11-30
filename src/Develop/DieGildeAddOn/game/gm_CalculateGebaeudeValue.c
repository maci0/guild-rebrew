#if defined(REBREW_GOLD)
extern unsigned char* g_7e3f30;

extern char* g_item_def_table;
unsigned short* __cdecl gm_QueryEntities(int container_id, int arg_count, ...);
float __cdecl eval_ObjektPreis2Credits(int, unsigned char);

/* ADDRESS: GOLD 0x00509b40 */
int __cdecl gm_CalculateGebaeudeValue(unsigned char* a0, int scale)
{
	unsigned char* row;
	unsigned short* words;
	unsigned short* ent;
	unsigned short* rec;
	unsigned char* kind;
	int acc;
	int i;
	int id;
	char seen;

	row = g_7e3f30 + *a0 * 0x24d;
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
			ent = gm_QueryEntities(*(int*) (a0 + 0x5d), 1, 0, id);
			if (ent == 0) {
				continue;
			}
			acc = (int) (eval_ObjektPreis2Credits(ent[0], *((unsigned char*) ent + 0x12)) + acc);
			if (i >= 0x3f) {
				continue;
			}
			id = words[0] & 0x7fff;
			if (g_item_def_table[id * 0x41] != 2 && g_item_def_table[id * 0x41] != 6) {
				seen = 1;
			}
		} else if (ent != 0) {
			rec = gm_QueryEntities(*(int*) ((unsigned char*) ent + 0x14), 1, 0, id);
			if (rec != 0) {
				acc = (int) (eval_ObjektPreis2Credits(rec[0], *((unsigned char*) rec + 0x12)) + acc);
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
	return (int) (acc * (scale * 0.01f));
}
#else
extern unsigned char* lpGebaeudePROT;
extern char* lpObjektePROT;

float __cdecl eval_ObjektPreis2Credits(int, unsigned char);
char* __cdecl gm_QueryEntities(int, int, int, int);

/* ADDRESS: GOLDTL 0x0050cf50 */
/* ADDRESS: GOLDDE 0x004f7ce0 */
int __cdecl gm_CalculateGebaeudeValue(unsigned char* obj, int param2)
{
	char* record;
	unsigned short* query_result;
	int total;
	char have_query;
	unsigned short* comp_ptr;
	unsigned short* sub;
	int i;
	unsigned short comp;
	unsigned short next_comp;
	int q_slot;
	char* comp_record;

	record = (char*) lpGebaeudePROT + (unsigned char) obj[0] * 0x24d;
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
		comp_record = (char*) lpObjektePROT + (comp & 0x7fff) * 0x41;
		if (have_query == 0) {
			if (*comp_record == 2 || *comp_record == 6) {
				query_result = (unsigned short*) gm_QueryEntities(*(int*) (obj + 0x5d), 1, 0, comp & 0x7fff);
				if (query_result != 0) {
					q_slot = *query_result;
					total = (int) (eval_ObjektPreis2Credits(q_slot, *(unsigned char*) ((char*) query_result + 0x12)) + (double) total);
					if (i < 0x3f) {
						next_comp = *comp_ptr;
						if (((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] != 2 && ((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] != 6) {
							have_query = 1;
						}
					}
				}
			}
		} else if (query_result != 0) {
			sub = (unsigned short*) gm_QueryEntities(*(int*) ((char*) query_result + 0x14), 1, 0, comp & 0x7fff);
			if (sub != 0) {
				total = (int) (eval_ObjektPreis2Credits(*sub, *(unsigned char*) ((char*) sub + 0x12)) + (double) total);
			}
			if (i < 0x3f) {
				next_comp = *comp_ptr;
				if (((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] == 2 || ((char*) lpObjektePROT)[(next_comp & 0x7fff) * 0x41] == 6) {
					have_query = 0;
				}
			}
		}
		i++;
		comp_ptr++;
	}
	return (int) ((param2 * 0.01f) * total);
}
#endif
