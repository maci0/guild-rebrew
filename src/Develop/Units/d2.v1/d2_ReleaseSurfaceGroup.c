typedef struct Item {
	char pad0[0x48];
	int refs;
	int size;
} Item;
/* SIZE 0x50 */

typedef struct Group {
	char pad0[0x24];
	int count;
	Item** items;
	int pad2c;
	void* extra;
} Group;
/* SIZE 0x34 */

extern int d2_TextureMemoryBytes;
extern int d2_TextureSurfaceCount;

void d2_ReleaseSurface(Item* p);
void m_FreeTracked(void* p);

/* ADDRESS: GOLDTL 0x0047ac60 */
/* ADDRESS: GOLDDETL 0x00469c50 */
void d2_ReleaseSurfaceGroup(Group* surfaceGroup, void* unused)
{
	int itemIndex;

	for (itemIndex = 0; itemIndex < surfaceGroup->count; itemIndex++) {
		surfaceGroup->items[itemIndex]->refs--;
		if (surfaceGroup->items[itemIndex]->refs <= 0) {
			d2_TextureMemoryBytes -= surfaceGroup->items[itemIndex]->size;
			d2_ReleaseSurface(surfaceGroup->items[itemIndex]);
			d2_TextureSurfaceCount--;
		}
	}
	m_FreeTracked(surfaceGroup->extra);
	surfaceGroup->extra = 0;
	m_FreeTracked(surfaceGroup->items);
	surfaceGroup->items = 0;
	m_FreeTracked(surfaceGroup);
}
