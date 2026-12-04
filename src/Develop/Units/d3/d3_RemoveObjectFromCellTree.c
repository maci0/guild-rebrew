

// SIZE 0x8
typedef struct Link {
	char* e;
	struct Link* next;
} Link;

// SIZE 0x44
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

void __cdecl m_pool_free(void*, void*);

/* ADDRESS: GOLDDE 0x0044a8b0 */
char __cdecl d3_RemoveObjectFromCellTree(char* e, Cell* c)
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
	} else {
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
	e[0x217] &= ~1;
	return 1;
}
