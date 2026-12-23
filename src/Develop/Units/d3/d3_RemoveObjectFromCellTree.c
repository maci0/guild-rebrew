/* SIZE 0x8 */
typedef struct Link {
	char* e;
	struct Link* next;
} Link;

/* SIZE 0x44 */
typedef struct Cell {
	struct Cell* child[4];
	int pad[8];
	int count;
	int pad2[2];
	Link* head;
	Link* tail;
} Cell;

extern char d3_QuadtreeNodePool[];
extern char d3_QuadtreeLinkPool[];

void m_pool_free(void*, void*);

/* ADDRESS: GOLD 0x004586c0 */
/* ADDRESS: GOLDDE 0x004586d0 */
/* ADDRESS: GOLDDETL 0x0044a8b0 */
char d3_RemoveObjectFromCellTree(char* e, Cell* c)
{
	Link* l;
	Link* prev;
	unsigned int i;
	Cell* ch;

	prev = 0;
	for (l = c->head; l != 0; l = l->next) {
		if (l->e == e) {
			break;
		}
		prev = l;
	}
	if (l == 0) {
		return 1;
	}
	if (prev != 0) {
		prev->next = l->next;
	}
	else {
		c->head = l->next;
	}
	if (c->tail == l) {
		c->tail = prev;
	}
	c->count--;
	m_pool_free(d3_QuadtreeLinkPool, l);
	for (i = 0; i < 4; i++) {
		ch = c->child[i];
		if (ch != 0) {
			d3_RemoveObjectFromCellTree(e, ch);
			if (ch->count == 0) {
				m_pool_free(d3_QuadtreeNodePool, ch);
				c->child[i] = 0;
			}
		}
	}
#ifdef REBREW_GOLD
	e[0x213] &= ~4;
#else
	e[0x217] &= ~1;
#endif
	return 1;
}
