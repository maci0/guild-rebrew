typedef struct D3_SCENE_NODE {
#ifdef REBREW_GOLD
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

void d3_AppendObjectSibling(D3_SCENE_NODE* a, D3_SCENE_NODE* b);
void d3_RegisterSceneObjectTl(D3_SCENE_NODE* b);

/* ADDRESS: GOLDTL 0x00439c00 */
/* ADDRESS: GOLDDE 0x00432b10 */
void d3_AttachSceneNode(D3_SCENE_NODE* a, D3_SCENE_NODE* b)
{
	b->root = a == 0;
	if (a != 0) {
		if (a->child != 0) {
			d3_AppendObjectSibling(a->child, b);
			b->parent = a;
			return;
		}
		a->child = b;
		b->parent = a;
		return;
	}
	d3_RegisterSceneObjectTl(b);
}
