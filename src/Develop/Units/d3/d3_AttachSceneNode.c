typedef struct Node {
#ifdef REBREW_GOLD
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
// SIZE 0x218

void __cdecl d3_AppendObjectSibling(Node* a, Node* b);
void __cdecl d3_RegisterSceneObjectTl(Node* b);

/* ADDRESS: GOLDTL 0x00439c00 */
/* ADDRESS: GOLDDE 0x00432b10 */
void __cdecl d3_AttachSceneNode(Node* a, Node* b)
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
