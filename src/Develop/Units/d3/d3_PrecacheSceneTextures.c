#include "Develop/Units/d3/d3_object.h"
extern unsigned char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl d3_VisitSceneNodes(int, int, int, void*);
int __cdecl d3_BuildFloorTileTextures(int);
int __cdecl d3_PrecacheObjectTextures();

/* ADDRESS: GOLD 0x00447860 */
void __cdecl d3_PrecacheSceneTextures(char buildFloor)
{
	unsigned int i;
	void* obj;
	typedef void (__stdcall* method_t)(void*);

	for (i = 0; i < d3_TextureBankCount; i++)
		d3_TextureBank[i * 0x80 + 0x68] &= 0x7f;
	obj = d3d_Device;
	((method_t) (*(void**) (*(char**) obj + 0x24)))(obj);
	d3_VisitSceneNodes((int) d3_ActiveScene, 0, 0x40, (void*) d3_PrecacheObjectTextures);
	obj = *(void**) &d3_CurrentFloor;
	if (obj != 0 && buildFloor != 0)
		d3_BuildFloorTileTextures((int) obj);
	obj = d3d_Device;
	((method_t) (*(void**) (*(char**) obj + 0x28)))(obj);
}
