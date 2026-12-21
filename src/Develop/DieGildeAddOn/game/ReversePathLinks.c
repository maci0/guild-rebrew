typedef struct {
	char pad16[0x16];
	unsigned short prev;
	unsigned short pad18;
	unsigned short next;
} PATH_LINK_NODE;
/* SIZE 0x1c */

typedef struct {
	char pad[0x24];
	PATH_LINK_NODE* table;
} PATH_LINK_GRID;
/* SIZE 0x28 */

/* ADDRESS: GOLDTL 0x00421f10 */
/* ADDRESS: GOLDDETL 0x0041ede0 */
/* ADDRESS: GOLDDE 0x00425af0 */
void ReversePathLinks(PATH_LINK_GRID* grid, unsigned short start_node_index)
{
	int last_node_index;
	int current_node_index;
	int _sr_c;

	_sr_c = (grid->table[start_node_index].next == 0xffff);
	if (_sr_c) {
		return;
	}
	last_node_index = start_node_index;
	grid->table[start_node_index].prev = 0xffff;
	if (start_node_index != 0xffff) {
		do {
			if (grid->table[start_node_index].next != 0xffff) {
				grid->table[grid->table[start_node_index].next].prev = start_node_index;
				last_node_index = grid->table[start_node_index].next;
			}
			start_node_index = grid->table[start_node_index].next;
		} while (start_node_index != 0xffff);
	}
	current_node_index = last_node_index;
	if (current_node_index == 0xffff) {
		return;
	}
	do {
		grid->table[current_node_index].next = grid->table[current_node_index].prev;
		current_node_index = grid->table[current_node_index].prev;
	} while (current_node_index != 0xffff);
}
