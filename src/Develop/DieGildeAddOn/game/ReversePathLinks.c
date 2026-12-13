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
/* ADDRESS: GOLDDE 0x0041ede0 */
void ReversePathLinks(PATH_LINK_GRID* grid, unsigned short startIndex)
{
	int tail;
	int cur;

	tail = startIndex;
	if (grid->table[startIndex].next == 0xffff) {
		return;
	}
	grid->table[startIndex].prev = 0xffff;
	cur = startIndex;
	while (cur != 0xffff) {
		if (grid->table[cur].next != 0xffff) {
			grid->table[grid->table[cur].next].prev = cur;
			tail = grid->table[cur].next;
		}
		cur = grid->table[cur].next;
	}
	cur = tail;
	if ((tail - 0xffff) == 0) {
		return;
	}
	do {
		grid->table[cur].next = grid->table[cur].prev;
		cur = grid->table[cur].prev;
	} while (cur != 0xffff);
}
