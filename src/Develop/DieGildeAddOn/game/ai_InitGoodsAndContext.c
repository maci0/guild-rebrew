#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x0047d9d0 */
int __cdecl ai_InitGoodsAndContext(void)
{
	*(int*) 0xf89580 = 0;
	*(int*) 0xf89584 = 0;
	sim_SetSyncParams(0xf89584, 6, 0, 0);
	*(int*) 0xf89594 = 0;
	if (!am_InitMethods()) {
		return 0;
	}
	*(int*) 0xf8a0f4 = 0;
	*(int*) 0xf8a0b0 = 0;
	*(int*) 0xf8a0e4 = 0x154;
	*(int*) 0xf8a0e0 = 0x156;
	*(int*) 0xf8a0e8 = 0x158;
	*(int*) 0xf8a0ec = 0x172;
	*(int*) 0xf8a0f0 = 0x16e;
	*(int*) 0xf8a0a0 = 0x174;
	*(int*) 0xf8a0a4 = 0x176;
	*(int*) 0xf8a0a8 = 0x15e;
	*(int*) 0xf8a0ac = 0x160;
	return 1;
}
