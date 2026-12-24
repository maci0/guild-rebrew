typedef struct {
	char pad16[0x16];
	unsigned short prev;
	unsigned short pad18;
	unsigned short next;
} PATH_LINK_NODE;

typedef struct {
	char pad24[0x24];
	PATH_LINK_NODE* table;
} PATH_LINK_GRID;
/* ADDRESS: GOLDTL 0x00421f10 */
/* ADDRESS: GOLDDETL 0x0041ede0 */
/* ADDRESS: GOLDDE 0x00425af0 */
/* ADDRESS: GOLD 0x00425af0 */
void ReversePathLinks(PATH_LINK_GRID* grid, unsigned int startIndex)
{
	int v;
	int tail;
	int i;

	if (grid->table[startIndex & 0xffff].next == 0xffff) {
		return;
	}
	v = startIndex & 0xffff;
	grid->table[startIndex & 0xffff].prev = 0xffff;
	if (v != 0xffff) {
		do {
			if (grid->table[v].next != 0xffff) {
				grid->table[grid->table[v].next].prev = v;
				tail = grid->table[v].next;
			}
			v = grid->table[v].next;
		} while (v != 0xffff);
	}
	for (i = tail; i != 0xffff; i = grid->table[i].prev) {
		grid->table[i].next = grid->table[i].prev;
	}
}
