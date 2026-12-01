#include "Develop/Units/d3/client_scene_loader.h"



void __cdecl d3_ReloadFloorTextures(int floor)
{
	if (floor == 0) {
		return;
	}
	d3_ReloadFloorTextureSlots(floor);
}
