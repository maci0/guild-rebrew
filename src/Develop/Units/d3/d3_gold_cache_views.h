extern unsigned int d3_CurrentTick;
extern unsigned int d3_FloorCacheCapacity;
extern int d3_FloorCacheSlots;
#ifndef D3_GOLD_CACHE_VIEWS_H
#define D3_GOLD_CACHE_VIEWS_H

/* Inferred Gold views. Callers retain their native load types. */
#define GOLD_D3_TICK_ADDRESS ((int) &d3_CurrentTick)
#define GOLD_FLOOR_CACHE_CAPACITY (*(unsigned int*) ((int) &d3_FloorCacheCapacity))
#define GOLD_FLOOR_CACHE_SLOTS_ADDRESS ((int) &d3_FloorCacheSlots)
#define GOLD_FLOOR_CACHE_SLOTS (*(FLOOR_TILE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS)

/* SIZE 0x44 */
typedef struct {
	void* texture;
	unsigned int last_used_tick;
	unsigned int extent;
	unsigned int checksum;
	char pad10[0x14];
	char patches[25];
	char pad3d[3];
	unsigned char f40;
	char pad41[3];
} FLOOR_TILE_SLOT;

#endif
