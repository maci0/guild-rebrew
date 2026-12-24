#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_gold.h"
extern unsigned char g_633450;
extern unsigned char g_63373c;
void d3_UpdateFloorChunkLods(D3_FLOOR_GOLD*);
char* d3_AcquireFloorTileTexture(unsigned char*, unsigned int, unsigned int, unsigned int, unsigned int, void*);
void d3_EnsureTextureSurface(char*);
void* d3_LockSurface(void*, int);
void d3_BlitFloorTileCells(void*, void*);
void d3_UnlockSurface(void*);
void d3_BuildTextureMipMaps(void*, int);
void d3_PrecacheTexture(void*);

/* ADDRESS: GOLD 0x00446180 */
/* ADDRESS: GOLDDE 0x00446180 */
int d3_BuildFloorTileTextures(D3_FLOOR_GOLD* floor)
{
	int created;
	unsigned int size;
	unsigned int grid_side;
	unsigned char* texture_map;
	unsigned int row;
	unsigned int column;
	D3_FLOOR_CHUNK* chunk;
	unsigned int step;
	unsigned int nx;
	unsigned int ny;
	unsigned int x;
	unsigned int y;
	unsigned int base_x;
	unsigned int base_y;
	char* resource;
	char* description;
	void* buffer;

	created = 0;
	if (g_633450 == 0 || *(int*) &d3_ActiveCamera == 0) {
		return 0;
	}
	size = floor->floorCellSpan.u32;
	grid_side = floor->heightGridSide.u32;
	texture_map = floor->textureMap;
	d3_UpdateFloorChunkLods(floor);
	for (row = 0; row < 8; row++) {
		for (column = 0; column < 8; column++) {
			base_x = column * size;
			base_y = row * size;
			chunk = &floor->chunks[row][column];
			if (chunk->step == 0) {
				if (floor->renderFlags.u8 & 0x1c) {
					step = (floor->renderFlags.u8 >> 2) & 7;
				}
				else {
					step = 1;
				}
			}
			else {
				step = chunk->step;
			}
			if (step != 0) {
				ny = size / step + 1;
				/* Assigning nx in both arms keeps column in esi. */
				nx = column == 7 ? ny - 4 / step : ny;
				if (row == 7) {
					ny -= 4 / step;
				}
				for (y = 0; y < ny - 1; y++) {
					for (x = 0; x < nx - 1; x++) {
						resource = d3_AcquireFloorTileTexture(
							texture_map,
							grid_side,
							base_x + x * step,
							base_y + y * step,
							step,
							floor->pad_30
						);
						if (resource != 0 && *resource == 0x2a) {
							description = *(char**) (resource + 0x4c);
							if (description[0x40] == 0) {
								*(int*) (resource + 0x58) = 0;
								if (*(void**) (resource + 0x60) == 0) {
									d3_EnsureTextureSurface(resource);
								}
								buffer = d3_LockSurface(*(void**) (resource + 0x60), 0x20);
								if (buffer != 0) {
									d3_BlitFloorTileCells(buffer, description + 0x10);
									d3_UnlockSurface(*(void**) (resource + 0x60));
									if (g_63373c != 0) {
										d3_BuildTextureMipMaps(*(void**) (resource + 0x60), 0);
									}
									description[0x40] = 1;
									created++;
								}
							}
							if ((*(unsigned char*) (resource + 0x68) & 0x80) == 0) {
								d3_PrecacheTexture(*(void**) (resource + 0x64));
								*(unsigned char*) (resource + 0x68) |= 0x80;
							}
						}
					}
				}
			}
		}
	}
	return created;
}
