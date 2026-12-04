#ifdef REBREW_GOLD
#define VA_454560 0x457c20
#else
#define VA_454560 0x454560
#endif

extern char d3_QuadtreeLinkPool[];
extern char d3_QuadtreeNodePool[];

void __cdecl m_pool_free(int* pool, void* p);

/* ADDRESS: GOLD 0x00457c20 */
/* ADDRESS: GOLDTL 0x00454560 */
/* ADDRESS: GOLDDE 0x00449e10 */
void __cdecl d3_FreeQuadtreeNode(char** n)
{
	char* p;
	char* nx;
	unsigned int i;

	if (n != 0) {
		p = n[0xf];
		while (p != 0) {
			nx = *(char**) (p + 4);
			m_pool_free(&(*(int*)d3_QuadtreeLinkPool), p);
			p = nx;
		}
		for (i = 0; i < 4; i++) {
			if (n[i] != 0) {
				d3_FreeQuadtreeNode((char**) n[i]);
			}
		}
		m_pool_free(&(*(int*)d3_QuadtreeNodePool), n);
	}
}
