#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_TerrainDetailSetting;
extern char d3_FloorDetailStep;

#if defined(REBREW_GOLD)
extern unsigned char g_633751;
void d3_SetFloorRenderMode(int obj, unsigned char tag, unsigned char flag);

/* Gold also selects the floor tile texture resolution: 0x80 at detail step 4, else 0x40. */
/* ADDRESS: GOLD 0x005135c0 */
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force)
{
	unsigned char al;
	int oldmode;
	int unit;
	unsigned int resolution;
	unsigned int current;

	resolution = 0;
	unit = 0;
	if (scene == 0) {
		return;
	}
	al = ((D3_FLOOR_GOLD*) scene)->renderFlags.u8;
	oldmode = (al >> 2) & 7;
	current = d3_FloorTileTexResolution << g_633751;
	if (d3_CurrentContextIndex == 0) {
		if (*(int*) scene == 0x40) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 1;
			unit = 1;
			resolution = 0x40;
		}
		else if (d2_CityMapWidth >= 0x780) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 1;
			unit = 1;
			resolution = 0x40;
		}
		else if (d3_TerrainDetailSetting == 0) {
			al = ((al & 0xf3) | 0x10);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 4;
			unit = 4;
			resolution = 0x80;
		}
		else if (d3_TerrainDetailSetting == 1) {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 2;
			unit = 2;
			resolution = 0x40;
		}
		else if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			d3_FloorDetailStep = 1;
			unit = 1;
			resolution = 0x40;
		}
	}
	else {
		if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			unit = 1;
		}
		else {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_GOLD*) scene)->renderFlags.u8 = al;
			unit = 2;
		}
		resolution = 0x40;
	}
	if (resolution != current || force != 0) {
		d3_SetFloorTextureResolution(resolution);
	}
	if (oldmode != ((((D3_FLOOR_GOLD*) scene)->renderFlags.u8 >> 2) & 7) || force != 0) {
		d3_SetFloorRenderMode((int) scene, (unsigned char) (unit >> 1), 1);
	}
}
#else
/* ADDRESS: GOLDTL 0x00516de0 */
/* ADDRESS: GOLDDETL 0x00501850 */
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force)
{
	unsigned char al;
	int oldmode;
	int unit;

	unit = 0;
	if (scene == 0) {
		return;
	}
	al = ((D3_FLOOR_TL*) scene)->renderFlags;
	oldmode = (al >> 2) & 7;
	if (d3_CurrentContextIndex == 0) {
		if (*(int*) scene == 0x40) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
		else if (d2_CityMapWidth >= 0x780) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
		else if (d3_TerrainDetailSetting == 0) {
			al = ((al & 0xf3) | 0x10);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 4;
			unit = 4;
		}
		else if (d3_TerrainDetailSetting == 1) {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 2;
			unit = 2;
		}
		else if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
	}
	else {
		if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			unit = 1;
		}
		else {
			al = ((al & 0xeb) | 8);
			((D3_FLOOR_TL*) scene)->renderFlags = al;
			unit = 2;
		}
	}
	if (oldmode != ((((D3_FLOOR_TL*) scene)->renderFlags >> 2) & 7) || force != 0) {
		d3_SetFloorDetailLevel(scene, (unit >> 1), 1);
	}
}
#endif
