#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDDE 0x00456ae0 */
void __cdecl d2_InitDirtyRectOwner(char* p)
{
	gm_EntityMessageNoop();
	*(char**) (p + 0xb10) = p + 0x8c;
	*(int*) (p + 0xb18) = 0x62799c;
	*(char**) (p + 0xb1c) = p + 0x980;
	*(int*) (p + 0xb24) = 0x6279b0;
	*(char**) (p + 0xb28) = p + 0xa74;
	*(int*) (p + 0xb30) = 0x6279c4;
	*(unsigned short*) (p + 0x16b0) = 0;
	*(int*) (p + 0x16b4) = 0;
	*(int*) (p + 0x16ac) = 8;
	d2_ResetDirtyRectOwner(p);
}
