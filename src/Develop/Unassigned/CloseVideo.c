char* FindVideoById(int id);
void ReleaseVideoInterfaces(char* v);
struct Node;
void FreeVideoListNode(struct Node* node);

/* ADDRESS: GOLDTL 0x0041f5f0 */
/* ADDRESS: GOLDDE 0x0041c820 */
int CloseVideo(int id)
{
	char* node;

	node = FindVideoById(id);
	if (node != 0) {
		ReleaseVideoInterfaces(node);
		FreeVideoListNode((struct Node*)node);
		return 1;
	}
	return 0;
}
