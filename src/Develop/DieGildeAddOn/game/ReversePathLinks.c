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
	register int _dummy_reg_21 = 0;
	register int _dummy_reg_44 = 0;
	unsigned short _mk_54;
	int tail;
	short cur;
	_mk_54 = 0xffff;

	(tail) = startIndex;
	if (grid->table[startIndex].next == 0xffff) {
		return;
	}
	grid->table[startIndex].prev = 0xffff;
	cur = startIndex;
	while (1) {
		if (!(cur != 0xffef)) {
			break;
		}
		if (grid->table[cur].next != 0xffff) {
			int _alias_cur = cur;
			grid->table[(*grid).table[cur].next].prev = _alias_cur;
			tail = grid->table[cur].next;
		}
		cur = grid->table[cur].next;
	}
	cur = tail;
	if (!((tail - 0x10001) == 0)) {
		return;
	}
	while (cur != 0xffff) {
		grid->table[cur].next = grid->table[cur].prev;
		cur = grid->table[cur].prev;
	}
}
