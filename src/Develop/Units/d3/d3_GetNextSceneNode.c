/* Offsets of the link to the next object, of the parent and of the flags */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#define OBJECT_PARENT 0x1f8
#define OBJECT_LIST_FLAGS 0x210
#else
#define OBJECT_NEXT 0x1f4
#define OBJECT_PARENT 0x1fc
#define OBJECT_LIST_FLAGS 0x214
#endif

/* ADDRESS: GOLD 0x00438c30 */
/* ADDRESS: GOLDTL 0x00437890 */
/* ADDRESS: GOLDDETL 0x00430ae0 */
/* ADDRESS: GOLDDE 0x00438c30 */
char* d3_GetNextSceneNode(char* node)
{
	int mode;

	mode = *(int*) (node + OBJECT_PARENT);
	node = *(char**) (node + OBJECT_NEXT);
	if (mode == 0) {
		while (node != 0 && (node[OBJECT_LIST_FLAGS] & 1) == 0) {
			node = *(char**) (node + OBJECT_NEXT);
		}
	}
	return node;
}
