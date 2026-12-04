typedef struct Item {
	char pad0[0x48];
	int refs;
	int size;
} Item;
// SIZE 0x50

typedef struct Group {
	char pad0[0x24];
	int count;
	Item** items;
	int pad2c;
	void* extra;
} Group;
// SIZE 0x34

extern int d2_TextureMemoryBytes;
extern int d2_TextureSurfaceCount;

void __cdecl d2_ReleaseSurface(Item* p);
void __cdecl m_FreeTracked(void* p);

/* ADDRESS: GOLDTL 0x0047ac60 */
/* ADDRESS: GOLDDE 0x00469c50 */
void __cdecl d2_ReleaseSurfaceGroup(Group* g)
{
	int i;

	for (i = 0; i < g->count; i++) {
		g->items[i]->refs--;
		if (g->items[i]->refs <= 0) {
			d2_TextureMemoryBytes -= g->items[i]->size;
			d2_ReleaseSurface(g->items[i]);
			d2_TextureSurfaceCount--;
		}
	}
	m_FreeTracked(g->extra);
	g->extra = 0;
	m_FreeTracked(g->items);
	g->items = 0;
	m_FreeTracked(g);
}
