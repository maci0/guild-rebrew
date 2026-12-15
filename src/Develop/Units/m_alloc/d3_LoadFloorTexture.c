#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"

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
} D3_FLOOR_TL_VIEW;
/* SIZE 0x50 */

int d3_ResolveTexturePath(char* name);
int d3_LoadOrReuseTexture(char* name, D3_FLOOR_TINT tint, int a, int b);
void d3_LoadTextureSurfaceTl(int anim);

/* ADDRESS: GOLDTL 0x0043f7e0 */
/* ADDRESS: GOLDDE 0x00438390 */
int d3_LoadFloorTexture(D3_FLOOR_TL_VIEW* floorView, char* textureName, int textureSlot)
{
	D3_FLOOR_TINT tint;
	char lookupBuffer[0x100];
	char texturePath[0x100];

	if (textureSlot < 0) {
		for (textureSlot = 0; ((D3_FLOOR_TL*) floorView)->textureNames[textureSlot * 0x40] != 0; textureSlot++) {
		}
	}
	if (textureSlot < 8) {
		strcpy(((D3_FLOOR_TL*) floorView)->textureNames + textureSlot * 0x40, "");
		if (floorView->anims[textureSlot] != 0) {
			d3_ReleaseTexture(floorView->anims[textureSlot]);
			floorView->anims[textureSlot] = 0;
		}
		strcpy(texturePath, textureName);
		strcat(texturePath, "_high");
		if (d3_ResolveTexturePath(texturePath) != 0) {
			strncpy(((D3_FLOOR_TL*) floorView)->textureNames + textureSlot * 0x40, textureName, 0x40);
			strcpy(lookupBuffer, textureName);
			strcat(lookupBuffer, "_high");
			if (d3_ResolveTexturePath(lookupBuffer) != 0) {
				*(int*) &tint = 0;
				tint.level = 0xff;
				floorView->anims[textureSlot] = d3_LoadOrReuseTexture(lookupBuffer, tint, 0, 0);
				if (floorView->anims[textureSlot] != 0) {
					d3_LoadTextureSurfaceTl(floorView->anims[textureSlot]);
					return textureSlot;
				}
			}
			else {
				strcat(lookupBuffer, " not found (FloorTexture)!");
			}
			return textureSlot;
		}
		sprintf(lookupBuffer, "Floor-Texture \"%s\" not found!", textureName);
	}
	return -1;
}
