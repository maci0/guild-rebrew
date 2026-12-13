#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_TerrainDetailSetting;
extern char d3_FloorDetailStep;

/* ADDRESS: GOLDTL 0x00516de0 */
/* ADDRESS: GOLDDE 0x00501850 */
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force)
{
	unsigned char al;
	int oldmode;
	int unit;

	unit = 0;
	if (scene == 0) {
		return;
	}
	al = *(unsigned char*) (scene + 0x8036);
	oldmode = (al >> 2) & 7;
	if (d3_CurrentContextIndex == 0) {
		if (*(int*) scene == 0x40) {
			al = ((al & 0xe7) | 4);
			*(unsigned char*) (scene + 0x8036) = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
		else if (d2_CityMapWidth >= 0x780) {
			al = ((al & 0xe7) | 4);
			*(unsigned char*) (scene + 0x8036) = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
		else if (d3_TerrainDetailSetting == 0) {
			al = ((al & 0xf3) | 0x10);
			*(unsigned char*) (scene + 0x8036) = al;
			d3_FloorDetailStep = 4;
			unit = 4;
		}
		else if (d3_TerrainDetailSetting == 1) {
			al = ((al & 0xeb) | 8);
			*(unsigned char*) (scene + 0x8036) = al;
			d3_FloorDetailStep = 2;
			unit = 2;
		}
		else if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			*(unsigned char*) (scene + 0x8036) = al;
			d3_FloorDetailStep = 1;
			unit = 1;
		}
	}
	else {
		if (d3_TerrainDetailSetting == 2) {
			al = ((al & 0xe7) | 4);
			*(unsigned char*) (scene + 0x8036) = al;
			unit = 1;
		}
		else {
			al = ((al & 0xeb) | 8);
			*(unsigned char*) (scene + 0x8036) = al;
			unit = 2;
		}
	}
	if (oldmode != ((*(unsigned char*) (scene + 0x8036) >> 2) & 7) || force != 0) {
		d3_SetFloorDetailLevel(scene, (unit >> 1), 1);
	}
}
