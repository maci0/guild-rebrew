typedef struct D3_SCENE_NODE {
#if defined(REBREW_GOLD)
	char pad0[0x1f0];
#else
	char pad0[0x1f4];
#endif
	struct D3_SCENE_NODE* next;
	struct D3_SCENE_NODE* prev;
	struct D3_SCENE_NODE* parent;
	struct D3_SCENE_NODE* child;
	char pad204[0x10];
	unsigned char root : 1;
} D3_SCENE_NODE;
/* SIZE 0x218 */

/* ADDRESS: GOLD 0x0043cb20 */
/* ADDRESS: GOLDTL 0x00439ba0 */
/* ADDRESS: GOLDDE 0x00432ab0 */
void d3_AppendObjectSibling(D3_SCENE_NODE* a, D3_SCENE_NODE* b)
{
	D3_SCENE_NODE* p;

	b->root = a->parent == 0;
	b->parent = a->parent;
	p = a;
	while (p->next != 0) {
		p = p->next;
	}
	p->next = b;
	b->prev = p;
}
