#include <string.h>
#include "Develop/Units/d3/d3_universe_view_gold.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_MegaCam[8];
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);

/* Inferred Gold level initialization; object and effect lists start at sentinels. */
/* ADDRESS: GOLD 0x004475f0 */
char d3_InitializeSceneLevel(D3_UNIVERSE_VIEW_GOLD* level)
{
	char *camera, *slot, *src;
	int i, n;
	if (!level || level->f_80 || level->f_a4) {
		return 0;
	}
	camera = d3_SpawnObject(3, str_MegaCam);
	level->f_8c = 0;
	level->f_90 = 0;
	level->f_94 = -256.0f;
	d3_SetNodePosition(camera, (float*) (((char*) level) + 0x8c));
	level->f_9c = 0;
	level->f_a0 = 0;
	d3_SetObjectRotation(camera, (float*) (((char*) level) + 0x98));
	level->f_98 = 0;
	camera[0x210] |= 3;
	*(char**) (camera + 0x208) = (char*) level;
	*(void**) (camera + 0x1f0) = d3_SceneRootSentinel;
	*(void**) (camera + 0x1f4) = (void*) 0xfc5100;
	level->f_88 = camera;
	level->f_84 = camera;
	level->f_80 = camera;
	level->f_a4 = (void*) 0xfb9280;
	level->f_a8 = (void*) 0xfb95e0;
	level->f_3d8 = 0;
	level->f_3dc = *(char*) 0x633450;
	level->f_bc = 200.0f;
	level->f_c0 = 200.0f;
	level->f_c4 = 200.0f;
	level->f_ac = 0;
	level->f_b8 = 0;
	level->f_b4 = 0;
	level->f_b0 = 0;
	level->f_c8 = 0;
	level->f_cc = 0;
	level->f_d0 = 0;
	level->f_d4 = 0;
	level->f_dc = 0;
	level->f_d8 = 0;
	src = ((char*) level) + 0xd4;
	slot = ((char*) level) + 0xe4;
	for (i = 0; i < 6; ++i) {
		*(int*) (slot - 4) = *(int*) src;
		*(int*) slot = *(int*) (src + 4);
		*(int*) (slot + 4) = *(int*) (src + 8);
		slot += 12;
		src = ((char*) level) + 0xd4;
	}
	src = ((char*) level) + 0xe0;
	n = 0x48;
	slot = ((char*) level) + 0x12c;
	for (i = 0; i < 7; ++i) {
		*(int*) (slot - 4) = *(int*) (((char*) level) + 0xbc);
		*(int*) slot = *(int*) (((char*) level) + 0xc0);
		*(int*) (slot + 4) = *(int*) (((char*) level) + 0xc4);
		*(int*) (slot + 8) = *(int*) (((char*) level) + 0xc8);
		*(int*) (slot + 0xc) = *(int*) (((char*) level) + 0xcc);
		*(int*) (slot + 0x10) = *(int*) (((char*) level) + 0xd0);
		memcpy(slot + 0x14, src, n);
		slot += 0x60;
	}
	level->f_3cc = 4;
	level->f_3d0 = 15;
	return 1;
}
