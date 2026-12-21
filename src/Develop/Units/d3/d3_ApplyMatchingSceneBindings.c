extern void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
extern unsigned char* g_entity_ptr;
/* ADDRESS: GOLD 0x0051d520 */
/* ADDRESS: GOLDDE 0x0051d4f0 */
unsigned char d3_ApplyMatchingSceneBindings(char* p)
{
	int offset;
	char* entry;
	for (offset = 0; offset < 0xa900; offset += 0xa9) {
		entry = *(char**) &g_entity_ptr + offset;
		if (*entry && *(int*) (p + 0x200) == *(int*) (entry + 1)) {
			d3_BindEntitySceneObject(p, entry, 2);
		}
	}
	return 1;
}
