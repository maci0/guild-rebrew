typedef struct D3_SCENE_NODE {
#ifdef REBREW_GOLD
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

void d3_AppendObjectSibling(D3_SCENE_NODE* a, D3_SCENE_NODE* b);
void d3_RegisterSceneObjectTl(D3_SCENE_NODE* b);

/* ADDRESS: GOLDTL 0x00439c00 */
/* ADDRESS: GOLDDETL 0x00432b10 */
/* ADDRESS: GOLDDE 0x0043cb80 */
void d3_AttachSceneNode(D3_SCENE_NODE* a, D3_SCENE_NODE* b)
{
	b->isRoot = a == 0;
	if (a != 0) {
		if (a->firstChild != 0) {
			d3_AppendObjectSibling(a->firstChild, b);
			b->parent = a;
			return;
		}
		a->firstChild = b;
		b->parent = a;
		return;
	}
	d3_RegisterSceneObjectTl(b);
}
