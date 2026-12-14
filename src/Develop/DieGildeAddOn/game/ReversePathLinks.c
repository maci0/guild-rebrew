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

	if (grid->table[startIndex].next == 0xffff) {
		return;
	}
	tail = startIndex;
	grid->table[startIndex].prev = 0xffff;
	if (startIndex != 0xffff) {
		do {
			if (grid->table[startIndex].next != 0xffff) {
				grid->table[grid->table[startIndex].next].prev = startIndex;
				tail = grid->table[startIndex].next;
			}
			startIndex = grid->table[startIndex].next;
		} while (startIndex != 0xffff);
	}
	cur = tail;
	if (cur == 0xffff) {
		return;
	}
	do {
		grid->table[cur].next = grid->table[cur].prev;
		cur = grid->table[cur].prev;
	} while (cur != 0xffff);
}
