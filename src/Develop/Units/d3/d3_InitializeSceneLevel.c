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
	char *camera, *slot;
	volatile char *src, *dst;
	char c, flags;
	int i, zero;
	volatile int n;
	zero = 0;
	if (!level || level->f_80 || level->f_a4) {
		return 0;
	}
	camera = d3_SpawnObject(3, str_MegaCam);
	*(char**) (((char*) level) + 0x8c) = (char*) zero;
	*(char**) (((char*) level) + 0x90) = (char*) zero;
	*(char**) (((char*) level) + 0x94) = (char*) 0xc3800000;
	d3_SetNodePosition(camera, (float*) (((char*) level) + 0x8c));
	slot = ((char*) level) + 0x98;
	*(char**) (((char*) level) + 0x9c) = (char*) zero;
	*(char**) slot = (char*) zero;
	*(char**) (((char*) level) + 0xa0) = (char*) zero;
	d3_SetObjectRotation(camera, (float*) slot);
	flags = camera[0x210] | 3;
	*(char**) (camera + 0x208) = (char*) level;
	*(void**) (camera + 0x1f0) = (void*) 0xfc2700;
	*(void**) (camera + 0x1f4) = (void*) 0xfc5100;
	camera[0x210] = flags;
	level->f_88 = camera;
	level->f_84 = camera;
	level->f_80 = camera;
	level->f_a4 = (void*) 0xfb9280;
	level->f_a8 = (void*) 0xfb95e0;
	c = *(char*) 0x633450;
	level->f_3d8 = zero;
	level->f_3dc = c;
	*(int*) (((char*) level) + 0xbc) = 0x43480000;
	*(int*) (((char*) level) + 0xc0) = 0x43480000;
	*(int*) (((char*) level) + 0xc4) = 0x43480000;
	level->f_ac = zero;
	level->f_b8 = zero;
	level->f_b4 = zero;
	level->f_b0 = zero;
	level->f_c8 = zero;
	level->f_cc = zero;
	level->f_d0 = zero;
	level->f_d4 = zero;
	level->f_dc = zero;
	level->f_d8 = zero;
	slot = ((char*) level) + 0xe4;
	for (i = 0; i < 6; ++i) {
		*(int*) (slot - 4) = *(int*) (((char*) level) + 0xd4);
		*(int*) slot = *(int*) (((char*) level) + 0xd8);
		*(int*) (slot + 4) = *(int*) (((char*) level) + 0xdc);
		slot += 12;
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
		dst = slot + 0x14;
		memcpy(dst, src, n);
		slot += 0x60;
	}
	level->f_3cc = 4;
	level->f_3d0 = 15;
	return 1;
}
