// SIZE 0x70
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
typedef struct Item {
	char pad[0x54];
	unsigned char flags;
	char pad2[0x1b];
} Item;

extern char* d3_TextureBank;

void __cdecl d3_TraverseSceneObjects(int, int, int, void*);
#include "Develop/Units/d3/d3_d3d.h"

/* ADDRESS: GOLDDE 0x0043b680 */
void __cdecl d3_PrecacheAllSceneTextures(int flag)
{
	unsigned int i;

	for (i = 0; i < d3_TextureBankCount; i++) {
		((Item*)d3_TextureBank)[i].flags &= 0xbf;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x40, d3_PrecacheObjectTextures);
}
