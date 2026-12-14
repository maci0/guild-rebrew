#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_resources.h"

#include <stdio.h>
#include <string.h>

typedef struct {
	unsigned char level;
	unsigned char pad1;
	unsigned char pad2;
	unsigned char pad3;
} D3_FLOOR_TINT;
/* SIZE 0x4 */

typedef struct {
	char pad0000[0x30];
	int anims[8];
	char pad0050[0x7e24 - 0x50];
	char names[8][0x40];
} D3_FLOOR_TL_VIEW;
/* SIZE 0x8024 */

int d3_ResolveTexturePath(char* name);
int d3_LoadOrReuseTexture(char* name, D3_FLOOR_TINT tint, int a, int b);
void d3_LoadTextureSurfaceTl(int anim);

/* ADDRESS: GOLDTL 0x0043f7e0 */
/* ADDRESS: GOLDDE 0x00438390 */
int d3_LoadFloorTexture(D3_FLOOR_TL_VIEW* o, char* name, int slot)
{
	D3_FLOOR_TINT tint;
	char msg[0x100];
	char path[0x100];

	if (slot < 0) {
		for (slot = 0; o->names[slot][0] != 0; slot++) {
		}
	}
	if (slot < 8) {
		strcpy(o->names[slot], "");
		if (o->anims[slot] != 0) {
			d3_ReleaseTexture(o->anims[slot]);
			o->anims[slot] = 0;
		}
		strcpy(path, name);
		strcat(path, "_high");
		if (d3_ResolveTexturePath(path) != 0) {
			strncpy(o->names[slot], name, 0x40);
			strcpy(msg, name);
			strcat(msg, "_high");
			if (d3_ResolveTexturePath(msg) != 0) {
				*(int*) &tint = 0;
				tint.level = 0xff;
				o->anims[slot] = d3_LoadOrReuseTexture(msg, tint, 0, 0);
				if (o->anims[slot] != 0) {
					d3_LoadTextureSurfaceTl(o->anims[slot]);
					return slot;
				}
			}
			else {
				strcat(msg, " not found (FloorTexture)!");
			}
			return slot;
		}
		sprintf(msg, "Floor-Texture \"%s\" not found!", name);
	}
	return -1;
}
