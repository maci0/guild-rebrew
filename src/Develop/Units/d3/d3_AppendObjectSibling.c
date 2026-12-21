typedef struct D3_SCENE_NODE {
#if defined(REBREW_GOLD)
	char pad0[0x1f0];
#else
	char pad0[0x1f4];
#endif
	struct D3_SCENE_NODE* nextSibling;
	struct D3_SCENE_NODE* previousSibling;
	struct D3_SCENE_NODE* parent;
	struct D3_SCENE_NODE* firstChild;
	char pad204[0x10];
	unsigned char isRoot : 1;
} D3_SCENE_NODE;
/* SIZE 0x218 */

/* ADDRESS: GOLD 0x0043cb20 */
/* ADDRESS: GOLDTL 0x00439ba0 */
/* ADDRESS: GOLDDETL 0x00432ab0 */
/* ADDRESS: GOLDDE 0x0043cb20 */
void d3_AppendObjectSibling(D3_SCENE_NODE* a, D3_SCENE_NODE* b)
{
	D3_SCENE_NODE* p;

	b->isRoot = a->parent == 0;
	b->parent = a->parent;
	p = a;
	while (p->nextSibling != 0) {
		p = p->nextSibling;
	}
	p->nextSibling = b;
	b->previousSibling = p;
}
