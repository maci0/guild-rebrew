typedef struct Node {
#if defined(REBREW_GOLD)
	char pad0[0x1f0];
#else
	char pad0[0x1f4];
#endif
	struct Node* next;
	struct Node* prev;
	struct Node* parent;
	struct Node* child;
	char pad204[0x10];
	unsigned char root : 1;
} Node;
/* SIZE 0x218 */

/* ADDRESS: GOLD 0x0043cb20 */
/* ADDRESS: GOLDTL 0x00439ba0 */
/* ADDRESS: GOLDDE 0x00432ab0 */
void d3_AppendObjectSibling(Node* a, Node* b)
{
	Node* p;

	b->root = a->parent == 0;
	b->parent = a->parent;
	p = a;
	while (p->next != 0) {
		p = p->next;
	}
	p->next = b;
	b->prev = p;
}
